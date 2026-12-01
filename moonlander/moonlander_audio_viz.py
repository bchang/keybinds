#!/usr/bin/env python3
"""
ZSA Moonlander Layer 1 Left-Hand Audio Spectrum Visualizer Daemon.

Captures system audio output (via PipeWire/PulseAudio `parec --monitor-stream`
or default monitor source on Linux, or `ffmpeg`/loopback), computes a 7-band
logarithmic FFT spectrum (matching the 7 columns of the Moonlander's left hand),
and streams 8-byte Raw HID frames `[0xA5, b0, b1, b2, b3, b4, b5, b6]` to the
keyboard at ~30 FPS.

When audio stops or is silent for >1.5s, the daemon stops sending packets so
the Moonlander automatically falls back to its procedural Layer 1 animations.
"""

import argparse
import glob
import math
import os
import struct
import subprocess
import sys
import time
from typing import List, Optional

ZSA_VID = 0x3297
MOONLANDER_PIDS = (0x1969, 0x1972)
RAW_USAGE_PAGE = 0xFF60
AUDIO_HID_MAGIC = 0xA5
RAW_PACKET_SIZE = 32


def find_moonlander_hidraw() -> Optional[str]:
    """Locate the Linux /dev/hidrawN node corresponding to Moonlander Raw HID (0xFF60)."""
    for sys_path in sorted(glob.glob("/sys/class/hidraw/hidraw*")):
        uevent_path = os.path.join(sys_path, "device", "uevent")
        rd_path = os.path.join(sys_path, "device", "report_descriptor")
        if not os.path.exists(uevent_path):
            continue
        try:
            with open(uevent_path, "r", encoding="utf-8") as f:
                uevent = f.read().upper()
            if not any(f"{ZSA_VID:04X}:{pid:04X}" in uevent for pid in MOONLANDER_PIDS):
                continue
            if os.path.exists(rd_path):
                with open(rd_path, "rb") as rf:
                    desc = rf.read()
                # Usage Page 0xFF60 in HID report descriptor is encoded as 0x06 0x60 0xFF
                if b"\x06\x60\xff" not in desc:
                    continue
            dev_name = os.path.basename(sys_path)
            return f"/dev/{dev_name}"
        except OSError:
            continue
    return None


def compute_7_bands(samples: List[int], sample_rate: int) -> List[int]:
    """Compute 7 logarithmic frequency band levels (0..255) using Goertzel / DFT bins."""
    n = len(samples)
    if n == 0:
        return [0] * 7

    # Apply Hann window and normalize to [-1.0, 1.0]
    windowed = [
        (samples[i] / 32768.0) * (0.5 - 0.5 * math.cos(2.0 * math.pi * i / (n - 1)))
        for i in range(n)
    ]

    # Center frequencies (Hz) for the 7 left-hand columns (Sub-bass -> Brilliance)
    center_freqs = [60.0, 140.0, 320.0, 750.0, 1700.0, 4000.0, 9000.0]
    band_gains = [1.2, 1.4, 1.6, 2.0, 2.5, 3.2, 4.0]
    levels: List[int] = []

    for freq, gain in zip(center_freqs, band_gains):
        k = int(0.5 + (n * freq) / sample_rate)
        w = (2.0 * math.pi * k) / n
        cosine = math.cos(w)
        coeff = 2.0 * cosine
        q0 = 0.0
        q1 = 0.0
        q2 = 0.0
        for x in windowed:
            q0 = coeff * q1 - q2 + x
            q2 = q1
            q1 = q0
        mag_sq = q1 * q1 + q2 * q2 - q1 * q2 * coeff
        mag = math.sqrt(max(0.0, mag_sq)) / (n * 0.15)
        scaled = int(min(255.0, max(0.0, math.sqrt(mag * gain) * 255.0)))
        levels.append(scaled)

    return levels


def get_default_monitor_source() -> Optional[str]:
    """Return the PulseAudio/PipeWire monitor source for the default output sink."""
    try:
        sink = subprocess.check_output(
            ["pactl", "get-default-sink"], text=True, stderr=subprocess.DEVNULL
        ).strip()
        if sink:
            return f"{sink}.monitor"
    except (OSError, subprocess.CalledProcessError):
        pass
    return None


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Stream 7-band system audio spectrum to ZSA Moonlander Layer 1 over USB Raw HID."
    )
    parser.add_argument(
        "--device",
        help="Explicit /dev/hidrawN path (auto-detected if omitted).",
    )
    parser.add_argument(
        "--source",
        help="PulseAudio/PipeWire monitor source name (auto-detected from default sink if omitted).",
    )
    parser.add_argument(
        "--fps",
        type=int,
        default=30,
        help="Frame rate for spectrum updates (default: 30).",
    )
    parser.add_argument(
        "--demo",
        action="store_true",
        help="Run a synthetic sine-wave spectrum demo without capturing audio.",
    )
    args = parser.parse_args()

    hid_path = args.device or find_moonlander_hidraw()
    if not hid_path:
        print(
            "Error: Could not find ZSA Moonlander Raw HID interface (0x3297:0x1969, usage page 0xFF60).",
            file=sys.stderr,
        )
        return 1

    print(f"Connected to Moonlander Raw HID at {hid_path}")
    sample_rate = 16000
    chunk_samples = max(256, sample_rate // args.fps)
    smoothed = [0.0] * 7

    with open(hid_path, "wb", buffering=0) as hid_dev:
        if args.demo:
            print("Running synthetic 7-band EQ demo (Ctrl+C to stop)...")
            t0 = time.monotonic()
            try:
                while True:
                    t = time.monotonic() - t0
                    bands = [
                        int((math.sin(t * 4.0 + i * 0.7) * 0.5 + 0.5) * 255)
                        for i in range(7)
                    ]
                    payload = bytes([0x00, AUDIO_HID_MAGIC] + bands + [0] * (RAW_PACKET_SIZE - 8))
                    hid_dev.write(payload)
                    time.sleep(1.0 / args.fps)
            except KeyboardInterrupt:
                return 0

        source = args.source or get_default_monitor_source()
        cmd = ["parec", "--raw", "--format=s16le", f"--rate={sample_rate}", "--channels=1"]
        if source:
            cmd.extend(["-d", source])
            print(f"Capturing system audio monitor from: {source}")
        else:
            print("Capturing from default PulseAudio/PipeWire source...")

        proc = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
        bytes_per_chunk = chunk_samples * 2
        try:
            while True:
                raw = proc.stdout.read(bytes_per_chunk) if proc.stdout else b""
                if len(raw) < bytes_per_chunk:
                    break
                samples = list(struct.unpack(f"<{chunk_samples}h", raw))
                target_bands = compute_7_bands(samples, sample_rate)

                # Fast attack, smooth decay
                for i in range(7):
                    if target_bands[i] > smoothed[i]:
                        smoothed[i] = smoothed[i] * 0.35 + target_bands[i] * 0.65
                    else:
                        smoothed[i] = smoothed[i] * 0.75 + target_bands[i] * 0.25

                out_bands = [int(round(v)) for v in smoothed]
                # Only transmit when audio is non-silent so idle keyboard falls back to procedural animations
                if max(out_bands) >= 8:
                    payload = bytes([0x00, AUDIO_HID_MAGIC] + out_bands + [0] * (RAW_PACKET_SIZE - 8))
                    hid_dev.write(payload)
        except KeyboardInterrupt:
            pass
        finally:
            proc.terminate()

    return 0


if __name__ == "__main__":
    sys.exit(main())
