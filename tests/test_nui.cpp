#include "nui_tokens.h"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <set>
#include <sstream>
#include <string>

#ifndef NUI_SOURCE_DIR
#define NUI_SOURCE_DIR "."
#endif

static int g_failures = 0;

#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);   \
      g_failures++;                                                          \
    }                                                                        \
  } while (0)

static std::string to_hex(const nui_rgb_t &c) {
  char buf[8];
  std::snprintf(buf, sizeof(buf), "#%02x%02x%02x", c.r, c.g, c.b);
  return std::string(buf);
}

static std::string read_file(const std::string &path) {
  std::ifstream ifs(path);
  if (!ifs) return "";
  std::ostringstream oss;
  oss << ifs.rdbuf();
  return oss.str();
}

static double srgb_channel_lum(uint8_t v) {
  double c = static_cast<double>(v) / 255.0;
  return (c <= 0.03928) ? (c / 12.92) : std::pow((c + 0.055) / 1.055, 2.4);
}

static double relative_luminance(const nui_rgb_t &c) {
  return 0.2126 * srgb_channel_lum(c.r) +
         0.7152 * srgb_channel_lum(c.g) +
         0.0722 * srgb_channel_lum(c.b);
}

static double contrast_ratio(const nui_rgb_t &a, const nui_rgb_t &b) {
  double l1 = relative_luminance(a);
  double l2 = relative_luminance(b);
  if (l1 < l2) std::swap(l1, l2);
  return (l1 + 0.05) / (l2 + 0.05);
}

static void check_contrast(
    const char *label,
    const nui_rgb_t &fg,
    const nui_rgb_t &bg,
    double min_ratio) {
  double ratio = contrast_ratio(fg, bg);
  if (ratio < min_ratio) {
    std::fprintf(stderr, "LOW CONTRAST %s: %.2f < %.2f (%s on %s)\n",
                 label, ratio, min_ratio, to_hex(fg).c_str(), to_hex(bg).c_str());
    g_failures++;
  } else {
    std::printf("  [OK] %-28s %.2f:1 (min %.1f:1)\n", label, ratio, min_ratio);
  }
}

static void check_palette_in_text(
    const nui_palette_rgb_t &p,
    const std::string &text,
    const char *label) {
  const std::string hexes[] = {
      to_hex(p.bg),
      to_hex(p.surface),
      to_hex(p.surface_muted),
      to_hex(p.border),
      to_hex(p.border_strong),
      to_hex(p.text),
      to_hex(p.text_muted),
      to_hex(p.primary),
      to_hex(p.primary_text),
      to_hex(p.accent_text),
      to_hex(p.stripe_navy),
      to_hex(p.stripe_red),
      to_hex(p.ok_bg),
      to_hex(p.ok_border),
      to_hex(p.ok_text),
      to_hex(p.err_bg),
      to_hex(p.err_border),
      to_hex(p.err_text),
      to_hex(p.warn_bg),
      to_hex(p.warn_border),
      to_hex(p.warn_text),
  };
  for (const auto &h : hexes) {
    if (text.find(h) == std::string::npos) {
      std::fprintf(stderr, "MISSING token %s in %s\n", h.c_str(), label);
      g_failures++;
    }
  }
}

