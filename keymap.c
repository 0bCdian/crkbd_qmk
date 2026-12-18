#include QMK_KEYBOARD_H
#ifdef OLED_ENABLE
#    include "oled_screen.h"
#endif
#if __has_include("keymap.h")
    #include "keymap.h"
#endif

// Tap dance declarations

// Define a type for the tap dance states
typedef enum {
    TD_NONE,
    TD_SINGLE_TAP,
    TD_SINGLE_HOLD,
    TD_DOUBLE_TAP
} td_state_t;

typedef struct {
    bool is_press_action;
    td_state_t state;
} td_tap_t;

// Function to determine current tap dance state
td_state_t cur_dance(tap_dance_state_t *state) {
    if (state->count == 1) {
        if (!state->pressed) return TD_SINGLE_TAP;
        else return TD_SINGLE_HOLD;
    } else if (state->count == 2) return TD_DOUBLE_TAP;
    else return TD_NONE;
}

// Initialize tap state
static td_tap_t key_tap_state = {
    .is_press_action = true,
    .state = TD_NONE
};

void thumb_3(tap_dance_state_t *state, void *user_data) {
    key_tap_state.state = cur_dance(state);
    switch (key_tap_state.state) {
        case TD_SINGLE_TAP:
            tap_code(KC_MINS);
            break;
        case TD_SINGLE_HOLD:
            // Momentarily activate your layer
            layer_on(3); // Replace YOUR_LAYER with your layer number
            break;
        case TD_DOUBLE_TAP:
            // Toggle your layer
            layer_invert(3); // Replace YOUR_LAYER with your layer number
            break;
        default:
            break;
    }
}

void thumb_3_reset(tap_dance_state_t *state, void *user_data) {
    // If the key was held down and now is released, turn off the layer
    if (key_tap_state.state == TD_SINGLE_HOLD) {
        layer_off(3); // Replace YOUR_LAYER with your layer number
    }
    key_tap_state.state = TD_NONE;
}

void thumb_5(tap_dance_state_t *state, void *user_data) {
    key_tap_state.state = cur_dance(state);
    switch (key_tap_state.state) {
        case TD_SINGLE_TAP:
            tap_code(KC_ESC);
            break;
        case TD_SINGLE_HOLD:
            layer_on(1);
            break;
        case TD_DOUBLE_TAP:
            layer_invert(1);
            break;
        default:
            break;
    }
}

void thumb_5_reset(tap_dance_state_t *state, void *user_data) {
    if (key_tap_state.state == TD_SINGLE_HOLD) {
        layer_off(1);
    }
    key_tap_state.state = TD_NONE;
}

void thumb_6(tap_dance_state_t *state, void *user_data) {
    key_tap_state.state = cur_dance(state);
    switch (key_tap_state.state) {
        case TD_SINGLE_TAP:
            tap_code(KC_DEL);
            break;
        case TD_SINGLE_HOLD:
            layer_on(2);
            break;
        case TD_DOUBLE_TAP:
            layer_invert(2);
            break;
        default:
            break;
    }
}

void thumb_6_reset(tap_dance_state_t *state, void *user_data) {
    if (key_tap_state.state == TD_SINGLE_HOLD) {
        layer_off(2);
    }
    key_tap_state.state = TD_NONE;
}



enum  {
    DEL_NUM = 0,
    ESC_SYM,
    DSH_HPR,
};


tap_dance_action_t tap_dance_actions[] = {
    [DEL_NUM] = ACTION_TAP_DANCE_FN_ADVANCED(NULL,thumb_6,thumb_6_reset),
    [ESC_SYM] = ACTION_TAP_DANCE_FN_ADVANCED(NULL,thumb_5,thumb_5_reset),
    [DSH_HPR] = ACTION_TAP_DANCE_FN_ADVANCED(NULL,thumb_3,thumb_3_reset),
};
// Custom keycodes
#define DOT_EXLM LT(0, KC_DOT)
#define COMM_PIPE LT(0, KC_COMM)
// Left hand homerowmods
#define GUI_A LGUI_T(KC_A)
#define ALT_S LALT_T(KC_S)
#define CTL_D LCTL_T(KC_D)
#define SFT_F LSFT_T(KC_F)

// Right-hand home row mods
#define SFT_J RSFT_T(KC_J)
#define CTL_K RCTL_T(KC_K)
#define ALT_L LALT_T(KC_L)
#define GUI_SCLN LGUI_T(KC_SCLN)

