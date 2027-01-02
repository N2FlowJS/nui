#ifndef NUI_GTK3_HPP
#define NUI_GTK3_HPP

#ifndef _WIN32

#include "nui_theme_gtk3.hpp"

#include <fontconfig/fontconfig.h>
#include <gtk/gtk.h>
#include <unistd.h>

#include <cstdio>
#include <string>
#include <vector>

namespace nui::gtk3 {

inline void register_disk_fonts(const char *app_name = nullptr) {
  FcConfig *cfg = FcConfigGetCurrent();
  if (!cfg) return;

  std::vector<std::string> dirs = {
      "assets/fonts",
      "studio/fonts",
  };
  if (app_name && app_name[0] != '\0') {
    std::string name(app_name);
    dirs.push_back("/usr/share/" + name + "/fonts");
    dirs.push_back("/usr/local/share/" + name + "/fonts");
  }
  char exe[1024] = {0};
  ssize_t n = readlink("/proc/self/exe", exe, sizeof(exe) - 1U);
  if (n > 0) {
    exe[n] = '\0';
    std::string exepath(exe);
    size_t slash = exepath.find_last_of('/');
    if (slash != std::string::npos) {
      std::string exedir = exepath.substr(0, slash);
      dirs.push_back(exedir + "/fonts");
      if (app_name && app_name[0] != '\0') {
        dirs.push_back(exedir + "/../share/" + std::string(app_name) + "/fonts");
      }
      dirs.push_back(exedir + "/../../assets/fonts");
    }
  }
  const char *files[2] = {"Prompt-Regular.ttf", "Prompt-Bold.ttf"};
  for (const auto &d : dirs) {
    for (const char *f : files) {
      std::string full = d + "/" + f;
      if (access(full.c_str(), R_OK) == 0) {
        FcConfigAppFontAddFile(cfg, reinterpret_cast<const FcChar8 *>(full.c_str()));
      }
    }
  }
}

inline const char *studio_css_stylesheet() {
  static const char *CSS =
      ".nui-header { background: #ffffff; border-bottom: 1px solid #d5dce6; padding: 10px 20px; }"
      ".nui-title { color: #0b3c78; font-size: 18px; font-weight: 700; }"
      ".nui-subtitle { color: #64748b; font-size: 11px; font-family: 'Consolas', monospace; }"
      ".nui-card-title { color: #0b3c78; font-size: 13px; font-weight: 700; margin-bottom: 4px; }"
      ".nui-kpi-label { color: #64748b; font-size: 11px; font-weight: 600; }"
      ".nui-kpi-value { color: #0b3c78; font-size: 20px; font-weight: 700; }"
      ".nui-progress-head { color: #1e293b; font-size: 11px; font-weight: 600; }"
      ".nui-progress-val { color: #64748b; font-size: 11px; font-family: 'Consolas', monospace; }"
      ".nui-kv-item { background: #f8fafc; border: 1px solid #d5dce6; border-radius: 4px; padding: 8px 10px; }"
      ".nui-kv-key { color: #64748b; font-size: 10px; font-weight: 700; font-family: 'Consolas', monospace; }"
      ".nui-kv-val { color: #1e293b; font-size: 12px; font-weight: 700; font-family: 'Consolas', monospace; }"
      ".nui-badge-neutral { background: #f8fafc; border: 1px solid #cbd5e1; border-radius: 4px; color: #64748b; padding: 3px 8px; font-weight: 700; }"
      ".nui-status-dot { border-radius: 999px; min-width: 8px; min-height: 8px; }"
      ".nui-status-ok .nui-status-dot { background: #047857; }"
      ".nui-status-warn .nui-status-dot { background: #92400e; }"
      ".nui-status-err .nui-status-dot { background: #b91c1c; }"
      ".nui-status-neutral .nui-status-dot { background: #64748b; }"
      ".nui-status-label { color: #1e293b; font-size: 12px; font-weight: 600; }"
      ".nui-toast { border: 1px solid #d5dce6; border-radius: 4px; padding: 8px 12px; font-weight: 600; }"
      ".nui-toast-ok { background: #ecfdf5; border-color: #6ee7b7; color: #047857; }"
      ".nui-toast-warn { background: #fffbeb; border-color: #fcd34d; color: #92400e; }"
      ".nui-toast-err { background: #fef2f2; border-color: #fca5a5; color: #b91c1c; }"
      ".nui-toast-neutral { background: #f8fafc; border-color: #cbd5e1; color: #64748b; }"
      ".nui-alert { border: 1px solid #d5dce6; border-left: 4px solid #0b3c78; border-radius: 6px; padding: 10px 12px; }"
      ".nui-alert-ok { background: #ecfdf5; border-color: #6ee7b7; border-left-color: #047857; }"
      ".nui-alert-warn { background: #fffbeb; border-color: #fcd34d; border-left-color: #92400e; }"
      ".nui-alert-err { background: #fef2f2; border-color: #fca5a5; border-left-color: #b91c1c; }"
      ".nui-alert-neutral { background: #f8fafc; border-color: #cbd5e1; border-left-color: #0b3c78; }"
      ".nui-alert-title { color: #1e293b; font-size: 13px; font-weight: 700; }"
      ".nui-alert-ok .nui-alert-title { color: #047857; }"
      ".nui-alert-warn .nui-alert-title { color: #92400e; }"
      ".nui-alert-err .nui-alert-title { color: #b91c1c; }"
      ".nui-alert-desc { color: #1e293b; font-size: 12px; }"
      ".nui-empty { background: #f8fafc; border: 1px dashed #cbd5e1; border-radius: 6px; padding: 18px 16px; }"
      ".nui-empty-title { color: #1e293b; font-size: 13px; font-weight: 700; }"
      ".nui-empty-desc { color: #64748b; font-size: 12px; }"
      ".nui-label { color: #64748b; font-size: 11px; font-weight: 700; }"
      "button.nui-btn { background: #ffffff; background-image: none; color: #1e293b; border: 1px solid #cbd5e1; border-radius: 4px; padding: 5px 12px; font-size: 12px; font-weight: 600; }"
      "button.nui-btn-primary { background: #0b3c78; background-image: none; color: #ffffff; border: 1px solid #0b3c78; border-radius: 4px; padding: 5px 12px; font-size: 12px; font-weight: 700; }"
      "button.nui-btn-danger { background: #fef2f2; background-image: none; color: #b91c1c; border: 1px solid #fca5a5; border-radius: 4px; padding: 5px 12px; font-size: 12px; font-weight: 700; }"
      "button.nui-btn:disabled, button.nui-btn-primary:disabled, button.nui-btn-danger:disabled { opacity: 0.55; }"
      "entry.nui-input { background: #ffffff; color: #1e293b; border: 1px solid #cbd5e1; border-radius: 4px; padding: 5px 8px; }"
      "entry.nui-input:focus { border-color: #0b3c78; }"
      "entry.nui-search { background: #ffffff; color: #1e293b; border: 1px solid #cbd5e1; border-radius: 4px; padding: 5px 8px; }"
      "entry.nui-search:focus { border-color: #0b3c78; }"
      "combobox.nui-select button { background: #ffffff; color: #1e293b; border: 1px solid #cbd5e1; border-radius: 4px; }"
      "scrolledwindow.nui-textarea-wrap { background: #ffffff; border: 1px solid #cbd5e1; border-radius: 4px; }"
      "textview.nui-textarea, textview.nui-textarea text { background: #ffffff; color: #1e293b; font-size: 12px; }"
      ".nui-code-block { background: #f8fafc; border: 1px solid #d5dce6; border-radius: 6px; }"
      ".nui-code-head { background: #ffffff; border-bottom: 1px solid #d5dce6; padding: 6px 10px; }"
      ".nui-code-title { color: #64748b; font-size: 11px; font-weight: 700; font-family: 'Consolas', monospace; }"
      "textview.nui-code-pre, textview.nui-code-pre text { background: #f8fafc; color: #1e293b; font-family: 'Consolas', monospace; font-size: 12px; }"
      "progressbar.nui-progress trough { background: #d5dce6; border: none; border-radius: 4px; min-height: 8px; }"
      "progressbar.nui-progress progress { background: #0b3c78; border: none; border-radius: 4px; min-height: 8px; }"
      ".nui-tabs { background: #ffffff; border-bottom: 1px solid #d5dce6; padding: 6px 20px; }"
      ".nui-tab { background: #ffffff; background-image: none; border: 1px solid #d5dce6; border-radius: 4px; color: #1e293b; padding: 5px 14px; font-size: 12px; font-weight: 600; }"
      ".nui-tab:hover { background: #f8fafc; }"
      ".nui-tab label { color: #1e293b; }"
      ".nui-tab-active { background: #0b3c78; background-image: none; border: 1px solid #0b3c78; color: #ffffff; font-weight: 700; }"
      ".nui-tab-active:hover { background: #0b3c78; }"
      ".nui-tab-active label { color: #ffffff; }"
      ".nui-tab-badge { font-family: 'Consolas', monospace; font-size: 10px; font-weight: 700; opacity: 0.9; }"
      "checkbutton.nui-check { color: #1e293b; font-size: 12px; font-weight: 600; }"
      "checkbutton.nui-check check { background: #ffffff; border: 1px solid #cbd5e1; border-radius: 3px; min-width: 15px; min-height: 15px; }"
      "checkbutton.nui-check check:checked { background: #0b3c78; border-color: #0b3c78; color: #ffffff; }"
      ".nui-table-wrap { background: #ffffff; border: 1px solid #d5dce6; border-radius: 6px; }"
      ".nui-table-head { background: #f8fafc; border-bottom: 1px solid #d5dce6; padding: 6px 10px; }"
      ".nui-table-row { background: #ffffff; border-bottom: 1px solid #d5dce6; padding: 6px 10px; }"
      ".nui-table-row-selected { background: #f8fafc; }"
      ".nui-table-th { color: #64748b; font-size: 10.5px; font-weight: 700; font-family: 'Consolas', monospace; }"
      ".nui-table-td { color: #1e293b; font-size: 12px; }"
      ".nui-divider { background: #d5dce6; min-height: 1px; }"
      ".nui-divider-text { color: #64748b; font-size: 10.5px; font-weight: 700; font-family: 'Consolas', monospace; }"
      ".nui-toolbar { background: #f8fafc; border: 1px solid #d5dce6; border-radius: 6px; padding: 6px 10px; }"
      ".nui-list-item { background: #ffffff; border: 1px solid #d5dce6; border-radius: 6px; padding: 8px 12px; }"
      ".nui-list-item:hover { background: #f8fafc; }"
      ".nui-list-item-selected { background: #f8fafc; border-color: #0b3c78; border-left: 3px solid #0b3c78; }"
      ".nui-list-item-title { color: #1e293b; font-size: 13px; font-weight: 700; }"
      ".nui-list-item-sub { color: #64748b; font-size: 11.5px; }"
      ".nui-chip-group { padding: 2px 0; }"
      "button.nui-chip { background: #ffffff; background-image: none; color: #1e293b; border: 1px solid #cbd5e1; border-radius: 999px; padding: 4px 12px; font-size: 12px; font-weight: 600; }"
      "button.nui-chip:hover { background: #f8fafc; }"
      "button.nui-chip-active { background: #0b3c78; background-image: none; color: #ffffff; border-color: #0b3c78; font-weight: 700; }"
      "button.nui-chip-active:hover { background: #0b3c78; }"
      "button.nui-chip-active label { color: #ffffff; }"
      "switch.nui-switch { background: #e2e8f0; border: 1px solid #cbd5e1; border-radius: 999px; min-width: 40px; min-height: 22px; }"
      "switch.nui-switch:checked { background: #0b3c78; border-color: #0b3c78; }"
      "switch.nui-switch slider { background: #ffffff; border-radius: 999px; min-width: 18px; min-height: 18px; }"
      ".nui-switch-label { color: #1e293b; font-size: 12.5px; font-weight: 600; }"
      ".nui-pagination { background: #f8fafc; border: 1px solid #d5dce6; border-radius: 6px; padding: 6px 10px; }"
      ".nui-pagination-info { color: #64748b; font-size: 11.5px; font-family: 'Consolas', monospace; }"
      ".nui-modal { background: #ffffff; border: 1px solid #d5dce6; border-left: 4px solid #0b3c78; border-radius: 6px; }"
      ".nui-modal-danger { border-left-color: #b91c1c; }"
      ".nui-modal-head { background: #f8fafc; border-bottom: 1px solid #d5dce6; padding: 10px 14px; }"
      ".nui-modal-body { padding: 14px; }"
      ".nui-modal-foot { background: #f8fafc; border-top: 1px solid #d5dce6; padding: 10px 14px; }"
      "expander.nui-accordion { border: 1px solid #d5dce6; border-radius: 6px; background: #ffffff; }"
      "expander.nui-accordion > title { background: #f8fafc; color: #1e293b; font-weight: 700; padding: 8px 10px; }"
      ".nui-accordion-panel { padding: 10px 12px; background: #ffffff; border-top: 1px solid #d5dce6; }"
      ".nui-skeleton-group { padding: 2px 0; }"
      ".nui-skeleton-card { background: #ffffff; border: 1px solid #d5dce6; border-radius: 6px; padding: 14px 16px; }"
      ".nui-skeleton { background: #e2e8f0; border: 1px solid #d5dce6; border-radius: 4px; }"
      ".nui-skeleton-line { min-height: 14px; }"
      ".nui-skeleton-circle { border-radius: 999px; }"
      ".nui-breadcrumbs { padding: 2px 0; }"
      ".nui-breadcrumbs-sep { color: #64748b; font-size: 12.5px; }"
      ".nui-breadcrumbs-link { color: #0b3c78; font-size: 12.5px; font-weight: 500; }"
      ".nui-breadcrumbs-current { color: #1e293b; font-size: 12.5px; font-weight: 700; }"
      ".nui-stepper { padding: 4px 0; }"
      ".nui-stepper-item { padding: 0 2px; }"
      ".nui-stepper-dot { min-width: 22px; min-height: 22px; border-radius: 999px; background: #f1f5f9; border: 1px solid #cbd5e1; color: #475569; font-size: 11px; font-weight: 700; }"
      ".nui-stepper-label { color: #64748b; font-size: 12.5px; font-weight: 500; }"
      ".nui-stepper-done .nui-stepper-dot { background: #ecfdf5; border-color: #6ee7b7; color: #065f46; }"
      ".nui-stepper-done .nui-stepper-label { color: #1e293b; }"
      ".nui-stepper-active .nui-stepper-dot { background: #0b3c78; border-color: #0b3c78; color: #ffffff; }"
      ".nui-stepper-active .nui-stepper-label { color: #0b3c78; font-weight: 700; }"
      ".nui-stepper-pending .nui-stepper-dot { background: #f1f5f9; border-color: #cbd5e1; color: #64748b; }"
      ".nui-stepper-connector { min-width: 18px; min-height: 2px; background: #d5dce6; }"
      ".nui-stepper-connector-done { background: #059669; }"
      ".nui-spinner { color: #475569; }"
      ".nui-spinner-ring { color: #059669; }"
      ".nui-spinner-label { color: #475569; font-weight: 500; }"
      ".nui-tooltip { padding: 4px 8px; border-radius: 6px; background: #0f172a; color: #f8fafc; font-size: 12px; }"
      ".nui-tooltip-trigger { color: #0b3c78; font-size: 12px; font-weight: 600; }"
      ".nui-kbd { padding: 2px 6px; border-radius: 5px; background: #f1f5f9; border: 1px solid #cbd5e1; color: #0f172a; font-family: monospace; font-size: 11px; font-weight: 600; }"
      ".nui-kbd-sep { color: #64748b; font-size: 11px; }"
      "button.nui-copy-btn { padding: 3px 10px; border-radius: 5px; background: #ffffff; border: 1px solid #cbd5e1; color: #0f172a; font-size: 12px; font-weight: 600; }"
      "button.nui-copy-btn.nui-copy-btn-copied { background: #ecfdf5; border-color: #6ee7b7; color: #065f46; }"
      ".nui-tag { padding: 2px 8px; border-radius: 999px; border: 1px solid #cbd5e1; background: #f1f5f9; color: #0f172a; font-size: 12px; font-weight: 600; }"
      ".nui-tag-ok { background: #ecfdf5; border-color: #6ee7b7; color: #065f46; }"
      ".nui-tag-warn { background: #fffbeb; border-color: #fcd34d; color: #92400e; }"
      ".nui-tag-err { background: #fef2f2; border-color: #fca5a5; color: #991b1b; }"
      ".nui-tag-neutral { background: #f1f5f9; border-color: #cbd5e1; color: #475569; }"
      "button.nui-tag-remove { padding: 0 3px; min-width: 16px; min-height: 16px; border: none; background: transparent; color: inherit; }"
      ".nui-avatar { border-radius: 999px; border: 1px solid #cbd5e1; background: #f1f5f9; color: #0f172a; font-size: 12px; font-weight: 700; }"
      ".nui-avatar-ok { background: #ecfdf5; border-color: #6ee7b7; color: #065f46; }"
      ".nui-avatar-warn { background: #fffbeb; border-color: #fcd34d; color: #92400e; }"
      ".nui-avatar-err { background: #fef2f2; border-color: #fca5a5; color: #991b1b; }"
      ".nui-avatar-neutral { background: #f1f5f9; border-color: #cbd5e1; color: #475569; }"
      ".nui-timeline { padding: 0; margin: 0; }"
      ".nui-timeline-item { padding: 4px 0; }"
      ".nui-timeline-dot { border-radius: 999px; border: 2px solid #cbd5e1; background: #f1f5f9; }"
      ".nui-timeline-dot-ok { background: #ecfdf5; border-color: #6ee7b7; }"
      ".nui-timeline-dot-warn { background: #fffbeb; border-color: #fcd34d; }"
      ".nui-timeline-dot-err { background: #fef2f2; border-color: #fca5a5; }"
      ".nui-timeline-dot-neutral { background: #f1f5f9; border-color: #cbd5e1; }"
      ".nui-timeline-title { color: #0f172a; font-size: 13px; font-weight: 600; }"
      ".nui-timeline-meta { color: #64748b; font-size: 11px; }"
      ".nui-timeline-desc { color: #475569; font-size: 12px; }"
      ".nui-callout { border: 1px solid #cbd5e1; border-left: 3px solid #0b3c78; border-radius: 6px; padding: 10px 12px; background: #f8fafc; }"
      ".nui-callout-ok { background: #ecfdf5; border-color: #6ee7b7; border-left-color: #047857; }"
      ".nui-callout-warn { background: #fffbeb; border-color: #fcd34d; border-left-color: #92400e; }"
      ".nui-callout-err { background: #fef2f2; border-color: #fca5a5; border-left-color: #b91c1c; }"
      ".nui-callout-neutral { background: #f8fafc; border-color: #cbd5e1; border-left-color: #0b3c78; }"
      ".nui-callout-title { color: #1e293b; font-size: 12.5px; font-weight: 700; }"
      ".nui-callout-ok .nui-callout-title { color: #047857; }"
      ".nui-callout-warn .nui-callout-title { color: #92400e; }"
      ".nui-callout-err .nui-callout-title { color: #b91c1c; }"
      ".nui-callout-body { color: #1e293b; font-size: 12px; }"
      ".nui-segmented { background: #f1f5f9; border: 1px solid #cbd5e1; border-radius: 999px; padding: 3px; }"
      ".nui-segmented-sm { padding: 2px; }"
      "button.nui-segmented-item { background: transparent; background-image: none; border: 1px solid transparent; border-radius: 999px; padding: 4px 12px; color: #475569; font-size: 12.5px; font-weight: 600; box-shadow: none; }"
      "button.nui-segmented-item:hover { color: #0f172a; }"
      "button.nui-segmented-item:focus-visible { outline: 2px solid #0b3c78; }"
      "button.nui-segmented-item:disabled { opacity: 0.55; }"
      ".nui-segmented-sm button.nui-segmented-item { padding: 2px 9px; font-size: 11.5px; }"
      "button.nui-segmented-active { background: #0b3c78; border-color: #0b3c78; color: #ffffff; }"
      "button.nui-segmented-active label { color: #ffffff; }"
      "window.nui-dark .nui-header { background: #111827; border-bottom-color: #1e293b; }"
      "window.nui-dark .nui-title { color: #7dd3fc; }"
      "window.nui-dark .nui-subtitle { color: #94a3b8; }"
      "window.nui-dark .nui-card-title { color: #7dd3fc; }"
      "window.nui-dark .nui-kpi-label { color: #94a3b8; }"
      "window.nui-dark .nui-kpi-value { color: #e2e8f0; }"
      "window.nui-dark .nui-progress-head { color: #e2e8f0; }"
      "window.nui-dark .nui-progress-val { color: #94a3b8; }"
      "window.nui-dark .nui-kv-item { background: #0f172a; border-color: #1e293b; }"
      "window.nui-dark .nui-kv-key { color: #94a3b8; }"
      "window.nui-dark .nui-kv-val { color: #e2e8f0; }"
      "window.nui-dark .nui-badge-neutral { background: #0f172a; border-color: #334155; color: #94a3b8; }"
      "window.nui-dark .nui-status-ok .nui-status-dot { background: #6ee7b7; }"
      "window.nui-dark .nui-status-warn .nui-status-dot { background: #fcd34d; }"
      "window.nui-dark .nui-status-err .nui-status-dot { background: #fca5a5; }"
      "window.nui-dark .nui-status-neutral .nui-status-dot { background: #94a3b8; }"
      "window.nui-dark .nui-status-label { color: #e2e8f0; }"
      "window.nui-dark .nui-toast { border-color: #1e293b; }"
      "window.nui-dark .nui-toast-ok { background: #064e3b; border-color: #059669; color: #6ee7b7; }"
      "window.nui-dark .nui-toast-warn { background: #451a03; border-color: #d97706; color: #fcd34d; }"
      "window.nui-dark .nui-toast-err { background: #450a0a; border-color: #dc2626; color: #fca5a5; }"
      "window.nui-dark .nui-toast-neutral { background: #0f172a; border-color: #334155; color: #94a3b8; }"
      "window.nui-dark .nui-alert { border-color: #1e293b; border-left-color: #0369a1; }"
      "window.nui-dark .nui-alert-ok { background: #064e3b; border-color: #059669; border-left-color: #6ee7b7; }"
      "window.nui-dark .nui-alert-warn { background: #451a03; border-color: #d97706; border-left-color: #fcd34d; }"
      "window.nui-dark .nui-alert-err { background: #450a0a; border-color: #dc2626; border-left-color: #fca5a5; }"
      "window.nui-dark .nui-alert-neutral { background: #0f172a; border-color: #334155; border-left-color: #0369a1; }"
      "window.nui-dark .nui-alert-title { color: #e2e8f0; }"
      "window.nui-dark .nui-alert-ok .nui-alert-title { color: #6ee7b7; }"
      "window.nui-dark .nui-alert-warn .nui-alert-title { color: #fcd34d; }"
      "window.nui-dark .nui-alert-err .nui-alert-title { color: #fca5a5; }"
      "window.nui-dark .nui-alert-desc { color: #e2e8f0; }"
      "window.nui-dark .nui-empty { background: #0f172a; border-color: #334155; }"
      "window.nui-dark .nui-empty-title { color: #e2e8f0; }"
      "window.nui-dark .nui-empty-desc { color: #94a3b8; }"
      "window.nui-dark .nui-label { color: #94a3b8; }"
      "window.nui-dark button.nui-btn { background: #111827; color: #e2e8f0; border-color: #334155; }"
      "window.nui-dark button.nui-btn-primary { background: #0369a1; color: #ffffff; border-color: #0369a1; }"
      "window.nui-dark button.nui-btn-danger { background: #450a0a; color: #fca5a5; border-color: #dc2626; }"
      "window.nui-dark entry.nui-input { background: #111827; color: #e2e8f0; border-color: #334155; }"
      "window.nui-dark entry.nui-input:focus { border-color: #0369a1; }"
      "window.nui-dark entry.nui-search { background: #111827; color: #e2e8f0; border-color: #334155; }"
      "window.nui-dark entry.nui-search:focus { border-color: #0369a1; }"
      "window.nui-dark combobox.nui-select button { background: #111827; color: #e2e8f0; border-color: #334155; }"
      "window.nui-dark scrolledwindow.nui-textarea-wrap { background: #111827; border-color: #334155; }"
      "window.nui-dark textview.nui-textarea, window.nui-dark textview.nui-textarea text { background: #111827; color: #e2e8f0; }"
      "window.nui-dark .nui-code-block { background: #0f172a; border-color: #1e293b; }"
      "window.nui-dark .nui-code-head { background: #111827; border-bottom-color: #1e293b; }"
      "window.nui-dark .nui-code-title { color: #94a3b8; }"
      "window.nui-dark textview.nui-code-pre, window.nui-dark textview.nui-code-pre text { background: #0f172a; color: #e2e8f0; }"
      "window.nui-dark progressbar.nui-progress trough { background: #1e293b; }"
      "window.nui-dark progressbar.nui-progress progress { background: #0369a1; }"
      "window.nui-dark .nui-tabs { background: #111827; border-bottom-color: #1e293b; }"
      "window.nui-dark .nui-tab { background: #0f172a; border-color: #1e293b; color: #e2e8f0; }"
      "window.nui-dark .nui-tab:hover { background: #1e293b; }"
      "window.nui-dark .nui-tab label { color: #e2e8f0; }"
      "window.nui-dark .nui-tab-active { background: #0369a1; border-color: #0369a1; color: #ffffff; }"
      "window.nui-dark .nui-tab-active:hover { background: #0369a1; }"
      "window.nui-dark .nui-tab-active label { color: #ffffff; }"
      "window.nui-dark button.nui-chip { background: #111827; color: #e2e8f0; border-color: #334155; }"
      "window.nui-dark button.nui-chip:hover { background: #1e293b; }"
      "window.nui-dark button.nui-chip-active { background: #0369a1; border-color: #0369a1; color: #ffffff; }"
      "window.nui-dark button.nui-chip-active:hover { background: #0369a1; }"
      "window.nui-dark button.nui-chip-active label { color: #ffffff; }"
      "window.nui-dark switch.nui-switch { background: #1e293b; border-color: #334155; }"
      "window.nui-dark switch.nui-switch:checked { background: #0369a1; border-color: #0369a1; }"
      "window.nui-dark switch.nui-switch slider { background: #f8fafc; }"
      "window.nui-dark .nui-switch-label { color: #e2e8f0; }"
      "window.nui-dark checkbutton.nui-check { color: #e2e8f0; }"
      "window.nui-dark checkbutton.nui-check check { background: #111827; border-color: #334155; }"
      "window.nui-dark checkbutton.nui-check check:checked { background: #0369a1; border-color: #0369a1; color: #ffffff; }"
      "window.nui-dark .nui-table-wrap { background: #111827; border-color: #1e293b; }"
      "window.nui-dark .nui-table-head { background: #0f172a; border-bottom-color: #1e293b; }"
      "window.nui-dark .nui-table-row { background: #111827; border-bottom-color: #1e293b; }"
      "window.nui-dark .nui-table-row-selected { background: #0f172a; }"
      "window.nui-dark .nui-table-th { color: #94a3b8; }"
      "window.nui-dark .nui-table-td { color: #e2e8f0; }"
      "window.nui-dark .nui-divider { background: #1e293b; }"
      "window.nui-dark .nui-divider-text { color: #94a3b8; }"
      "window.nui-dark .nui-toolbar { background: #0f172a; border-color: #1e293b; }"
      "window.nui-dark .nui-list-item { background: #111827; border-color: #1e293b; }"
      "window.nui-dark .nui-list-item:hover { background: #0f172a; }"
      "window.nui-dark .nui-list-item-selected { background: #0f172a; border-color: #0369a1; border-left-color: #0369a1; }"
      "window.nui-dark .nui-list-item-title { color: #e2e8f0; }"
      "window.nui-dark .nui-list-item-sub { color: #94a3b8; }"
      "window.nui-dark .nui-pagination { background: #0f172a; border-color: #1e293b; }"
      "window.nui-dark .nui-pagination-info { color: #94a3b8; }"
      "window.nui-dark .nui-modal { background: #111827; border-color: #1e293b; border-left-color: #0369a1; }"
      "window.nui-dark .nui-modal-danger { border-left-color: #dc2626; }"
      "window.nui-dark .nui-modal-head { background: #0f172a; border-bottom-color: #1e293b; }"
      "window.nui-dark .nui-modal-foot { background: #0f172a; border-top-color: #1e293b; }"
      "window.nui-dark expander.nui-accordion { background: #111827; border-color: #1e293b; }"
      "window.nui-dark expander.nui-accordion > title { background: #0f172a; color: #e2e8f0; }"
      "window.nui-dark .nui-accordion-panel { background: #111827; border-top-color: #1e293b; }"
      "window.nui-dark .nui-skeleton-card { background: #111827; border-color: #1e293b; }"
      "window.nui-dark .nui-skeleton { background: #1e293b; border-color: #334155; }"
      "window.nui-dark .nui-breadcrumbs-sep { color: #94a3b8; }"
      "window.nui-dark .nui-breadcrumbs-link { color: #7dd3fc; }"
      "window.nui-dark .nui-breadcrumbs-current { color: #e2e8f0; }"
      "window.nui-dark .nui-stepper-dot { background: #0f172a; border-color: #334155; color: #94a3b8; }"
      "window.nui-dark .nui-stepper-label { color: #94a3b8; }"
      "window.nui-dark .nui-stepper-done .nui-stepper-dot { background: #064e3b; border-color: #059669; color: #6ee7b7; }"
      "window.nui-dark .nui-stepper-done .nui-stepper-label { color: #e2e8f0; }"
      "window.nui-dark .nui-stepper-active .nui-stepper-dot { background: #0369a1; border-color: #0369a1; color: #ffffff; }"
      "window.nui-dark .nui-stepper-active .nui-stepper-label { color: #7dd3fc; }"
      "window.nui-dark .nui-stepper-pending .nui-stepper-dot { background: #0f172a; border-color: #334155; color: #94a3b8; }"
      "window.nui-dark .nui-stepper-connector { background: #1e293b; }"
      "window.nui-dark .nui-stepper-connector-done { background: #059669; }"
      "window.nui-dark .nui-spinner { color: #94a3b8; }"
      "window.nui-dark .nui-spinner-ring { color: #10b981; }"
      "window.nui-dark .nui-spinner-label { color: #94a3b8; }"
      "window.nui-dark .nui-tooltip { background: #e2e8f0; color: #0f172a; }"
      "window.nui-dark .nui-tooltip-trigger { color: #7dd3fc; }"
      "window.nui-dark .nui-kbd { background: #1e293b; border-color: #334155; color: #e2e8f0; }"
      "window.nui-dark .nui-kbd-sep { color: #94a3b8; }"
      "window.nui-dark button.nui-copy-btn { background: #1e293b; border-color: #334155; color: #e2e8f0; }"
      "window.nui-dark button.nui-copy-btn.nui-copy-btn-copied { background: #064e3b; border-color: #059669; color: #6ee7b7; }"
      "window.nui-dark .nui-tag { background: #1e293b; border-color: #334155; color: #e2e8f0; }"
      "window.nui-dark .nui-tag-ok { background: #064e3b; border-color: #059669; color: #6ee7b7; }"
      "window.nui-dark .nui-tag-warn { background: #451a03; border-color: #d97706; color: #fcd34d; }"
      "window.nui-dark .nui-tag-err { background: #450a0a; border-color: #dc2626; color: #fca5a5; }"
      "window.nui-dark .nui-tag-neutral { background: #0f172a; border-color: #334155; color: #94a3b8; }"
      "window.nui-dark .nui-avatar { background: #1e293b; border-color: #334155; color: #e2e8f0; }"
      "window.nui-dark .nui-avatar-ok { background: #064e3b; border-color: #059669; color: #6ee7b7; }"
      "window.nui-dark .nui-avatar-warn { background: #451a03; border-color: #d97706; color: #fcd34d; }"
      "window.nui-dark .nui-avatar-err { background: #450a0a; border-color: #dc2626; color: #fca5a5; }"
      "window.nui-dark .nui-avatar-neutral { background: #0f172a; border-color: #334155; color: #94a3b8; }"
      "window.nui-dark .nui-timeline-dot { background: #0f172a; border-color: #334155; }"
      "window.nui-dark .nui-timeline-dot-ok { background: #064e3b; border-color: #059669; }"
      "window.nui-dark .nui-timeline-dot-warn { background: #451a03; border-color: #d97706; }"
      "window.nui-dark .nui-timeline-dot-err { background: #450a0a; border-color: #dc2626; }"
      "window.nui-dark .nui-timeline-dot-neutral { background: #0f172a; border-color: #334155; }"
      "window.nui-dark .nui-timeline-title { color: #e2e8f0; }"
      "window.nui-dark .nui-timeline-meta { color: #94a3b8; }"
      "window.nui-dark .nui-timeline-desc { color: #94a3b8; }"
      "window.nui-dark .nui-callout { border-color: #334155; border-left-color: #0369a1; background: #0f172a; }"
      "window.nui-dark .nui-callout-ok { background: #064e3b; border-color: #059669; border-left-color: #6ee7b7; }"
      "window.nui-dark .nui-callout-warn { background: #451a03; border-color: #d97706; border-left-color: #fcd34d; }"
      "window.nui-dark .nui-callout-err { background: #450a0a; border-color: #dc2626; border-left-color: #fca5a5; }"
      "window.nui-dark .nui-callout-neutral { background: #0f172a; border-color: #334155; border-left-color: #0369a1; }"
      "window.nui-dark .nui-callout-title { color: #e2e8f0; }"
      "window.nui-dark .nui-callout-ok .nui-callout-title { color: #6ee7b7; }"
      "window.nui-dark .nui-callout-warn .nui-callout-title { color: #fcd34d; }"
      "window.nui-dark .nui-callout-err .nui-callout-title { color: #fca5a5; }"
      "window.nui-dark .nui-callout-body { color: #e2e8f0; }"
      "window.nui-dark .nui-segmented { background: #0f172a; border-color: #334155; }"
      "window.nui-dark button.nui-segmented-item { background: transparent; border-color: transparent; color: #94a3b8; }"
      "window.nui-dark button.nui-segmented-item:hover { color: #e2e8f0; }"
      "window.nui-dark button.nui-segmented-item:focus-visible { outline: 2px solid #0369a1; }"
      "window.nui-dark button.nui-segmented-active { background: #0369a1; border-color: #0369a1; color: #ffffff; }"
      "window.nui-dark button.nui-segmented-active label { color: #ffffff; }";
  return CSS;
}

inline void apply_studio_theme(const char *app_name = nullptr) {
  register_disk_fonts(app_name);
  ::nui::apply_gtk3_css();
  GtkCssProvider *provider = gtk_css_provider_new();
  gtk_css_provider_load_from_data(provider, studio_css_stylesheet(), -1, nullptr);
  GdkScreen *screen = gdk_screen_get_default();
  if (screen) {
    gtk_style_context_add_provider_for_screen(
        screen, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
  }
  g_object_unref(provider);
}

inline GtkWidget *make_stripe() {
  GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
  GtkWidget *navy = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
  GtkWidget *red = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
  gtk_style_context_add_class(gtk_widget_get_style_context(navy), "nui-stripe-navy");
  gtk_style_context_add_class(gtk_widget_get_style_context(red), "nui-stripe-red");
  gtk_box_pack_start(GTK_BOX(row), navy, TRUE, TRUE, 0);
  gtk_box_pack_start(GTK_BOX(row), red, FALSE, FALSE, 0);
  gtk_widget_set_size_request(red, 160, 4);
  return row;
}

inline const char *tone_suffix(nui_tone_t tone) {
  switch (tone) {
    case NUI_TONE_OK:
      return "ok";
    case NUI_TONE_ERR:
      return "err";
    case NUI_TONE_WARN:
      return "warn";
    case NUI_TONE_NEUTRAL:
    default:
      return "neutral";
  }
}

inline GtkWidget *make_badge_tone(const char *text, nui_tone_t tone) {
  GtkWidget *lbl = gtk_label_new(text ? text : "");
  const std::string cls = std::string("nui-badge-") + tone_suffix(tone);
  gtk_style_context_add_class(gtk_widget_get_style_context(lbl), cls.c_str());
  return lbl;
}

inline GtkWidget *make_badge(const char *text, bool ok) {
  return make_badge_tone(text, ok ? NUI_TONE_OK : NUI_TONE_ERR);
}

inline GtkWidget *make_neutral_badge(const char *text) {
  return make_badge_tone(text, NUI_TONE_NEUTRAL);
}

inline GtkWidget *make_warn_badge(const char *text) {
  return make_badge_tone(text, NUI_TONE_WARN);
}

inline GtkWidget *make_toast(const char *text, nui_tone_t tone = NUI_TONE_NEUTRAL) {
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
  GtkStyleContext *ctx = gtk_widget_get_style_context(box);
  gtk_style_context_add_class(ctx, "nui-toast");
  const std::string tcls = std::string("nui-toast-") + tone_suffix(tone);
  gtk_style_context_add_class(ctx, tcls.c_str());
  GtkWidget *lbl = gtk_label_new(text ? text : "");
  gtk_widget_set_halign(lbl, GTK_ALIGN_START);
  gtk_label_set_line_wrap(GTK_LABEL(lbl), TRUE);
  gtk_box_pack_start(GTK_BOX(box), lbl, TRUE, TRUE, 0);
  return box;
}

inline GtkWidget *make_alert(
    const char *title,
    const char *description = nullptr,
    nui_tone_t tone = NUI_TONE_NEUTRAL,
    GtkWidget *action_widget = nullptr) {
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
  GtkStyleContext *ctx = gtk_widget_get_style_context(box);
  gtk_style_context_add_class(ctx, "nui-alert");
  const std::string tcls = std::string("nui-alert-") + tone_suffix(tone);
  gtk_style_context_add_class(ctx, tcls.c_str());

  GtkWidget *t = gtk_label_new(title ? title : "");
  gtk_widget_set_halign(t, GTK_ALIGN_START);
  gtk_label_set_line_wrap(GTK_LABEL(t), TRUE);
  gtk_style_context_add_class(gtk_widget_get_style_context(t), "nui-alert-title");
  gtk_box_pack_start(GTK_BOX(box), t, FALSE, FALSE, 0);

  if (description && description[0] != '\0') {
    GtkWidget *d = gtk_label_new(description);
    gtk_widget_set_halign(d, GTK_ALIGN_START);
    gtk_label_set_line_wrap(GTK_LABEL(d), TRUE);
    gtk_style_context_add_class(gtk_widget_get_style_context(d), "nui-alert-desc");
    gtk_box_pack_start(GTK_BOX(box), d, FALSE, FALSE, 0);
  }
  if (action_widget) {
    GtkWidget *actions = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_style_context_add_class(gtk_widget_get_style_context(actions), "nui-alert-actions");
    gtk_box_pack_start(GTK_BOX(actions), action_widget, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), actions, FALSE, FALSE, 2);
  }
  return box;
}

inline GtkWidget *make_empty_state(
    const char *title,
    const char *description = nullptr,
    GtkWidget *action_widget = nullptr) {
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
  gtk_style_context_add_class(gtk_widget_get_style_context(box), "nui-empty");

  GtkWidget *t = gtk_label_new(title ? title : "");
  gtk_widget_set_halign(t, GTK_ALIGN_CENTER);
  gtk_style_context_add_class(gtk_widget_get_style_context(t), "nui-empty-title");
  gtk_box_pack_start(GTK_BOX(box), t, FALSE, FALSE, 0);

  if (description && description[0] != '\0') {
    GtkWidget *d = gtk_label_new(description);
    gtk_widget_set_halign(d, GTK_ALIGN_CENTER);
    gtk_label_set_justify(GTK_LABEL(d), GTK_JUSTIFY_CENTER);
    gtk_label_set_line_wrap(GTK_LABEL(d), TRUE);
    gtk_style_context_add_class(gtk_widget_get_style_context(d), "nui-empty-desc");
    gtk_box_pack_start(GTK_BOX(box), d, FALSE, FALSE, 0);
  }
  if (action_widget) {
    gtk_widget_set_halign(action_widget, GTK_ALIGN_CENTER);
    gtk_box_pack_start(GTK_BOX(box), action_widget, FALSE, FALSE, 4);
  }
  return box;
}

inline GtkWidget *make_primary_button(const char *label) {
  GtkWidget *btn = gtk_button_new_with_label(label ? label : "");
  gtk_style_context_add_class(gtk_widget_get_style_context(btn), "nui-btn-primary");
  return btn;
}

inline GtkWidget *make_secondary_button(const char *label) {
  GtkWidget *btn = gtk_button_new_with_label(label ? label : "");
  gtk_style_context_add_class(gtk_widget_get_style_context(btn), "nui-btn");
  return btn;
}

inline GtkWidget *make_danger_button(const char *label) {
  GtkWidget *btn = gtk_button_new_with_label(label ? label : "");
  GtkStyleContext *ctx = gtk_widget_get_style_context(btn);
  gtk_style_context_add_class(ctx, "nui-btn");
  gtk_style_context_add_class(ctx, "nui-btn-danger");
  return btn;
}

inline GtkWidget *make_button(
    const char *label,
    nui_button_variant_t variant = NUI_BTN_SECONDARY) {
  if (variant == NUI_BTN_PRIMARY) {
    GtkWidget *btn = make_primary_button(label);
    gtk_style_context_add_class(gtk_widget_get_style_context(btn), "nui-btn");
    return btn;
  }
  if (variant == NUI_BTN_DANGER) {
    return make_danger_button(label);
  }
  return make_secondary_button(label);
}

inline GtkWidget *make_tab_button(
    const char *label,
    bool active = false,
    const char *badge = nullptr) {
  GtkWidget *btn = nullptr;
  if (badge && badge[0] != '\0') {
    btn = gtk_button_new();
    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    GtkWidget *lbl = gtk_label_new(label ? label : "");
    GtkWidget *bdg = gtk_label_new(badge);
    gtk_style_context_add_class(gtk_widget_get_style_context(bdg), "nui-tab-badge");
    gtk_box_pack_start(GTK_BOX(row), lbl, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row), bdg, FALSE, FALSE, 0);
    gtk_container_add(GTK_CONTAINER(btn), row);
  } else {
    btn = gtk_button_new_with_label(label ? label : "");
  }
  GtkStyleContext *ctx = gtk_widget_get_style_context(btn);
  gtk_style_context_add_class(ctx, "nui-tab");
  if (active) {
    gtk_style_context_add_class(ctx, "nui-tab-active");
  }
  return btn;
}

