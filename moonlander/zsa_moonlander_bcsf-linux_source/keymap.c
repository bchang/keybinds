#include QMK_KEYBOARD_H
#include "version.h"
#include <lib/lib8tion/lib8tion.h>
#define MOON_LED_LEVEL LED_LEVEL
#ifndef ZSA_SAFE_RANGE
#define ZSA_SAFE_RANGE SAFE_RANGE
#endif

enum custom_keycodes {
  RGB_SLD = ZSA_SAFE_RANGE,
  L1_ANIM_NEXT,  // Cycle to next Layer 1 left-hand procedural animation (locks selection)
  L1_ANIM_RAND,  // Resume random animation pick each time Layer 1 is entered
  L1_ANIM_0,     // Lock Layer 1 Animation 0: Aurora Wave
  L1_ANIM_1,     // Lock Layer 1 Animation 1: Starlight Twinkle
  L1_ANIM_2,     // Lock Layer 1 Animation 2: Digital Rain
  L1_ANIM_3,     // Lock Layer 1 Animation 3: Plasma Ripple
};




const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [0] = LAYOUT_moonlander(
    // Left Hand                                                                                                    // Right Hand
    KC_GRAVE,       KC_1,           KC_2,           KC_3,           KC_4,           KC_5,           CW_TOGG,
    KC_EQUAL,       KC_6,           KC_7,           KC_8,           KC_9,           KC_0,           KC_MINUS,

    LT(1, KC_TAB),  KC_Q,           KC_W,           KC_E,           KC_R,           KC_T,           KC_RIGHT_SHIFT,
    KC_LBRC,        KC_Y,           KC_U,           KC_I,           KC_O,           KC_P,           KC_BSLS,

    KC_LEFT_CTRL,   KC_A,           KC_S,           KC_D,           KC_F,           KC_G,           KC_RIGHT_CTRL,
    KC_RBRC,        KC_H,           KC_J,           KC_K,           KC_L,           KC_SCLN,        KC_QUOTE,

    KC_LEFT_SHIFT,  KC_Z,           KC_X,           KC_C,           KC_V,           KC_B,
                    KC_N,           KC_M,           KC_COMMA,       KC_DOT,         KC_SLASH,       KC_RIGHT_SHIFT,

    KC_LEFT_CTRL,   KC_LEFT_GUI,    KC_LEFT_ALT,    MO(2),          MO(2),          KC_BSPC,
    KC_DELETE,                      KC_LEFT,        KC_RIGHT,       KC_DOWN,        KC_UP,          KC_RIGHT_CTRL,

    KC_SPACE,       KC_RIGHT_GUI,   KC_RIGHT_ALT,
    LCTL(KC_PAGE_UP), LCTL(KC_PGDN), KC_ENTER
  ),

  [1] = LAYOUT_moonlander(
    // Left Hand                                                                                                    // Right Hand
    KC_ESCAPE,      KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_CAPS,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_NUM,         KC_KP_SLASH,    KC_KP_ASTERISK, KC_KP_MINUS,    QK_BOOT,

    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_KP_7,        KC_KP_8,        KC_KP_9,        KC_KP_PLUS,     KC_TRANSPARENT,

    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_KP_4,        KC_KP_5,        KC_KP_6,        KC_KP_PLUS,     KC_TRANSPARENT,

    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
                    KC_TRANSPARENT, KC_KP_1,        KC_KP_2,        KC_KP_3,        KC_KP_ENTER,    KC_TRANSPARENT,

    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT,                 KC_KP_0,        KC_KP_0,        KC_KP_DOT,      KC_KP_ENTER,    KC_TRANSPARENT,

    KC_TRANSPARENT, RGB_VAD,        RGB_VAI,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),

  [2] = LAYOUT_moonlander(
    // Left Hand                                                                                                    // Right Hand
    KC_TRANSPARENT, KC_F1,          KC_F2,          KC_F3,          KC_F4,          KC_F5,          KC_TRANSPARENT,
    KC_TRANSPARENT, KC_F6,          KC_F7,          KC_F8,          KC_F9,          KC_F10,         KC_F11,

    LALT(KC_TAB),   KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_HOME,        LCTL(KC_LEFT),  KC_PAGE_UP,     KC_PGDN,        LCTL(KC_RIGHT), KC_END,         KC_F12,

    KC_TRANSPARENT, MEH(KC_1),      MEH(KC_2),      MEH(KC_3),      MEH(KC_4),      MEH(KC_5),      KC_TRANSPARENT,
    KC_TRANSPARENT, KC_LEFT,        KC_DOWN,        KC_UP,          KC_RIGHT,       KC_TRANSPARENT, KC_TRANSPARENT,

    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
                    LCTL(KC_BSPC),  KC_BSPC,        KC_DELETE,      LCTL(KC_DELETE), MEH(KC_SLASH), KC_TRANSPARENT,

    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, LCTL(KC_BSPC),
    LCTL(KC_DELETE),                KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,

    KC_TRANSPARENT, KC_AUDIO_VOL_DOWN, KC_AUDIO_VOL_UP,
    KC_MS_BTN4,     KC_MS_BTN5,     KC_TRANSPARENT
  ),
};