enum custom_keycodes {
    MAC_TOG = SAFE_RANGE,  // flip macOS mode by hand if OS detection guesses wrong
    RGB_COLR,              // next light color
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
//        ┌────────────┬───────┬───────┬───────────────┬───────┬─────────────┐   ┌─────┬─────────────┬─────────────┬──────────┬──────────┬──────────┐
//        │ LT(2, esc) │   q   │   w   │       e       │   r   │      t      │   │  y  │      u      │      i      │    o     │    p     │   bspc   │
//        ├────────────┼───────┼───────┼───────────────┼───────┼─────────────┤   ├─────┼─────────────┼─────────────┼──────────┼──────────┼──────────┤
//        │    tab     │ GUI_A │ ALT_S │     CTL_D     │ SFT_F │      g      │   │  h  │    SFT_J    │    CTL_K    │  ALT_L   │ GUI_SCLN │    '     │
//        ├────────────┼───────┼───────┼───────────────┼───────┼─────────────┤   ├─────┼─────────────┼─────────────┼──────────┼──────────┼──────────┤
//        │   OSL(4)   │   z   │   x   │       c       │   v   │      b      │   │  n  │  LT(3, m)   │  COMM_PIPE  │ DOT_EXLM │    /     │ LT(5, `) │
//        └────────────┴───────┴───────┼───────────────┼───────┼─────────────┤   ├─────┼─────────────┼─────────────┼──────────┴──────────┴──────────┘
//                                     │ OSM(MOD_RALT) │  spc  │ TD(DSH_HPR) │   │ ent │ TD(ESC_SYM) │ TD(DEL_NUM) │
//                                     └───────────────┴───────┴─────────────┘   └─────┴─────────────┴─────────────┘
[0] = LAYOUT_split_3x6_3(
      LT(2, KC_ESC) , KC_Q  , KC_W  , KC_E          , KC_R   , KC_T        ,     KC_Y   , KC_U        , KC_I        , KC_O     , KC_P     , KC_BSPC      ,
      KC_TAB        , GUI_A , ALT_S , CTL_D         , SFT_F  , KC_G        ,     KC_H   , SFT_J       , CTL_K       , ALT_L    , GUI_SCLN , KC_QUOT      ,
      OSL(4)        , KC_Z  , KC_X  , KC_C          , KC_V   , KC_B        ,     KC_N   , LT(3, KC_M) , COMM_PIPE   , DOT_EXLM , KC_SLSH  , LT(5, KC_GRV),
                                      OSM(MOD_RALT) , KC_SPC , TD(DSH_HPR) ,     KC_ENT , TD(ESC_SYM) , TD(DEL_NUM)
),

//        ┌───────┬───┬───┬─────┬───┬───┐   ┌─────────┬─────────┬─────────┬─────────┬─────────┬──────┐
//        │ TO(0) │ # │ @ │  {  │ } │ % │   │ LCTL(c) │ LCTL(v) │ LCTL(x) │ LCTL(x) │ LCTL(z) │ bspc │
//        ├───────┼───┼───┼─────┼───┼───┤   ├─────────┼─────────┼─────────┼─────────┼─────────┼──────┤
//        │  tab  │ ! │ & │  (  │ ) │ = │   │  caps   │  lsft   │  lctl   │  lalt   │    ;    │  '   │
//        ├───────┼───┼───┼─────┼───┼───┤   ├─────────┼─────────┼─────────┼─────────┼─────────┼──────┤
//        │  no   │ ^ │ $ │  [  │ ] │ \ │   │ RCS(c)  │ RCS(v)  │ RCS(x)  │ RCS(x)  │ LCTL(z) │      │
//        └───────┴───┴───┼─────┼───┼───┤   ├─────────┼─────────┼─────────┼─────────┴─────────┴──────┘
//                        │     │ | │ - │   │         │  TO(0)  │         │
//                        └─────┴───┴───┘   └─────────┴─────────┴─────────┘
[1] = LAYOUT_split_3x6_3(
      TO(0)  , KC_HASH , KC_AT   , KC_LCBR , KC_RCBR , KC_PERC      ,     LCTL(KC_C) , LCTL(KC_V) , LCTL(KC_X) , LCTL(KC_X) , LCTL(KC_Z) , KC_BSPC,
      KC_TAB , KC_EXLM , KC_AMPR , KC_LPRN , KC_RPRN , KC_EQUAL     ,     KC_CAPS    , KC_LSFT    , KC_LCTL    , KC_LALT    , KC_SCLN    , KC_QUOT,
      KC_NO  , KC_CIRC , KC_DLR  , KC_LBRC , KC_RBRC , KC_BACKSLASH ,     RCS(KC_C)  , RCS(KC_V)  , RCS(KC_X)  , RCS(KC_X)  , LCTL(KC_Z) , KC_TRNS,
                                   KC_TRNS , KC_PIPE , KC_MINS      ,     KC_TRNS    , TO(0)      , KC_TRNS
),

//        ┌───────┬───┬───┬─────┬───┬──────┐   ┌──────┬──────┬───────┬──────┬─────────┬──────┐
//        │ TO(0) │ [ │ 7 │  8  │ 9 │  /   │   │ pgup │ home │  up   │ end  │ CW_TOGG │ bspc │
//        ├───────┼───┼───┼─────┼───┼──────┤   ├──────┼──────┼───────┼──────┼─────────┼──────┤
//        │  tab  │ ; │ 4 │  5  │ 6 │  =   │   │ pgdn │ left │ down  │ rght │   del   │  no  │
//        ├───────┼───┼───┼─────┼───┼──────┤   ├──────┼──────┼───────┼──────┼─────────┼──────┤
//        │  no   │ _ │ 1 │  2  │ 3 │ kp_* │   │  no  │  no  │   ,   │  .   │   no    │  no  │
//        └───────┴───┴───┼─────┼───┼──────┤   ├──────┼──────┼───────┼──────┴─────────┴──────┘
//                        │     │ 0 │      │   │      │      │ TO(0) │
//                        └─────┴───┴──────┘   └──────┴──────┴───────┘
[2] = LAYOUT_split_3x6_3(
      TO(0)  , KC_LBRC , KC_7 , KC_8    , KC_9 , KC_SLSH ,     KC_PGUP , KC_HOME , KC_UP   , KC_END  , CW_TOGG , KC_BSPC,
      KC_TAB , KC_SCLN , KC_4 , KC_5    , KC_6 , KC_EQL  ,     KC_PGDN , KC_LEFT , KC_DOWN , KC_RGHT , KC_DEL  , KC_NO  ,
      KC_NO  , KC_UNDS , KC_1 , KC_2    , KC_3 , KC_PAST ,     KC_NO   , KC_NO   , KC_COMM , KC_DOT  , KC_NO   , KC_NO  ,
                                KC_TRNS , KC_0 , KC_TRNS ,     KC_TRNS , KC_TRNS , TO(0)
),

//        ┌───────────┬─────────┬─────────┬─────────┬─────────┬───────────┐   ┌───────────┬────────────┬────────────┬────────────┬──────┬──────┐
//        │   TO(0)   │ LGUI(q) │ LGUI(7) │ LGUI(8) │ LGUI(9) │    no     │   │    no     │     no     │  LGUI(up)  │     no     │  no  │ bspc │
//        ├───────────┼─────────┼─────────┼─────────┼─────────┼───────────┤   ├───────────┼────────────┼────────────┼────────────┼──────┼──────┤
//        │ LGUI(tab) │   no    │ LGUI(4) │ LGUI(5) │ LGUI(6) │ LGUI(spc) │   │ LGUI(spc) │ LGUI(left) │ LGUI(down) │ LGUI(rght) │ lgui │  no  │
//        ├───────────┼─────────┼─────────┼─────────┼─────────┼───────────┤   ├───────────┼────────────┼────────────┼────────────┼──────┼──────┤
//        │    no     │   no    │ LGUI(1) │ LGUI(2) │ LGUI(3) │ LGUI(ent) │   │    no     │     no     │     ,      │     .      │  no  │  no  │
//        └───────────┴─────────┴─────────┼─────────┼─────────┼───────────┤   ├───────────┼────────────┼────────────┼────────────┴──────┴──────┘
//                                        │         │ LGUI(0) │   TO(0)   │   │ LGUI(ent) │            │            │
//                                        └─────────┴─────────┴───────────┘   └───────────┴────────────┴────────────┘
[3] = LAYOUT_split_3x6_3(
      TO(0)        , LGUI(KC_Q) , LGUI(KC_7) , LGUI(KC_8) , LGUI(KC_9) , KC_NO        ,     KC_NO        , KC_NO         , LGUI(KC_UP)   , KC_NO         , KC_NO   , KC_BSPC,
      LGUI(KC_TAB) , KC_NO      , LGUI(KC_4) , LGUI(KC_5) , LGUI(KC_6) , LGUI(KC_SPC) ,     LGUI(KC_SPC) , LGUI(KC_LEFT) , LGUI(KC_DOWN) , LGUI(KC_RGHT) , KC_LGUI , KC_NO  ,
      KC_NO        , KC_NO      , LGUI(KC_1) , LGUI(KC_2) , LGUI(KC_3) , LGUI(KC_ENT) ,     KC_NO        , KC_NO         , KC_COMM       , KC_DOT        , KC_NO   , KC_NO  ,
                                               KC_TRNS    , LGUI(KC_0) , TO(0)        ,     LGUI(KC_ENT) , KC_TRNS       , KC_TRNS
),

//        ┌───────┬─────┬────┬─────┬─────┬────────┐   ┌─────┬──────┬──────┬──────┬──────┬─────┐
//        │ TO(0) │light│ f7 │ f8  │ f9  │  pscr  │   │mode+│  no  │  no  │  no  │  no  │ del │
//        ├───────┼─────┼────┼─────┼─────┼────────┤   ├─────┼──────┼──────┼──────┼──────┼─────┤
//        │ color │ f12 │ f4 │ f5  │ f6  │  ins   │   │ no  │ lsft │ lctl │ ralt │ lgui │ no  │
//        ├───────┼─────┼────┼─────┼─────┼────────┤   ├─────┼──────┼──────┼──────┼──────┼─────┤
//        │ TO(0) │ f11 │ f1 │ f2  │ f3  │ LSG(e) │   │ no  │MACTOG│  no  │  no  │  no  │ no  │
//        └───────┴─────┴────┼─────┼─────┼────────┤   ├─────┼──────┼──────┼──────┴──────┴─────┘
//                           │     │ f10 │        │   │     │      │      │
//                           └─────┴─────┴────────┘   └─────┴──────┴──────┘
[4] = LAYOUT_split_3x6_3(
      TO(0) , UG_TOGG, KC_F7 , KC_F8   , KC_F9  , KC_PSCR   ,     UG_NEXT , KC_NO   , KC_NO   , KC_NO   , KC_NO   , KC_DEL,
      RGB_COLR, KC_F12, KC_F4 , KC_F5   , KC_F6  , KC_INS    ,     KC_NO   , KC_LSFT , KC_LCTL , KC_RALT , KC_LGUI , KC_NO ,
      TO(0) , KC_F11 , KC_F1 , KC_F2   , KC_F3  , LSG(KC_E) ,     KC_NO   , MAC_TOG , KC_NO   , KC_NO   , KC_NO   , KC_NO ,
                               KC_TRNS , KC_F10 , KC_TRNS   ,     KC_TRNS , KC_TRNS , KC_TRNS
),

//        ┌──────┬───┬───┬──────┬─────┬───┐   ┌─────┬──────┬─────────┬───┬───┬───────┐
//        │ esc  │ q │ w │  e   │  r  │ t │   │  y  │  u   │    i    │ o │ p │ bspc  │
//        ├──────┼───┼───┼──────┼─────┼───┤   ├─────┼──────┼─────────┼───┼───┼───────┤
//        │ tab  │ a │ s │  d   │  f  │ g │   │  h  │  j   │    k    │ l │ ; │   '   │
//        ├──────┼───┼───┼──────┼─────┼───┤   ├─────┼──────┼─────────┼───┼───┼───────┤
//        │ lctl │ z │ x │  c   │  v  │ b │   │  n  │  m   │    ,    │ . │ / │ TG(0) │
//        └──────┴───┴───┼──────┼─────┼───┤   ├─────┼──────┼─────────┼───┴───┴───────┘
//                       │ lalt │ spc │ - │   │ ent │ lgui │ QK_LLCK │
//                       └──────┴─────┴───┘   └─────┴──────┴─────────┘
[5] = LAYOUT_split_3x6_3(
      KC_ESC  , KC_Q , KC_W , KC_E    , KC_R   , KC_T    ,     KC_Y   , KC_U    , KC_I    , KC_O   , KC_P    , KC_BSPC,
      KC_TAB  , KC_A , KC_S , KC_D    , KC_F   , KC_G    ,     KC_H   , KC_J    , KC_K    , KC_L   , KC_SCLN , KC_QUOT,
      KC_LCTL , KC_Z , KC_X , KC_C    , KC_V   , KC_B    ,     KC_N   , KC_M    , KC_COMM , KC_DOT , KC_SLSH , TG(0)  ,
                              KC_LALT , KC_SPC , KC_MINS ,     KC_ENT , KC_LGUI , QK_LLCK
)
};