inline GtkWidget *make_tabs(
    const char *const *labels,
    size_t count,
    int active_index = 0,
    std::vector<GtkWidget *> *out_buttons = nullptr) {
  GtkWidget *bar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
  gtk_style_context_add_class(gtk_widget_get_style_context(bar), "nui-tabs");
  if (out_buttons) {
    out_buttons->clear();
  }
  if (!labels) {
    return bar;
  }
  for (size_t i = 0U; i < count; i++) {
    bool is_active = (static_cast<int>(i) == active_index);
    GtkWidget *btn = make_tab_button(labels[i] ? labels[i] : "", is_active);
    gtk_box_pack_start(GTK_BOX(bar), btn, FALSE, FALSE, 0);
    if (out_buttons) {
      out_buttons->push_back(btn);
    }
  }
  return bar;
}

inline void set_active_tab(GtkWidget *const *buttons, size_t count, int active_index) {
  if (!buttons) return;
  for (size_t i = 0U; i < count; i++) {
    if (!buttons[i]) continue;
    GtkStyleContext *ctx = gtk_widget_get_style_context(buttons[i]);
    if (static_cast<int>(i) == active_index) {
      gtk_style_context_add_class(ctx, "nui-tab-active");
    } else {
      gtk_style_context_remove_class(ctx, "nui-tab-active");
    }
  }
}

