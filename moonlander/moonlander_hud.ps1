# ==============================================================================
# moonlander_hud.ps1: Native In-Process Borderless HUD for ZSA Moonlander.
# Centered, zero window decorations, instant latency.
# Press Layer 2 + '/' (Ctrl+Alt+Shift+/) to toggle.
# Press 'Esc' or click outside to immediately dismiss.
#
# Notes on the fixes vs. the first prototype:
#  * RegisterHotKey runs in OnHandleCreated (forced via CreateHandle in the
#    constructor), NOT in the Form.Load event. Load only fires on the first
#    Show(), and the form stays hidden, so the old hotkey never registered.
#  * The script instantiates the ApplicationContext with -ArgumentList.
# ==============================================================================

param(
    [string]$Path = "$PSScriptRoot\cheat_sheet.svg"
)

Add-Type -AssemblyName System.Windows.Forms, System.Drawing

if (-not (Test-Path $Path)) {
    $alt = Join-Path $HOME "git\keybinds\moonlander\cheat_sheet.svg"
    if (Test-Path $alt) { $Path = $alt }
}

$Path = (Resolve-Path $Path).Path
Write-Host "==========================================================" -ForegroundColor Cyan
Write-Host "  ZSA Moonlander Instant HUD (Pure In-Process Window)" -ForegroundColor Cyan
Write-Host "==========================================================" -ForegroundColor Cyan
Write-Host "  Target SVG:  $Path"
Write-Host "  Show/Hide:   Hold Layer 2 and tap '/'  (Ctrl+Alt+Shift+/)"
Write-Host "  Dismiss:     Press 'Esc' or click outside"
Write-Host "  To Exit:     Press Ctrl + C in this terminal" -ForegroundColor Yellow
Write-Host ""

$csharp = @"
using System;
using System.Drawing;
using System.IO;
using System.Runtime.InteropServices;
using System.Windows.Forms;