// char chordal_hold_handedness(keypos_t key) {
//     if (key.col == 0 || key.col == MATRIX_COLS - 1) {
//         return '*';  // Exempt the outer columns.
//     }
//     // On split keyboards, typically, the first half of the rows are on the
//     // left, and the other half are on the right.
//     return key.row < MATRIX_ROWS / 2 ? 'L' : 'R';
// }
static bool process_tap_or_long_press_key(
    keyrecord_t* record, uint16_t long_press_keycode) {
  if (record->tap.count == 0) {  // Key is being held.
    if (record->event.pressed) {
      tap_code16(long_press_keycode);
    }
    return false;  // Skip default handling.
  }
  return true;  // Continue default handling.
}

bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        // Keycodes that continue Caps Word, with shift applied.
        case KC_A ... KC_Z:
        case KC_MINS:
            add_weak_mods(MOD_BIT(KC_LSFT));  // Apply shift to next key.
            return true;

        // Keycodes that continue Caps Word, without shifting.
        case KC_1 ... KC_0:
        case KC_BSPC:
        case KC_DEL:
        case KC_UNDS:
            return true;

        default:
            return false;  // Deactivate Caps Word.
    }
}

/* macOS MODE START */
// The layout stays the Linux one; on macOS only the modifiers are translated:
//   left Super (pinky holds, hypr layer) -> Cmd+Option, the AeroSpace modifier
//   left Alt   (ring holds)              -> Cmd, for app shortcuts
//   Ctrl, Shift and right Alt (AltGr, accents) are untouched.
static bool mac_mode     = false;
static bool mac_override = false;  // set by MAC_TOG so detection can't flip it back