inline GtkWidget *make_input(const char *placeholder = nullptr, const char *initial_text = nullptr) {
  GtkWidget *entry = gtk_entry_new();
  gtk_style_context_add_class(gtk_widget_get_style_context(entry), "nui-input");
  if (placeholder && placeholder[0] != '\0') {
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry), placeholder);
  }
  if (initial_text && initial_text[0] != '\0') {
    gtk_entry_set_text(GTK_ENTRY(entry), initial_text);
  }
  return entry;
}

inline GtkWidget *make_search_input(
    const char *placeholder = nullptr,
    const char *initial_text = nullptr) {
  GtkWidget *entry = gtk_search_entry_new();
  GtkStyleContext *ctx = gtk_widget_get_style_context(entry);
  gtk_style_context_add_class(ctx, "nui-input");
  gtk_style_context_add_class(ctx, "nui-search");
  if (placeholder && placeholder[0] != '\0') {
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry), placeholder);
  }
  if (initial_text && initial_text[0] != '\0') {
    gtk_entry_set_text(GTK_ENTRY(entry), initial_text);
  }
  return entry;
}

inline GtkWidget *make_field(const char *label_text, GtkWidget *input_widget) {
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
  if (label_text && label_text[0] != '\0') {
    GtkWidget *lbl = gtk_label_new(label_text);
    gtk_widget_set_halign(lbl, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "nui-label");
    gtk_box_pack_start(GTK_BOX(box), lbl, FALSE, FALSE, 0);
  }
  if (input_widget) {
    gtk_box_pack_start(GTK_BOX(box), input_widget, FALSE, FALSE, 0);
  }
  return box;
}

