#ifndef NUI_THEME_GTK3_HPP
#define NUI_THEME_GTK3_HPP

#ifndef _WIN32
#include "nui_tokens.h"

#include <gtk/gtk.h>

namespace nui {

inline const char *gtk3_css_stylesheet() {
  static const char *CSS =
      "window { background: #f3f5f8; font-family: 'Prompt', 'DejaVu Sans', sans-serif; color: #1e293b; }"
      ".nui-stripe-navy { background: #0b3c78; min-height: 4px; }"
      ".nui-stripe-red { background: #dc2626; min-height: 4px; }"
      ".nui-card { background: #ffffff; border: 1px solid #d5dce6; border-left: 4px solid #0b3c78; border-radius: 4px; padding: 12px 16px; color: #1e293b; }"
      ".nui-surface-muted { background: #f8fafc; }"
      ".nui-text-muted { color: #64748b; }"
      ".nui-accent-text { color: #0b3c78; }"
      ".nui-btn { background: #ffffff; background-image: none; border: 1px solid #cbd5e1; border-radius: 4px; color: #1e293b; padding: 5px 12px; font-weight: 600; }"
      ".nui-btn-primary { background: #0b3c78; background-image: none; border: 1px solid #0b3c78; border-radius: 4px; color: #ffffff; padding: 5px 12px; font-weight: 700; }"
      ".nui-btn-primary label { color: #ffffff; }"
      ".nui-badge-ok { background: #ecfdf5; border: 1px solid #6ee7b7; border-radius: 4px; color: #047857; padding: 3px 8px; font-weight: 700; }"
      ".nui-badge-warn { background: #fffbeb; border: 1px solid #fcd34d; border-radius: 4px; color: #92400e; padding: 3px 8px; font-weight: 700; }"
      ".nui-badge-err { background: #fef2f2; border: 1px solid #fca5a5; border-radius: 4px; color: #b91c1c; padding: 3px 8px; font-weight: 700; }"
      "window.nui-dark { background: #0b1120; color: #e2e8f0; }"
      "window.nui-dark .nui-card { background: #111827; border-color: #1e293b; border-left-color: #0369a1; color: #e2e8f0; }"
      "window.nui-dark .nui-surface-muted { background: #0f172a; }"
      "window.nui-dark .nui-text-muted { color: #94a3b8; }"
      "window.nui-dark .nui-accent-text { color: #7dd3fc; }"
      "window.nui-dark .nui-btn { background: #111827; border-color: #334155; color: #e2e8f0; }"
      "window.nui-dark .nui-btn-primary { background: #0369a1; border-color: #0369a1; color: #ffffff; }"
      "window.nui-dark .nui-btn-primary label { color: #ffffff; }"
      "window.nui-dark .nui-badge-ok { background: #064e3b; border-color: #059669; color: #6ee7b7; }"
      "window.nui-dark .nui-badge-warn { background: #451a03; border-color: #d97706; color: #fcd34d; }"
      "window.nui-dark .nui-badge-err { background: #450a0a; border-color: #dc2626; color: #fca5a5; }";
  return CSS;
}

inline void apply_gtk3_css() {
  GtkCssProvider *provider = gtk_css_provider_new();
  gtk_css_provider_load_from_data(provider, gtk3_css_stylesheet(), -1, nullptr);
  GdkScreen *screen = gdk_screen_get_default();
  if (screen) {
    gtk_style_context_add_provider_for_screen(
        screen, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
  }
  g_object_unref(provider);
}

inline void set_dark_mode(GtkWidget *window, bool dark) {
  if (!window) return;
  GtkStyleContext *ctx = gtk_widget_get_style_context(window);
  if (dark) {
    gtk_style_context_add_class(ctx, "nui-dark");
  } else {
    gtk_style_context_remove_class(ctx, "nui-dark");
  }
}

inline bool open_url_safe(const char *url) {
  if (!nui_is_safe_http_url(url)) {
    return false;
  }
  return gtk_show_uri_on_window(nullptr, url, GDK_CURRENT_TIME, nullptr) != FALSE;
}

}  // namespace nui

#endif  // !_WIN32
#endif  // NUI_THEME_GTK3_HPP