bool process_detected_host_os_user(os_variant_t os) {
    if (!mac_override) {
        mac_mode = (os == OS_MACOS || os == OS_IOS);
    }
    return true;
}

// Overrides QMK's weak magic hook, which every mod-tap, one-shot mod and
// LGUI(kc)-style key passes through. Mods are 5-bit packed; bit 4 marks
// right-hand mods, which are left alone.
uint8_t mod_config(uint8_t mod) {
    if (!mac_mode || (mod & 0x10)) {
        return mod;
    }
    uint8_t out = mod & ~(MOD_LALT | MOD_LGUI);
    if (mod & MOD_LGUI) out |= MOD_LGUI | MOD_LALT;
    if (mod & MOD_LALT) out |= MOD_LGUI;
    return out;
}

// register_code16 bypasses mod_config, so `mac` goes out exactly as written.
static bool send_mac(uint16_t mac, keyrecord_t* record) {
    if (record->event.pressed) {
        register_code16(mac);
    } else {
        unregister_code16(mac);
    }
    return false;
}
/* macOS MODE END */

bool process_record_user(uint16_t keycode, keyrecord_t* record) {
    switch(keycode){
        case DOT_EXLM:
            return process_tap_or_long_press_key(record,KC_EXLM);
        case COMM_PIPE:
            return process_tap_or_long_press_key(record,KC_PIPE);
        case RGB_COLR:
            // white -> 8 hues -> white; plain UG_HUEU does nothing visible on white
            if (record->event.pressed) {
                uint8_t hue = rgblight_get_sat() ? rgblight_get_hue() + 32 : 0;
                bool    wrapped = rgblight_get_sat() && hue < 32;
                rgblight_sethsv(wrapped ? 0 : hue, wrapped ? 0 : 255, rgblight_get_val());
            }
            return false;
        case MAC_TOG:
            if (record->event.pressed) {
                mac_override = true;
                mac_mode     = !mac_mode;
            }
            return false;
    };

    if (!mac_mode) {
        return true;
    }

    switch (keycode) {
        // Standalone modifiers bypass mod_config, so translate them here too.
        case KC_LGUI:
            if (record->event.pressed) {
                register_mods(MOD_BIT(KC_LGUI) | MOD_BIT(KC_LALT));
            } else {
                unregister_mods(MOD_BIT(KC_LGUI) | MOD_BIT(KC_LALT));
            }
            return false;
        case KC_LALT:
            return send_mac(KC_LGUI, record);
        // Sym layer: Linux copy/paste (Ctrl and terminal Ctrl+Shift) -> Cmd.
        case LCTL(KC_C):
        case RCS(KC_C):
            return send_mac(G(KC_C), record);
        case LCTL(KC_V):
        case RCS(KC_V):
            return send_mac(G(KC_V), record);
        case LCTL(KC_X):
        case RCS(KC_X):
            return send_mac(G(KC_X), record);
        case LCTL(KC_Z):
            return send_mac(G(KC_Z), record);
        // Nav layer: macOS Home/End scroll the document instead of moving the caret.
        case KC_HOME:
            return send_mac(G(KC_LEFT), record);
        case KC_END:
            return send_mac(G(KC_RGHT), record);
        // Hypr layer launcher -> Spotlight.
        case LGUI(KC_SPC):
            return send_mac(G(KC_SPC), record);
        // Fn layer: capture menu -> screenshot toolbar, emoji picker -> macOS picker.
        case KC_PSCR:
            return send_mac(G(S(KC_5)), record);
        case LSG(KC_E):
            return send_mac(C(G(KC_SPC)), record);
    }

  return true;
};