const uint16_t PROGMEM combo0[] = { KC_J, KC_K, COMBO_END };
const uint16_t PROGMEM combo1[] = { KC_D, KC_F, COMBO_END };
const uint16_t PROGMEM combo2[] = { KC_GRAVE, LT(1, KC_TAB), COMBO_END };
const uint16_t PROGMEM combo3[] = { KC_W, KC_R, COMBO_END };
const uint16_t PROGMEM combo4[] = { LT(1, KC_TAB), KC_W, COMBO_END };

combo_t key_combos[COMBO_COUNT] = {
    COMBO(combo0, KC_ESCAPE),
    COMBO(combo1, KC_ESCAPE),
    COMBO(combo2, KC_ESCAPE),
    COMBO(combo3, LCTL(KC_R)),
    COMBO(combo4, LCTL(KC_W)),
};


bool capslock_active = false;
bool numlock_active = false;

bool led_update_user(led_t led_state) {
  capslock_active = led_state.caps_lock;
  numlock_active = led_state.num_lock;
  return true;
}

extern rgb_config_t rgb_matrix_config;

RGB hsv_to_rgb_with_value(HSV hsv) {
  RGB rgb = hsv_to_rgb( hsv );
  float f = (float)rgb_matrix_config.hsv.v / UINT8_MAX;
  return (RGB){ f * rgb.r, f * rgb.g, f * rgb.b };
}

void keyboard_post_init_user(void) {
  rgb_matrix_enable();
  if (rgb_matrix_config.hsv.v < 50) {
    rgb_matrix_sethsv(rgb_matrix_config.hsv.h, rgb_matrix_config.hsv.s, 255);
  }
  keyboard_config.disable_layer_led = 0;
  eeconfig_update_kb(keyboard_config.raw);
}