inline GtkWidget *make_select(
    const char *const *options,
    size_t count,
    int active_index = 0) {
  GtkWidget *combo = gtk_combo_box_text_new();
  gtk_style_context_add_class(gtk_widget_get_style_context(combo), "nui-select");
  if (options) {
    for (size_t i = 0U; i < count; i++) {
      if (options[i]) {
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), options[i]);
      }
    }
    if (count > 0U) {
      int idx = (active_index >= 0 && static_cast<size_t>(active_index) < count) ? active_index : 0;
      gtk_combo_box_set_active(GTK_COMBO_BOX(combo), idx);
    }
  }
  return combo;
}

inline GtkWidget *make_checkbox(const char *label, bool checked = false) {
  GtkWidget *chk = gtk_check_button_new_with_label(label ? label : "");
  gtk_style_context_add_class(gtk_widget_get_style_context(chk), "nui-check");
  gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(chk), checked ? TRUE : FALSE);
  return chk;
}

inline GtkWidget *make_switch(
    const char *label = nullptr,
    bool checked = false,
    GtkWidget **out_switch = nullptr) {
  GtkWidget *sw = gtk_switch_new();
  gtk_style_context_add_class(gtk_widget_get_style_context(sw), "nui-switch");
  gtk_switch_set_active(GTK_SWITCH(sw), checked ? TRUE : FALSE);
  gtk_widget_set_valign(sw, GTK_ALIGN_CENTER);
  if (out_switch) *out_switch = sw;
  if (!label || label[0] == '\0') {
    return sw;
  }
  GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
  GtkWidget *lbl = gtk_label_new(label);
  gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "nui-switch-label");
  gtk_widget_set_valign(lbl, GTK_ALIGN_CENTER);
  gtk_box_pack_start(GTK_BOX(row), sw, FALSE, FALSE, 0);
  gtk_box_pack_start(GTK_BOX(row), lbl, FALSE, FALSE, 0);
  return row;
}