public class CheatSheetHud : Form, IMessageFilter {
    [DllImport("user32.dll")] public static extern bool RegisterHotKey(IntPtr hWnd, int id, uint fsModifiers, uint vk);
    [DllImport("user32.dll")] public static extern bool UnregisterHotKey(IntPtr hWnd, int id);
    [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr hWnd);
    [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
    [DllImport("user32.dll")] public static extern bool IsChild(IntPtr hWndParent, IntPtr hWnd);

    private const int HotkeyId = 9001;
    private const int WM_HOTKEY = 0x0312;
    private const int WM_KEYDOWN = 0x0100;
    private const int VK_ESCAPE = 0x1B;
    // MOD_ALT (1) | MOD_CONTROL (2) | MOD_SHIFT (4) = 7; VK_OEM_2 ('/') = 0xBF
    private const uint MOD_COMBO = 7;
    private const uint VK_OEM_2 = 0xBF;

    private WebBrowser _browser;
    private string _svgPath;
    private bool _armed;

    public CheatSheetHud(string svgPath) {
        _svgPath = svgPath;

        this.FormBorderStyle = FormBorderStyle.None;
        this.StartPosition = FormStartPosition.CenterScreen;
        this.ShowInTaskbar = false;
        this.TopMost = true;
        this.BackColor = Color.FromArgb(15, 23, 42); // #0f172a, matches SVG background

        // ~92% of working-area height, 1275:1650 aspect ratio
        Rectangle screen = Screen.PrimaryScreen.WorkingArea;
        int h = (int)(screen.Height * 0.92);
        int w = (int)(h * (1275.0 / 1650.0));
        this.Size = new Size(w, h);

        _browser = new WebBrowser();
        _browser.Dock = DockStyle.Fill;
        _browser.ScrollBarsEnabled = false;
        _browser.IsWebBrowserContextMenuEnabled = false;
        _browser.AllowWebBrowserDrop = false;
        this.Controls.Add(_browser);

        // Click outside (focus lost) dismisses. Only armed once the window has
        // actually been activated; otherwise a Deactivate fired during Show()
        // (focus-steal race) would hide the HUD before the user ever sees it.
        this.Activated += (s, e) => { _armed = true; };
        this.Deactivate += (s, e) => {
            // The embedded WebBrowser is a child HWND and can take focus, which
            // fires Deactivate on the form. Only dismiss when the foreground
            // window is truly outside the HUD (not the form or one of its children).
            if (!_armed || !this.Visible) return;
            this.BeginInvoke((MethodInvoker)delegate {
                IntPtr fg = GetForegroundWindow();
                bool inside = fg == this.Handle || IsChild(this.Handle, fg);
                if (_armed && this.Visible && !inside) {
                    _armed = false;
                    this.Hide();
                    Console.WriteLine("[HUD] dismissed (focus lost to " + fg + ")");
                } else {
                    Console.WriteLine("[HUD] deactivate ignored (fg=" + fg + " inside=" + inside + ")");
                }
            });
        };

        // Esc dismisses from anywhere in this thread's message loop
        Application.AddMessageFilter(this);

        // Force the HWND to exist now so RegisterHotKey can run immediately
        this.CreateHandle();
        LoadSvg();
    }

    protected override void OnHandleCreated(EventArgs e) {
        base.OnHandleCreated(e);
        bool ok = RegisterHotKey(this.Handle, HotkeyId, MOD_COMBO, VK_OEM_2);
        Console.WriteLine(ok
            ? "[OK] Global hotkey registered (Ctrl+Alt+Shift+/)."
            : "[WARN] Hotkey Ctrl+Alt+Shift+/ registration failed. Another app may own it.");
        Console.WriteLine("[OK] Listening. Press Layer 2 + '/' now.");
    }

    private void LoadSvg() {
        try {
            string rawSvg = File.ReadAllText(_svgPath);
            string html = "<!DOCTYPE html><html><head><meta http-equiv=\"X-UA-Compatible\" content=\"IE=edge\">" +
                "<style>" +
                "html, body { margin: 0; padding: 0; width: 100%; height: 100%; overflow: hidden; background: #0f172a; }" +
                "svg { width: 100%; height: 100%; display: block; }" +
                "</style></head><body>" +
                rawSvg +
                "</body></html>";
            _browser.DocumentText = html;
        } catch (Exception ex) {
            Console.WriteLine("[ERROR] Failed to load SVG: " + ex.Message);
        }
    }

    public bool PreFilterMessage(ref Message m) {
        if (m.Msg == WM_KEYDOWN && m.WParam.ToInt32() == VK_ESCAPE && this.Visible) {
            this.Hide();
            return true; // swallow Esc
        }
        return false;
    }

    protected override void WndProc(ref Message m) {
        if (m.Msg == WM_HOTKEY && m.WParam.ToInt32() == HotkeyId) {
            Toggle();
            return;
        }
        base.WndProc(ref m);
    }

    public void Toggle() {
        if (this.Visible) {
            _armed = false;
            this.Hide();
            Console.WriteLine("[HUD] hidden");
        } else {
            _armed = false;
            this.Show();
            this.Activate();
            SetForegroundWindow(this.Handle);
            Console.WriteLine("[HUD] shown");
        }
    }

    protected override void OnFormClosing(FormClosingEventArgs e) {
        // Never destroy on user close; hide so the hotkey can always reopen it
        if (e.CloseReason == CloseReason.UserClosing) {
            e.Cancel = true;
            this.Hide();
            return;
        }
        UnregisterHotKey(this.Handle, HotkeyId);
        Application.RemoveMessageFilter(this);
        base.OnFormClosing(e);
    }
}

public class HudContext : ApplicationContext {
    private CheatSheetHud _form;
    public HudContext(string svgPath) {
        _form = new CheatSheetHud(svgPath);
    }
}
"@

if (-not ([System.Management.Automation.PSTypeName]'CheatSheetHud').Type) {
    Add-Type -TypeDefinition $csharp -ReferencedAssemblies "System.Windows.Forms", "System.Drawing"
}

$context = New-Object -TypeName HudContext -ArgumentList $Path
[System.Windows.Forms.Application]::Run($context)
