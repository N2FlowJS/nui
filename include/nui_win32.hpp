#ifndef NUI_WIN32_HPP
#define NUI_WIN32_HPP

#include "nui_theme_win32.hpp"

#ifdef _WIN32

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <shellapi.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <string>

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
      int n = 0;
      if (app_name && app_name[0] != '\0') {
        n = std::snprintf(cand, sizeof(cand), "%s\\..\\share\\%s\\fonts\\%s", exe_path, app_name, filename);
        if (n > 0 && static_cast<size_t>(n) < sizeof(cand) && try_add_disk_font(cand)) return true;
        n = std::snprintf(cand, sizeof(cand), "%s\\..\\share\\%s\\studio\\fonts\\%s", exe_path, app_name, filename);
        if (n > 0 && static_cast<size_t>(n) < sizeof(cand) && try_add_disk_font(cand)) return true;
      }
      n = std::snprintf(cand, sizeof(cand), "%s\\fonts\\%s", exe_path, filename);
      if (n > 0 && static_cast<size_t>(n) < sizeof(cand) && try_add_disk_font(cand)) return true;
      n = std::snprintf(cand, sizeof(cand), "%s\\studio\\fonts\\%s", exe_path, filename);
      if (n > 0 && static_cast<size_t>(n) < sizeof(cand) && try_add_disk_font(cand)) return true;
    }
  }
  if (app_name && app_name[0] != '\0') {
    const char *local_app = std::getenv("LOCALAPPDATA");
    if (local_app && local_app[0] != '\0') {
      int n = std::snprintf(cand, sizeof(cand), "%s\\%s\\share\\%s\\fonts\\%s", local_app, app_name, app_name, filename);
      if (n > 0 && static_cast<size_t>(n) < sizeof(cand) && try_add_disk_font(cand)) return true;
    }
  }
  int n = std::snprintf(cand, sizeof(cand), "assets\\fonts\\%s", filename);
  return n > 0 && static_cast<size_t>(n) < sizeof(cand) && try_add_disk_font(cand);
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
    destroy();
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

inline void resolve_tone_colors(
    const Palette &p,
    nui_tone_t tone,
    COLORREF *bg,
    COLORREF *bd,
    COLORREF *tx) {
  switch (tone) {
    case NUI_TONE_OK:
      *bg = p.ok_bg;
      *bd = p.ok_border;
      *tx = p.ok_text;
      break;
    case NUI_TONE_ERR:
      *bg = p.err_bg;
      *bd = p.err_border;
      *tx = p.err_text;
      break;
    case NUI_TONE_WARN:
      *bg = p.warn_bg;
      *bd = p.warn_border;
      *tx = p.warn_text;
      break;
    case NUI_TONE_NEUTRAL:
    default:
      *bg = p.surface_muted;
      *bd = p.border_strong;
      *tx = p.text_muted;
      break;
  }
}