const uint8_t PROGMEM ledmap[][RGB_MATRIX_LED_COUNT][3] = {
    [0] = {
        // Left Hand (LEDs 0..35, column by column top-to-bottom)
        {  0,   0,   0}, { 41, 255, 255}, {143, 255, 255}, {143, 255, 255}, {143, 255, 255}, //  0..4  : `     Tab   LCtrl LShft LCtrl
        {135, 110, 255}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {195, 230, 255}, //  5..9  : 1     Q     A     Z     LGUI
        {135, 110, 255}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {195, 230, 255}, // 10..14 : 2     W     S     X     LAlt
        {135, 110, 255}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, { 41, 255, 255}, // 15..19 : 3     E     D     C     MO(2)
        {135, 110, 255}, {  0,   0,   0}, {123, 218, 204}, {  0,   0,   0}, { 41, 255, 255}, // 20..24 : 4     R     F     V     MO(2)
        {135, 110, 255}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0},                  // 25..28 : 5     T     G     B
        {  0,   0,   0}, {143, 255, 255}, {143, 255, 255},                                   // 29..31 : CapsW RShft RCtrl (Inner Col)
        {  0,   0, 255}, {195, 230, 255}, {195, 230, 255}, { 18, 240, 250},                  // 32..35 : Space RGUI  RAlt  Bksp  (Thumb)

        // Right Hand (LEDs 36..71, outer-to-inner column by column top-to-bottom)
        {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {143, 255, 255}, {143, 255, 255}, // 36..40 : -     \     '     RShft RCtrl
        {135, 110, 255}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, { 74, 255, 206}, // 41..45 : 0     P     ;     /     Up
        {135, 110, 255}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, { 74, 255, 206}, // 46..50 : 9     O     L     .     Down
        {135, 110, 255}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, { 74, 255, 206}, // 51..55 : 8     I     K     ,     Right
        {135, 110, 255}, {  0,   0,   0}, {123, 218, 204}, {  0,   0,   0}, { 74, 255, 206}, // 56..60 : 7     U     J     M     Left
        {135, 110, 255}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0},                  // 61..64 : 6     Y     H     N
        {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0},                                   // 65..67 : =     [     ]     (Inner Col)
        {  0,   0, 255}, {128, 255, 255}, {128, 255, 255}, { 18, 240, 250}                   // 68..71 : Enter Tab-> Tab<- Del   (Thumb)
    },

    [1] = {
        // Left Hand (LEDs 0..35: {  0,   0,   0} entries form the dynamic animation canvas)
        { 18, 240, 250}, { 41, 255, 255}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, //  0..4  : Esc   HELD  ~     ~     ~
        {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, //  5..9  : ~     ~     ~     ~     ~
        {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, // 10..14 : ~     ~     ~     ~     ~
        {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, // 15..19 : ~     ~     ~     ~     ~
        {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, // 20..24 : ~     ~     ~     ~     ~
        {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0},                  // 25..28 : ~     ~     ~     ~
        {195, 230, 255}, {  0,   0,   0}, {  0,   0,   0},                                   // 29..31 : Caps  ~     ~     (Inner Col)
        {  0,   0,   0}, { 98, 175, 255}, { 98, 175, 255}, {  0,   0,   0},                  // 32..35 : ~     Br-   Br+   ~     (Thumb)

        // Right Hand (LEDs 36..71: Numpad)
        {  0, 245, 245}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, // 36..40 : Boot  ~     ~     ~     ~
        {123, 218, 204}, {123, 218, 204}, {123, 218, 204}, {143, 255, 255}, {143, 255, 255}, // 41..45 : KP-   KP+   KP+   KPEnt KPEnt
        {123, 218, 204}, {135, 110, 255}, {135, 110, 255}, {135, 110, 255}, {123, 218, 204}, // 46..50 : KP*   KP9   KP6   KP3   KP.
        {123, 218, 204}, {135, 110, 255}, {135, 110, 255}, {135, 110, 255}, {135, 110, 255}, // 51..55 : KP/   KP8   KP5   KP2   KP0
        {195, 230, 255}, {135, 110, 255}, {135, 110, 255}, {135, 110, 255}, {135, 110, 255}, // 56..60 : NumLk KP7   KP4   KP1   KP0
        {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0},                  // 61..64 : ~     ~     ~     ~
        {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0},                                   // 65..67 : ~     ~     ~     (Inner Col)
        {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}                   // 68..71 : ~     ~     ~     ~     (Thumb)
    },

    [2] = {
        // Left Hand (LEDs 0..35)
        {  0,   0,   0}, {128, 255, 255}, {  0,   0,   0}, {143, 255, 255}, {  0,   0,   0}, //  0..4  : ~     AltTb ~     LShft ~
        {242, 215, 255}, {  0,   0,   0}, {195, 230, 255}, {  0,   0,   0}, {  0,   0,   0}, //  5..9  : F1    ~     Desk1 ~     ~
        {242, 215, 255}, {  0,   0,   0}, {195, 230, 255}, {  0,   0,   0}, {  0,   0,   0}, // 10..14 : F2    ~     Desk2 ~     ~
        {242, 215, 255}, {  0,   0,   0}, {195, 230, 255}, {  0,   0,   0}, { 41, 255, 255}, // 15..19 : F3    ~     Desk3 ~     HELD
        {242, 215, 255}, {  0,   0,   0}, {195, 230, 255}, {  0,   0,   0}, { 41, 255, 255}, // 20..24 : F4    ~     Desk4 ~     HELD
        {242, 215, 255}, {  0,   0,   0}, {195, 230, 255}, {  0,   0,   0},                  // 25..28 : F5    ~     Desk5 ~
        {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0},                                   // 29..31 : ~     ~     ~     (Inner Col)
        {  0,   0,   0}, { 98, 175, 255}, { 98, 175, 255}, {  0, 245, 245},                  // 32..35 : ~     Vol-  Vol+  BkspW (Thumb)

        // Right Hand (LEDs 36..71)
        {242, 215, 255}, {242, 215, 255}, {  0,   0,   0}, {  0,   0,   0}, {  0,   0,   0}, // 36..40 : F11   F12   ~     ~     ~
        {242, 215, 255}, {123, 218, 204}, {  0,   0,   0}, {128, 255, 255}, { 74, 255, 206}, // 41..45 : F10   End   ~     ?SVG  Up
        {242, 215, 255}, {143, 255, 255}, { 74, 255, 206}, {  0, 245, 245}, { 74, 255, 206}, // 46..50 : F9    Wrd-> Right DelW  Down
        {242, 215, 255}, { 74, 255, 206}, { 74, 255, 206}, { 18, 240, 250}, { 74, 255, 206}, // 51..55 : F8    PgDn  Up    Del   Right
        {242, 215, 255}, { 74, 255, 206}, { 74, 255, 206}, { 18, 240, 250}, { 74, 255, 206}, // 56..60 : F7    PgUp  Down  Bksp  Left
        {242, 215, 255}, {143, 255, 255}, { 74, 255, 206}, {  0, 245, 245},                  // 61..64 : F6    <-Wrd Left  BkspW
        {  0,   0,   0}, {123, 218, 204}, {  0,   0,   0},                                   // 65..67 : ~     Home  ~     (Inner Col)
        {  0,   0,   0}, {128, 255, 255}, {128, 255, 255}, {  0, 245, 245}                   // 68..71 : ~     Fwd   Back  DelW  (Thumb)
    },
};

// =============================================================================
// LAYER 1 LEFT-HAND ANIMATION ENGINE & USB RAW HID AUDIO SPECTRUM VISUALIZER
// =============================================================================
#define AUDIO_HID_MAGIC      0xA5
#define AUDIO_HID_TIMEOUT_MS 1500
#define LEFT_LED_COUNT       36

static uint8_t  l1_current_anim = 0;
static bool     l1_anim_locked  = false;
static uint16_t l1_rng_state    = 0xACE1;

static uint8_t  audio_bands[7]    = {0};
static uint16_t audio_last_rx_ms  = 0;
static bool     audio_stream_live = false;

static uint16_t l1_next_rand(void) {
  l1_rng_state ^= timer_read();
  if (l1_rng_state == 0) {
    l1_rng_state = 0xACE1;
  }
  l1_rng_state ^= l1_rng_state << 7;
  l1_rng_state ^= l1_rng_state >> 9;
  l1_rng_state ^= l1_rng_state << 8;
  return l1_rng_state;
}

// Map Left-Hand LED index (0..35) to logical 2D coordinates (col 0..6, row 0..4)
static void left_led_coords(uint8_t led, uint8_t *col, uint8_t *row) {
  if (led < 25) {
    *col = led / 5;
    *row = led % 5;
  } else if (led < 29) {
    *col = 5;
    *row = led - 25;
  } else if (led < 32) {
    *col = 6;
    *row = led - 29;
  } else {
    // Left thumb cluster (32=Space, 33=Br-, 34=Br+, 35=Bksp bar)
    *col = (led == 32 || led == 35) ? 5 : 6;
    *row = 4;
  }
}

typedef HSV (*l1_anim_fn_t)(uint8_t led, uint8_t col, uint8_t row, uint16_t tick);

// Animation 0: Diagonal Aurora Wave (Indigo -> Purple -> Teal -> Emerald)
static HSV anim_aurora_wave(uint8_t led, uint8_t col, uint8_t row, uint16_t tick) {
  (void)led;
  uint8_t phase = (uint8_t)((tick / 18) + (col * 22) + (row * 18));
  uint8_t wave  = sin8(phase);
  uint8_t hue   = 115 + scale8(wave, 85);      // Oscillates between Teal (115) and Purple (200)
  uint8_t val   = 90 + scale8(sin8(phase + 64), 165);
  return (HSV){ hue, 235, val };
}

// Animation 1: Starlight Twinkle (Independent per-key phase hashes)
static HSV anim_starlight_twinkle(uint8_t led, uint8_t col, uint8_t row, uint16_t tick) {
  (void)col;
  (void)row;
  uint8_t speed = 12 + (led % 7) * 3;
  uint8_t phase = (uint8_t)((tick / speed) + (led * 73));
  uint8_t wave  = sin8(phase);
  uint8_t val   = (wave > 110) ? scale8((wave - 110) * 255 / 145, 255) : 25;
  uint8_t hue   = 128 + ((led * 19) & 0x3F);   // Cyan / Ice-Blue / Lavender stars
  uint8_t sat   = (val > 210) ? 140 : 230;     // Brightest peak twinkles white-ice
  return (HSV){ hue, sat, val };
}

// Animation 2: Digital Rain (Column droplets falling top-to-bottom)
static HSV anim_digital_rain(uint8_t led, uint8_t col, uint8_t row, uint16_t tick) {
  (void)led;
  uint8_t col_speed = 90 + (col * 23);
  uint8_t head_pos  = (uint8_t)(((tick / col_speed) + (col * 3)) % 8);
  int8_t  dist      = (int8_t)head_pos - (int8_t)row;
  if (dist == 0) {
    return (HSV){ 96, 150, 255 };              // Bright electric mint/green droplet head
  } else if (dist > 0 && dist <= 3) {
    return (HSV){ 106, 245, (uint8_t)(210 - dist * 55) }; // Trailing emerald tail
  }
  return (HSV){ 115, 255, 28 };                // Subtle dark teal background glow
}

// Animation 3: Plasma Ripple (Concentric rings expanding from home-row center)
static HSV anim_plasma_ripple(uint8_t led, uint8_t col, uint8_t row, uint16_t tick) {
  (void)led;
  int8_t  dx   = (int8_t)col - 3;
  int8_t  dy   = (int8_t)row - 2;
  uint8_t dist = (uint8_t)((dx * dx + dy * dy) * 18);
  uint8_t wave = sin8((uint8_t)(dist - (tick / 12)));
  uint8_t hue  = (uint8_t)((tick / 40) + dist);
  uint8_t val  = 80 + scale8(wave, 175);
  return (HSV){ hue, 230, val };
}

static const l1_anim_fn_t l1_animations[] = {
  anim_aurora_wave,
  anim_starlight_twinkle,
  anim_digital_rain,
  anim_plasma_ripple,
};
#define L1_ANIM_COUNT (sizeof(l1_animations) / sizeof(l1_animations[0]))

// Audio Spectrum Visualizer (7-column bottom-up EQ bar graph driven by USB Raw HID)
static HSV anim_audio_spectrum(uint8_t col, uint8_t row) {
  uint8_t level = (col < 7) ? audio_bands[col] : 0; // 0..255
  // Row 4 is bottom (threshold 20), Row 0 is top peak (threshold 210)
  uint8_t row_from_bottom = (row <= 4) ? (4 - row) : 0;
  uint8_t row_floor       = row_from_bottom * 48;
  if (level <= row_floor) {
    return (HSV){ 140, 240, 22 }; // Subtle dim midnight baseline
  }
  uint8_t cell_fill = (level >= row_floor + 48) ? 255 : (uint8_t)((level - row_floor) * 255 / 48);
  // Color gradient from bottom to top: Green (85) -> Cyan (128) -> Purple (195) -> Coral Peak (245)
  static const uint8_t row_hues[5] = { 245, 200, 150, 120, 85 };
  uint8_t hue = row_hues[row <= 4 ? row : 4];
  uint8_t val = 60 + scale8(cell_fill, 195);
  return (HSV){ hue, 240, val };
}

layer_state_t layer_state_set_user(layer_state_t state) {
  static bool was_layer1 = false;
  bool is_layer1 = (biton32(state) == 1);
  if (is_layer1 && !was_layer1 && !l1_anim_locked) {
    l1_current_anim = l1_next_rand() % L1_ANIM_COUNT;
  }
  was_layer1 = is_layer1;
  return state;
}

static bool handle_audio_hid_packet(uint8_t *data, uint8_t length) {
  if (length >= 8 && data[0] == AUDIO_HID_MAGIC) {
    for (uint8_t i = 0; i < 7; i++) {
      audio_bands[i] = data[i + 1];
    }
    audio_last_rx_ms  = timer_read();
    audio_stream_live = true;
    return true;
  }
  return false;
}

#ifdef ORYX_ENABLE
extern void __real_raw_hid_receive(uint8_t *data, uint8_t length);
void __wrap_raw_hid_receive(uint8_t *data, uint8_t length) {
  if (!handle_audio_hid_packet(data, length)) {
    __real_raw_hid_receive(data, length);
  }
}
#elif defined(RAW_ENABLE)
void raw_hid_receive(uint8_t *data, uint8_t length) {
  handle_audio_hid_packet(data, length);
}
#endif

void set_layer_color(int layer) {
  uint16_t now       = timer_read();
  bool     use_audio = audio_stream_live && (timer_elapsed(audio_last_rx_ms) < AUDIO_HID_TIMEOUT_MS);
  if (!use_audio) {
    audio_stream_live = false;
  }

  for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
    HSV hsv = {
      .h = pgm_read_byte(&ledmap[layer][i][0]),
      .s = pgm_read_byte(&ledmap[layer][i][1]),
      .v = pgm_read_byte(&ledmap[layer][i][2]),
    };
    if (!hsv.h && !hsv.s && !hsv.v) {
      if (layer == 1 && i < LEFT_LED_COUNT) {
        uint8_t col = 0, row = 0;
        left_led_coords((uint8_t)i, &col, &row);
        HSV anim_hsv = use_audio
          ? anim_audio_spectrum(col, row)
          : l1_animations[l1_current_anim % L1_ANIM_COUNT]((uint8_t)i, col, row, now);
        RGB rgb = hsv_to_rgb_with_value(anim_hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
      } else {
        rgb_matrix_set_color(i, 0, 0, 0);
      }
    } else {
      RGB rgb = hsv_to_rgb_with_value(hsv);
      rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
  }
}

bool rgb_matrix_indicators_user(void) {
  if (rawhid_state.rgb_control) {
      return false;
  }
  switch (biton32(layer_state)) {
    case 0:
      set_layer_color(0);
      break;
    case 1:
      set_layer_color(1);
      break;
    case 2:
      set_layer_color(2);
      break;
    default:
      rgb_matrix_set_color_all(0, 0, 0);
      break;
  }

  if (capslock_active && biton32(layer_state) == 1) {
    RGB rgb = hsv_to_rgb_with_value((HSV) { 74, 255, 206 });
    rgb_matrix_set_color( 29, rgb.r, rgb.g, rgb.b );
  } 
  if (numlock_active && biton32(layer_state) == 1) {
    RGB rgb = hsv_to_rgb_with_value((HSV) { 74, 255, 206 });
    rgb_matrix_set_color( 56, rgb.r, rgb.g, rgb.b );
  } 
  return true;
}




bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
  case QK_MODS ... QK_MODS_MAX:
    // Mouse and consumer keys (volume, media) with modifiers work inconsistently across operating systems,
    // this makes sure that modifiers are always applied to the key that was pressed.
    if (IS_MOUSE_KEYCODE(QK_MODS_GET_BASIC_KEYCODE(keycode)) || IS_CONSUMER_KEYCODE(QK_MODS_GET_BASIC_KEYCODE(keycode))) {
      if (record->event.pressed) {
        add_mods(QK_MODS_GET_MODS(keycode));
        send_keyboard_report();
        wait_ms(2);
        register_code(QK_MODS_GET_BASIC_KEYCODE(keycode));
        return false;
      } else {
        wait_ms(2);
        del_mods(QK_MODS_GET_MODS(keycode));
      }
    }
    break;

    case L1_ANIM_NEXT:
      if (record->event.pressed) {
        l1_current_anim = (l1_current_anim + 1) % L1_ANIM_COUNT;
        l1_anim_locked  = true;
      }
      return false;

    case L1_ANIM_RAND:
      if (record->event.pressed) {
        l1_anim_locked  = false;
        l1_current_anim = l1_next_rand() % L1_ANIM_COUNT;
      }
      return false;

    case L1_ANIM_0 ... L1_ANIM_3:
      if (record->event.pressed) {
        l1_current_anim = (keycode - L1_ANIM_0) % L1_ANIM_COUNT;
        l1_anim_locked  = true;
      }
      return false;

    case RGB_SLD:
        if (rawhid_state.rgb_control) {
            return false;
        }
        if (record->event.pressed) {
            rgblight_mode(1);
        }
        return false;
  }
  return true;
}

