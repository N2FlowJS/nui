#ifndef NUI_THEME_WIN32_HPP
#define NUI_THEME_WIN32_HPP

#include "nui_tokens.h"

#ifdef _WIN32
#include <windows.h>

namespace nui {

struct Palette {
  COLORREF bg;
  COLORREF surface;
  COLORREF surface_muted;
  COLORREF border;
  COLORREF border_strong;
  COLORREF text;
  COLORREF text_muted;
  COLORREF primary;
  COLORREF primary_text;
  COLORREF accent_text;
  COLORREF stripe_navy;
  COLORREF stripe_red;
  COLORREF ok_bg;
  COLORREF ok_border;
  COLORREF ok_text;
  COLORREF err_bg;
  COLORREF err_border;
  COLORREF err_text;
  COLORREF warn_bg;
  COLORREF warn_border;
  COLORREF warn_text;
};

inline COLORREF to_colorref(const nui_rgb_t &c) {
  return RGB(c.r, c.g, c.b);
}

inline Palette from_rgb_palette(const nui_palette_rgb_t &p) {
  return Palette{
      to_colorref(p.bg),            to_colorref(p.surface),    to_colorref(p.surface_muted),
      to_colorref(p.border),        to_colorref(p.border_strong), to_colorref(p.text),
      to_colorref(p.text_muted),    to_colorref(p.primary),    to_colorref(p.primary_text),
      to_colorref(p.accent_text),   to_colorref(p.stripe_navy), to_colorref(p.stripe_red),
      to_colorref(p.ok_bg),         to_colorref(p.ok_border),  to_colorref(p.ok_text),
      to_colorref(p.err_bg),        to_colorref(p.err_border), to_colorref(p.err_text),
      to_colorref(p.warn_bg),       to_colorref(p.warn_border), to_colorref(p.warn_text)};
}

inline Palette light_palette() {
  return from_rgb_palette(nui_palette_light());
}

inline Palette dark_palette() {
  return from_rgb_palette(nui_palette_dark());
}

inline void draw_stripe(HDC hdc, int width, const Palette &p) {
  int split = (width * 3) / 4;
  HBRUSH br_n = CreateSolidBrush(p.stripe_navy);
  HBRUSH br_r = CreateSolidBrush(p.stripe_red);
  RECT r1 = {0, 0, split, 4};
  RECT r2 = {split, 0, width, 4};
  FillRect(hdc, &r1, br_n);
  FillRect(hdc, &r2, br_r);
  DeleteObject(br_n);
  DeleteObject(br_r);
}

inline bool try_add_disk_font(const char *path) {
  DWORD attr = GetFileAttributesA(path);
  if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY) != 0) return false;
  return AddFontResourceExA(path, FR_PRIVATE, nullptr) > 0;
}

}  // namespace nui

#endif  // _WIN32
#endif  // NUI_THEME_WIN32_HPP