int main() {
  const std::string root = NUI_SOURCE_DIR;
  const std::string colors_json = read_file(root + "/tokens/colors.json");
  const std::string css = read_file(root + "/css/nui.css");
  const std::string gtk_hdr = read_file(root + "/include/nui_theme_gtk3.hpp");
  const std::string gtk_comp = read_file(root + "/include/nui_gtk3.hpp");
  const std::string win_hdr = read_file(root + "/include/nui_theme_win32.hpp");
  const std::string win_comp = read_file(root + "/include/nui_win32.hpp");
  const std::string web_js = read_file(root + "/web/components.js");
  const std::string integ_doc = read_file(root + "/docs/integration.md");

  CHECK(!colors_json.empty());
  CHECK(!css.empty());
  CHECK(!gtk_hdr.empty());
  CHECK(!gtk_comp.empty());
  CHECK(!win_hdr.empty());
  CHECK(!win_comp.empty());
  CHECK(!web_js.empty());
  CHECK(!integ_doc.empty());

  const nui_palette_rgb_t light = nui_palette_light();
  const nui_palette_rgb_t dark = nui_palette_dark();

  CHECK(to_hex(light.stripe_navy) == NUI_STRIPE_NAVY_HEX);
  CHECK(to_hex(light.stripe_red) == NUI_STRIPE_RED_HEX);
  CHECK(to_hex(dark.stripe_navy) == NUI_STRIPE_NAVY_HEX);
  CHECK(to_hex(dark.stripe_red) == NUI_STRIPE_RED_HEX);

  check_palette_in_text(light, colors_json, "tokens/colors.json (light)");
  check_palette_in_text(dark, colors_json, "tokens/colors.json (dark)");
  check_palette_in_text(light, css, "css/nui.css (light)");
  check_palette_in_text(dark, css, "css/nui.css (dark)");
  check_palette_in_text(light, gtk_hdr, "include/nui_theme_gtk3.hpp (light)");
  check_palette_in_text(dark, gtk_hdr, "include/nui_theme_gtk3.hpp (dark)");

  /* Strict Light/Dark block slicing in css/nui.css and exact CSS var parity */
  const size_t root_pos = css.find(":root {");
  const size_t dark_pos = css.find("[data-theme=\"dark\"]");
  CHECK(root_pos != std::string::npos && dark_pos != std::string::npos && root_pos < dark_pos);
  if (root_pos != std::string::npos && dark_pos != std::string::npos && root_pos < dark_pos) {
    const std::string css_light_block = css.substr(root_pos, dark_pos - root_pos);
    const std::string css_dark_block = css.substr(dark_pos);
    CHECK(css_light_block.find("--nui-bg: " + to_hex(light.bg) + ";") != std::string::npos);
    CHECK(css_light_block.find("--nui-surface: " + to_hex(light.surface) + ";") != std::string::npos);
    CHECK(css_light_block.find("--nui-primary: " + to_hex(light.primary) + ";") != std::string::npos);
    CHECK(css_light_block.find("--nui-text: " + to_hex(light.text) + ";") != std::string::npos);
    CHECK(css_light_block.find("--nui-ok-text: " + to_hex(light.ok_text) + ";") != std::string::npos);
    CHECK(css_light_block.find("--nui-err-text: " + to_hex(light.err_text) + ";") != std::string::npos);
    CHECK(css_light_block.find("--nui-warn-text: " + to_hex(light.warn_text) + ";") != std::string::npos);

    CHECK(css_dark_block.find("--nui-bg: " + to_hex(dark.bg) + ";") != std::string::npos);
    CHECK(css_dark_block.find("--nui-surface: " + to_hex(dark.surface) + ";") != std::string::npos);
    CHECK(css_dark_block.find("--nui-primary: " + to_hex(dark.primary) + ";") != std::string::npos);
    CHECK(css_dark_block.find("--nui-text: " + to_hex(dark.text) + ";") != std::string::npos);
    CHECK(css_dark_block.find("--nui-ok-text: " + to_hex(dark.ok_text) + ";") != std::string::npos);
    CHECK(css_dark_block.find("--nui-err-text: " + to_hex(dark.err_text) + ";") != std::string::npos);
    CHECK(css_dark_block.find("--nui-warn-text: " + to_hex(dark.warn_text) + ";") != std::string::npos);
  }

  /* Shared utility class parity across Web CSS and GTK3 */
  const char *shared_classes[] = {
      ".nui-card",
      ".nui-btn",
      ".nui-btn-primary",
      ".nui-badge-ok",
      ".nui-badge-warn",
      ".nui-badge-err",
      ".nui-surface-muted",
      ".nui-text-muted",
      ".nui-accent-text",
  };
  for (const char *cls : shared_classes) {
    CHECK(css.find(cls) != std::string::npos);
    CHECK(gtk_hdr.find(cls) != std::string::npos);
    CHECK(gtk_hdr.find(std::string("window.nui-dark ") + cls) != std::string::npos);
  }
  CHECK(gtk_hdr.find("set_dark_mode") != std::string::npos);
  CHECK(win_hdr.find("ok_bg") != std::string::npos);
  CHECK(win_hdr.find("err_bg") != std::string::npos);
  CHECK(win_hdr.find("nui_tokens.h") != std::string::npos);
  CHECK(gtk_comp.find("make_header") != std::string::npos);
  CHECK(gtk_comp.find("make_kpi_card") != std::string::npos);
  CHECK(gtk_comp.find("make_secondary_button") != std::string::npos);
  CHECK(gtk_comp.find("make_progress_bar") != std::string::npos);
  CHECK(gtk_comp.find("set_progress_bar") != std::string::npos);
  CHECK(gtk_comp.find("make_kv_item") != std::string::npos);
  CHECK(gtk_comp.find("make_kv_grid") != std::string::npos);
  CHECK(gtk_comp.find("register_disk_fonts") != std::string::npos);
  CHECK(win_comp.find("struct Win32Theme") != std::string::npos);
  CHECK(win_comp.find("draw_header") != std::string::npos);
  CHECK(win_comp.find("draw_card") != std::string::npos);
  CHECK(win_comp.find("draw_kpi_card") != std::string::npos);
  CHECK(win_comp.find("draw_progress_bar") != std::string::npos);
  CHECK(win_comp.find("draw_kv_item") != std::string::npos);
  CHECK(win_comp.find("draw_badge") != std::string::npos);
  CHECK(win_comp.find("copy_utf8_to_clipboard") != std::string::npos);
  CHECK(gtk_hdr.find("nui_is_safe_http_url") != std::string::npos);
  CHECK(win_comp.find("nui_is_safe_http_url") != std::string::npos);
  CHECK(nui_is_safe_http_url("http://127.0.0.1:8787/#traces"));
  CHECK(nui_is_safe_http_url("https://github.com/N2FlowJS/nui"));
  CHECK(!nui_is_safe_http_url("file:///tmp/x"));
  CHECK(!nui_is_safe_http_url("javascript:alert(1)"));
  CHECK(!nui_is_safe_http_url("https://example.com/a\nb"));
  CHECK(web_js.find("initTheme") != std::string::npos);
  CHECK(web_js.find("createStripe") != std::string::npos);
  CHECK(web_js.find("createBadge") != std::string::npos);
  CHECK(web_js.find("createCard") != std::string::npos);
  CHECK(web_js.find("createKpiCard") != std::string::npos);
  CHECK(web_js.find("createProgressBar") != std::string::npos);
  CHECK(web_js.find("createKvGrid") != std::string::npos);
  CHECK(gtk_comp.find("make_badge_tone") != std::string::npos);
  CHECK(gtk_comp.find("make_neutral_badge") != std::string::npos);
  CHECK(gtk_comp.find("make_warn_badge") != std::string::npos);
  CHECK(gtk_comp.find("make_toast") != std::string::npos);
  CHECK(gtk_comp.find("make_empty_state") != std::string::npos);
  CHECK(gtk_comp.find(".nui-badge-neutral") != std::string::npos);
  CHECK(gtk_comp.find(".nui-toast-ok") != std::string::npos);
  CHECK(gtk_comp.find(".nui-toast-warn") != std::string::npos);
  CHECK(gtk_comp.find(".nui-toast-err") != std::string::npos);
  CHECK(gtk_comp.find(".nui-toast-neutral") != std::string::npos);
  CHECK(css.find(".nui-badge-warn") != std::string::npos);
  CHECK(css.find(".nui-toast-warn") != std::string::npos);
  CHECK(css.find(".nui-alert-warn") != std::string::npos);
  CHECK(gtk_comp.find(".nui-alert-warn") != std::string::npos);
  CHECK(win_hdr.find("warn_bg") != std::string::npos);
  CHECK(gtk_comp.find(".nui-empty") != std::string::npos);
  CHECK(gtk_comp.find(".nui-empty-title") != std::string::npos);
  CHECK(gtk_comp.find(".nui-empty-desc") != std::string::npos);
  CHECK(win_comp.find("draw_badge_tone") != std::string::npos);
  CHECK(win_comp.find("draw_toast") != std::string::npos);
  CHECK(win_comp.find("draw_empty_state") != std::string::npos);
  CHECK(web_js.find("createBadgeTone") != std::string::npos);
  CHECK(web_js.find("createToast") != std::string::npos);
  CHECK(web_js.find("createEmptyState") != std::string::npos);
  CHECK(css.find(".nui-empty") != std::string::npos);
  CHECK(css.find(".nui-empty-title") != std::string::npos);
  CHECK(css.find(".nui-empty-desc") != std::string::npos);
  CHECK(css.find(".nui-empty-actions") != std::string::npos);
  CHECK(css.find(".nui-field") != std::string::npos);
  CHECK(css.find(".nui-label") != std::string::npos);
  CHECK(css.find(".nui-input") != std::string::npos);
  CHECK(css.find(".nui-select") != std::string::npos);
  CHECK(css.find(".nui-textarea") != std::string::npos);
  CHECK(css.find(".nui-field-error") != std::string::npos);
  CHECK(gtk_comp.find("make_input") != std::string::npos);
  CHECK(gtk_comp.find("make_field") != std::string::npos);
  CHECK(gtk_comp.find("make_select") != std::string::npos);
  CHECK(gtk_comp.find("entry.nui-input") != std::string::npos);
  CHECK(gtk_comp.find("combobox.nui-select button") != std::string::npos);
  CHECK(win_comp.find("draw_input_box") != std::string::npos);
  CHECK(win_comp.find("draw_select_box") != std::string::npos);
  CHECK(web_js.find("createInput") != std::string::npos);
  CHECK(web_js.find("createField") != std::string::npos);
  CHECK(web_js.find("createSelect") != std::string::npos);
  CHECK(css.find(".nui-code-block") != std::string::npos);
  CHECK(css.find(".nui-code-head") != std::string::npos);
  CHECK(css.find(".nui-code-title") != std::string::npos);
  CHECK(css.find(".nui-code-pre") != std::string::npos);
  CHECK(gtk_comp.find("make_code_block") != std::string::npos);
  CHECK(gtk_comp.find("textview.nui-code-pre") != std::string::npos);
  CHECK(win_comp.find("draw_code_block") != std::string::npos);
  CHECK(web_js.find("createCodeBlock") != std::string::npos);
  CHECK(css.find(".nui-alert") != std::string::npos);
  CHECK(css.find(".nui-alert-ok") != std::string::npos);
  CHECK(css.find(".nui-alert-err") != std::string::npos);
  CHECK(css.find(".nui-alert-neutral") != std::string::npos);
  CHECK(css.find(".nui-alert-head") != std::string::npos);
  CHECK(css.find(".nui-alert-title") != std::string::npos);
  CHECK(css.find(".nui-alert-desc") != std::string::npos);
  CHECK(css.find(".nui-alert-actions") != std::string::npos);
  CHECK(gtk_comp.find("make_alert") != std::string::npos);
  CHECK(win_comp.find("draw_alert") != std::string::npos);
  CHECK(web_js.find("createAlert") != std::string::npos);
  CHECK(css.find(".nui-tabs") != std::string::npos);
  CHECK(css.find(".nui-tab") != std::string::npos);
  CHECK(css.find(".nui-tab-active") != std::string::npos);
  CHECK(css.find(".nui-tab-badge") != std::string::npos);
  CHECK(css.find(".nui-tab:focus-visible") != std::string::npos);
  CHECK(gtk_comp.find(".nui-tabs") != std::string::npos);
  CHECK(gtk_comp.find(".nui-tab") != std::string::npos);
  CHECK(gtk_comp.find(".nui-tab-active") != std::string::npos);
  CHECK(gtk_comp.find(".nui-tab-badge") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-tabs") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-tab-active") != std::string::npos);
  CHECK(gtk_comp.find("make_tab_button") != std::string::npos);
  CHECK(gtk_comp.find("make_tabs") != std::string::npos);
  CHECK(gtk_comp.find("set_active_tab") != std::string::npos);
  CHECK(win_comp.find("draw_tab_item") != std::string::npos);
  CHECK(win_comp.find("draw_tab_strip") != std::string::npos);
  CHECK(web_js.find("createTabs") != std::string::npos);
  CHECK(css.find(".nui-check") != std::string::npos);
  CHECK(css.find(".nui-check-input") != std::string::npos);
  CHECK(css.find(".nui-check-body") != std::string::npos);
  CHECK(css.find(".nui-check-label") != std::string::npos);
  CHECK(css.find(".nui-check-desc") != std::string::npos);
  CHECK(gtk_comp.find("checkbutton.nui-check") != std::string::npos);
  CHECK(gtk_comp.find("make_checkbox") != std::string::npos);
  CHECK(gtk_comp.find("scrolledwindow.nui-textarea-wrap") != std::string::npos);
  CHECK(gtk_comp.find("textview.nui-textarea") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark scrolledwindow.nui-textarea-wrap") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark textview.nui-textarea") != std::string::npos);
  CHECK(gtk_comp.find("make_textarea") != std::string::npos);
  CHECK(gtk_comp.find("get_textarea_text") != std::string::npos);
  CHECK(win_comp.find("draw_checkbox") != std::string::npos);
  CHECK(win_comp.find("draw_textarea_box") != std::string::npos);
  CHECK(win_comp.find("draw_button") != std::string::npos);
  CHECK(win_comp.find("draw_table_row") != std::string::npos);
  CHECK(win_comp.find("draw_divider") != std::string::npos);
  CHECK(win_comp.find("draw_toolbar") != std::string::npos);
  CHECK(win_comp.find("draw_list_item") != std::string::npos);
  CHECK(win_comp.find("draw_pagination") != std::string::npos);
  CHECK(css.find(".nui-btn-secondary") != std::string::npos);
  CHECK(css.find(".nui-btn-danger") != std::string::npos);
  CHECK(css.find(".nui-btn:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-btn:disabled") != std::string::npos);
  CHECK(css.find(".nui-table-wrap") != std::string::npos);
  CHECK(css.find(".nui-table") != std::string::npos);
  CHECK(css.find(".nui-table-row-selected") != std::string::npos);
  CHECK(css.find(".nui-table-empty") != std::string::npos);
  CHECK(css.find(".nui-divider") != std::string::npos);
  CHECK(css.find(".nui-divider-label") != std::string::npos);
  CHECK(css.find(".nui-toolbar") != std::string::npos);
  CHECK(css.find(".nui-toolbar-group") != std::string::npos);
  CHECK(css.find(".nui-list-item") != std::string::npos);
  CHECK(css.find(".nui-list-item-selected") != std::string::npos);
  CHECK(css.find(".nui-list-item-title") != std::string::npos);
  CHECK(css.find(".nui-list-item-sub") != std::string::npos);
  CHECK(css.find(".nui-pagination") != std::string::npos);
  CHECK(css.find(".nui-pagination-info") != std::string::npos);
  CHECK(css.find(".nui-pagination-actions") != std::string::npos);
  CHECK(gtk_comp.find(".nui-table-wrap") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-table-wrap") != std::string::npos);
  CHECK(gtk_comp.find(".nui-divider") != std::string::npos);
  CHECK(gtk_comp.find(".nui-toolbar") != std::string::npos);
  CHECK(gtk_comp.find(".nui-list-item") != std::string::npos);
  CHECK(gtk_comp.find(".nui-pagination") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-divider") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-toolbar") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-list-item") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-pagination") != std::string::npos);
  CHECK(gtk_comp.find("make_divider") != std::string::npos);
  CHECK(gtk_comp.find("make_toolbar") != std::string::npos);
  CHECK(gtk_comp.find("make_list_item") != std::string::npos);
  CHECK(gtk_comp.find("make_pagination") != std::string::npos);
  CHECK(gtk_comp.find("make_table_row") != std::string::npos);
  CHECK(gtk_comp.find("make_table") != std::string::npos);
  CHECK(gtk_comp.find("button.nui-btn-danger") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark button.nui-btn-danger") != std::string::npos);
  CHECK(gtk_comp.find("make_danger_button") != std::string::npos);
  CHECK(gtk_comp.find("make_button") != std::string::npos);
  CHECK(web_js.find("createButton") != std::string::npos);
  CHECK(web_js.find("createTable") != std::string::npos);
  CHECK(web_js.find("createDivider") != std::string::npos);
  CHECK(web_js.find("createToolbar") != std::string::npos);
  CHECK(web_js.find("createListItem") != std::string::npos);
  CHECK(web_js.find("createPagination") != std::string::npos);
  CHECK(web_js.find("createCheckbox") != std::string::npos);
  CHECK(web_js.find("createTextarea") != std::string::npos);
  CHECK(css.find(".nui-kv-grid") != std::string::npos);
  CHECK(css.find(".nui-kv-item") != std::string::npos);
  CHECK(css.find(".nui-progress-track") != std::string::npos);
  CHECK(css.find(".nui-progress-fill") != std::string::npos);
  CHECK(css.find(".nui-chip-group") != std::string::npos);
  CHECK(css.find(".nui-chip") != std::string::npos);
  CHECK(css.find(".nui-chip-active") != std::string::npos);
  CHECK(css.find(".nui-chip-count") != std::string::npos);
  CHECK(gtk_comp.find("button.nui-chip") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark button.nui-chip") != std::string::npos);
  CHECK(gtk_comp.find("make_chip") != std::string::npos);
  CHECK(gtk_comp.find("make_chip_group") != std::string::npos);
  CHECK(win_comp.find("draw_chip") != std::string::npos);
  CHECK(web_js.find("createChip") != std::string::npos);
  CHECK(web_js.find("createChipGroup") != std::string::npos);
  CHECK(css.find(".nui-switch") != std::string::npos);
  CHECK(css.find(".nui-switch-btn") != std::string::npos);
  CHECK(css.find(".nui-switch-checked") != std::string::npos);
  CHECK(css.find(".nui-switch-thumb") != std::string::npos);
  CHECK(css.find(".nui-switch-label") != std::string::npos);
  CHECK(gtk_comp.find("switch.nui-switch") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark switch.nui-switch") != std::string::npos);
  CHECK(gtk_comp.find("make_switch") != std::string::npos);
  CHECK(win_comp.find("draw_switch") != std::string::npos);
  CHECK(web_js.find("createSwitch") != std::string::npos);
  CHECK(css.find(".nui-status") != std::string::npos);
  CHECK(css.find(".nui-status-dot") != std::string::npos);
  CHECK(css.find(".nui-status-ok") != std::string::npos);
  CHECK(css.find(".nui-status-warn") != std::string::npos);
  CHECK(css.find(".nui-status-err") != std::string::npos);
  CHECK(css.find(".nui-status-neutral") != std::string::npos);
  CHECK(css.find(".nui-status-label") != std::string::npos);
  CHECK(gtk_comp.find(".nui-status-dot") != std::string::npos);
  CHECK(gtk_comp.find("make_status_dot") != std::string::npos);
  CHECK(win_comp.find("draw_status_dot") != std::string::npos);
  CHECK(web_js.find("createStatusDot") != std::string::npos);
  CHECK(css.find(".nui-accordion") != std::string::npos);
  CHECK(css.find(".nui-accordion-btn") != std::string::npos);
  CHECK(css.find(".nui-accordion-chevron") != std::string::npos);
  CHECK(css.find(".nui-accordion-panel") != std::string::npos);
  CHECK(gtk_comp.find("expander.nui-accordion") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark expander.nui-accordion") != std::string::npos);
  CHECK(gtk_comp.find("make_accordion") != std::string::npos);
  CHECK(win_comp.find("draw_accordion_header") != std::string::npos);
  CHECK(web_js.find("createAccordion") != std::string::npos);
  CHECK(css.find(".nui-skeleton") != std::string::npos);
  CHECK(css.find(".nui-skeleton-group") != std::string::npos);
  CHECK(css.find(".nui-skeleton-line") != std::string::npos);
  CHECK(css.find(".nui-skeleton-circle") != std::string::npos);
  CHECK(css.find(".nui-skeleton-card") != std::string::npos);
  CHECK(css.find(".nui-skeleton-animated") != std::string::npos);
  CHECK(css.find("@media (prefers-reduced-motion: reduce)") != std::string::npos);
  {
    const auto rm_pos = css.find("@media (prefers-reduced-motion: reduce)");
    CHECK(rm_pos != std::string::npos);
    const std::string rm_block = rm_pos == std::string::npos ? "" : css.substr(rm_pos, 480);
    CHECK(rm_block.find(".nui-progress-fill") != std::string::npos);
    CHECK(rm_block.find(".nui-bar-fill") != std::string::npos);
    CHECK(rm_block.find(".nui-chip") != std::string::npos);
    CHECK(rm_block.find(".nui-switch-btn") != std::string::npos);
    CHECK(rm_block.find(".nui-switch-thumb") != std::string::npos);
    CHECK(rm_block.find(".nui-tooltip-bubble") != std::string::npos);
    CHECK(rm_block.find(".nui-copy-btn") != std::string::npos);
    CHECK(rm_block.find(".nui-segmented-item") != std::string::npos);
    CHECK(rm_block.find(".nui-skeleton-animated") != std::string::npos);
    CHECK(rm_block.find(".nui-spinner-ring") != std::string::npos);
  }
  CHECK(css.find(".nui-btn:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-tab:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-json-nested-sum:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-search-clear:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-check-input:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-list-item-clickable:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-chip:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-switch-btn:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-accordion-btn:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-breadcrumbs-link:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-tooltip-trigger:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-copy-btn:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-tag-remove:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-segmented-item:focus-visible") != std::string::npos);
  CHECK(gtk_comp.find(".nui-skeleton") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-skeleton") != std::string::npos);
  CHECK(gtk_comp.find("make_skeleton_line") != std::string::npos);
  CHECK(gtk_comp.find("make_skeleton_card") != std::string::npos);
  CHECK(win_comp.find("draw_skeleton_block") != std::string::npos);
  CHECK(win_comp.find("draw_skeleton_lines") != std::string::npos);
  CHECK(web_js.find("createSkeleton") != std::string::npos);
  CHECK(css.find(".nui-breadcrumbs") != std::string::npos);
  CHECK(css.find(".nui-breadcrumbs-list") != std::string::npos);
  CHECK(css.find(".nui-breadcrumbs-item") != std::string::npos);
  CHECK(css.find(".nui-breadcrumbs-sep") != std::string::npos);
  CHECK(css.find(".nui-breadcrumbs-link") != std::string::npos);
  CHECK(css.find(".nui-breadcrumbs-current") != std::string::npos);
  CHECK(gtk_comp.find(".nui-breadcrumbs") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-breadcrumbs-link") != std::string::npos);
  CHECK(gtk_comp.find("make_breadcrumbs") != std::string::npos);
  CHECK(win_comp.find("draw_breadcrumbs") != std::string::npos);
  CHECK(web_js.find("createBreadcrumbs") != std::string::npos);
  CHECK(css.find(".nui-stepper") != std::string::npos);
  CHECK(css.find(".nui-stepper-item") != std::string::npos);
  CHECK(css.find(".nui-stepper-dot") != std::string::npos);
  CHECK(css.find(".nui-stepper-label") != std::string::npos);
  CHECK(css.find(".nui-stepper-done") != std::string::npos);
  CHECK(css.find(".nui-stepper-active") != std::string::npos);
  CHECK(css.find(".nui-stepper-pending") != std::string::npos);
  CHECK(css.find(".nui-stepper-connector") != std::string::npos);
  CHECK(css.find(".nui-stepper-connector-done") != std::string::npos);
  CHECK(gtk_comp.find(".nui-stepper") != std::string::npos);
  CHECK(gtk_comp.find(".nui-stepper-item") != std::string::npos);
  CHECK(gtk_comp.find(".nui-stepper-dot") != std::string::npos);
  CHECK(gtk_comp.find(".nui-stepper-label") != std::string::npos);
  CHECK(gtk_comp.find(".nui-stepper-done") != std::string::npos);
  CHECK(gtk_comp.find(".nui-stepper-active") != std::string::npos);
  CHECK(gtk_comp.find(".nui-stepper-pending") != std::string::npos);
  CHECK(gtk_comp.find(".nui-stepper-connector") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-stepper-dot") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-stepper-active .nui-stepper-dot") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-stepper-done .nui-stepper-dot") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-stepper-connector-done") != std::string::npos);
  CHECK(gtk_comp.find("struct StepperItem") != std::string::npos);
  CHECK(gtk_comp.find("enum StepState") != std::string::npos);
  CHECK(gtk_comp.find("make_stepper") != std::string::npos);
  CHECK(win_comp.find("draw_stepper") != std::string::npos);
  CHECK(win_comp.find("enum StepState") != std::string::npos);
  CHECK(win_comp.find("theme.palette") != std::string::npos);
  CHECK(web_js.find("createStepper") != std::string::npos);
  CHECK(css.find(".nui-spinner") != std::string::npos);
  CHECK(css.find(".nui-spinner-ring") != std::string::npos);
  CHECK(css.find(".nui-spinner-sm") != std::string::npos);
  CHECK(css.find(".nui-spinner-md") != std::string::npos);
  CHECK(css.find(".nui-spinner-lg") != std::string::npos);
  CHECK(css.find(".nui-spinner-paused") != std::string::npos);
  CHECK(css.find(".nui-spinner-label") != std::string::npos);
  CHECK(css.find("@keyframes nui-spin") != std::string::npos);
  CHECK(gtk_comp.find(".nui-spinner") != std::string::npos);
  CHECK(gtk_comp.find(".nui-spinner-ring") != std::string::npos);
  CHECK(gtk_comp.find(".nui-spinner-label") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-spinner") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-spinner-ring") != std::string::npos);
  CHECK(gtk_comp.find("make_spinner") != std::string::npos);
  CHECK(win_comp.find("draw_spinner") != std::string::npos);
  CHECK(web_js.find("createSpinner") != std::string::npos);
  CHECK(css.find(".nui-tooltip") != std::string::npos);
  CHECK(css.find(".nui-tooltip-trigger") != std::string::npos);
  CHECK(css.find(".nui-tooltip-bubble") != std::string::npos);
  CHECK(css.find(".nui-tooltip-top") != std::string::npos);
  CHECK(css.find(".nui-tooltip-bottom") != std::string::npos);
  CHECK(css.find(".nui-tooltip-left") != std::string::npos);
  CHECK(css.find(".nui-tooltip-right") != std::string::npos);
  CHECK(gtk_comp.find(".nui-tooltip") != std::string::npos);
  CHECK(gtk_comp.find(".nui-tooltip-trigger") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-tooltip") != std::string::npos);
  CHECK(gtk_comp.find("set_tooltip") != std::string::npos);
  CHECK(gtk_comp.find("make_tooltip_hint") != std::string::npos);
  CHECK(win_comp.find("enum TooltipPlacement") != std::string::npos);
  CHECK(win_comp.find("draw_tooltip") != std::string::npos);
  CHECK(web_js.find("createTooltip") != std::string::npos);
  CHECK(css.find(".nui-kbd-group") != std::string::npos);
  CHECK(css.find(".nui-kbd-sep") != std::string::npos);
  CHECK(css.find(".nui-kbd") != std::string::npos);
  CHECK(css.find(".nui-kbd-sm") != std::string::npos);
  CHECK(gtk_comp.find(".nui-kbd") != std::string::npos);
  CHECK(gtk_comp.find(".nui-kbd-sep") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-kbd") != std::string::npos);
  CHECK(gtk_comp.find("make_kbd") != std::string::npos);
  CHECK(gtk_comp.find("make_kbd_group") != std::string::npos);
  CHECK(win_comp.find("draw_kbd") != std::string::npos);
  CHECK(web_js.find("createKbd") != std::string::npos);
  CHECK(css.find(".nui-copy-btn") != std::string::npos);
  CHECK(css.find(".nui-copy-btn-sm") != std::string::npos);
  CHECK(css.find(".nui-copy-btn-copied") != std::string::npos);
  CHECK(gtk_comp.find("button.nui-copy-btn") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark button.nui-copy-btn.nui-copy-btn-copied") != std::string::npos);
  CHECK(gtk_comp.find("make_copy_button") != std::string::npos);
  CHECK(win_comp.find("draw_copy_button") != std::string::npos);
  CHECK(web_js.find("createCopyButton") != std::string::npos);
  CHECK(css.find(".nui-tag-ok") != std::string::npos);
  CHECK(css.find(".nui-tag-warn") != std::string::npos);
  CHECK(css.find(".nui-tag-err") != std::string::npos);
  CHECK(css.find(".nui-tag-neutral") != std::string::npos);
  CHECK(css.find(".nui-tag-label") != std::string::npos);
  CHECK(css.find(".nui-tag-remove") != std::string::npos);
  CHECK(gtk_comp.find(".nui-tag-warn") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-tag-ok") != std::string::npos);
  CHECK(gtk_comp.find("make_tag") != std::string::npos);
  CHECK(win_comp.find("draw_tag") != std::string::npos);
  CHECK(web_js.find("createTag") != std::string::npos);
  CHECK(css.find(".nui-avatar") != std::string::npos);
  CHECK(css.find(".nui-avatar-sm") != std::string::npos);
  CHECK(css.find(".nui-avatar-md") != std::string::npos);
  CHECK(css.find(".nui-avatar-lg") != std::string::npos);
  CHECK(css.find(".nui-avatar-ok") != std::string::npos);
  CHECK(css.find(".nui-avatar-warn") != std::string::npos);
  CHECK(css.find(".nui-avatar-err") != std::string::npos);
  CHECK(css.find(".nui-avatar-neutral") != std::string::npos);
  CHECK(css.find(".nui-avatar-initials") != std::string::npos);
  CHECK(gtk_comp.find(".nui-avatar-ok") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-avatar-warn") != std::string::npos);
  CHECK(gtk_comp.find("make_avatar") != std::string::npos);
  CHECK(win_comp.find("draw_avatar") != std::string::npos);
  CHECK(web_js.find("createAvatar") != std::string::npos);
  CHECK(css.find(".nui-timeline") != std::string::npos);
  CHECK(css.find(".nui-timeline-item") != std::string::npos);
  CHECK(css.find(".nui-timeline-dot") != std::string::npos);
  CHECK(css.find(".nui-timeline-dot-ok") != std::string::npos);
  CHECK(css.find(".nui-timeline-dot-warn") != std::string::npos);
  CHECK(css.find(".nui-timeline-dot-err") != std::string::npos);
  CHECK(css.find(".nui-timeline-dot-neutral") != std::string::npos);
  CHECK(css.find(".nui-timeline-body") != std::string::npos);
  CHECK(css.find(".nui-timeline-title") != std::string::npos);
  CHECK(css.find(".nui-timeline-meta") != std::string::npos);
  CHECK(css.find(".nui-timeline-desc") != std::string::npos);
  CHECK(gtk_comp.find(".nui-timeline-dot-ok") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-timeline-title") != std::string::npos);
  CHECK(gtk_comp.find("struct TimelineItem") != std::string::npos);
  CHECK(gtk_comp.find("make_timeline") != std::string::npos);
  CHECK(win_comp.find("struct TimelineItem") != std::string::npos);
  CHECK(win_comp.find("draw_timeline") != std::string::npos);
  CHECK(web_js.find("createTimeline") != std::string::npos);
  CHECK(css.find(".nui-callout") != std::string::npos);
  CHECK(css.find(".nui-callout-ok") != std::string::npos);
  CHECK(css.find(".nui-callout-warn") != std::string::npos);
  CHECK(css.find(".nui-callout-err") != std::string::npos);
  CHECK(css.find(".nui-callout-neutral") != std::string::npos);
  CHECK(css.find(".nui-callout-title") != std::string::npos);
  CHECK(css.find(".nui-callout-body") != std::string::npos);
  CHECK(gtk_comp.find(".nui-callout-ok") != std::string::npos);
  CHECK(gtk_comp.find(".nui-callout-warn") != std::string::npos);
  CHECK(gtk_comp.find(".nui-callout-err") != std::string::npos);
  CHECK(gtk_comp.find(".nui-callout-neutral") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-callout-title") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-callout-body") != std::string::npos);
  CHECK(gtk_comp.find("make_callout") != std::string::npos);
  CHECK(win_comp.find("draw_callout") != std::string::npos);
  CHECK(web_js.find("createCallout") != std::string::npos);
  CHECK(css.find(".nui-segmented") != std::string::npos);
  CHECK(css.find(".nui-segmented-item") != std::string::npos);
  CHECK(css.find(".nui-segmented-active") != std::string::npos);
  CHECK(css.find(".nui-segmented-sm") != std::string::npos);
  CHECK(css.find(".nui-segmented-item:focus-visible") != std::string::npos);
  CHECK(css.find(".nui-segmented-item:disabled") != std::string::npos);
  CHECK(gtk_comp.find("button.nui-segmented-item") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark .nui-segmented") != std::string::npos);
  CHECK(gtk_comp.find("window.nui-dark button.nui-segmented-active") != std::string::npos);
  CHECK(gtk_comp.find("make_segmented") != std::string::npos);
  CHECK(gtk_comp.find("set_segmented_active") != std::string::npos);
  CHECK(win_comp.find("draw_segmented") != std::string::npos);
  CHECK(web_js.find("createSegmented") != std::string::npos);
  CHECK(css.find("@media (max-width: 640px)") != std::string::npos);
  CHECK(css.find("min-height: 40px;") != std::string::npos);

  /* WCAG 2.1 AA contrast checks for Light & Dark palettes */
  check_contrast("light text/bg", light.text, light.bg, 4.5);
  check_contrast("light text/surface", light.text, light.surface, 4.5);
  check_contrast("light text/surface_muted", light.text, light.surface_muted, 4.5);
  check_contrast("light text_muted/surface", light.text_muted, light.surface, 4.5);
  check_contrast("light text_muted/surface_muted", light.text_muted, light.surface_muted, 4.5);
  check_contrast("light primary_text/primary", light.primary_text, light.primary, 4.5);
  check_contrast("light accent_text/surface", light.accent_text, light.surface, 4.5);
  check_contrast("light ok_text/ok_bg", light.ok_text, light.ok_bg, 4.5);
  check_contrast("light warn_text/warn_bg", light.warn_text, light.warn_bg, 4.5);
  check_contrast("light err_text/err_bg", light.err_text, light.err_bg, 4.5);

  check_contrast("dark text/bg", dark.text, dark.bg, 4.5);
  check_contrast("dark text/surface", dark.text, dark.surface, 4.5);
  check_contrast("dark text/surface_muted", dark.text, dark.surface_muted, 4.5);
  check_contrast("dark text_muted/surface", dark.text_muted, dark.surface, 4.5);
  check_contrast("dark text_muted/surface_muted", dark.text_muted, dark.surface_muted, 4.5);
  check_contrast("dark primary_text/primary", dark.primary_text, dark.primary, 4.5);
  check_contrast("dark accent_text/surface", dark.accent_text, dark.surface, 4.5);
  check_contrast("dark ok_text/ok_bg", dark.ok_text, dark.ok_bg, 4.5);
  check_contrast("dark warn_text/warn_bg", dark.warn_text, dark.warn_bg, 4.5);
  check_contrast("dark err_text/err_bg", dark.err_text, dark.err_bg, 4.5);

  /* Ensure every var(--nui-*) referenced in css/nui.css is declared */
  CHECK(css.find("--nui-radius-sm: 4px;") != std::string::npos);
  CHECK(css.find("--nui-radius-md: 6px;") != std::string::npos);
  CHECK(css.find("--nui-radius: 6px;") != std::string::npos);
  {
    auto is_tok_char = [](unsigned char ch) {
      return std::isalnum(ch) || ch == '-';
    };
    std::set<std::string> declared_tokens;
    std::size_t pos = 0;
    while ((pos = css.find("--nui-", pos)) != std::string::npos) {
      std::size_t end = pos;
      while (end < css.size() && is_tok_char(static_cast<unsigned char>(css[end]))) {
        end++;
      }
      std::size_t colon = end;
      while (colon < css.size() && (css[colon] == ' ' || css[colon] == '\t')) {
        colon++;
      }
      if (colon < css.size() && css[colon] == ':') {
        declared_tokens.insert(css.substr(pos, end - pos));
      }
      pos = end;
    }
    std::set<std::string> missing_tokens;
    pos = 0;
    while ((pos = css.find("var(", pos)) != std::string::npos) {
      pos += 4;
      while (pos < css.size() && (css[pos] == ' ' || css[pos] == '\t')) {
        pos++;
      }
      if (css.compare(pos, 6, "--nui-") == 0) {
        std::size_t end = pos;
        while (end < css.size() && is_tok_char(static_cast<unsigned char>(css[end]))) {
          end++;
        }
        std::string tok = css.substr(pos, end - pos);
        if (declared_tokens.find(tok) == declared_tokens.end()) {
          missing_tokens.insert(tok);
        }
        pos = end;
      }
    }
    for (const std::string &tok : missing_tokens) {
      std::fprintf(stderr, "FAIL: CSS token referenced via var() but never declared: %s\n", tok.c_str());
      g_failures++;
    }
    CHECK(missing_tokens.empty());
  }

  if (g_failures > 0) {
    std::fprintf(stderr, "nui tests failed: %d error(s)\n", g_failures);
    return 1;
  }
  std::printf("nui tests passed (all Light/Dark tokens verified across JSON, CSS, GTK3, Win32)\n");
  return 0;
}