inline GtkWidget *make_textarea(
    const char *initial_text = nullptr,
    bool monospace = true,
    int min_height = 84,
    GtkWidget **out_text_view = nullptr) {
  GtkWidget *scroll = gtk_scrolled_window_new(nullptr, nullptr);
  gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
  gtk_widget_set_size_request(scroll, -1, min_height > 0 ? min_height : 84);
  gtk_style_context_add_class(gtk_widget_get_style_context(scroll), "nui-textarea-wrap");

  GtkWidget *tv = gtk_text_view_new();
  gtk_text_view_set_editable(GTK_TEXT_VIEW(tv), TRUE);
  gtk_text_view_set_monospace(GTK_TEXT_VIEW(tv), monospace ? TRUE : FALSE);
  gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(tv), GTK_WRAP_WORD_CHAR);
  gtk_text_view_set_left_margin(GTK_TEXT_VIEW(tv), 8);
  gtk_text_view_set_right_margin(GTK_TEXT_VIEW(tv), 8);
  gtk_text_view_set_top_margin(GTK_TEXT_VIEW(tv), 6);
  gtk_text_view_set_bottom_margin(GTK_TEXT_VIEW(tv), 6);
  gtk_style_context_add_class(gtk_widget_get_style_context(tv), "nui-textarea");
  if (initial_text && initial_text[0] != '\0') {
    gtk_text_buffer_set_text(gtk_text_view_get_buffer(GTK_TEXT_VIEW(tv)), initial_text, -1);
  }
  gtk_container_add(GTK_CONTAINER(scroll), tv);
  if (out_text_view) {
    *out_text_view = tv;
  }
  return scroll;
}

inline std::string get_textarea_text(GtkWidget *text_view) {
  if (!text_view || !GTK_IS_TEXT_VIEW(text_view)) return "";
  GtkTextBuffer *buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(text_view));
  if (!buf) return "";
  GtkTextIter start;
  GtkTextIter end;
  gtk_text_buffer_get_bounds(buf, &start, &end);
  gchar *raw = gtk_text_buffer_get_text(buf, &start, &end, FALSE);
  if (!raw) return "";
  std::string out(raw);
  g_free(raw);
  return out;
}

inline GtkWidget *make_code_block(
    const char *title,
    const char *code,
    GtkWidget *action_widget = nullptr,
    GtkWidget **out_text_view = nullptr) {
  GtkWidget *wrap = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
  gtk_style_context_add_class(gtk_widget_get_style_context(wrap), "nui-code-block");
  if ((title && title[0] != '\0') || action_widget) {
    GtkWidget *head = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_style_context_add_class(gtk_widget_get_style_context(head), "nui-code-head");
    if (title && title[0] != '\0') {
      GtkWidget *t = gtk_label_new(title);
      gtk_widget_set_halign(t, GTK_ALIGN_START);
      gtk_style_context_add_class(gtk_widget_get_style_context(t), "nui-code-title");
      gtk_box_pack_start(GTK_BOX(head), t, TRUE, TRUE, 0);
    }
    if (action_widget) {
      gtk_box_pack_end(GTK_BOX(head), action_widget, FALSE, FALSE, 0);
    }
    gtk_box_pack_start(GTK_BOX(wrap), head, FALSE, FALSE, 0);
  }
  GtkWidget *scroll = gtk_scrolled_window_new(nullptr, nullptr);
  gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
  GtkWidget *tv = gtk_text_view_new();
  gtk_text_view_set_editable(GTK_TEXT_VIEW(tv), FALSE);
  gtk_text_view_set_monospace(GTK_TEXT_VIEW(tv), TRUE);
  gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(tv), GTK_WRAP_WORD_CHAR);
  gtk_text_view_set_left_margin(GTK_TEXT_VIEW(tv), 10);
  gtk_text_view_set_right_margin(GTK_TEXT_VIEW(tv), 10);
  gtk_text_view_set_top_margin(GTK_TEXT_VIEW(tv), 8);
  gtk_text_view_set_bottom_margin(GTK_TEXT_VIEW(tv), 8);
  gtk_style_context_add_class(gtk_widget_get_style_context(tv), "nui-code-pre");
  gtk_text_buffer_set_text(gtk_text_view_get_buffer(GTK_TEXT_VIEW(tv)), code ? code : "", -1);
  gtk_container_add(GTK_CONTAINER(scroll), tv);
  gtk_box_pack_start(GTK_BOX(wrap), scroll, TRUE, TRUE, 0);
  if (out_text_view) {
    *out_text_view = tv;
  }
  return wrap;
}

inline double clamp_percent(double percent) {
  if (!(percent == percent)) return 0.0;
  if (percent < 0.0) return 0.0;
  if (percent > 100.0) return 100.0;
  return percent;
}

inline void set_progress_bar(GtkWidget *bar, GtkWidget *val_label, double percent) {
  double clamped = clamp_percent(percent);
  if (bar) {
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(bar), clamped / 100.0);
  }
  if (val_label) {
    char pct_buf[16];
    std::snprintf(pct_buf, sizeof(pct_buf), "%d%%", static_cast<int>(clamped + 0.5));
    gtk_label_set_text(GTK_LABEL(val_label), pct_buf);
  }
}

inline GtkWidget *make_progress_bar(
    const char *label,
    double percent,
    GtkWidget **out_bar = nullptr,
    GtkWidget **out_val_label = nullptr) {
  GtkWidget *wrap = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
  GtkWidget *head = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
  GtkWidget *lbl = gtk_label_new(label ? label : "");
  gtk_widget_set_halign(lbl, GTK_ALIGN_START);
  gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "nui-progress-head");

  GtkWidget *val = gtk_label_new("0%");
  gtk_widget_set_halign(val, GTK_ALIGN_END);
  gtk_style_context_add_class(gtk_widget_get_style_context(val), "nui-progress-val");

  gtk_box_pack_start(GTK_BOX(head), lbl, TRUE, TRUE, 0);
  gtk_box_pack_end(GTK_BOX(head), val, FALSE, FALSE, 0);

  GtkWidget *bar = gtk_progress_bar_new();
  gtk_style_context_add_class(gtk_widget_get_style_context(bar), "nui-progress");
  gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(bar), FALSE);
  set_progress_bar(bar, val, percent);

  gtk_box_pack_start(GTK_BOX(wrap), head, FALSE, FALSE, 0);
  gtk_box_pack_start(GTK_BOX(wrap), bar, FALSE, FALSE, 0);

  if (out_bar) *out_bar = bar;
  if (out_val_label) *out_val_label = val;
  return wrap;
}

inline GtkWidget *make_header(const char *title, const char *subtitle, GtkWidget *right_box = nullptr) {
  GtkWidget *bar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
  gtk_style_context_add_class(gtk_widget_get_style_context(bar), "nui-header");

  GtkWidget *left = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
  GtkWidget *t = gtk_label_new(title ? title : "");
  gtk_widget_set_halign(t, GTK_ALIGN_START);
  gtk_style_context_add_class(gtk_widget_get_style_context(t), "nui-title");
  gtk_box_pack_start(GTK_BOX(left), t, FALSE, FALSE, 0);

  if (subtitle && subtitle[0] != '\0') {
    GtkWidget *sub = gtk_label_new(subtitle);
    gtk_widget_set_halign(sub, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(sub), "nui-subtitle");
    gtk_box_pack_start(GTK_BOX(left), sub, FALSE, FALSE, 0);
  }
  gtk_box_pack_start(GTK_BOX(bar), left, TRUE, TRUE, 0);
  if (right_box) {
    gtk_box_pack_end(GTK_BOX(bar), right_box, FALSE, FALSE, 0);
  }
  return bar;
}

inline GtkWidget *make_card(const char *title, GtkWidget **out_content_box = nullptr) {
  GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
  gtk_style_context_add_class(gtk_widget_get_style_context(card), "nui-card");
  if (title && title[0] != '\0') {
    GtkWidget *lbl = gtk_label_new(title);
    gtk_widget_set_halign(lbl, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "nui-card-title");
    gtk_box_pack_start(GTK_BOX(card), lbl, FALSE, FALSE, 0);
  }
  if (out_content_box) {
    *out_content_box = card;
  }
  return card;
}

inline GtkWidget *make_kpi_card(const char *label, const char *value, GtkWidget **out_value_label = nullptr) {
  GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
  gtk_style_context_add_class(gtk_widget_get_style_context(card), "nui-card");
  GtkWidget *lbl = gtk_label_new(label ? label : "");
  gtk_widget_set_halign(lbl, GTK_ALIGN_START);
  gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "nui-kpi-label");
  GtkWidget *val = gtk_label_new(value ? value : "-");
  gtk_widget_set_halign(val, GTK_ALIGN_START);
  gtk_style_context_add_class(gtk_widget_get_style_context(val), "nui-kpi-value");
  gtk_box_pack_start(GTK_BOX(card), lbl, FALSE, FALSE, 0);
  gtk_box_pack_start(GTK_BOX(card), val, FALSE, FALSE, 0);
  if (out_value_label) {
    *out_value_label = val;
  }
  return card;
}

struct KvEntry {
  const char *key;
  const char *value;
};

inline GtkWidget *make_kv_item(const char *key, const char *value, GtkWidget **out_val_label = nullptr) {
  GtkWidget *item = gtk_box_new(GTK_ORIENTATION_VERTICAL, 3);
  gtk_style_context_add_class(gtk_widget_get_style_context(item), "nui-kv-item");
  GtkWidget *klbl = gtk_label_new(key ? key : "");
  gtk_widget_set_halign(klbl, GTK_ALIGN_START);
  gtk_style_context_add_class(gtk_widget_get_style_context(klbl), "nui-kv-key");
  const char *disp = (value && value[0] != '\0') ? value : "\xE2\x80\x94";
  GtkWidget *vlbl = gtk_label_new(disp);
  gtk_widget_set_halign(vlbl, GTK_ALIGN_START);
  gtk_label_set_selectable(GTK_LABEL(vlbl), TRUE);
  gtk_label_set_ellipsize(GTK_LABEL(vlbl), PANGO_ELLIPSIZE_END);
  gtk_style_context_add_class(gtk_widget_get_style_context(vlbl), "nui-kv-val");
  gtk_box_pack_start(GTK_BOX(item), klbl, FALSE, FALSE, 0);
  gtk_box_pack_start(GTK_BOX(item), vlbl, FALSE, FALSE, 0);
  if (out_val_label) {
    *out_val_label = vlbl;
  }
  return item;
}