// Define homerowmods speeds per key
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    // List of keycodes with a custom tapping term
    switch (keycode) {
    case TD(DEL_NUM):
    case TD(ESC_SYM):
      return TAPPING_TERM - 100;
    case SFT_J:
    case SFT_F:
      return TAPPING_TERM - 20;
    case TD(DSH_HPR):
      return TAPPING_TERM - 125;
    default:
      return TAPPING_TERM;
    }
};

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t* record) {
  // If you quickly hold a tap-hold key after tapping it, the tap action is
  // repeated. Key repeating is useful e.g. for Vim navigation keys, but can
  // lead to missed triggers in fast typing. Here, returning 0 means we
  // instead want to "force hold" and disable key repeating.
  switch (keycode) {
    case RSFT_T(KC_J):
    case RCTL_T(KC_K):
    case LGUI(KC_L):
      return QUICK_TAP_TERM;
    default:
      return 0;  // Otherwise, force hold and disable key repeating.
  }
};

bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        // Immediately select the hold action when another key is tapped.
        case LSFT_T(KC_F):
        case RSFT_T(KC_J):
            return true;
        // Do not select the hold action when another key is tapped.
        default:
            return false;
    }
};



#ifdef RGBLIGHT_ENABLE
// Turn the LEDs off when idle; RGBLIGHT_SPLIT makes the other half follow.
void housekeeping_task_user(void) {
    static bool asleep = false;
    if (!is_keyboard_master()) return;

    if (last_input_activity_elapsed() > IDLE_TIMEOUT) {
        // Checked every time, because waking from USB suspend turns them back on
        if (rgblight_is_enabled()) {
            rgblight_suspend();
            asleep = true;
        }
    } else if (asleep) {
        rgblight_wakeup();
        asleep = false;
    }
}
#endif

