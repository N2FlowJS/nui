#ifndef NUI_WIN32_HPP
#define NUI_WIN32_HPP

#include "nui_theme_win32.hpp"

#ifdef _WIN32

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <shellapi.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace nui::win32 {

inline bool load_disk_font(const char *app_name, const char *filename) {
  if (!filename || filename[0] == '\0') return false;
  char exe_path[512] = {0};
  DWORD elen = GetModuleFileNameA(nullptr, exe_path, static_cast<DWORD>(sizeof(exe_path) - 1));
  char cand[512];
  if (elen > 0) {
    char *slash = std::strrchr(exe_path, '\\');
    if (slash) {
      *slash = '\0';
      if (app_name && app_name[0] != '\0') {
        std::snprintf(cand, sizeof(cand), "%s\\..\\share\\%s\\fonts\\%s", exe_path, app_name, filename);
        if (try_add_disk_font(cand)) return true;
        std::snprintf(cand, sizeof(cand), "%s\\..\\share\\%s\\studio\\fonts\\%s", exe_path, app_name, filename);
        if (try_add_disk_font(cand)) return true;
      }
      std::snprintf(cand, sizeof(cand), "%s\\fonts\\%s", exe_path, filename);
      if (try_add_disk_font(cand)) return true;
      std::snprintf(cand, sizeof(cand), "%s\\studio\\fonts\\%s", exe_path, filename);
      if (try_add_disk_font(cand)) return true;
    }
  }
  if (app_name && app_name[0] != '\0') {
    const char *local_app = std::getenv("LOCALAPPDATA");
    if (local_app && local_app[0] != '\0') {
      std::snprintf(cand, sizeof(cand), "%s\\%s\\share\\%s\\fonts\\%s", local_app, app_name, app_name, filename);
      if (try_add_disk_font(cand)) return true;
    }
  }
  std::snprintf(cand, sizeof(cand), "assets\\fonts\\%s", filename);
  return try_add_disk_font(cand);
}

struct Win32Theme {
  Palette palette = light_palette();
  bool dark = false;

  HFONT font_ui = nullptr;
  HFONT font_bold = nullptr;
  HFONT font_title = nullptr;
  HFONT font_mono = nullptr;

  HBRUSH br_bg = nullptr;
  HBRUSH br_surface = nullptr;
  HBRUSH br_primary = nullptr;

  void rebuild_brushes() {
    if (br_bg) DeleteObject(br_bg);
    if (br_surface) DeleteObject(br_surface);
    if (br_primary) DeleteObject(br_primary);
    br_bg = CreateSolidBrush(palette.bg);
    br_surface = CreateSolidBrush(palette.surface);
    br_primary = CreateSolidBrush(palette.primary);
  }

  void init(const char *app_name = nullptr) {
    bool has_reg = load_disk_font(app_name, "Prompt-Regular.ttf");
    bool has_bold = load_disk_font(app_name, "Prompt-Bold.ttf");
    const wchar_t *ui_face = (has_reg || has_bold) ? L"Prompt" : L"Segoe UI";
    font_ui = CreateFontW(-13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                          OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, ui_face);
    font_bold = CreateFontW(-13, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, ui_face);
    font_title = CreateFontW(-18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                             OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, ui_face);
    font_mono = CreateFontW(-12, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, FIXED_PITCH, L"Consolas");
    palette = dark ? dark_palette() : light_palette();
    rebuild_brushes();
  }

  void set_dark(bool enable_dark) {
    dark = enable_dark;
    palette = dark ? dark_palette() : light_palette();
    rebuild_brushes();
  }

  void destroy() {
    if (font_ui) { DeleteObject(font_ui); font_ui = nullptr; }
    if (font_bold) { DeleteObject(font_bold); font_bold = nullptr; }
    if (font_title) { DeleteObject(font_title); font_title = nullptr; }
    if (font_mono) { DeleteObject(font_mono); font_mono = nullptr; }
    if (br_bg) { DeleteObject(br_bg); br_bg = nullptr; }
    if (br_surface) { DeleteObject(br_surface); br_surface = nullptr; }
    if (br_primary) { DeleteObject(br_primary); br_primary = nullptr; }
  }
};

inline void draw_card(HDC hdc, const RECT &rc, const Palette &p, bool accent_err = false) {
  HBRUSH br_fill = CreateSolidBrush(p.surface);
  HBRUSH br_border = CreateSolidBrush(p.border);
  HBRUSH br_accent = CreateSolidBrush(accent_err ? p.stripe_red : p.primary);
  FillRect(hdc, &rc, br_fill);
  FrameRect(hdc, &rc, br_border);
  RECT bar = {rc.left, rc.top, rc.left + 4, rc.bottom};
  FillRect(hdc, &bar, br_accent);
  DeleteObject(br_accent);
  DeleteObject(br_border);
  DeleteObject(br_fill);
}

inline void draw_badge(HDC hdc, const RECT &rc, const wchar_t *text, HFONT font, const Palette &p, bool ok) {
  HBRUSH br_fill = CreateSolidBrush(ok ? p.ok_bg : p.err_bg);
  HBRUSH br_border = CreateSolidBrush(ok ? p.ok_border : p.err_border);
  FillRect(hdc, &rc, br_fill);
  FrameRect(hdc, &rc, br_border);
  DeleteObject(br_border);
  DeleteObject(br_fill);

  HFONT old_font = font ? reinterpret_cast<HFONT>(SelectObject(hdc, font)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, ok ? p.ok_text : p.err_text);
  int old_bk = SetBkMode(hdc, TRANSPARENT);
  RECT inner = rc;
  DrawTextW(hdc, text ? text : L"", -1, &inner, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline bool copy_utf8_to_clipboard(HWND owner, const char *utf8) {
  if (!utf8) return false;
  int wlen = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, nullptr, 0);
  if (wlen <= 0) return false;
  if (!OpenClipboard(owner)) return false;
  EmptyClipboard();
  HGLOBAL hmem = GlobalAlloc(GMEM_MOVEABLE, static_cast<size_t>(wlen) * sizeof(wchar_t));
  if (!hmem) {
    CloseClipboard();
    return false;
  }
  wchar_t *dst = reinterpret_cast<wchar_t *>(GlobalLock(hmem));
  if (!dst) {
    GlobalFree(hmem);
    CloseClipboard();
    return false;
  }
  MultiByteToWideChar(CP_UTF8, 0, utf8, -1, dst, wlen);
  GlobalUnlock(hmem);
  SetClipboardData(CF_UNICODETEXT, hmem);
  CloseClipboard();
  return true;
}

inline bool open_url_safe(const char *url) {
  if (!url) return false;
  if (std::strncmp(url, "https://", 8) != 0 && std::strncmp(url, "http://", 7) != 0) {
    return false;
  }
  return reinterpret_cast<INT_PTR>(ShellExecuteA(nullptr, "open", url, nullptr, nullptr, SW_SHOWNORMAL)) > 32;
}

}  // namespace nui::win32

#endif  // _WIN32
#endif  // NUI_WIN32_HPP