inline GtkWidget *make_kv_grid(const KvEntry *entries, size_t count, int columns = 3) {
  int cols = (columns < 1) ? 1 : columns;
  GtkWidget *grid = gtk_grid_new();
  gtk_grid_set_row_spacing(GTK_GRID(grid), 8);
  gtk_grid_set_column_spacing(GTK_GRID(grid), 8);
  gtk_grid_set_column_homogeneous(GTK_GRID(grid), TRUE);
  if (!entries) return grid;
  for (size_t i = 0; i < count; i++) {
    int col = static_cast<int>(i % static_cast<size_t>(cols));
    int row = static_cast<int>(i / static_cast<size_t>(cols));
    gtk_grid_attach(GTK_GRID(grid), make_kv_item(entries[i].key, entries[i].value), col, row, 1, 1);
  }
  return grid;
}

inline GtkWidget *make_table_row(
    const char *const *cells,
    size_t count,
    bool header = false,
    bool selected = false) {
  GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
  gtk_box_set_homogeneous(GTK_BOX(row), TRUE);
  GtkStyleContext *rctx = gtk_widget_get_style_context(row);
  gtk_style_context_add_class(rctx, header ? "nui-table-head" : "nui-table-row");
  if (!header && selected) {
    gtk_style_context_add_class(rctx, "nui-table-row-selected");
  }
  if (!cells || count == 0U) return row;
  for (size_t i = 0U; i < count; i++) {
    GtkWidget *lbl = gtk_label_new(cells[i] ? cells[i] : "");
    gtk_widget_set_halign(lbl, GTK_ALIGN_START);
    gtk_label_set_ellipsize(GTK_LABEL(lbl), PANGO_ELLIPSIZE_END);
    gtk_style_context_add_class(gtk_widget_get_style_context(lbl),
                                header ? "nui-table-th" : "nui-table-td");
    gtk_box_pack_start(GTK_BOX(row), lbl, TRUE, TRUE, 0);
  }
  return row;
}

inline GtkWidget *make_table(
    const char *const *headers,
    size_t col_count,
    const char *const *const *rows = nullptr,
    size_t row_count = 0U,
    int selected_row = -1) {
  GtkWidget *wrap = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
  gtk_style_context_add_class(gtk_widget_get_style_context(wrap), "nui-table-wrap");
  if (headers && col_count > 0U) {
    gtk_box_pack_start(GTK_BOX(wrap), make_table_row(headers, col_count, true, false), FALSE, FALSE, 0);
  }
  if (rows && col_count > 0U) {
    for (size_t r = 0U; r < row_count; r++) {
      if (!rows[r]) continue;
      bool is_sel = (selected_row >= 0 && static_cast<size_t>(selected_row) == r);
      gtk_box_pack_start(GTK_BOX(wrap), make_table_row(rows[r], col_count, false, is_sel), FALSE, FALSE, 0);
    }
  }
  return wrap;
}

inline GtkWidget *make_divider(const char *label = nullptr) {
  if (!label || label[0] == '\0') {
    GtkWidget *sep = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_style_context_add_class(gtk_widget_get_style_context(sep), "nui-divider");
    return sep;
  }
  GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
  GtkWidget *lsep = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
  gtk_widget_set_valign(lsep, GTK_ALIGN_CENTER);
  gtk_style_context_add_class(gtk_widget_get_style_context(lsep), "nui-divider");
  GtkWidget *lbl = gtk_label_new(label);
  gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "nui-divider-text");
  GtkWidget *rsep = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
  gtk_widget_set_valign(rsep, GTK_ALIGN_CENTER);
  gtk_style_context_add_class(gtk_widget_get_style_context(rsep), "nui-divider");
  gtk_box_pack_start(GTK_BOX(row), lsep, TRUE, TRUE, 0);
  gtk_box_pack_start(GTK_BOX(row), lbl, FALSE, FALSE, 0);
  gtk_box_pack_start(GTK_BOX(row), rsep, TRUE, TRUE, 0);
  return row;
}

inline GtkWidget *make_toolbar(GtkWidget *left_box = nullptr, GtkWidget *right_box = nullptr) {
  GtkWidget *bar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
  gtk_style_context_add_class(gtk_widget_get_style_context(bar), "nui-toolbar");
  if (left_box) {
    gtk_box_pack_start(GTK_BOX(bar), left_box, TRUE, TRUE, 0);
  }
  if (right_box) {
    gtk_box_pack_end(GTK_BOX(bar), right_box, FALSE, FALSE, 0);
  }
  return bar;
}

inline GtkWidget *make_list_item(
    const char *title,
    const char *subtitle = nullptr,
    const char *badge_text = nullptr,
    nui_tone_t badge_tone = NUI_TONE_NEUTRAL,
    bool selected = false) {
  GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
  GtkStyleContext *rctx = gtk_widget_get_style_context(row);
  gtk_style_context_add_class(rctx, "nui-list-item");
  if (selected) {
    gtk_style_context_add_class(rctx, "nui-list-item-selected");
  }

  GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
  GtkWidget *tlbl = gtk_label_new(title ? title : "");
  gtk_widget_set_halign(tlbl, GTK_ALIGN_START);
  gtk_label_set_ellipsize(GTK_LABEL(tlbl), PANGO_ELLIPSIZE_END);
  gtk_style_context_add_class(gtk_widget_get_style_context(tlbl), "nui-list-item-title");
  gtk_box_pack_start(GTK_BOX(main_box), tlbl, FALSE, FALSE, 0);

  if (subtitle && subtitle[0] != '\0') {
    GtkWidget *slbl = gtk_label_new(subtitle);
    gtk_widget_set_halign(slbl, GTK_ALIGN_START);
    gtk_label_set_ellipsize(GTK_LABEL(slbl), PANGO_ELLIPSIZE_END);
    gtk_style_context_add_class(gtk_widget_get_style_context(slbl), "nui-list-item-sub");
    gtk_box_pack_start(GTK_BOX(main_box), slbl, FALSE, FALSE, 0);
  }

  gtk_box_pack_start(GTK_BOX(row), main_box, TRUE, TRUE, 0);

  if (badge_text && badge_text[0] != '\0') {
    GtkWidget *bdg = make_badge_tone(badge_text, badge_tone);
    gtk_widget_set_valign(bdg, GTK_ALIGN_CENTER);
    gtk_box_pack_end(GTK_BOX(row), bdg, FALSE, FALSE, 0);
  }
  return row;
}

inline GtkWidget *make_pagination(
    const char *info_text,
    bool can_prev,
    bool can_next,
    GtkWidget **out_prev_btn = nullptr,
    GtkWidget **out_next_btn = nullptr) {
  GtkWidget *bar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
  gtk_style_context_add_class(gtk_widget_get_style_context(bar), "nui-pagination");

  GtkWidget *info = gtk_label_new(info_text ? info_text : "");
  gtk_widget_set_halign(info, GTK_ALIGN_START);
  gtk_style_context_add_class(gtk_widget_get_style_context(info), "nui-pagination-info");
  gtk_box_pack_start(GTK_BOX(bar), info, TRUE, TRUE, 0);

  GtkWidget *prev = make_button("Prev", NUI_BTN_SECONDARY);
  gtk_widget_set_sensitive(prev, can_prev ? TRUE : FALSE);
  GtkWidget *next = make_button("Next", NUI_BTN_SECONDARY);
  gtk_widget_set_sensitive(next, can_next ? TRUE : FALSE);
  gtk_box_pack_end(GTK_BOX(bar), next, FALSE, FALSE, 0);
  gtk_box_pack_end(GTK_BOX(bar), prev, FALSE, FALSE, 0);

  if (out_prev_btn) *out_prev_btn = prev;
  if (out_next_btn) *out_next_btn = next;
  return bar;
}

inline GtkWidget *make_modal_panel(
    const char *title,
    GtkWidget *body,
    GtkWidget *footer = nullptr,
    bool danger = false) {
  GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
  GtkStyleContext *ctx = gtk_widget_get_style_context(card);
  gtk_style_context_add_class(ctx, "nui-modal");
  if (danger) gtk_style_context_add_class(ctx, "nui-modal-danger");

  GtkWidget *head = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
  gtk_style_context_add_class(gtk_widget_get_style_context(head), "nui-modal-head");
  GtkWidget *tlbl = gtk_label_new(title ? title : "");
  gtk_widget_set_halign(tlbl, GTK_ALIGN_START);
  gtk_style_context_add_class(gtk_widget_get_style_context(tlbl), "nui-card-title");
  gtk_box_pack_start(GTK_BOX(head), tlbl, TRUE, TRUE, 0);
  gtk_box_pack_start(GTK_BOX(card), head, FALSE, FALSE, 0);

  if (body) {
    GtkWidget *bwrap = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_style_context_add_class(gtk_widget_get_style_context(bwrap), "nui-modal-body");
    gtk_box_pack_start(GTK_BOX(bwrap), body, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(card), bwrap, TRUE, TRUE, 0);
  }

  if (footer) {
    GtkWidget *fwrap = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_style_context_add_class(gtk_widget_get_style_context(fwrap), "nui-modal-foot");
    gtk_box_pack_end(GTK_BOX(fwrap), footer, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(card), fwrap, FALSE, FALSE, 0);
  }
  return card;
}

inline bool confirm_dialog(
    GtkWindow *parent,
    const char *title,
    const char *message,
    const char *confirm_label = "Confirm",
    bool danger = false) {
  GtkWidget *dlg = gtk_dialog_new();
  gtk_window_set_title(GTK_WINDOW(dlg), (title && title[0] != '\0') ? title : "Confirm");
  if (parent) gtk_window_set_transient_for(GTK_WINDOW(dlg), parent);
  gtk_window_set_modal(GTK_WINDOW(dlg), TRUE);
  gtk_window_set_destroy_with_parent(GTK_WINDOW(dlg), TRUE);

  GtkWidget *cancel_btn = make_button("Cancel", NUI_BTN_SECONDARY);
  GtkWidget *ok_btn = make_button(
      (confirm_label && confirm_label[0] != '\0') ? confirm_label : "Confirm",
      danger ? NUI_BTN_DANGER : NUI_BTN_PRIMARY);
  gtk_dialog_add_action_widget(GTK_DIALOG(dlg), cancel_btn, GTK_RESPONSE_CANCEL);
  gtk_dialog_add_action_widget(GTK_DIALOG(dlg), ok_btn, GTK_RESPONSE_ACCEPT);
  gtk_dialog_set_default_response(GTK_DIALOG(dlg), danger ? GTK_RESPONSE_CANCEL : GTK_RESPONSE_ACCEPT);

  GtkWidget *area = gtk_dialog_get_content_area(GTK_DIALOG(dlg));
  gtk_container_set_border_width(GTK_CONTAINER(area), 12);
  GtkWidget *msg_box = make_alert(
      (title && title[0] != '\0') ? title : "Confirm",
      message ? message : "",
      danger ? NUI_TONE_ERR : NUI_TONE_NEUTRAL);
  gtk_box_pack_start(GTK_BOX(area), msg_box, TRUE, TRUE, 0);
  gtk_widget_show_all(dlg);
  const gint resp = gtk_dialog_run(GTK_DIALOG(dlg));
  gtk_widget_destroy(dlg);
  return resp == GTK_RESPONSE_ACCEPT;
}

inline GtkWidget *make_chip(
    const char *label,
    bool active = false,
    const char *count_text = nullptr) {
  std::string text = (label && label[0] != '\0') ? label : "";
  if (count_text && count_text[0] != '\0') {
    text += "  (";
    text += count_text;
    text += ")";
  }
  GtkWidget *btn = gtk_button_new_with_label(text.c_str());
  GtkStyleContext *ctx = gtk_widget_get_style_context(btn);
  gtk_style_context_add_class(ctx, "nui-chip");
  if (active) gtk_style_context_add_class(ctx, "nui-chip-active");
  return btn;
}

inline void set_chip_active(GtkWidget *chip, bool active) {
  if (!chip) return;
  GtkStyleContext *ctx = gtk_widget_get_style_context(chip);
  if (active) {
    gtk_style_context_add_class(ctx, "nui-chip-active");
  } else {
    gtk_style_context_remove_class(ctx, "nui-chip-active");
  }
}