inline void draw_badge_tone(
    HDC hdc,
    const RECT &rc,
    const wchar_t *text,
    HFONT font,
    const Palette &p,
    nui_tone_t tone) {
  COLORREF bg = p.surface_muted;
  COLORREF bd = p.border_strong;
  COLORREF tx = p.text_muted;
  resolve_tone_colors(p, tone, &bg, &bd, &tx);

  HBRUSH br_fill = CreateSolidBrush(bg);
  HBRUSH br_border = CreateSolidBrush(bd);
  FillRect(hdc, &rc, br_fill);
  FrameRect(hdc, &rc, br_border);
  DeleteObject(br_border);
  DeleteObject(br_fill);

  HFONT old_font = font ? reinterpret_cast<HFONT>(SelectObject(hdc, font)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, tx);
  int old_bk = SetBkMode(hdc, TRANSPARENT);
  RECT inner = rc;
  DrawTextW(hdc, text ? text : L"", -1, &inner, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_badge(HDC hdc, const RECT &rc, const wchar_t *text, HFONT font, const Palette &p, bool ok) {
  draw_badge_tone(hdc, rc, text, font, p, ok ? NUI_TONE_OK : NUI_TONE_ERR);
}

inline void draw_toast(
    HDC hdc,
    const RECT &rc,
    const wchar_t *text,
    const Win32Theme &theme,
    nui_tone_t tone = NUI_TONE_NEUTRAL) {
  const Palette &p = theme.palette;
  COLORREF bg = p.surface_muted;
  COLORREF bd = p.border_strong;
  COLORREF tx = p.text_muted;
  resolve_tone_colors(p, tone, &bg, &bd, &tx);

  HBRUSH br_fill = CreateSolidBrush(bg);
  HBRUSH br_border = CreateSolidBrush(bd);
  FillRect(hdc, &rc, br_fill);
  FrameRect(hdc, &rc, br_border);
  DeleteObject(br_border);
  DeleteObject(br_fill);

  HFONT old_font = theme.font_bold ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_bold)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, tx);
  int old_bk = SetBkMode(hdc, TRANSPARENT);
  RECT inner = {rc.left + 12, rc.top + 4, rc.right - 12, rc.bottom - 4};
  DrawTextW(hdc, text ? text : L"", -1, &inner, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline double clamp_percent(double percent) {
  if (!(percent == percent)) return 0.0;
  if (percent < 0.0) return 0.0;
  if (percent > 100.0) return 100.0;
  return percent;
}

inline void draw_header(
    HDC hdc,
    const RECT &rc,
    const wchar_t *title,
    const wchar_t *subtitle,
    const Win32Theme &theme) {
  const Palette &p = theme.palette;
  HBRUSH br_surface = CreateSolidBrush(p.surface);
  HBRUSH br_border = CreateSolidBrush(p.border);
  FillRect(hdc, &rc, br_surface);
  RECT sep = {rc.left, rc.bottom - 1, rc.right, rc.bottom};
  FillRect(hdc, &sep, br_border);
  DeleteObject(br_border);
  DeleteObject(br_surface);

  int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT old_font = theme.font_title ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_title)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, p.accent_text);
  RECT t_rc = {rc.left + 16, rc.top + 8, rc.right - 16, rc.top + 32};
  DrawTextW(hdc, title ? title : L"", -1, &t_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

  if (subtitle && subtitle[0] != L'\0') {
    if (theme.font_mono) SelectObject(hdc, theme.font_mono);
    SetTextColor(hdc, p.text_muted);
    RECT s_rc = {rc.left + 16, rc.top + 32, rc.right - 16, rc.bottom - 6};
    DrawTextW(hdc, subtitle, -1, &s_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  }
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_kpi_card(
    HDC hdc,
    const RECT &rc,
    const wchar_t *label,
    const wchar_t *value,
    const Win32Theme &theme) {
  const Palette &p = theme.palette;
  draw_card(hdc, rc, p);

  int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT old_font = theme.font_bold ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_bold)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, p.text_muted);
  RECT l_rc = {rc.left + 12, rc.top + 8, rc.right - 10, rc.top + 26};
  DrawTextW(hdc, label ? label : L"", -1, &l_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

  if (theme.font_title) SelectObject(hdc, theme.font_title);
  SetTextColor(hdc, theme.dark ? p.text : p.primary);
  RECT v_rc = {rc.left + 12, rc.top + 26, rc.right - 10, rc.bottom - 8};
  DrawTextW(hdc, value ? value : L"-", -1, &v_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_progress_bar(
    HDC hdc,
    const RECT &rc,
    const wchar_t *label,
    double percent,
    const Win32Theme &theme) {
  const Palette &p = theme.palette;
  double clamped = clamp_percent(percent);
  int pct_int = static_cast<int>(clamped + 0.5);
  wchar_t pct_buf[16];
  std::swprintf(pct_buf, sizeof(pct_buf) / sizeof(pct_buf[0]), L"%d%%", pct_int);

  int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT old_font = theme.font_bold ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_bold)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, p.text);
  RECT l_rc = {rc.left, rc.top, rc.right - 48, rc.top + 16};
  DrawTextW(hdc, label ? label : L"", -1, &l_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

  if (theme.font_mono) SelectObject(hdc, theme.font_mono);
  SetTextColor(hdc, p.text_muted);
  RECT p_rc = {rc.right - 48, rc.top, rc.right, rc.top + 16};
  DrawTextW(hdc, pct_buf, -1, &p_rc, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);

  int track_top = rc.top + 18;
  int track_bottom = track_top + 8;
  if (track_bottom > rc.bottom) track_bottom = rc.bottom;
  if (track_bottom <= track_top) return;

  RECT track = {rc.left, track_top, rc.right, track_bottom};
  HBRUSH br_track = CreateSolidBrush(p.border);
  FillRect(hdc, &track, br_track);
  DeleteObject(br_track);

  int total_w = track.right - track.left;
  int fill_w = static_cast<int>((static_cast<double>(total_w) * clamped) / 100.0);
  if (fill_w > 0) {
    RECT fill = {track.left, track.top, track.left + fill_w, track.bottom};
    HBRUSH br_fill = CreateSolidBrush(p.primary);
    FillRect(hdc, &fill, br_fill);
    DeleteObject(br_fill);
  }
}

inline void draw_kv_item(
    HDC hdc,
    const RECT &rc,
    const wchar_t *key,
    const wchar_t *value,
    const Win32Theme &theme) {
  const Palette &p = theme.palette;
  HBRUSH br_fill = CreateSolidBrush(p.surface_muted);
  HBRUSH br_border = CreateSolidBrush(p.border);
  FillRect(hdc, &rc, br_fill);
  FrameRect(hdc, &rc, br_border);
  DeleteObject(br_border);
  DeleteObject(br_fill);

  int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT old_font = theme.font_mono ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_mono)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, p.text_muted);
  RECT k_rc = {rc.left + 10, rc.top + 6, rc.right - 10, rc.top + 22};
  DrawTextW(hdc, key ? key : L"", -1, &k_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

  if (theme.font_bold) SelectObject(hdc, theme.font_bold);
  SetTextColor(hdc, p.text);
  const wchar_t *disp = (value && value[0] != L'\0') ? value : L"\x2014";
  RECT v_rc = {rc.left + 10, rc.top + 22, rc.right - 10, rc.bottom - 6};
  DrawTextW(hdc, disp, -1, &v_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_empty_state(
    HDC hdc,
    const RECT &rc,
    const wchar_t *title,
    const wchar_t *description,
    const Win32Theme &theme) {
  const Palette &p = theme.palette;
  HBRUSH br_fill = CreateSolidBrush(p.surface_muted);
  FillRect(hdc, &rc, br_fill);
  DeleteObject(br_fill);

  HPEN pen = CreatePen(PS_DASH, 1, p.border_strong);
  HGDIOBJ old_pen = SelectObject(hdc, pen);
  HGDIOBJ old_br = SelectObject(hdc, GetStockObject(NULL_BRUSH));
  int old_bk = SetBkMode(hdc, TRANSPARENT);
  Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
  SelectObject(hdc, old_br);
  SelectObject(hdc, old_pen);
  DeleteObject(pen);

  int h = rc.bottom - rc.top;
  int mid_y = rc.top + (h / 2);
  bool has_desc = (description && description[0] != L'\0');
  HFONT old_font = theme.font_bold ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_bold)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, p.text);
  RECT t_rc = {
      rc.left + 16,
      has_desc ? (mid_y - 22) : (mid_y - 11),
      rc.right - 16,
      has_desc ? (mid_y - 2) : (mid_y + 11)};
  DrawTextW(hdc, title ? title : L"", -1, &t_rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

  if (has_desc) {
    if (theme.font_ui) SelectObject(hdc, theme.font_ui);
    SetTextColor(hdc, p.text_muted);
    RECT d_rc = {rc.left + 16, mid_y + 2, rc.right - 16, rc.bottom - 10};
    DrawTextW(hdc, description, -1, &d_rc, DT_CENTER | DT_TOP | DT_WORDBREAK);
  }

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_input_box(
    HDC hdc,
    const RECT &rc,
    const wchar_t *label,
    const wchar_t *value,
    const Win32Theme &theme,
    bool focused = false) {
  const Palette &p = theme.palette;
  int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT old_font = theme.font_bold ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_bold)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, p.text_muted);

  int box_top = rc.top;
  if (label && label[0] != L'\0') {
    RECT l_rc = {rc.left, rc.top, rc.right, rc.top + 16};
    DrawTextW(hdc, label, -1, &l_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    box_top = rc.top + 18;
  }

  RECT box_rc = {rc.left, box_top, rc.right, rc.bottom};
  if (box_rc.bottom > box_rc.top) {
    HBRUSH br_bg = CreateSolidBrush(p.surface);
    HBRUSH br_bd = CreateSolidBrush(focused ? p.primary : p.border_strong);
    FillRect(hdc, &box_rc, br_bg);
    FrameRect(hdc, &box_rc, br_bd);
    DeleteObject(br_bd);
    DeleteObject(br_bg);

    if (theme.font_ui) SelectObject(hdc, theme.font_ui);
    SetTextColor(hdc, (value && value[0] != L'\0') ? p.text : p.text_muted);
    RECT v_rc = {box_rc.left + 8, box_rc.top + 2, box_rc.right - 8, box_rc.bottom - 2};
    DrawTextW(hdc, value ? value : L"", -1, &v_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  }

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_textarea_box(
    HDC hdc,
    const RECT &rc,
    const wchar_t *label,
    const wchar_t *value,
    const Win32Theme &theme,
    bool focused = false,
    bool monospace = true) {
  const Palette &p = theme.palette;
  int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT old_font = theme.font_bold ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_bold)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, p.text_muted);

  int box_top = rc.top;
  if (label && label[0] != L'\0') {
    RECT l_rc = {rc.left, rc.top, rc.right, rc.top + 16};
    DrawTextW(hdc, label, -1, &l_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    box_top = rc.top + 18;
  }

  RECT box_rc = {rc.left, box_top, rc.right, rc.bottom};
  if (box_rc.bottom > box_rc.top) {
    HBRUSH br_bg = CreateSolidBrush(p.surface);
    HBRUSH br_bd = CreateSolidBrush(focused ? p.primary : p.border_strong);
    FillRect(hdc, &box_rc, br_bg);
    FrameRect(hdc, &box_rc, br_bd);
    DeleteObject(br_bd);
    DeleteObject(br_bg);

    HFONT body_font = monospace ? theme.font_mono : theme.font_ui;
    if (body_font) SelectObject(hdc, body_font);
    SetTextColor(hdc, (value && value[0] != L'\0') ? p.text : p.text_muted);
    if (box_rc.right - box_rc.left > 16 && box_rc.bottom - box_rc.top > 12) {
      RECT v_rc = {box_rc.left + 8, box_rc.top + 6, box_rc.right - 8, box_rc.bottom - 6};
      DrawTextW(hdc, value ? value : L"", -1, &v_rc, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_NOPREFIX);
    }
  }

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_select_box(
    HDC hdc,
    const RECT &rc,
    const wchar_t *label,
    const wchar_t *selected_text,
    const Win32Theme &theme,
    bool focused = false) {
  const Palette &p = theme.palette;
  int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT old_font = theme.font_bold ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_bold)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, p.text_muted);

  int box_top = rc.top;
  if (label && label[0] != L'\0') {
    RECT l_rc = {rc.left, rc.top, rc.right, rc.top + 16};
    DrawTextW(hdc, label, -1, &l_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    box_top = rc.top + 18;
  }

  RECT box_rc = {rc.left, box_top, rc.right, rc.bottom};
  if (box_rc.bottom > box_rc.top) {
    HBRUSH br_bg = CreateSolidBrush(p.surface);
    HBRUSH br_bd = CreateSolidBrush(focused ? p.primary : p.border_strong);
    FillRect(hdc, &box_rc, br_bg);
    FrameRect(hdc, &box_rc, br_bd);
    DeleteObject(br_bd);
    DeleteObject(br_bg);

    if (theme.font_ui) SelectObject(hdc, theme.font_ui);
    SetTextColor(hdc, (selected_text && selected_text[0] != L'\0') ? p.text : p.text_muted);
    const int text_right = (box_rc.right - 24 > box_rc.left + 8) ? (box_rc.right - 24) : box_rc.right;
    RECT v_rc = {box_rc.left + 8, box_rc.top + 2, text_right, box_rc.bottom - 2};
    DrawTextW(hdc, selected_text ? selected_text : L"", -1, &v_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    if (box_rc.right - box_rc.left >= 28) {
      SetTextColor(hdc, p.text_muted);
      RECT a_rc = {box_rc.right - 22, box_rc.top + 2, box_rc.right - 6, box_rc.bottom - 2};
      DrawTextW(hdc, L"\x25BE", -1, &a_rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
  }

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_code_block(
    HDC hdc,
    const RECT &rc,
    const wchar_t *title,
    const wchar_t *code,
    const Win32Theme &theme) {
  const Palette &p = theme.palette;
  HBRUSH br_fill = CreateSolidBrush(p.surface_muted);
  HBRUSH br_bd = CreateSolidBrush(p.border);
  FillRect(hdc, &rc, br_fill);
  FrameRect(hdc, &rc, br_bd);

  int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT old_font = theme.font_mono ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_mono)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, p.text);

  int body_top = rc.top;
  if (title && title[0] != L'\0') {
    int hdr_bot = (rc.top + 24 < rc.bottom) ? (rc.top + 24) : rc.bottom;
    RECT h_rc = {rc.left + 1, rc.top + 1, rc.right - 1, hdr_bot};
    HBRUSH br_hdr = CreateSolidBrush(p.surface);
    FillRect(hdc, &h_rc, br_hdr);
    DeleteObject(br_hdr);
    RECT line_rc = {rc.left, hdr_bot - 1, rc.right, hdr_bot};
    FillRect(hdc, &line_rc, br_bd);
    if (theme.font_bold) SelectObject(hdc, theme.font_bold);
    SetTextColor(hdc, p.text_muted);
    RECT t_rc = {rc.left + 10, rc.top + 2, rc.right - 10, hdr_bot - 2};
    DrawTextW(hdc, title, -1, &t_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    body_top = hdr_bot;
  }

  if (body_top + 6 < rc.bottom && code && code[0] != L'\0') {
    if (theme.font_mono) SelectObject(hdc, theme.font_mono);
    SetTextColor(hdc, p.text);
    RECT c_rc = {rc.left + 10, body_top + 8, rc.right - 10, rc.bottom - 8};
    DrawTextW(hdc, code, -1, &c_rc, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_NOPREFIX);
  }

  DeleteObject(br_bd);
  DeleteObject(br_fill);
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_alert(
    HDC hdc,
    const RECT &rc,
    const wchar_t *title,
    const wchar_t *description,
    const Win32Theme &theme,
    nui_tone_t tone = NUI_TONE_NEUTRAL) {
  const Palette &p = theme.palette;
  COLORREF bg = p.surface_muted;
  COLORREF bd = p.border_strong;
  COLORREF tx = p.text_muted;
  resolve_tone_colors(p, tone, &bg, &bd, &tx);
  COLORREF accent = (tone == NUI_TONE_NEUTRAL) ? p.primary : tx;
  COLORREF tx_title = (tone == NUI_TONE_NEUTRAL) ? p.text : tx;

  HBRUSH br_fill = CreateSolidBrush(bg);
  HBRUSH br_bd = CreateSolidBrush(bd);
  HBRUSH br_bar = CreateSolidBrush(accent);
  FillRect(hdc, &rc, br_fill);
  FrameRect(hdc, &rc, br_bd);
  int bar_r = (rc.left + 4 < rc.right) ? (rc.left + 4) : rc.right;
  RECT bar = {rc.left, rc.top, bar_r, rc.bottom};
  FillRect(hdc, &bar, br_bar);
  DeleteObject(br_bar);
  DeleteObject(br_bd);
  DeleteObject(br_fill);

  int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT old_font = theme.font_bold ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_bold)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, tx_title);
  int text_left = rc.left + 14;
  if (text_left < rc.right - 8) {
    int title_bot = (rc.top + 26 < rc.bottom) ? (rc.top + 26) : rc.bottom;
    RECT t_rc = {text_left, rc.top + 8, rc.right - 10, title_bot};
    DrawTextW(hdc, title ? title : L"", -1, &t_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    if (description && description[0] != L'\0' && title_bot + 4 < rc.bottom) {
      if (theme.font_ui) SelectObject(hdc, theme.font_ui);
      SetTextColor(hdc, p.text);
      RECT d_rc = {text_left, title_bot + 2, rc.right - 10, rc.bottom - 8};
      DrawTextW(hdc, description, -1, &d_rc, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_NOPREFIX);
    }
  }
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_tab_item(
    HDC hdc,
    const RECT &rc,
    const wchar_t *label,
    bool active,
    const Win32Theme &theme,
    const wchar_t *badge = nullptr) {
  const Palette &p = theme.palette;
  COLORREF bg = active ? p.primary : p.surface_muted;
  COLORREF bd = active ? p.primary : p.border;
  COLORREF tx = active ? p.primary_text : p.text;

  HBRUSH br_fill = CreateSolidBrush(bg);
  HBRUSH br_bd = CreateSolidBrush(bd);
  FillRect(hdc, &rc, br_fill);
  FrameRect(hdc, &rc, br_bd);
  DeleteObject(br_bd);
  DeleteObject(br_fill);

  int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT pref_font = active ? theme.font_bold : theme.font_ui;
  HFONT old_font = pref_font ? reinterpret_cast<HFONT>(SelectObject(hdc, pref_font)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, tx);

  int w = rc.right - rc.left;
  if (badge && badge[0] != L'\0' && w > 64) {
    int badge_w = 34;
    RECT l_rc = {rc.left + 8, rc.top, rc.right - badge_w - 4, rc.bottom};
    DrawTextW(hdc, label ? label : L"", -1, &l_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    if (theme.font_mono) SelectObject(hdc, theme.font_mono);
    if (!active) SetTextColor(hdc, p.text_muted);
    RECT b_rc = {rc.right - badge_w - 4, rc.top, rc.right - 6, rc.bottom};
    DrawTextW(hdc, badge, -1, &b_rc, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  } else {
    RECT inner = {rc.left + 6, rc.top, rc.right - 6, rc.bottom};
    DrawTextW(hdc, label ? label : L"", -1, &inner, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  }

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_tab_strip(
    HDC hdc,
    const RECT &rc,
    const wchar_t *const *labels,
    size_t count,
    int active_index,
    const Win32Theme &theme) {
  const Palette &p = theme.palette;
  HBRUSH br_fill = CreateSolidBrush(p.surface);
  FillRect(hdc, &rc, br_fill);
  DeleteObject(br_fill);

  if (rc.bottom > rc.top) {
    HBRUSH br_bd = CreateSolidBrush(p.border);
    RECT line = {rc.left, rc.bottom - 1, rc.right, rc.bottom};
    FillRect(hdc, &line, br_bd);
    DeleteObject(br_bd);
  }
  if (!labels || count == 0U) return;

  int pad_x = 12;
  int pad_y = 6;
  int gap = 6;
  int avail_w = (rc.right - rc.left) - (pad_x * 2) - (static_cast<int>(count > 1U ? count - 1U : 0U) * gap);
  int avail_h = (rc.bottom - rc.top) - (pad_y * 2);
  if (avail_w <= 0 || avail_h <= 0) return;

  int tab_w = avail_w / static_cast<int>(count);
  if (tab_w > 160) tab_w = 160;
  if (tab_w < 24) tab_w = 24;

  for (size_t i = 0U; i < count; i++) {
    int x0 = rc.left + pad_x + static_cast<int>(i) * (tab_w + gap);
    int x1 = x0 + tab_w;
    if (x0 >= rc.right - pad_x) break;
    if (x1 > rc.right - pad_x) x1 = rc.right - pad_x;
    RECT item_rc = {x0, rc.top + pad_y, x1, rc.bottom - pad_y};
    draw_tab_item(hdc, item_rc, labels[i] ? labels[i] : L"", static_cast<int>(i) == active_index, theme);
  }
}

inline void draw_checkbox(
    HDC hdc,
    const RECT &rc,
    const wchar_t *label,
    bool checked,
    const Win32Theme &theme) {
  const Palette &p = theme.palette;
  int h = rc.bottom - rc.top;
  int box_sz = (h >= 18) ? 15 : ((h > 4) ? (h - 2) : 12);
  int top = rc.top + ((h - box_sz) / 2);
  RECT box = {rc.left, top, rc.left + box_sz, top + box_sz};

  HBRUSH br_fill = CreateSolidBrush(checked ? p.primary : p.surface);
  HBRUSH br_bd = CreateSolidBrush(checked ? p.primary : p.border_strong);
  FillRect(hdc, &box, br_fill);
  FrameRect(hdc, &box, br_bd);
  DeleteObject(br_bd);
  DeleteObject(br_fill);

  if (checked && box_sz >= 10) {
    HPEN pen = CreatePen(PS_SOLID, 2, p.primary_text);
    HGDIOBJ old_pen = SelectObject(hdc, pen);
    int mx = box.left + (box_sz / 4);
    int my = box.top + (box_sz / 2);
    MoveToEx(hdc, mx, my, nullptr);
    LineTo(hdc, box.left + (box_sz * 44) / 100, box.bottom - (box_sz / 4));
    LineTo(hdc, box.right - (box_sz / 5), box.top + (box_sz / 4));
    SelectObject(hdc, old_pen);
    DeleteObject(pen);
  }

  if (label && label[0] != L'\0' && box.right + 8 < rc.right) {
    int old_bk = SetBkMode(hdc, TRANSPARENT);
    HFONT old_font = theme.font_ui ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_ui)) : nullptr;
    COLORREF old_tx = SetTextColor(hdc, p.text);
    RECT lbl_rc = {box.right + 8, rc.top, rc.right, rc.bottom};
    DrawTextW(hdc, label, -1, &lbl_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    SetBkMode(hdc, old_bk);
    SetTextColor(hdc, old_tx);
    if (old_font) SelectObject(hdc, old_font);
  }
}

inline void draw_button(
    HDC hdc,
    const RECT &rc,
    const wchar_t *label,
    nui_button_variant_t variant,
    const Win32Theme &theme,
    bool disabled = false) {
  const Palette &p = theme.palette;
  COLORREF bg = p.surface;
  COLORREF bd = p.border_strong;
  COLORREF tx = p.text;
  bool bold = false;

  if (variant == NUI_BTN_PRIMARY) {
    bg = disabled ? p.surface_muted : p.primary;
    bd = disabled ? p.border_strong : p.primary;
    tx = disabled ? p.text_muted : p.primary_text;
    bold = true;
  } else if (variant == NUI_BTN_DANGER) {
    bg = disabled ? p.surface_muted : p.err_bg;
    bd = disabled ? p.border_strong : p.err_border;
    tx = disabled ? p.text_muted : p.err_text;
    bold = true;
  } else if (disabled) {
    bg = p.surface_muted;
    bd = p.border;
    tx = p.text_muted;
  }

  HBRUSH br_fill = CreateSolidBrush(bg);
  HBRUSH br_bd = CreateSolidBrush(bd);
  FillRect(hdc, &rc, br_fill);
  FrameRect(hdc, &rc, br_bd);
  DeleteObject(br_bd);
  DeleteObject(br_fill);

  int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT pref_font = bold ? theme.font_bold : theme.font_ui;
  HFONT old_font = pref_font ? reinterpret_cast<HFONT>(SelectObject(hdc, pref_font)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, tx);
  RECT inner = {rc.left + 8, rc.top, rc.right - 8, rc.bottom};
  DrawTextW(hdc, label ? label : L"", -1, &inner,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_table_row(
    HDC hdc,
    const RECT &rc,
    const wchar_t *const *cells,
    size_t count,
    const Win32Theme &theme,
    bool is_header = false,
    bool is_selected = false) {
  const Palette &p = theme.palette;
  COLORREF bg = (is_header || is_selected) ? p.surface_muted : p.surface;
  HBRUSH br_fill = CreateSolidBrush(bg);
  FillRect(hdc, &rc, br_fill);
  DeleteObject(br_fill);

  if (rc.bottom > rc.top) {
    HBRUSH br_bd = CreateSolidBrush(p.border);
    RECT line = {rc.left, rc.bottom - 1, rc.right, rc.bottom};
    FillRect(hdc, &line, br_bd);
    DeleteObject(br_bd);
  }
  if (!is_header && is_selected && rc.right - rc.left > 4) {
    HBRUSH br_bar = CreateSolidBrush(p.primary);
    RECT bar = {rc.left, rc.top, rc.left + 3, rc.bottom};
    FillRect(hdc, &bar, br_bar);
    DeleteObject(br_bar);
  }
  if (!cells || count == 0U) return;

  int inner_l = rc.left + 10;
  int inner_r = rc.right - 10;
  if (inner_r <= inner_l) return;
  int col_w = (inner_r - inner_l) / static_cast<int>(count);
  if (col_w < 16) return;

  int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT font = is_header
                   ? (theme.font_mono ? theme.font_mono : theme.font_bold)
                   : (is_selected && theme.font_bold ? theme.font_bold : theme.font_ui);
  HFONT old_font = font ? reinterpret_cast<HFONT>(SelectObject(hdc, font)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, is_header ? p.text_muted : p.text);

  for (size_t i = 0U; i < count; i++) {
    int cl = inner_l + (static_cast<int>(i) * col_w);
    int cr = (i + 1U == count) ? inner_r : (cl + col_w - 8);
    if (cr <= cl) continue;
    RECT cell_rc = {cl, rc.top, cr, rc.bottom};
    DrawTextW(hdc, cells[i] ? cells[i] : L"", -1, &cell_rc,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
  }

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_divider(
    HDC hdc,
    const RECT &rc,
    const Win32Theme &theme,
    const wchar_t *label = nullptr) {
  const Palette &p = theme.palette;
  int mid_y = (rc.top + rc.bottom) / 2;
  HBRUSH br_line = CreateSolidBrush(p.border);
  RECT line_rc = {rc.left, mid_y, rc.right, mid_y + 1};
  FillRect(hdc, &line_rc, br_line);
  DeleteObject(br_line);

  if (label && label[0] != L'\0' && (rc.right - rc.left) > 64) {
    int old_bk = SetBkMode(hdc, OPAQUE);
    COLORREF old_bg = SetBkColor(hdc, p.bg);
    HFONT font = theme.font_mono ? theme.font_mono : theme.font_ui;
    HFONT old_font = font ? reinterpret_cast<HFONT>(SelectObject(hdc, font)) : nullptr;
    COLORREF old_tx = SetTextColor(hdc, p.text_muted);
    SIZE sz = {0, 0};
    GetTextExtentPoint32W(hdc, label, static_cast<int>(std::wcslen(label)), &sz);
    int pad = 8;
    int lw = sz.cx + (pad * 2);
    int cx = (rc.left + rc.right) / 2;
    RECT lbl_rc = {cx - (lw / 2), rc.top, cx + (lw / 2), rc.bottom};
    if (lbl_rc.left < rc.left) lbl_rc.left = rc.left;
    if (lbl_rc.right > rc.right) lbl_rc.right = rc.right;
    DrawTextW(hdc, label, -1, &lbl_rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    SetBkColor(hdc, old_bg);
    SetBkMode(hdc, old_bk);
    SetTextColor(hdc, old_tx);
    if (old_font) SelectObject(hdc, old_font);
  }
}

inline void draw_toolbar(
    HDC hdc,
    const RECT &rc,
    const Win32Theme &theme,
    const wchar_t *title = nullptr) {
  const Palette &p = theme.palette;
  HBRUSH br_fill = CreateSolidBrush(p.surface_muted);
  HBRUSH br_bd = CreateSolidBrush(p.border);
  FillRect(hdc, &rc, br_fill);
  FrameRect(hdc, &rc, br_bd);
  DeleteObject(br_bd);
  DeleteObject(br_fill);

  if (title && title[0] != L'\0' && (rc.right - rc.left) > 24) {
    int old_bk = SetBkMode(hdc, TRANSPARENT);
    HFONT font = theme.font_bold ? theme.font_bold : theme.font_ui;
    HFONT old_font = font ? reinterpret_cast<HFONT>(SelectObject(hdc, font)) : nullptr;
    COLORREF old_tx = SetTextColor(hdc, p.text_muted);
    RECT trc = {rc.left + 12, rc.top, rc.right - 12, rc.bottom};
    DrawTextW(hdc, title, -1, &trc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    SetBkMode(hdc, old_bk);
    SetTextColor(hdc, old_tx);
    if (old_font) SelectObject(hdc, old_font);
  }
}

inline void draw_list_item(
    HDC hdc,
    const RECT &rc,
    const wchar_t *title,
    const wchar_t *subtitle,
    const wchar_t *badge_text,
    nui_tone_t badge_tone,
    const Win32Theme &theme,
    bool selected = false) {
  const Palette &p = theme.palette;
  HBRUSH br_fill = CreateSolidBrush(selected ? p.surface_muted : p.surface);
  HBRUSH br_bd = CreateSolidBrush(selected ? p.primary : p.border);
  FillRect(hdc, &rc, br_fill);
  FrameRect(hdc, &rc, br_bd);
  DeleteObject(br_bd);
  DeleteObject(br_fill);

  if (selected && (rc.right - rc.left) > 8) {
    RECT accent_rc = {rc.left, rc.top, rc.left + 3, rc.bottom};
    HBRUSH br_acc = CreateSolidBrush(p.primary);
    FillRect(hdc, &accent_rc, br_acc);
    DeleteObject(br_acc);
  }

  HFONT f_bold = theme.font_bold ? theme.font_bold : theme.font_ui;
  HFONT f_ui = theme.font_ui ? theme.font_ui : theme.font_bold;

  int text_right = rc.right - 12;
  if (badge_text && badge_text[0] != L'\0' && (rc.right - rc.left) > 160) {
    const int bw = 104;
    const int mid_y = (rc.top + rc.bottom) / 2;
    RECT brc = {rc.right - 12 - bw, mid_y - 11, rc.right - 12, mid_y + 11};
    draw_badge_tone(hdc, brc, badge_text, f_bold, p, badge_tone);
    text_right = brc.left - 8;
  }

  const int text_left = rc.left + 12;
  if (text_right <= text_left + 16) return;

  const int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT old_font = f_bold ? reinterpret_cast<HFONT>(SelectObject(hdc, f_bold)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, p.text);

  if (subtitle && subtitle[0] != L'\0' && (rc.bottom - rc.top) >= 34) {
    const int mid_y = (rc.top + rc.bottom) / 2;
    RECT trc = {text_left, rc.top + 4, text_right, mid_y + 1};
    DrawTextW(hdc, title ? title : L"", -1, &trc,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    if (f_ui) SelectObject(hdc, f_ui);
    SetTextColor(hdc, p.text_muted);
    RECT src = {text_left, mid_y - 1, text_right, rc.bottom - 4};
    DrawTextW(hdc, subtitle, -1, &src,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
  } else {
    RECT trc = {text_left, rc.top, text_right, rc.bottom};
    DrawTextW(hdc, title ? title : L"", -1, &trc,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
  }

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_pagination(
    HDC hdc,
    const RECT &rc,
    const wchar_t *info_text,
    const Win32Theme &theme) {
  const Palette &p = theme.palette;
  HBRUSH br_fill = CreateSolidBrush(p.surface_muted);
  HBRUSH br_bd = CreateSolidBrush(p.border);
  FillRect(hdc, &rc, br_fill);
  FrameRect(hdc, &rc, br_bd);
  DeleteObject(br_bd);
  DeleteObject(br_fill);

  if (info_text && info_text[0] != L'\0' && (rc.right - rc.left) > 32) {
    const int old_bk = SetBkMode(hdc, TRANSPARENT);
    HFONT font = theme.font_mono ? theme.font_mono : theme.font_ui;
    HFONT old_font = font ? reinterpret_cast<HFONT>(SelectObject(hdc, font)) : nullptr;
    COLORREF old_tx = SetTextColor(hdc, p.text_muted);
    RECT trc = {rc.left + 12, rc.top, rc.right - 12, rc.bottom};
    DrawTextW(hdc, info_text, -1, &trc,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    SetBkMode(hdc, old_bk);
    SetTextColor(hdc, old_tx);
    if (old_font) SelectObject(hdc, old_font);
  }
}

inline void draw_modal_panel(
    HDC hdc,
    const RECT &rc,
    const wchar_t *title,
    const wchar_t *body,
    const Win32Theme &theme,
    bool danger = false) {
  const Palette &p = theme.palette;
  draw_card(hdc, rc, p);

  const int w = rc.right - rc.left;
  const int h = rc.bottom - rc.top;
  if (w > 4 && h > 4) {
    RECT accent_bar = {rc.left + 1, rc.top + 1, rc.left + 5, rc.bottom - 1};
    HBRUSH br_acc = CreateSolidBrush(danger ? p.err_border : p.primary);
    FillRect(hdc, &accent_bar, br_acc);
    DeleteObject(br_acc);
  }

  const int head_h = (h >= 84) ? 32 : (h / 2);
  if (head_h > 4 && w > 8) {
    RECT head_rc = {rc.left + 5, rc.top + 1, rc.right - 1, rc.top + head_h};
    HBRUSH br_hd = CreateSolidBrush(p.surface_muted);
    FillRect(hdc, &head_rc, br_hd);
    DeleteObject(br_hd);

    RECT div_rc = {rc.left + 5, rc.top + head_h, rc.right - 1, rc.top + head_h + 1};
    HBRUSH br_div = CreateSolidBrush(p.border);
    FillRect(hdc, &div_rc, br_div);
    DeleteObject(br_div);

    if (title && title[0] != L'\0') {
      const int old_bk = SetBkMode(hdc, TRANSPARENT);
      HFONT f_head = theme.font_bold ? theme.font_bold : theme.font_ui;
      HFONT old_font = f_head ? reinterpret_cast<HFONT>(SelectObject(hdc, f_head)) : nullptr;
      COLORREF old_tx = SetTextColor(hdc, danger ? p.err_text : p.text);
      RECT trc = {rc.left + 14, rc.top + 2, rc.right - 12, rc.top + head_h};
      DrawTextW(hdc, title, -1, &trc,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
      SetBkMode(hdc, old_bk);
      SetTextColor(hdc, old_tx);
      if (old_font) SelectObject(hdc, old_font);
    }
  }

  if (body && body[0] != L'\0' && (rc.bottom - rc.top) > head_h + 14 && w > 24) {
    const int old_bk = SetBkMode(hdc, TRANSPARENT);
    HFONT old_font = theme.font_ui ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_ui)) : nullptr;
    COLORREF old_tx = SetTextColor(hdc, p.text);
    RECT brc = {rc.left + 14, rc.top + head_h + 8, rc.right - 14, rc.bottom - 10};
    DrawTextW(hdc, body, -1, &brc, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_NOPREFIX);
    SetBkMode(hdc, old_bk);
    SetTextColor(hdc, old_tx);
    if (old_font) SelectObject(hdc, old_font);
  }
}

inline bool confirm_dialog(
    HWND parent,
    const wchar_t *title,
    const wchar_t *message,
    bool danger = false) {
  const UINT flags = static_cast<UINT>(
      MB_OKCANCEL | (danger ? (MB_ICONWARNING | MB_DEFBUTTON2) : MB_ICONQUESTION));
  return MessageBoxW(parent, message ? message : L"", title ? title : L"Confirm", flags) == IDOK;
}

inline void draw_search_box(
    HDC hdc,
    const RECT &rc,
    const wchar_t *placeholder,
    const wchar_t *value,
    const Win32Theme &theme) {
  const Palette &p = theme.palette;
  HBRUSH br_fill = CreateSolidBrush(p.surface);
  HBRUSH br_bd = CreateSolidBrush(p.border_strong);
  FillRect(hdc, &rc, br_fill);
  FrameRect(hdc, &rc, br_bd);
  DeleteObject(br_bd);
  DeleteObject(br_fill);

  const int w = rc.right - rc.left;
  const int h = rc.bottom - rc.top;
  if (w < 36 || h < 14) return;

  const int cy = (rc.top + rc.bottom) / 2;
  const int icon_cx = rc.left + 14;
  HPEN pen_icon = CreatePen(PS_SOLID, 1, p.text_muted);
  HGDIOBJ old_pen = SelectObject(hdc, pen_icon);
  HGDIOBJ old_br = SelectObject(hdc, GetStockObject(NULL_BRUSH));
  Ellipse(hdc, icon_cx - 4, cy - 4, icon_cx + 3, cy + 3);
  MoveToEx(hdc, icon_cx + 2, cy + 2, nullptr);
  LineTo(hdc, icon_cx + 6, cy + 6);
  SelectObject(hdc, old_br);
  SelectObject(hdc, old_pen);
  DeleteObject(pen_icon);

  const bool has_val = (value && value[0] != L'\0');
  const wchar_t *txt = has_val ? value : (placeholder ? placeholder : L"");
  const int text_left = rc.left + 26;
  const int text_right = (has_val && w > 54) ? (rc.right - 22) : (rc.right - 8);
  const int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT old_font = theme.font_ui ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_ui)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, has_val ? p.text : p.text_muted);

  if (txt[0] != L'\0' && text_right > text_left + 8) {
    RECT trc = {text_left, rc.top + 2, text_right, rc.bottom - 2};
    DrawTextW(hdc, txt, -1, &trc,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
  }
  if (has_val && w > 54) {
    SetTextColor(hdc, p.text_muted);
    RECT crc = {rc.right - 20, rc.top + 2, rc.right - 4, rc.bottom - 2};
    DrawTextW(hdc, L"\x00D7", -1, &crc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
  }

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_chip(
    HDC hdc,
    const RECT &rc,
    const wchar_t *label,
    bool active,
    const Win32Theme &theme,
    const wchar_t *count_text = nullptr,
    bool disabled = false) {
  const Palette &p = theme.palette;
  COLORREF bg = disabled ? p.surface_muted : (active ? p.primary : p.surface);
  COLORREF bd = disabled ? p.border : (active ? p.primary : p.border_strong);
  COLORREF tx = disabled ? p.text_muted : (active ? p.primary_text : p.text);

  const int h = rc.bottom - rc.top;
  const int rad = (h > 4) ? ((h < 22) ? h : 22) : 4;
  HBRUSH br_fill = CreateSolidBrush(bg);
  HPEN pen_bd = CreatePen(PS_SOLID, 1, bd);
  HGDIOBJ old_br = SelectObject(hdc, br_fill);
  HGDIOBJ old_pen = SelectObject(hdc, pen_bd);
  RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, rad, rad);
  SelectObject(hdc, old_pen);
  SelectObject(hdc, old_br);
  DeleteObject(pen_bd);
  DeleteObject(br_fill);

  std::wstring txt = label ? label : L"";
  if (count_text && count_text[0] != L'\0') {
    txt += L" (";
    txt += count_text;
    txt += L")";
  }
  const int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT pick_font = (active && theme.font_bold) ? theme.font_bold : theme.font_ui;
  HFONT old_font = pick_font ? reinterpret_cast<HFONT>(SelectObject(hdc, pick_font)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, tx);
  RECT inner = {rc.left + 8, rc.top + 1, rc.right - 8, rc.bottom - 1};
  if (inner.right > inner.left) {
    DrawTextW(hdc, txt.c_str(), -1, &inner,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
  }
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_switch(
    HDC hdc,
    const RECT &rc,
    const wchar_t *label,
    bool checked,
    const Win32Theme &theme,
    bool disabled = false) {
  const Palette &p = theme.palette;
  const int track_w = 38;
  const int track_h = 20;
  const int cy = (rc.top + rc.bottom) / 2;
  RECT trk = {rc.left, cy - track_h / 2, rc.left + track_w, cy + track_h / 2};
  COLORREF track_bg = disabled ? p.surface_muted : (checked ? p.primary : p.surface_muted);
  COLORREF track_bd = disabled ? p.border : (checked ? p.primary : p.border_strong);
  HBRUSH br_t = CreateSolidBrush(track_bg);
  HPEN pen_t = CreatePen(PS_SOLID, 1, track_bd);
  HGDIOBJ obr = SelectObject(hdc, br_t);
  HGDIOBJ op = SelectObject(hdc, pen_t);
  RoundRect(hdc, trk.left, trk.top, trk.right, trk.bottom, track_h, track_h);
  SelectObject(hdc, op);
  SelectObject(hdc, obr);
  DeleteObject(pen_t);
  DeleteObject(br_t);

  const int knob_d = 14;
  const int knob_x = checked ? (trk.right - 3 - knob_d) : (trk.left + 3);
  const int knob_y = trk.top + (track_h - knob_d) / 2;
  HBRUSH br_k = CreateSolidBrush(disabled ? p.text_muted : RGB(255, 255, 255));
  HPEN pen_k = CreatePen(PS_SOLID, 1, checked ? track_bg : p.border_strong);
  obr = SelectObject(hdc, br_k);
  op = SelectObject(hdc, pen_k);
  Ellipse(hdc, knob_x, knob_y, knob_x + knob_d, knob_y + knob_d);
  SelectObject(hdc, op);
  SelectObject(hdc, obr);
  DeleteObject(pen_k);
  DeleteObject(br_k);

  if (label && label[0] != L'\0' && rc.right > trk.right + 10) {
    const int old_bk = SetBkMode(hdc, TRANSPARENT);
    HFONT old_font = theme.font_ui ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_ui)) : nullptr;
    COLORREF old_tx = SetTextColor(hdc, disabled ? p.text_muted : p.text);
    RECT lrc = {trk.right + 8, rc.top, rc.right, rc.bottom};
    DrawTextW(hdc, label, -1, &lrc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    SetBkMode(hdc, old_bk);
    SetTextColor(hdc, old_tx);
    if (old_font) SelectObject(hdc, old_font);
  }
}

inline void draw_status_dot(
    HDC hdc,
    const RECT &rc,
    const wchar_t *label,
    nui_tone_t tone,
    const Win32Theme &theme) {
  const Palette &p = theme.palette;
  COLORREF bg = 0, bd = 0, tx = 0;
  resolve_tone_colors(p, tone, &bg, &bd, &tx);
  const int dot_d = 8;
  const int cy = (rc.top + rc.bottom) / 2;
  const int dx = rc.left;
  const int dy = cy - dot_d / 2;
  HBRUSH br = CreateSolidBrush(tx);
  HPEN pen = CreatePen(PS_SOLID, 1, bd);
  HGDIOBJ obr = SelectObject(hdc, br);
  HGDIOBJ op = SelectObject(hdc, pen);
  Ellipse(hdc, dx, dy, dx + dot_d, dy + dot_d);
  SelectObject(hdc, op);
  SelectObject(hdc, obr);
  DeleteObject(pen);
  DeleteObject(br);

  if (label && label[0] != L'\0' && rc.right > dx + dot_d + 6) {
    const int old_bk = SetBkMode(hdc, TRANSPARENT);
    HFONT old_font = theme.font_ui ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_ui)) : nullptr;
    COLORREF old_tx = SetTextColor(hdc, p.text);
    RECT lrc = {dx + dot_d + 6, rc.top, rc.right, rc.bottom};
    DrawTextW(hdc, label, -1, &lrc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    SetBkMode(hdc, old_bk);
    SetTextColor(hdc, old_tx);
    if (old_font) SelectObject(hdc, old_font);
  }
}

inline void draw_accordion_header(
    HDC hdc,
    const RECT &rc,
    const wchar_t *title,
    bool expanded,
    const Win32Theme &theme,
    const wchar_t *summary = nullptr) {
  if (rc.right <= rc.left || rc.bottom <= rc.top) return;
  const nui::Palette &p = theme.palette;
  HBRUSH br = CreateSolidBrush(p.surface_muted);
  HPEN pen = CreatePen(PS_SOLID, 1, p.border);
  HGDIOBJ obr = SelectObject(hdc, br);
  HGDIOBJ op = SelectObject(hdc, pen);
  RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, 6, 6);
  SelectObject(hdc, op);
  SelectObject(hdc, obr);
  DeleteObject(pen);
  DeleteObject(br);

  const int pad_x = 10;
  const int chev_w = 14;
  const int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT f_ui = theme.font_ui ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_ui)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, expanded ? p.accent_text : p.text_muted);
  RECT crc = {rc.left + pad_x, rc.top, rc.left + pad_x + chev_w, rc.bottom};
  DrawTextW(hdc, expanded ? L"\x25BC" : L"\x25B6", -1, &crc,
            DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

  int right_limit = rc.right - pad_x;
  if (summary && summary[0] != L'\0' && right_limit > crc.right + 80) {
    const int sum_w = 110;
    RECT src = {right_limit - sum_w, rc.top, right_limit, rc.bottom};
    SetTextColor(hdc, p.text_muted);
    DrawTextW(hdc, summary, -1, &src, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    right_limit = src.left - 8;
  }

  if (title && title[0] != L'\0' && right_limit > crc.right + 4) {
    if (theme.font_bold) SelectObject(hdc, theme.font_bold);
    SetTextColor(hdc, p.text);
    RECT trc = {crc.right + 6, rc.top, right_limit, rc.bottom};
    DrawTextW(hdc, title, -1, &trc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
  }
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (f_ui) SelectObject(hdc, f_ui);
}

inline void draw_skeleton_block(
    HDC hdc,
    const RECT &rc,
    const Win32Theme &theme,
    int radius = 4) {
  if (rc.right <= rc.left || rc.bottom <= rc.top) return;
  const nui::Palette &p = theme.palette;
  const int r = radius > 0 ? radius : 0;
  HBRUSH br = CreateSolidBrush(p.surface_muted);
  HPEN pen = CreatePen(PS_SOLID, 1, p.border);
  HGDIOBJ obr = SelectObject(hdc, br);
  HGDIOBJ op = SelectObject(hdc, pen);
  if (r > 0) {
    RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, r, r);
  } else {
    Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
  }
  SelectObject(hdc, op);
  SelectObject(hdc, obr);
  DeleteObject(pen);
  DeleteObject(br);
}

inline void draw_skeleton_lines(
    HDC hdc,
    const RECT &rc,
    size_t line_count,
    const Win32Theme &theme,
    int line_height = 12,
    int gap = 8) {
  if (rc.right <= rc.left || rc.bottom <= rc.top || line_count == 0U) return;
  const int lh = line_height > 4 ? line_height : 4;
  const int g = gap >= 0 ? gap : 0;
  const int total_w = rc.right - rc.left;
  const size_t count = line_count > 12U ? 12U : line_count;
  int y = rc.top;
  for (size_t i = 0U; i < count; ++i) {
    if (y + lh > rc.bottom) break;
    int line_w = (count > 1U && i + 1U == count) ? (total_w * 65) / 100 : total_w;
    if (line_w < 1) line_w = 1;
    RECT line_rc = {rc.left, y, rc.left + line_w, y + lh};
    draw_skeleton_block(hdc, line_rc, theme, 4);
    y += lh + g;
  }
}

inline void draw_breadcrumbs(
    HDC hdc,
    const RECT &rc,
    const wchar_t *const *items,
    size_t count,
    const Win32Theme &theme) {
  if (rc.right <= rc.left || rc.bottom <= rc.top || !items || count == 0U) return;
  const nui::Palette &p = theme.palette;
  const int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT f_ui = theme.font_ui ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_ui)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, p.text);

  int x = rc.left;
  for (size_t i = 0U; i < count && x < rc.right; ++i) {
    if (i > 0U) {
      if (theme.font_ui) SelectObject(hdc, theme.font_ui);
      SetTextColor(hdc, p.text_muted);
      RECT msep = {0, 0, 0, 0};
      DrawTextW(hdc, L" / ", -1, &msep, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
      const int sw = msep.right - msep.left;
      if (x + sw > rc.right) break;
      RECT sdc = {x, rc.top, rc.right, rc.bottom};
      DrawTextW(hdc, L" / ", -1, &sdc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
      x += sw;
    }
    const wchar_t *lbl = items[i] ? items[i] : L"";
    if (lbl[0] == L'\0') continue;
    const bool is_cur = (i + 1U == count);
    if (is_cur && theme.font_bold) {
      SelectObject(hdc, theme.font_bold);
    } else if (theme.font_ui) {
      SelectObject(hdc, theme.font_ui);
    }
    SetTextColor(hdc, is_cur ? p.text : p.accent_text);
    RECT mtxt = {0, 0, 0, 0};
    DrawTextW(hdc, lbl, -1, &mtxt, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
    const int tw = mtxt.right - mtxt.left;
    RECT trc = {x, rc.top, rc.right, rc.bottom};
    DrawTextW(hdc, lbl, -1, &trc,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    x += tw;
  }

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (f_ui) SelectObject(hdc, f_ui);
}

enum StepState {
  STEP_PENDING = 0,
  STEP_ACTIVE = 1,
  STEP_DONE = 2
};

inline void draw_stepper(
    HDC hdc,
    const RECT &rc,
    const wchar_t *const *labels,
    const int *states,
    size_t count,
    const Win32Theme &theme) {
  if (!hdc || rc.right <= rc.left || rc.bottom <= rc.top || !labels || count == 0U) return;
  const nui::Palette &p = theme.palette;
  const int avail_h = rc.bottom - rc.top;
  const int dot_d = avail_h < 22 ? avail_h : 22;
  if (dot_d < 8) return;
  const int mid_y = rc.top + avail_h / 2;
  const int gap = 6;
  const int conn_w = 18;

  const int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT old_font = theme.font_ui ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_ui)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, p.text);

  int x = rc.left;
  for (size_t i = 0U; i < count && x < rc.right; ++i) {
    const int st = states ? states[i] : STEP_PENDING;
    if (i > 0U) {
      const int prev_st = states ? states[i - 1U] : STEP_PENDING;
      if (x + conn_w > rc.right) break;
      RECT conn_rc = {x, mid_y - 1, x + conn_w, mid_y + 1};
      HBRUSH cbr = CreateSolidBrush(prev_st == STEP_DONE ? p.ok_border : p.border);
      FillRect(hdc, &conn_rc, cbr);
      DeleteObject(cbr);
      x += conn_w + gap;
    }
    if (x + dot_d > rc.right) break;

    COLORREF dot_bg = p.surface_muted;
    COLORREF dot_bd = p.border_strong;
    COLORREF dot_tx = p.text_muted;
    COLORREF lbl_tx = p.text_muted;
    if (st == STEP_DONE) {
      dot_bg = p.ok_bg;
      dot_bd = p.ok_border;
      dot_tx = p.ok_text;
      lbl_tx = p.text;
    } else if (st == STEP_ACTIVE) {
      dot_bg = p.primary;
      dot_bd = p.primary;
      dot_tx = p.primary_text;
      lbl_tx = p.accent_text;
    }

    HBRUSH br = CreateSolidBrush(dot_bg);
    HPEN pen = CreatePen(PS_SOLID, 1, dot_bd);
    HGDIOBJ old_br = SelectObject(hdc, br);
    HGDIOBJ old_pen = SelectObject(hdc, pen);
    RECT dot_rc = {x, mid_y - dot_d / 2, x + dot_d, mid_y - dot_d / 2 + dot_d};
    Ellipse(hdc, dot_rc.left, dot_rc.top, dot_rc.right, dot_rc.bottom);
    SelectObject(hdc, old_br);
    SelectObject(hdc, old_pen);
    DeleteObject(br);
    DeleteObject(pen);

    wchar_t num_buf[24];
    if (st == STEP_DONE) {
      num_buf[0] = L'\x2713';
      num_buf[1] = L'\0';
    } else {
      std::swprintf(num_buf, sizeof(num_buf) / sizeof(num_buf[0]), L"%lu",
                    static_cast<unsigned long>(i + 1U));
    }
    if (theme.font_bold) {
      SelectObject(hdc, theme.font_bold);
    } else if (theme.font_ui) {
      SelectObject(hdc, theme.font_ui);
    }
    SetTextColor(hdc, dot_tx);
    DrawTextW(hdc, num_buf, -1, &dot_rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    x += dot_d + gap;

    const wchar_t *lbl = labels[i] ? labels[i] : L"";
    if (lbl[0] != L'\0' && x < rc.right) {
      if (st == STEP_ACTIVE && theme.font_bold) {
        SelectObject(hdc, theme.font_bold);
      } else if (theme.font_ui) {
        SelectObject(hdc, theme.font_ui);
      }
      SetTextColor(hdc, lbl_tx);
      RECT mtxt = {0, 0, 0, 0};
      DrawTextW(hdc, lbl, -1, &mtxt, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
      const int tw = mtxt.right - mtxt.left;
      RECT trc = {x, rc.top, rc.right, rc.bottom};
      DrawTextW(hdc, lbl, -1, &trc,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
      x += tw + gap;
    }
  }

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_spinner(HDC hdc, const RECT &rc, int phase_deg, const wchar_t *label,
                         const Win32Theme &theme, int size_px = 16) {
  if (!hdc || rc.right <= rc.left || rc.bottom <= rc.top) return;
  const Palette &p = theme.palette;
  const int sz = (size_px > 0) ? size_px : 16;
  const int h = rc.bottom - rc.top;
  const int d = (sz < h) ? sz : h;
  if (d <= 0) return;
  const int r = d / 2;
  const int sx = rc.left;
  const int sy = rc.top + (h - d) / 2;
  const int cx = sx + r;
  const int cy = sy + r;

  HPEN track_pen = CreatePen(PS_SOLID, (d >= 20) ? 3 : 2, p.border_strong);
  HBRUSH null_br = reinterpret_cast<HBRUSH>(GetStockObject(NULL_BRUSH));
  HGDIOBJ old_pen = SelectObject(hdc, track_pen);
  HGDIOBJ old_br = SelectObject(hdc, null_br);
  Ellipse(hdc, sx, sy, sx + d, sy + d);

  const double pi = 3.14159265358979323846;
  const int norm_deg = ((phase_deg % 360) + 360) % 360;
  const double a0 = static_cast<double>(norm_deg) * pi / 180.0;
  const double a1 = static_cast<double>(norm_deg + 100) * pi / 180.0;
  const double rad = static_cast<double>((r > 1) ? r : 2);
  const int x_end = cx + static_cast<int>(std::cos(a0) * rad * 10.0);
  const int y_end = cy + static_cast<int>(std::sin(a0) * rad * 10.0);
  const int x_start = cx + static_cast<int>(std::cos(a1) * rad * 10.0);
  const int y_start = cy + static_cast<int>(std::sin(a1) * rad * 10.0);

  HPEN arc_pen = CreatePen(PS_SOLID, (d >= 20) ? 3 : 2, p.primary);
  SelectObject(hdc, arc_pen);
  Arc(hdc, sx, sy, sx + d, sy + d, x_start, y_start, x_end, y_end);

  SelectObject(hdc, old_br);
  SelectObject(hdc, old_pen);
  DeleteObject(track_pen);
  DeleteObject(arc_pen);

  if (label && label[0] != L'\0') {
    const int gap = 8;
    const int tx = sx + d + gap;
    if (tx < rc.right) {
      int old_bk = SetBkMode(hdc, TRANSPARENT);
      COLORREF old_tx = SetTextColor(hdc, p.text_muted);
      HGDIOBJ old_font = theme.font_ui ? SelectObject(hdc, theme.font_ui) : nullptr;
      RECT trc = {tx, rc.top, rc.right, rc.bottom};
      DrawTextW(hdc, label, -1, &trc,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
      if (old_font) SelectObject(hdc, old_font);
      SetBkMode(hdc, old_bk);
      SetTextColor(hdc, old_tx);
    }
  }
}

enum TooltipPlacement {
  TOOLTIP_TOP = 0,
  TOOLTIP_BOTTOM = 1,
  TOOLTIP_LEFT = 2,
  TOOLTIP_RIGHT = 3
};

inline void draw_tooltip(HDC hdc, const RECT &rc, const wchar_t *text,
                         const Win32Theme &theme, TooltipPlacement placement = TOOLTIP_TOP) {
  if (!hdc || !text || text[0] == L'\0' || rc.right <= rc.left || rc.bottom <= rc.top) return;
  const Palette &p = theme.palette;

  HBRUSH br = CreateSolidBrush(p.text);
  HPEN pen = CreatePen(PS_SOLID, 1, p.border_strong);
  HGDIOBJ old_br = SelectObject(hdc, br);
  HGDIOBJ old_pen = SelectObject(hdc, pen);
  RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, 6, 6);
  SelectObject(hdc, old_br);
  SelectObject(hdc, old_pen);
  DeleteObject(br);
  DeleteObject(pen);

  // Edge indicator strip showing anchor direction cleanly without extra GDI regions
  const int rw = rc.right - rc.left;
  const int rh = rc.bottom - rc.top;
  if (rw >= 16 && rh >= 12) {
    RECT accent_rc = {rc.left + 6, rc.bottom - 3, rc.left + 14, rc.bottom - 1};
    if (placement == TOOLTIP_BOTTOM) {
      accent_rc = {rc.left + 6, rc.top + 1, rc.left + 14, rc.top + 3};
    } else if (placement == TOOLTIP_LEFT) {
      accent_rc = {rc.right - 3, rc.top + rh / 2 - 4, rc.right - 1, rc.top + rh / 2 + 4};
    } else if (placement == TOOLTIP_RIGHT) {
      accent_rc = {rc.left + 1, rc.top + rh / 2 - 4, rc.left + 3, rc.top + rh / 2 + 4};
    }
    HBRUSH abr = CreateSolidBrush(p.primary);
    FillRect(hdc, &accent_rc, abr);
    DeleteObject(abr);
  }

  int old_bk = SetBkMode(hdc, TRANSPARENT);
  COLORREF old_tx = SetTextColor(hdc, p.surface);
  HGDIOBJ old_font = theme.font_ui ? SelectObject(hdc, theme.font_ui) : nullptr;
  RECT trc = {rc.left + 8, rc.top + 2, rc.right - 8, rc.bottom - 2};
  if (trc.right > trc.left && trc.bottom > trc.top) {
    DrawTextW(hdc, text, -1, &trc,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
  }
  if (old_font) SelectObject(hdc, old_font);
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
}

inline void draw_kbd(HDC hdc, const RECT &rc, const wchar_t *const *keys, size_t count,
                     const Win32Theme &theme, const wchar_t *sep = L"+") {
  if (!hdc || !keys || count == 0U || rc.right <= rc.left || rc.bottom <= rc.top) return;
  const Palette &p = theme.palette;
  const wchar_t *separator = (sep && sep[0] != L'\0') ? sep : L"+";
  HFONT key_font = theme.font_mono ? theme.font_mono : theme.font_ui;
  HGDIOBJ old_font = key_font ? SelectObject(hdc, key_font) : nullptr;
  int old_bk = SetBkMode(hdc, TRANSPARENT);
  COLORREF old_tx = SetTextColor(hdc, p.text);

  const int h = rc.bottom - rc.top;
  const int box_h = (h < 22) ? h : 22;
  const int top = rc.top + (h - box_h) / 2;
  int x = rc.left;

  for (size_t i = 0U; i < count && x < rc.right; ++i) {
    if (i > 0U) {
      if (theme.font_ui) SelectObject(hdc, theme.font_ui);
      SetTextColor(hdc, p.text_muted);
      RECT msep = {0, 0, 0, 0};
      DrawTextW(hdc, separator, -1, &msep, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
      const int sw = (msep.right - msep.left) + 6;
      if (x + sw >= rc.right) break;
      RECT s_rc = {x, top, x + sw, top + box_h};
      DrawTextW(hdc, separator, -1, &s_rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
      x += sw;
    }
    const wchar_t *k = keys[i] ? keys[i] : L"";
    if (key_font) SelectObject(hdc, key_font);
    RECT mk = {0, 0, 0, 0};
    DrawTextW(hdc, k, -1, &mk, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
    int kw = (mk.right - mk.left) + 12;
    if (kw < 20) kw = 20;
    if (x + kw > rc.right) kw = rc.right - x;
    if (kw < 10) break;

    HBRUSH br = CreateSolidBrush(p.surface_muted);
    HPEN pen = CreatePen(PS_SOLID, 1, p.border_strong);
    HGDIOBJ obr = SelectObject(hdc, br);
    HGDIOBJ open = SelectObject(hdc, pen);
    RoundRect(hdc, x, top, x + kw, top + box_h, 5, 5);
    SelectObject(hdc, obr);
    SelectObject(hdc, open);
    DeleteObject(br);
    DeleteObject(pen);

    SetTextColor(hdc, p.text);
    RECT trc = {x + 2, top, x + kw - 2, top + box_h};
    DrawTextW(hdc, k, -1, &trc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    x += kw + 3;
  }

  if (old_font) SelectObject(hdc, old_font);
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
}

inline void draw_copy_button(HDC hdc, const RECT &rc, const wchar_t *label,
                             bool copied, const Win32Theme &theme,
                             bool disabled = false) {
  if (!hdc || rc.right <= rc.left || rc.bottom <= rc.top) return;
  const Palette &p = theme.palette;
  const COLORREF bg = copied ? p.ok_bg : (disabled ? p.surface_muted : p.surface);
  const COLORREF bd = copied ? p.ok_border : (disabled ? p.border : p.border_strong);
  const COLORREF tx = copied ? p.ok_text : (disabled ? p.text_muted : p.text);

  HBRUSH br = CreateSolidBrush(bg);
  HPEN pen = CreatePen(PS_SOLID, 1, bd);
  HGDIOBJ obr = SelectObject(hdc, br);
  HGDIOBJ open = SelectObject(hdc, pen);
  RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, 6, 6);
  SelectObject(hdc, obr);
  SelectObject(hdc, open);
  DeleteObject(br);
  DeleteObject(pen);

  const wchar_t *text = (label && label[0] != L'\0') ? label : (copied ? L"Copied!" : L"Copy");
  HGDIOBJ old_font = theme.font_ui ? SelectObject(hdc, theme.font_ui) : nullptr;
  int old_bk = SetBkMode(hdc, TRANSPARENT);
  COLORREF old_tx = SetTextColor(hdc, tx);
  RECT trc = {rc.left + 8, rc.top, rc.right - 8, rc.bottom};
  if (trc.right > trc.left && trc.bottom > trc.top) {
    DrawTextW(hdc, text, -1, &trc,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
  }
  if (old_font) SelectObject(hdc, old_font);
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
}

inline void draw_tag(HDC hdc, const RECT &rc, const wchar_t *label,
                     const Win32Theme &theme,
                     nui_tone_t tone = NUI_TONE_NEUTRAL,
                     bool removable = false) {
  if (!hdc || rc.right <= rc.left || rc.bottom <= rc.top) return;
  const Palette &p = theme.palette;
  COLORREF bg = p.surface_muted, bd = p.border_strong, tx = p.text_muted;
  resolve_tone_colors(p, tone, &bg, &bd, &tx);

  const int h = rc.bottom - rc.top;
  HBRUSH br = CreateSolidBrush(bg);
  HPEN pen = CreatePen(PS_SOLID, 1, bd);
  HGDIOBJ obr = SelectObject(hdc, br);
  HGDIOBJ open = SelectObject(hdc, pen);
  RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, h, h);
  SelectObject(hdc, obr);
  SelectObject(hdc, open);
  DeleteObject(br);
  DeleteObject(pen);

  HGDIOBJ old_font = theme.font_ui ? SelectObject(hdc, theme.font_ui) : nullptr;
  int old_bk = SetBkMode(hdc, TRANSPARENT);
  COLORREF old_tx = SetTextColor(hdc, tx);
  const int right_pad = removable ? 22 : 9;
  RECT trc = {rc.left + 9, rc.top, rc.right - right_pad, rc.bottom};
  if (label && label[0] != L'\0' && trc.right > trc.left) {
    DrawTextW(hdc, label, -1, &trc,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
  }
  if (removable && (rc.right - rc.left) > 26) {
    RECT xrc = {rc.right - 20, rc.top, rc.right - 5, rc.bottom};
    DrawTextW(hdc, L"\x00D7", -1, &xrc,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
  }
  if (old_font) SelectObject(hdc, old_font);
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
}

inline void draw_avatar(HDC hdc, const RECT &rc, const wchar_t *label,
                        const Win32Theme &theme,
                        nui_tone_t tone = NUI_TONE_NEUTRAL) {
  if (!hdc || rc.right <= rc.left || rc.bottom <= rc.top) return;
  const Palette &p = theme.palette;
  COLORREF bg = p.surface_muted, bd = p.border_strong, tx = p.text_muted;
  resolve_tone_colors(p, tone, &bg, &bd, &tx);

  const int w = rc.right - rc.left;
  const int h = rc.bottom - rc.top;
  const int d = (w < h) ? w : h;
  const int x0 = rc.left + (w - d) / 2;
  const int y0 = rc.top + (h - d) / 2;
  RECT crc = {x0, y0, x0 + d, y0 + d};

  HBRUSH br = CreateSolidBrush(bg);
  HPEN pen = CreatePen(PS_SOLID, 1, bd);
  HGDIOBJ obr = SelectObject(hdc, br);
  HGDIOBJ open = SelectObject(hdc, pen);
  Ellipse(hdc, crc.left, crc.top, crc.right, crc.bottom);
  SelectObject(hdc, obr);
  SelectObject(hdc, open);
  DeleteObject(br);
  DeleteObject(pen);

  wchar_t initials[3] = {L'?', L'\0', L'\0'};
  size_t count = 0U;
  bool take_next = true;
  if (label) {
    for (const wchar_t *q = label; *q != L'\0' && count < 2U; ++q) {
      if (*q == L' ' || *q == L'\t' || *q == L'-' || *q == L'_') {
        take_next = true;
        continue;
      }
      if (take_next) {
        wchar_t ch = *q;
        if (ch >= L'a' && ch <= L'z') ch = static_cast<wchar_t>(ch - (L'a' - L'A'));
        initials[count++] = ch;
        take_next = false;
      }
    }
    initials[count] = L'\0';
  }
  HFONT f = theme.font_bold ? theme.font_bold : theme.font_ui;
  HGDIOBJ old_font = f ? SelectObject(hdc, f) : nullptr;
  int old_bk = SetBkMode(hdc, TRANSPARENT);
  COLORREF old_tx = SetTextColor(hdc, tx);
  DrawTextW(hdc, initials, -1, &crc,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
  if (old_font) SelectObject(hdc, old_font);
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
}

struct TimelineItem {
  const wchar_t *title = nullptr;
  const wchar_t *desc = nullptr;
  const wchar_t *meta = nullptr;
  nui_tone_t tone = NUI_TONE_NEUTRAL;
};

inline void draw_timeline(
    HDC hdc,
    const RECT &rc,
    const TimelineItem *items,
    size_t count,
    const Win32Theme &theme) {
  if (!hdc || !items || count == 0U || rc.right <= rc.left || rc.bottom <= rc.top) return;
  const Palette &p = theme.palette;
  const int dot_d = 10;
  const int dot_x = rc.left;
  const int dot_cx = dot_x + dot_d / 2;
  const int text_x = dot_x + dot_d + 12;
  if (text_x >= rc.right) return;

  const int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT old_font = theme.font_ui ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_ui)) : nullptr;
  COLORREF old_tx = SetTextColor(hdc, p.text);

  int y = rc.top;
  for (size_t i = 0U; i < count && y < rc.bottom; ++i) {
    const TimelineItem &it = items[i];
    const bool has_meta = (it.meta && it.meta[0] != L'\0');
    const bool has_desc = (it.desc && it.desc[0] != L'\0');
    const int row_h = 20 + (has_meta ? 16 : 0) + (has_desc ? 18 : 0);
    const int dot_y = y + 4;

    if (i + 1U < count) {
      const int next_dot_y = y + row_h + 10 + 4;
      RECT line_rc = {dot_cx - 1, dot_y + dot_d, dot_cx + 1, next_dot_y};
      if (line_rc.bottom > rc.bottom) line_rc.bottom = rc.bottom;
      if (line_rc.bottom > line_rc.top) {
        HBRUSH lbr = CreateSolidBrush(p.border);
        FillRect(hdc, &line_rc, lbr);
        DeleteObject(lbr);
      }
    }

    COLORREF bg = p.surface_muted, bd = p.border_strong, tx = p.text_muted;
    resolve_tone_colors(p, it.tone, &bg, &bd, &tx);

    HBRUSH br = CreateSolidBrush(bg);
    HPEN pen = CreatePen(PS_SOLID, 2, bd);
    HGDIOBJ obr = SelectObject(hdc, br);
    HGDIOBJ open = SelectObject(hdc, pen);
    Ellipse(hdc, dot_x, dot_y, dot_x + dot_d, dot_y + dot_d);
    SelectObject(hdc, obr);
    SelectObject(hdc, open);
    DeleteObject(br);
    DeleteObject(pen);

    int ty = y;
    const wchar_t *title = it.title ? it.title : L"";
    if (theme.font_bold) {
      SelectObject(hdc, theme.font_bold);
    } else if (theme.font_ui) {
      SelectObject(hdc, theme.font_ui);
    }
    SetTextColor(hdc, p.text);
    RECT trc = {text_x, ty, rc.right, ty + 18};
    if (trc.bottom > rc.bottom) trc.bottom = rc.bottom;
    DrawTextW(hdc, title, -1, &trc,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    ty += 20;

    if (has_meta && ty < rc.bottom) {
      if (theme.font_ui) SelectObject(hdc, theme.font_ui);
      SetTextColor(hdc, p.text_muted);
      RECT mrc = {text_x, ty, rc.right, ty + 14};
      if (mrc.bottom > rc.bottom) mrc.bottom = rc.bottom;
      DrawTextW(hdc, it.meta, -1, &mrc,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
      ty += 16;
    }

    if (has_desc && ty < rc.bottom) {
      if (theme.font_ui) SelectObject(hdc, theme.font_ui);
      SetTextColor(hdc, p.text_muted);
      RECT drc = {text_x, ty, rc.right, ty + 16};
      if (drc.bottom > rc.bottom) drc.bottom = rc.bottom;
      DrawTextW(hdc, it.desc, -1, &drc,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    }

    y += row_h + 10;
  }

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_callout(
    HDC hdc,
    const RECT &rc,
    const wchar_t *title,
    const wchar_t *body,
    const Win32Theme &theme,
    nui_tone_t tone = NUI_TONE_NEUTRAL) {
  const Palette &p = theme.palette;
  COLORREF bg = p.surface_muted;
  COLORREF bd = p.border_strong;
  COLORREF tx = p.text_muted;
  resolve_tone_colors(p, tone, &bg, &bd, &tx);
  const bool is_neutral = (tone != NUI_TONE_OK && tone != NUI_TONE_WARN && tone != NUI_TONE_ERR);
  const COLORREF accent = is_neutral ? p.primary : tx;
  const COLORREF title_tx = is_neutral ? p.text : tx;

  HBRUSH br_fill = CreateSolidBrush(bg);
  HBRUSH br_bd = CreateSolidBrush(bd);
  HBRUSH br_bar = CreateSolidBrush(accent);
  FillRect(hdc, &rc, br_fill);
  FrameRect(hdc, &rc, br_bd);
  const int bar_r = (rc.left + 3 < rc.right) ? (rc.left + 3) : rc.right;
  RECT bar = {rc.left, rc.top, bar_r, rc.bottom};
  FillRect(hdc, &bar, br_bar);
  DeleteObject(br_bar);
  DeleteObject(br_bd);
  DeleteObject(br_fill);

  const int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT old_font = theme.font_bold ? reinterpret_cast<HFONT>(SelectObject(hdc, theme.font_bold)) : nullptr;
  const COLORREF old_tx = SetTextColor(hdc, title_tx);

  const int text_left = rc.left + 12;
  const int text_right = rc.right - 10;
  if (text_left < text_right) {
    int y = rc.top + 8;
    const bool has_title = (title && title[0] != L'\0');
    const bool has_body = (body && body[0] != L'\0');

    if (has_title && y < rc.bottom - 4) {
      if (theme.font_bold) {
        SelectObject(hdc, theme.font_bold);
      } else if (theme.font_ui) {
        SelectObject(hdc, theme.font_ui);
      }
      SetTextColor(hdc, title_tx);
      const int title_bot = (y + 18 < rc.bottom - 4) ? (y + 18) : (rc.bottom - 4);
      RECT t_rc = {text_left, y, text_right, title_bot};
      DrawTextW(hdc, title, -1, &t_rc,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
      y = title_bot + 3;
    }

    if (has_body && y < rc.bottom - 4) {
      if (theme.font_ui) SelectObject(hdc, theme.font_ui);
      SetTextColor(hdc, p.text);
      RECT b_rc = {text_left, y, text_right, rc.bottom - 8};
      DrawTextW(hdc, body, -1, &b_rc, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_NOPREFIX);
    }
  }

  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
  if (old_font) SelectObject(hdc, old_font);
}

inline void draw_segmented(
    HDC hdc,
    const RECT &rc,
    const wchar_t *const *labels,
    size_t count,
    int active_index,
    const Win32Theme &theme,
    bool small = false,
    bool disabled = false) {
  if (!hdc || rc.right <= rc.left || rc.bottom <= rc.top) return;
  const Palette &p = theme.palette;
  const int h = rc.bottom - rc.top;
  const int pad = small ? 2 : 3;
  const int track_r = h;

  HBRUSH track_br = CreateSolidBrush(p.surface_muted);
  HPEN track_pen = CreatePen(PS_SOLID, 1, p.border);
  HGDIOBJ obr = SelectObject(hdc, track_br);
  HGDIOBJ open = SelectObject(hdc, track_pen);
  RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, track_r, track_r);
  SelectObject(hdc, obr);
  SelectObject(hdc, open);
  DeleteObject(track_pen);
  DeleteObject(track_br);

  if (!labels || count == 0U) return;
  const int inner_left = rc.left + pad;
  const int inner_right = rc.right - pad;
  const int inner_top = rc.top + pad;
  const int inner_bottom = rc.bottom - pad;
  if (inner_right <= inner_left || inner_bottom <= inner_top) return;

  const int inner_w = inner_right - inner_left;
  const int inner_h = inner_bottom - inner_top;
  const int gap = 2;
  const int total_gap = static_cast<int>(count > 1U ? (count - 1U) : 0U) * gap;
  const int seg_w = (inner_w - total_gap) / static_cast<int>(count);
  if (seg_w <= 0) return;

  const int old_bk = SetBkMode(hdc, TRANSPARENT);
  HFONT f = theme.font_bold ? theme.font_bold : theme.font_ui;
  HGDIOBJ old_font = f ? SelectObject(hdc, f) : nullptr;
  const COLORREF old_tx = SetTextColor(hdc, p.text_muted);

  for (size_t i = 0U; i < count; ++i) {
    const int sx = inner_left + static_cast<int>(i) * (seg_w + gap);
    const int sx_r = (i + 1U == count) ? inner_right : (sx + seg_w);
    RECT seg_rc = {sx, inner_top, sx_r, inner_bottom};
    const bool is_active = (static_cast<int>(i) == active_index);

    if (is_active) {
      const COLORREF pill_bg = disabled ? p.border_strong : p.primary;
      HBRUSH pbr = CreateSolidBrush(pill_bg);
      HPEN ppen = CreatePen(PS_SOLID, 1, pill_bg);
      HGDIOBJ pobr = SelectObject(hdc, pbr);
      HGDIOBJ popen = SelectObject(hdc, ppen);
      RoundRect(hdc, seg_rc.left, seg_rc.top, seg_rc.right, seg_rc.bottom, inner_h, inner_h);
      SelectObject(hdc, pobr);
      SelectObject(hdc, popen);
      DeleteObject(ppen);
      DeleteObject(pbr);
    }

    const wchar_t *txt = labels[i] ? labels[i] : L"";
    const COLORREF tx = is_active ? p.primary_text : (disabled ? p.border_strong : p.text_muted);
    SetTextColor(hdc, tx);
    DrawTextW(hdc, txt, -1, &seg_rc,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
  }

  if (old_font) SelectObject(hdc, old_font);
  SetBkMode(hdc, old_bk);
  SetTextColor(hdc, old_tx);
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
  if (!nui_is_safe_http_url(url)) {
    return false;
  }
  return reinterpret_cast<INT_PTR>(ShellExecuteA(nullptr, "open", url, nullptr, nullptr, SW_SHOWNORMAL)) > 32;
}

}  // namespace nui::win32

#endif  // _WIN32
#endif  // NUI_WIN32_HPP
