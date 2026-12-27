#ifndef NUI_THEME_WIN32_HPP
#define NUI_THEME_WIN32_HPP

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
};

inline Palette light_palette() {
  return Palette{
      RGB(243, 245, 248), RGB(255, 255, 255), RGB(248, 250, 252),
      RGB(213, 220, 230), RGB(203, 213, 225), RGB(30, 41, 59),
      RGB(100, 116, 139), RGB(11, 60, 120),   RGB(255, 255, 255),
      RGB(11, 60, 120),   RGB(11, 60, 120),   RGB(220, 38, 38)};
}

inline Palette dark_palette() {
  return Palette{
      RGB(11, 17, 32),    RGB(17, 24, 39),    RGB(15, 23, 42),
      RGB(30, 41, 59),    RGB(51, 65, 85),    RGB(226, 232, 240),
      RGB(148, 163, 184), RGB(2, 132, 199),   RGB(255, 255, 255),
      RGB(125, 211, 252), RGB(11, 60, 120),   RGB(220, 38, 38)};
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
