#ifndef NUI_TOKENS_H
#define NUI_TOKENS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define NUI_FONT_SANS "'Prompt', 'Segoe UI', 'DejaVu Sans', sans-serif"
#define NUI_FONT_MONO "'Consolas', 'JetBrains Mono', monospace"

#define NUI_STRIPE_NAVY_HEX "#0b3c78"
#define NUI_STRIPE_RED_HEX  "#dc2626"

typedef enum nui_tone {
  NUI_TONE_OK = 0,
  NUI_TONE_ERR = 1,
  NUI_TONE_NEUTRAL = 2,
  NUI_TONE_WARN = 3
} nui_tone_t;

typedef enum nui_button_variant {
  NUI_BTN_SECONDARY = 0,
  NUI_BTN_PRIMARY = 1,
  NUI_BTN_DANGER = 2
} nui_button_variant_t;

typedef struct nui_rgb {
  uint8_t r;
  uint8_t g;
  uint8_t b;
} nui_rgb_t;

typedef struct nui_palette_rgb {
  nui_rgb_t bg;
  nui_rgb_t surface;
  nui_rgb_t surface_muted;
  nui_rgb_t border;
  nui_rgb_t border_strong;
  nui_rgb_t text;
  nui_rgb_t text_muted;
  nui_rgb_t primary;
  nui_rgb_t primary_text;
  nui_rgb_t accent_text;
  nui_rgb_t stripe_navy;
  nui_rgb_t stripe_red;
  nui_rgb_t ok_bg;
  nui_rgb_t ok_border;
  nui_rgb_t ok_text;
  nui_rgb_t err_bg;
  nui_rgb_t err_border;
  nui_rgb_t err_text;
  nui_rgb_t warn_bg;
  nui_rgb_t warn_border;
  nui_rgb_t warn_text;
} nui_palette_rgb_t;

static inline nui_palette_rgb_t nui_palette_light(void) {
  nui_palette_rgb_t p = {
      {243, 245, 248}, /* bg            #f3f5f8 */
      {255, 255, 255}, /* surface       #ffffff */
      {248, 250, 252}, /* surface_muted #f8fafc */
      {213, 220, 230}, /* border        #d5dce6 */
      {203, 213, 225}, /* border_strong #cbd5e1 */
      {30, 41, 59},    /* text          #1e293b */
      {100, 116, 139}, /* text_muted    #64748b */
      {11, 60, 120},   /* primary       #0b3c78 */
      {255, 255, 255}, /* primary_text  #ffffff */
      {11, 60, 120},   /* accent_text   #0b3c78 */
      {11, 60, 120},   /* stripe_navy   #0b3c78 */
      {220, 38, 38},   /* stripe_red    #dc2626 */
      {236, 253, 245}, /* ok_bg         #ecfdf5 */
      {110, 231, 183}, /* ok_border     #6ee7b7 */
      {4, 120, 87},    /* ok_text       #047857 */
      {254, 242, 242}, /* err_bg        #fef2f2 */
      {252, 165, 165}, /* err_border    #fca5a5 */
      {185, 28, 28},   /* err_text      #b91c1c */
      {255, 251, 235}, /* warn_bg       #fffbeb */
      {252, 211, 77},  /* warn_border   #fcd34d */
      {146, 64, 14},   /* warn_text     #92400e */
  };
  return p;
}

static inline nui_palette_rgb_t nui_palette_dark(void) {
  nui_palette_rgb_t p = {
      {11, 17, 32},    /* bg            #0b1120 */
      {17, 24, 39},    /* surface       #111827 */
      {15, 23, 42},    /* surface_muted #0f172a */
      {30, 41, 59},    /* border        #1e293b */
      {51, 65, 85},    /* border_strong #334155 */
      {226, 232, 240}, /* text          #e2e8f0 */
      {148, 163, 184}, /* text_muted    #94a3b8 */
      {3, 105, 161},   /* primary       #0369a1 */
      {255, 255, 255}, /* primary_text  #ffffff */
      {125, 211, 252}, /* accent_text   #7dd3fc */
      {11, 60, 120},   /* stripe_navy   #0b3c78 */
      {220, 38, 38},   /* stripe_red    #dc2626 */
      {6, 78, 59},     /* ok_bg         #064e3b */
      {5, 150, 105},   /* ok_border     #059669 */
      {110, 231, 183}, /* ok_text       #6ee7b7 */
      {69, 10, 10},    /* err_bg        #450a0a */
      {220, 38, 38},   /* err_border    #dc2626 */
      {252, 165, 165}, /* err_text      #fca5a5 */
      {69, 26, 3},     /* warn_bg       #451a03 */
      {217, 119, 6},   /* warn_border   #d97706 */
      {252, 211, 77},  /* warn_text     #fcd34d */
  };
  return p;
}

static inline bool nui_is_safe_http_url(const char *url) {
  if (!url) return false;
  size_t off = 0U;
  if (url[0] == 'h' && url[1] == 't' && url[2] == 't' && url[3] == 'p') {
    if (url[4] == ':' && url[5] == '/' && url[6] == '/') {
      off = 7U;
    } else if (url[4] == 's' && url[5] == ':' && url[6] == '/' && url[7] == '/') {
      off = 8U;
    } else {
      return false;
    }
  } else {
    return false;
  }
  if (url[off] == '\0' || url[off] == '/' || url[off] == '?' || url[off] == '#') {
    return false;
  }
  for (size_t i = 0U; url[i] != '\0'; i++) {
    unsigned char ch = (unsigned char)url[i];
    if (i >= 2048U || ch <= 0x20U || ch >= 0x7fU ||
        ch == '"' || ch == '\'' || ch == '`' ||
        ch == '<' || ch == '>' || ch == '\\') {
      return false;
    }
  }
  return true;
}

#ifdef __cplusplus
}
#endif

#endif /* NUI_TOKENS_H */