#ifdef OLED_ENABLE
static const char *const layer_names[] = {"Base", "Sym", "Num", "Hypr", "fn", "Game"};

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_270;
}

static void draw_status(void) {
    static screen_state_t state = {.layer_count = ARRAY_SIZE(layer_names)};
    static uint32_t       last_sample;

    if (timer_elapsed32(last_sample) >= 1000) {
        last_sample = timer_read32();
        memmove(state.wpm, state.wpm + 1, WPM_POINTS - 1);
        state.wpm[WPM_POINTS - 1] = get_current_wpm();
    }
    state.ms         = timer_read32();
    state.host       = mac_mode ? "MAC" : "LNX";
    state.caps       = host_keyboard_led_state().caps_lock;
    state.layer      = get_highest_layer(layer_state);
    state.layer_name = state.layer < ARRAY_SIZE(layer_names) ? layer_names[state.layer] : "?";
    draw_status_screen(&state);
}

bool oled_task_user(void) {
    if (is_keyboard_master()) {
        // SPLIT_OLED_ENABLE makes the other half follow
        if (last_input_activity_elapsed() > OLED_TIMEOUT) {
            oled_off();
            return false;
        }
        oled_on();
        draw_status();
    } else {
        // drawing would turn the screen back on
        if (!is_oled_on()) return false;
        draw_balloon_screen(timer_read32());
    }
    for (uint16_t i = 0; i < sizeof(screen); i++) {
        oled_write_raw_byte(screen[i], i);  // only sends what changed
    }
    return false;
}
#endif // OLED_ENABLE