inline void set_active_chip(GtkWidget *const *chips, size_t count, size_t active_idx) {
  if (!chips) return;
  for (size_t i = 0U; i < count; i++) {
    set_chip_active(chips[i], i == active_idx);
  }
}

inline GtkWidget *make_chip_group(
    const char *const *labels,
    size_t count,
    size_t active_idx = 0U,
    std::vector<GtkWidget *> *out_chips = nullptr) {
  GtkWidget *bar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
  gtk_style_context_add_class(gtk_widget_get_style_context(bar), "nui-chip-group");
  if (out_chips) out_chips->clear();
  for (size_t i = 0U; i < count; i++) {
    GtkWidget *chip = make_chip((labels && labels[i]) ? labels[i] : "", i == active_idx);
    gtk_box_pack_start(GTK_BOX(bar), chip, FALSE, FALSE, 0);
    if (out_chips) out_chips->push_back(chip);
  }
  return bar;
}

inline GtkWidget *make_status_dot(
    const char *label = nullptr,
    nui_tone_t tone = NUI_TONE_NEUTRAL) {
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
  GtkStyleContext *bctx = gtk_widget_get_style_context(box);
  gtk_style_context_add_class(bctx, "nui-status");
  std::string tcls = std::string("nui-status-") + tone_suffix(tone);
  gtk_style_context_add_class(bctx, tcls.c_str());

  GtkWidget *dot = gtk_drawing_area_new();
  gtk_widget_set_size_request(dot, 8, 8);
  gtk_widget_set_valign(dot, GTK_ALIGN_CENTER);
  gtk_style_context_add_class(gtk_widget_get_style_context(dot), "nui-status-dot");
  gtk_box_pack_start(GTK_BOX(box), dot, FALSE, FALSE, 0);

  if (label && label[0] != '\0') {
    GtkWidget *lbl = gtk_label_new(label);
    gtk_widget_set_valign(lbl, GTK_ALIGN_CENTER);
    gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "nui-status-label");
    gtk_box_pack_start(GTK_BOX(box), lbl, FALSE, FALSE, 0);
  }
  return box;
}

inline GtkWidget *make_accordion(
    const char *title,
    GtkWidget *child = nullptr,
    bool expanded = false) {
  GtkWidget *exp = gtk_expander_new(title ? title : "");
  gtk_style_context_add_class(gtk_widget_get_style_context(exp), "nui-accordion");
  gtk_expander_set_expanded(GTK_EXPANDER(exp), expanded ? TRUE : FALSE);
  if (child) {
    gtk_style_context_add_class(gtk_widget_get_style_context(child), "nui-accordion-panel");
    gtk_container_add(GTK_CONTAINER(exp), child);
  }
  return exp;
}

inline GtkWidget *make_skeleton_line(int height_px = 14, int width_px = -1) {
  GtkWidget *line = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
  GtkStyleContext *ctx = gtk_widget_get_style_context(line);
  gtk_style_context_add_class(ctx, "nui-skeleton");
  gtk_style_context_add_class(ctx, "nui-skeleton-line");
  const int h = height_px > 4 ? height_px : 4;
  gtk_widget_set_size_request(line, width_px > 0 ? width_px : -1, h);
  gtk_widget_set_hexpand(line, width_px > 0 ? FALSE : TRUE);
  return line;
}

inline GtkWidget *make_skeleton_card(size_t lines = 3U, int line_height_px = 14) {
  GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
  GtkStyleContext *ctx = gtk_widget_get_style_context(card);
  gtk_style_context_add_class(ctx, "nui-skeleton-card");
  gtk_style_context_add_class(ctx, "nui-skeleton-group");
  size_t count = lines > 0U ? lines : 1U;
  if (count > 12U) count = 12U;
  for (size_t i = 0U; i < count; ++i) {
    GtkWidget *line = make_skeleton_line(line_height_px, -1);
    if (count > 1U && i + 1U == count) {
      gtk_widget_set_margin_end(line, 48);
    }
    gtk_box_pack_start(GTK_BOX(card), line, FALSE, FALSE, 0);
  }
  return card;
}

struct BreadcrumbItem {
  const char *label = nullptr;
  bool current = false;
};

inline GtkWidget *make_breadcrumbs(const BreadcrumbItem *items, size_t count) {
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
  gtk_style_context_add_class(gtk_widget_get_style_context(box), "nui-breadcrumbs");
  if (!items || count == 0U) return box;
  for (size_t i = 0U; i < count; ++i) {
    if (i > 0U) {
      GtkWidget *sep = gtk_label_new("/");
      gtk_style_context_add_class(gtk_widget_get_style_context(sep), "nui-breadcrumbs-sep");
      gtk_box_pack_start(GTK_BOX(box), sep, FALSE, FALSE, 0);
    }
    const bool is_cur = items[i].current || (i + 1U == count);
    GtkWidget *lbl = gtk_label_new(items[i].label ? items[i].label : "");
    gtk_style_context_add_class(
        gtk_widget_get_style_context(lbl),
        is_cur ? "nui-breadcrumbs-current" : "nui-breadcrumbs-link");
    gtk_box_pack_start(GTK_BOX(box), lbl, FALSE, FALSE, 0);
  }
  return box;
}

enum StepState {
  STEP_PENDING = 0,
  STEP_ACTIVE = 1,
  STEP_DONE = 2
};

struct StepperItem {
  const char *label = nullptr;
  StepState state = STEP_PENDING;
};

inline GtkWidget *make_stepper(const StepperItem *items, size_t count) {
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
  gtk_style_context_add_class(gtk_widget_get_style_context(box), "nui-stepper");
  if (!items || count == 0U) return box;
  for (size_t i = 0U; i < count; ++i) {
    if (i > 0U) {
      GtkWidget *conn = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
      GtkStyleContext *cctx = gtk_widget_get_style_context(conn);
      gtk_style_context_add_class(cctx, "nui-stepper-connector");
      if (items[i - 1U].state == STEP_DONE) {
        gtk_style_context_add_class(cctx, "nui-stepper-connector-done");
      }
      gtk_widget_set_valign(conn, GTK_ALIGN_CENTER);
      gtk_widget_set_size_request(conn, 18, 2);
      gtk_box_pack_start(GTK_BOX(box), conn, FALSE, FALSE, 0);
    }
    GtkWidget *step = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    GtkStyleContext *sctx = gtk_widget_get_style_context(step);
    gtk_style_context_add_class(sctx, "nui-stepper-item");
    const char *state_cls = "nui-stepper-pending";
    if (items[i].state == STEP_DONE) {
      state_cls = "nui-stepper-done";
    } else if (items[i].state == STEP_ACTIVE) {
      state_cls = "nui-stepper-active";
    }
    gtk_style_context_add_class(sctx, state_cls);

    char num_buf[24];
    if (items[i].state == STEP_DONE) {
      std::snprintf(num_buf, sizeof(num_buf), "\xE2\x9C\x93");
    } else {
      std::snprintf(num_buf, sizeof(num_buf), "%lu", static_cast<unsigned long>(i + 1U));
    }
    GtkWidget *dot = gtk_label_new(num_buf);
    gtk_style_context_add_class(gtk_widget_get_style_context(dot), "nui-stepper-dot");
    gtk_label_set_xalign(GTK_LABEL(dot), 0.5f);
    gtk_widget_set_valign(dot, GTK_ALIGN_CENTER);
    gtk_widget_set_size_request(dot, 22, 22);
    gtk_box_pack_start(GTK_BOX(step), dot, FALSE, FALSE, 0);

    GtkWidget *lbl = gtk_label_new(items[i].label ? items[i].label : "");
    gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "nui-stepper-label");
    gtk_widget_set_valign(lbl, GTK_ALIGN_CENTER);
    gtk_box_pack_start(GTK_BOX(step), lbl, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(box), step, FALSE, FALSE, 0);
  }
  return box;
}

inline GtkWidget *make_spinner(const char *label = nullptr, int size_px = 16, bool spinning = true) {
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
  gtk_style_context_add_class(gtk_widget_get_style_context(box), "nui-spinner");
  const int sz = (size_px > 0) ? size_px : 16;
  GtkWidget *spin = gtk_spinner_new();
  gtk_style_context_add_class(gtk_widget_get_style_context(spin), "nui-spinner-ring");
  gtk_widget_set_size_request(spin, sz, sz);
  gtk_widget_set_valign(spin, GTK_ALIGN_CENTER);
  if (spinning) {
    gtk_spinner_start(GTK_SPINNER(spin));
  } else {
    gtk_spinner_stop(GTK_SPINNER(spin));
  }
  gtk_box_pack_start(GTK_BOX(box), spin, FALSE, FALSE, 0);
  if (label && label[0] != '\0') {
    GtkWidget *lbl = gtk_label_new(label);
    gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "nui-spinner-label");
    gtk_widget_set_valign(lbl, GTK_ALIGN_CENTER);
    gtk_box_pack_start(GTK_BOX(box), lbl, FALSE, FALSE, 0);
  }
  return box;
}

inline void set_tooltip(GtkWidget *widget, const char *text) {
  if (!widget) return;
  gtk_widget_set_tooltip_text(widget, (text && text[0] != '\0') ? text : nullptr);
}

inline GtkWidget *make_tooltip_hint(const char *label, const char *tooltip) {
  GtkWidget *lbl = gtk_label_new((label && label[0] != '\0') ? label : "?");
  GtkStyleContext *ctx = gtk_widget_get_style_context(lbl);
  gtk_style_context_add_class(ctx, "nui-tooltip-trigger");
  gtk_widget_set_valign(lbl, GTK_ALIGN_CENTER);
  set_tooltip(lbl, tooltip);
  return lbl;
}

inline GtkWidget *make_kbd(const char *key) {
  GtkWidget *lbl = gtk_label_new((key && key[0] != '\0') ? key : "");
  gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "nui-kbd");
  gtk_widget_set_valign(lbl, GTK_ALIGN_CENTER);
  return lbl;
}

inline GtkWidget *make_kbd_group(const char *const *keys, size_t count, const char *sep = "+") {
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 4);
  gtk_style_context_add_class(gtk_widget_get_style_context(box), "nui-kbd-group");
  if (!keys || count == 0U) return box;
  const char *separator = (sep && sep[0] != '\0') ? sep : "+";
  for (size_t i = 0U; i < count; ++i) {
    if (i > 0U) {
      GtkWidget *s = gtk_label_new(separator);
      gtk_style_context_add_class(gtk_widget_get_style_context(s), "nui-kbd-sep");
      gtk_box_pack_start(GTK_BOX(box), s, FALSE, FALSE, 0);
    }
    gtk_box_pack_start(GTK_BOX(box), make_kbd(keys[i]), FALSE, FALSE, 0);
  }
  return box;
}

inline void on_copy_btn_destroy(GtkWidget *btn, gpointer) {
  guint tid = GPOINTER_TO_UINT(g_object_get_data(G_OBJECT(btn), "nui-copy-timer"));
  if (tid != 0U) {
    g_source_remove(tid);
    g_object_set_data(G_OBJECT(btn), "nui-copy-timer", GUINT_TO_POINTER(0U));
  }
}

inline gboolean on_copy_btn_reset(gpointer data) {
  GtkWidget *btn = GTK_WIDGET(data);
  const char *lbl = static_cast<const char *>(g_object_get_data(G_OBJECT(btn), "nui-copy-label"));
  gtk_button_set_label(GTK_BUTTON(btn), (lbl && lbl[0] != '\0') ? lbl : "Copy");
  gtk_style_context_remove_class(gtk_widget_get_style_context(btn), "nui-copy-btn-copied");
  g_object_set_data(G_OBJECT(btn), "nui-copy-timer", GUINT_TO_POINTER(0U));
  return G_SOURCE_REMOVE;
}

inline void on_copy_btn_clicked(GtkButton *btn, gpointer) {
  if (!btn) return;
  const char *text = static_cast<const char *>(g_object_get_data(G_OBJECT(btn), "nui-copy-text"));
  const char *copied_lbl = static_cast<const char *>(g_object_get_data(G_OBJECT(btn), "nui-copy-copied-label"));
  GtkClipboard *cb = gtk_clipboard_get(GDK_SELECTION_CLIPBOARD);
  if (cb && text) {
    gtk_clipboard_set_text(cb, text, -1);
  }
  gtk_button_set_label(GTK_BUTTON(btn), (copied_lbl && copied_lbl[0] != '\0') ? copied_lbl : "Copied!");
  gtk_style_context_add_class(gtk_widget_get_style_context(GTK_WIDGET(btn)), "nui-copy-btn-copied");
  guint old_tid = GPOINTER_TO_UINT(g_object_get_data(G_OBJECT(btn), "nui-copy-timer"));
  if (old_tid != 0U) g_source_remove(old_tid);
  guint tid = g_timeout_add(1500U, on_copy_btn_reset, btn);
  g_object_set_data(G_OBJECT(btn), "nui-copy-timer", GUINT_TO_POINTER(tid));
}

inline GtkWidget *make_copy_button(
    const char *text_to_copy,
    const char *label = "Copy",
    const char *copied_label = "Copied!") {
  const char *lbl = (label && label[0] != '\0') ? label : "Copy";
  const char *clbl = (copied_label && copied_label[0] != '\0') ? copied_label : "Copied!";
  GtkWidget *btn = gtk_button_new_with_label(lbl);
  gtk_style_context_add_class(gtk_widget_get_style_context(btn), "nui-btn");
  gtk_style_context_add_class(gtk_widget_get_style_context(btn), "nui-copy-btn");
  g_object_set_data_full(G_OBJECT(btn), "nui-copy-text", g_strdup(text_to_copy ? text_to_copy : ""), g_free);
  g_object_set_data_full(G_OBJECT(btn), "nui-copy-label", g_strdup(lbl), g_free);
  g_object_set_data_full(G_OBJECT(btn), "nui-copy-copied-label", g_strdup(clbl), g_free);
  g_signal_connect(btn, "clicked", G_CALLBACK(on_copy_btn_clicked), nullptr);
  g_signal_connect(btn, "destroy", G_CALLBACK(on_copy_btn_destroy), nullptr);
  return btn;
}

inline GtkWidget *make_tag(
    const char *label,
    nui_tone_t tone = NUI_TONE_NEUTRAL,
    bool removable = false,
    GtkWidget **out_remove_btn = nullptr) {
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 4);
  GtkStyleContext *ctx = gtk_widget_get_style_context(box);
  gtk_style_context_add_class(ctx, "nui-tag");
  const std::string tcls = std::string("nui-tag-") + tone_suffix(tone);
  gtk_style_context_add_class(ctx, tcls.c_str());

  GtkWidget *lbl = gtk_label_new((label && label[0] != '\0') ? label : "");
  gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "nui-tag-label");
  gtk_box_pack_start(GTK_BOX(box), lbl, FALSE, FALSE, 0);

  if (removable) {
    GtkWidget *rm = gtk_button_new_with_label("\xC3\x97");
    gtk_button_set_relief(GTK_BUTTON(rm), GTK_RELIEF_NONE);
    gtk_style_context_add_class(gtk_widget_get_style_context(rm), "nui-tag-remove");
    gtk_box_pack_start(GTK_BOX(box), rm, FALSE, FALSE, 0);
    if (out_remove_btn) *out_remove_btn = rm;
  } else if (out_remove_btn) {
    *out_remove_btn = nullptr;
  }
  return box;
}

inline std::string avatar_initials_from_label(const char *label) {
  if (!label) return "?";
  std::string out;
  bool take_next = true;
  for (const unsigned char *p = reinterpret_cast<const unsigned char *>(label); *p != '\0'; ++p) {
    if (*p == ' ' || *p == '\t' || *p == '-' || *p == '_') {
      take_next = true;
      continue;
    }
    if (take_next && out.size() < 2U) {
      char c = static_cast<char>(*p);
      if (c >= 'a' && c <= 'z') c = static_cast<char>(c - ('a' - 'A'));
      out.push_back(c);
      take_next = false;
    }
  }
  if (out.empty()) return "?";
  return out;
}

inline GtkWidget *make_avatar(
    const char *label,
    nui_tone_t tone = NUI_TONE_NEUTRAL,
    int size_px = 32) {
  const int sz = (size_px >= 16) ? size_px : 32;
  const std::string initials = avatar_initials_from_label(label);
  GtkWidget *lbl = gtk_label_new(initials.c_str());
  gtk_widget_set_size_request(lbl, sz, sz);
  gtk_widget_set_halign(lbl, GTK_ALIGN_CENTER);
  gtk_widget_set_valign(lbl, GTK_ALIGN_CENTER);
  GtkStyleContext *ctx = gtk_widget_get_style_context(lbl);
  gtk_style_context_add_class(ctx, "nui-avatar");
  const std::string tcls = std::string("nui-avatar-") + tone_suffix(tone);
  gtk_style_context_add_class(ctx, tcls.c_str());
  if (label && label[0] != '\0') {
    gtk_widget_set_tooltip_text(lbl, label);
  }
  return lbl;
}

struct TimelineItem {
  const char *title = nullptr;
  const char *desc = nullptr;
  const char *meta = nullptr;
  nui_tone_t tone = NUI_TONE_NEUTRAL;
};

inline GtkWidget *make_timeline(
    const TimelineItem *items,
    size_t count) {
  GtkWidget *list = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
  gtk_style_context_add_class(gtk_widget_get_style_context(list), "nui-timeline");
  if (!items || count == 0U) {
    return list;
  }

  for (size_t i = 0U; i < count; ++i) {
    const TimelineItem &it = items[i];
    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_style_context_add_class(gtk_widget_get_style_context(row), "nui-timeline-item");

    GtkWidget *dot = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_widget_set_size_request(dot, 10, 10);
    gtk_widget_set_valign(dot, GTK_ALIGN_START);
    gtk_widget_set_margin_top(dot, 4);
    GtkStyleContext *dctx = gtk_widget_get_style_context(dot);
    gtk_style_context_add_class(dctx, "nui-timeline-dot");
    const std::string tcls = std::string("nui-timeline-dot-") + tone_suffix(it.tone);
    gtk_style_context_add_class(dctx, tcls.c_str());
    gtk_box_pack_start(GTK_BOX(row), dot, FALSE, FALSE, 0);

    GtkWidget *body = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
    gtk_style_context_add_class(gtk_widget_get_style_context(body), "nui-timeline-body");

    GtkWidget *tlbl = gtk_label_new((it.title && it.title[0] != '\0') ? it.title : "");
    gtk_widget_set_halign(tlbl, GTK_ALIGN_START);
    gtk_label_set_line_wrap(GTK_LABEL(tlbl), TRUE);
    gtk_style_context_add_class(gtk_widget_get_style_context(tlbl), "nui-timeline-title");
    gtk_box_pack_start(GTK_BOX(body), tlbl, FALSE, FALSE, 0);

    if (it.meta && it.meta[0] != '\0') {
      GtkWidget *mlbl = gtk_label_new(it.meta);
      gtk_widget_set_halign(mlbl, GTK_ALIGN_START);
      gtk_style_context_add_class(gtk_widget_get_style_context(mlbl), "nui-timeline-meta");
      gtk_box_pack_start(GTK_BOX(body), mlbl, FALSE, FALSE, 0);
    }

    if (it.desc && it.desc[0] != '\0') {
      GtkWidget *dlbl = gtk_label_new(it.desc);
      gtk_widget_set_halign(dlbl, GTK_ALIGN_START);
      gtk_label_set_line_wrap(GTK_LABEL(dlbl), TRUE);
      gtk_style_context_add_class(gtk_widget_get_style_context(dlbl), "nui-timeline-desc");
      gtk_box_pack_start(GTK_BOX(body), dlbl, FALSE, FALSE, 0);
    }

    gtk_box_pack_start(GTK_BOX(row), body, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(list), row, FALSE, FALSE, 0);
  }
  return list;
}

inline GtkWidget *make_callout(
    const char *title,
    const char *body,
    nui_tone_t tone = NUI_TONE_NEUTRAL) {
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
  GtkStyleContext *ctx = gtk_widget_get_style_context(box);
  gtk_style_context_add_class(ctx, "nui-callout");
  const std::string tcls = std::string("nui-callout-") + tone_suffix(tone);
  gtk_style_context_add_class(ctx, tcls.c_str());

  if (title && title[0] != '\0') {
    GtkWidget *tlbl = gtk_label_new(title);
    gtk_widget_set_halign(tlbl, GTK_ALIGN_START);
    gtk_label_set_line_wrap(GTK_LABEL(tlbl), TRUE);
    gtk_style_context_add_class(gtk_widget_get_style_context(tlbl), "nui-callout-title");
    gtk_box_pack_start(GTK_BOX(box), tlbl, FALSE, FALSE, 0);
  }

  if (body && body[0] != '\0') {
    GtkWidget *blbl = gtk_label_new(body);
    gtk_widget_set_halign(blbl, GTK_ALIGN_START);
    gtk_label_set_line_wrap(GTK_LABEL(blbl), TRUE);
    gtk_style_context_add_class(gtk_widget_get_style_context(blbl), "nui-callout-body");
    gtk_box_pack_start(GTK_BOX(box), blbl, FALSE, FALSE, 0);
  }
  return box;
}

inline GtkWidget *make_segmented(
    const char *const *labels,
    size_t count,
    int active_index = 0,
    std::vector<GtkWidget *> *out_buttons = nullptr,
    bool small = false) {
  GtkWidget *bar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 2);
  GtkStyleContext *bctx = gtk_widget_get_style_context(bar);
  gtk_style_context_add_class(bctx, "nui-segmented");
  if (small) {
    gtk_style_context_add_class(bctx, "nui-segmented-sm");
  }
  if (out_buttons) {
    out_buttons->clear();
  }
  if (!labels || count == 0U) {
    return bar;
  }
  for (size_t i = 0U; i < count; ++i) {
    GtkWidget *btn = gtk_button_new_with_label(labels[i] ? labels[i] : "");
    GtkStyleContext *ctx = gtk_widget_get_style_context(btn);
    gtk_style_context_add_class(ctx, "nui-segmented-item");
    if (static_cast<int>(i) == active_index) {
      gtk_style_context_add_class(ctx, "nui-segmented-active");
    }
    gtk_box_pack_start(GTK_BOX(bar), btn, FALSE, FALSE, 0);
    if (out_buttons) {
      out_buttons->push_back(btn);
    }
  }
  return bar;
}

inline void set_segmented_active(GtkWidget *const *buttons, size_t count, int active_index) {
  if (!buttons) return;
  for (size_t i = 0U; i < count; ++i) {
    if (!buttons[i]) continue;
    GtkStyleContext *ctx = gtk_widget_get_style_context(buttons[i]);
    if (static_cast<int>(i) == active_index) {
      gtk_style_context_add_class(ctx, "nui-segmented-active");
    } else {
      gtk_style_context_remove_class(ctx, "nui-segmented-active");
    }
  }
}

inline void set_dark_mode(GtkWidget *window, bool dark) {
  ::nui::set_dark_mode(window, dark);
}

inline bool open_url_safe(const char *url) {
  return ::nui::open_url_safe(url);
}

}  // namespace nui::gtk3

#endif  // !_WIN32
#endif  // NUI_GTK3_HPP
