# Integrating `nui` Across N2FlowJS Platforms

All N2FlowJS apps (`nbase`, `nflow`, `nhub`) share one visual identity and Light/Dark token set from `nui`, with **zero external runtime dependencies** and **no embedded font/image blobs**.

## 1. CMake Setup (Native Desktop Apps)

```cmake
# From a sibling submodule inside the N2FlowJS workspace
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../nui ${CMAKE_BINARY_DIR}/nui)
target_link_libraries(my-studio PRIVATE nui)
```

Or header-only include path:

```cmake
target_include_directories(my-studio PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../nui/include)
```

## 2. Linux GTK3 (`nui/include/nui_gtk3.hpp`)

```cpp
#include "nui_gtk3.hpp"

// Registers disk-loaded Prompt fonts (share/<app>/fonts) + Light/Dark CSS
nui::gtk3::apply_studio_theme("nhub");

GtkWidget *stripe = nui::gtk3::make_stripe();
GtkWidget *badge  = nui::gtk3::make_badge("RUNNING", true);
GtkWidget *nbadge = nui::gtk3::make_neutral_badge("STANDBY");
GtkWidget *wbadge = nui::gtk3::make_warn_badge("DEGRADED");
GtkWidget *toast  = nui::gtk3::make_toast("Synced registry", NUI_TONE_OK);
GtkWidget *alert  = nui::gtk3::make_alert("Index Synced", "HNSW checkpoint verified.", NUI_TONE_OK);
GtkWidget *header = nui::gtk3::make_header("nhub", "N2FlowJS Hub & Updater", badge);
GtkWidget *kpi    = nui::gtk3::make_kpi_card("Managed Apps", "2");
GtkWidget *prog   = nui::gtk3::make_progress_bar("Cache Hit Rate", 82.0);
GtkWidget *btn    = nui::gtk3::make_button("Refresh", NUI_BTN_SECONDARY);
GtkWidget *del    = nui::gtk3::make_danger_button("Reset");
nui::gtk3::KvEntry kv_rows[] = {{"HOST", "127.0.0.1"}, {"PORT", "1307"}};
GtkWidget *kv     = nui::gtk3::make_kv_grid(kv_rows, 2, 2);
const char *tabs[] = {"Overview", "Collections"};
std::vector<GtkWidget *> tab_btns;
GtkWidget *tabbar = nui::gtk3::make_tabs(tabs, 2, 0, &tab_btns);
nui::gtk3::set_active_tab(tab_btns.data(), tab_btns.size(), 1);
const char *cols[] = {"ID", "Status"};
const char *row0[] = {"1", "ONLINE"};
const char *const *trows[] = {row0};
GtkWidget *tbl    = nui::gtk3::make_table(cols, 2, trows, 1, 0);
GtkWidget *div    = nui::gtk3::make_divider("Diagnostics");
GtkWidget *tbar   = nui::gtk3::make_toolbar(btn, del);
const char *modes[] = {"BM25", "Vector", "Hybrid"};
GtkWidget *mode   = nui::gtk3::make_select(modes, 3, 2);
GtkWidget *exact  = nui::gtk3::make_checkbox("Exact Cache", true);
GtkWidget *prompt_tv = nullptr;
GtkWidget *prompt = nui::gtk3::make_field("Prompt", nui::gtk3::make_textarea("{\n  \"query\": \"nbase\"\n}", true, 84, &prompt_tv));
GtkWidget *search = nui::gtk3::make_search_input("Filter records...");
const char *chips[] = {"All", "HNSW", "BM25"};
std::vector<GtkWidget *> chip_btns;
GtkWidget *cgrp   = nui::gtk3::make_chip_group(chips, 3, 0, &chip_btns);
nui::gtk3::set_active_chip(chip_btns.data(), chip_btns.size(), 1);
GtkWidget *sw_ptr = nullptr;
GtkWidget *sw_row = nui::gtk3::make_switch("Semantic Cache", true, &sw_ptr);
GtkWidget *status = nui::gtk3::make_status_dot("Gateway Online", NUI_TONE_OK);
GtkWidget *acc    = nui::gtk3::make_accordion("Raw Telemetry JSON", prompt_tv, false);
GtkWidget *spin   = nui::gtk3::make_spinner("Syncing index...", 16, true);
GtkWidget *hint   = nui::gtk3::make_tooltip_hint("?", "Cosine similarity uses normalized L2");
const char *kkeys[] = {"Ctrl", "K"};
GtkWidget *kbd    = nui::gtk3::make_kbd_group(kkeys, 2U);
bool ok = nui::gtk3::confirm_dialog(GTK_WINDOW(window), "Reset Cache", "Purge exact & semantic cache entries?", "Purge", true);
nui::gtk3::set_dark_mode(window, is_dark);
```

## 3. Windows Win32 GDI (`nui/include/nui_win32.hpp`)

```cpp
#include "nui_win32.hpp"

nui::win32::Win32Theme theme;
theme.init("nhub");  // Loads Prompt TTF from disk if present, falls back to Segoe UI
theme.set_dark(is_dark);

nui::draw_stripe(hdc, client_width, theme.palette);
nui::win32::draw_header(hdc, header_rc, L"nhub", L"N2FlowJS Hub & Updater", theme);
nui::win32::draw_kpi_card(hdc, kpi_rc, L"MANAGED APPS", L"2", theme);
nui::win32::draw_progress_bar(hdc, prog_rc, L"Verify SHA-256", 82.0, theme);
nui::win32::draw_kv_item(hdc, kv_rc, L"HOST", L"127.0.0.1", theme);
nui::win32::draw_card(hdc, card_rc, theme.palette);
nui::win32::draw_badge(hdc, badge_rc, L"RUNNING", theme.font_bold, theme.palette, true);
nui::win32::draw_badge_tone(hdc, nbadge_rc, L"STANDBY", theme.font_bold, theme.palette, NUI_TONE_NEUTRAL);
nui::win32::draw_badge_tone(hdc, wbadge_rc, L"DEGRADED", theme.font_bold, theme.palette, NUI_TONE_WARN);
nui::win32::draw_toast(hdc, toast_rc, L"Synced registry", theme, NUI_TONE_OK);
nui::win32::draw_alert(hdc, alert_rc, L"Index Synced", L"HNSW checkpoint verified.", theme, NUI_TONE_OK);
nui::win32::draw_empty_state(hdc, empty_rc, L"No results", L"Try another query.", theme);
nui::win32::draw_select_box(hdc, sel_rc, L"MODE", L"Hybrid (RRF)", theme);
nui::win32::draw_checkbox(hdc, chk_rc, L"Exact Cache", true, theme);
nui::win32::draw_button(hdc, btn_rc, L"Save", NUI_BTN_PRIMARY, theme);
nui::win32::draw_textarea_box(hdc, ta_rc, L"PAYLOAD", L"{\"query\":\"nbase\"}", theme);
nui::win32::draw_code_block(hdc, code_rc, L"SHA-256", L"e3b0c44298fc1c149afbf4c8996fb924", theme);
const wchar_t *tabs[] = {L"Overview", L"Apps"};
nui::win32::draw_tab_strip(hdc, tabs_rc, tabs, 2, 0, theme);
const wchar_t *tcols[] = {L"ID", L"STATUS"};
nui::win32::draw_table_row(hdc, hdr_rc, tcols, 2, theme, true, false);
nui::win32::draw_divider(hdc, div_rc, theme, L"DIAGNOSTICS");
nui::win32::draw_toolbar(hdc, tb_rc, theme, L"ACTIONS");
nui::win32::draw_modal_panel(hdc, modal_rc, L"Reset Cache", L"Purge all cached records?", theme, true);
nui::win32::draw_search_box(hdc, search_rc, L"Filter records...", L"cosine", theme);
nui::win32::draw_chip(hdc, chip_rc, L"HNSW", true, theme, L"12");
nui::win32::draw_switch(hdc, sw_rc, L"Semantic Cache", true, theme);
nui::win32::draw_status_dot(hdc, status_rc, L"Gateway Online", NUI_TONE_OK, theme);
nui::win32::draw_accordion_header(hdc, acc_rc, L"Raw Telemetry JSON", true, theme, L"12 KB");
nui::win32::draw_skeleton_lines(hdc, sk_rc, 3U, theme);
const wchar_t *crumbs[] = {L"Collections", L"default", L"Settings"};
nui::win32::draw_breadcrumbs(hdc, bc_rc, crumbs, 3U, theme);
nui::win32::draw_spinner(hdc, spin_rc, phase_deg, L"Syncing index...", theme, 16);
nui::win32::draw_tooltip(hdc, tip_rc, L"Cosine similarity uses normalized L2", theme);
const wchar_t *kkeys[] = {L"Ctrl", L"K"};
nui::win32::draw_kbd(hdc, kbd_rc, kkeys, 2U, theme);
bool ok = nui::win32::confirm_dialog(hwnd, L"Reset Cache", L"Purge all cached records?", true);
theme.destroy();
```

## 4. Web (`nui/css/nui.css` + `nui/web/components.js` + `nui/web/react/`)

Vanilla JS:

```html
<link rel="stylesheet" href="nui.css" />
<script src="components.js"></script>
<script>
  NUI.initTheme();
  document.body.prepend(NUI.createStripe());
  document.body.appendChild(NUI.createKpiCard("Vectors", 1024, "HNSW"));
  document.body.appendChild(NUI.createProgressBar("Index Sync", 82));
  document.body.appendChild(NUI.createKvGrid({ host: "127.0.0.1", tls: true }));
  document.body.appendChild(NUI.createToast("Ready", "ok"));
  document.body.appendChild(NUI.createAlert("Index Synced", "HNSW checkpoint verified.", "ok"));
  document.body.appendChild(NUI.createEmptyState("No records", "Insert vectors to start"));
  document.body.appendChild(NUI.createSelect(["bm25", "hybrid"], { value: "hybrid", ariaLabel: "Mode" }));
  document.body.appendChild(NUI.createCheckbox("Exact Cache", { checked: true, description: "Fast lookup" }));
  document.body.appendChild(NUI.createButton("Delete Index", { variant: "danger" }));
  document.body.appendChild(NUI.createField("Payload", NUI.createTextarea({ rows: 4, value: '{"nbase":1307}', ariaLabel: "Payload" })));
  document.body.appendChild(NUI.createCodeBlock("mcp.json", '{"nbase":1307}'));
  document.body.appendChild(NUI.createTabs([{ id: "overview", label: "Overview" }, { id: "apps", label: "Apps", badge: "2" }], { activeId: "overview" }));
  document.body.appendChild(NUI.createTable([{ key: "id", label: "ID" }, { key: "status", label: "Status" }], [{ id: "nbase", status: "ONLINE" }], { selectedIndex: 0 }));
  document.body.appendChild(NUI.createDivider("Diagnostics"));
  document.body.appendChild(NUI.createToolbar([NUI.createButton("Refresh")], [NUI.createButton("Save", { variant: "primary" })]));
  document.body.appendChild(NUI.createModal("Reset Cache", { body: "Purge entries?", danger: true, footer: [NUI.createButton("Cancel"), NUI.createButton("Purge", { variant: "danger" })] }));
  document.body.appendChild(NUI.createSearchInput({ placeholder: "Filter apps...", ariaLabel: "Search" }));
  document.body.appendChild(NUI.createChipGroup([{ id: "all", label: "All", count: 3 }, { id: "hnsw", label: "HNSW" }], { activeId: "all" }));
  document.body.appendChild(NUI.createSwitch("Semantic Cache", { checked: true, description: "Embed lookup" }));
  document.body.appendChild(NUI.createStatusDot("Gateway Online", "ok"));
  document.body.appendChild(NUI.createSkeleton({ variant: "card", lines: 3 }));
  document.body.appendChild(NUI.createBreadcrumbs([{ label: "Collections", href: "#collections" }, { label: "default" }]));
  document.body.appendChild(NUI.createStepper([{ label: "Connect", state: "done" }, { label: "Sync", state: "active" }, { label: "Ready" }]));
  document.body.appendChild(NUI.createSpinner("Syncing index...", { size: "md" }));
  document.body.appendChild(NUI.createTooltip("Cosine similarity uses normalized L2", { placement: "top" }));
  document.body.appendChild(NUI.createKbd(["Ctrl", "K"]));
</script>
```

React / TypeScript (zero extra dependencies besides `react` + `nui.css`):

```tsx
import "nui/css/nui.css";
import {
  useNuiTheme,
  NuiStripe,
  NuiHeader,
  NuiCard,
  NuiKpiCard,
  NuiBadge,
  NuiButton,
  NuiTabs,
  NuiModal,
  NuiToast,
  NuiBarChart,
  NuiDonutChart,
  NuiSparkline,
  NuiKeyValueGrid,
  NuiJsonTable,
  NuiJsonViewer,
  NuiAlert,
  NuiEmptyState,
  NuiInput,
  NuiTextarea,
  NuiSelect,
  NuiCheckbox,
  NuiCodeBlock,
  NuiTable,
  NuiDivider,
  NuiToolbar,
  NuiListItem,
  NuiPagination,
  NuiSearchInput,
  NuiChip,
  NuiChipGroup,
  NuiSwitch,
  NuiStatusDot,
  NuiAccordion,
  NuiSkeleton,
  NuiBreadcrumbs,
  NuiStepper,
  NuiSpinner,
  NuiTooltip,
  NuiKbd,
  NuiCopyButton,
  NuiTag,
} from "nui/web/react";

export function App() {
  const { theme, toggleTheme } = useNuiTheme();
  return (
    <>
      <NuiStripe />
      <NuiHeader
        title="nbase Studio"
        subtitle="v1.35.52"
        actions={
          <>
            <NuiBadge tone="ok">READY</NuiBadge>
            <NuiThemeToggle theme={theme} onToggle={toggleTheme} />
          </>
        }
      />
      <NuiKpiCard label="Vectors" value={1024} />
      <NuiCard title="Cache" actions={<NuiButton variant="primary">Refresh</NuiButton>}>
        <NuiProgressBar label="Hit Rate" percent={82} />
      </NuiCard>
    </>
  );
}
```

## 5. Pure C11 / C++17 Tokens (`nui/include/nui_tokens.h`)

Use `nui_palette_light()` / `nui_palette_dark()` anywhere you need exact RGB parity with `tokens/colors.json`.

## 6. Verified WCAG 2.1 AA Contrast (16/16 Pairs >= 4.5:1)

All foreground/background token pairs verified by `nui_tokens_parity`:

| Token Pair | Light | Dark | Minimum |
| :--- | ---: | ---: | ---: |
| `text` / `bg` | 13.39:1 | 15.27:1 | 4.5:1 |
| `text` / `surface` | 14.63:1 | 14.39:1 | 4.5:1 |
| `text_muted` / `surface` | 4.76:1 | 6.92:1 | 4.5:1 |
| `primary_text` / `primary` | 10.87:1 | 5.93:1 | 4.5:1 |
| `accent_text` / `surface` | 10.87:1 | 10.64:1 | 4.5:1 |
| `ok_text` / `ok_bg` | 5.21:1 | 6.38:1 | 4.5:1 |
| `warn_text` / `warn_bg` | 6.84:1 | 10.39:1 | 4.5:1 |
| `err_text` / `err_bg` | 5.91:1 | 8.51:1 | 4.5:1 |

## 7. Cross-Platform Primitive Matrix (Recent Additions)

| Primitive | CSS (`css/nui.css`) | GTK3 (`nui_gtk3.hpp`) | Win32 GDI (`nui_win32.hpp`) | Vanilla DOM (`web/components.js`) | React (`web/react/`) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **`Avatar`** | `.nui-avatar`, `.nui-avatar-sm\|md\|lg`, `.nui-avatar-<tone>` | `nui::gtk3::make_avatar(label, tone, size_px)` | `nui::win32::draw_avatar(hdc, rc, label, theme, tone)` | `NUI.createAvatar(label, { tone, size, ariaLabel })` | `NuiAvatar`, `NuiAvatarSize` |
| **`Timeline`** | `.nui-timeline`, `.nui-timeline-item`, `.nui-timeline-dot-<tone>` | `nui::gtk3::make_timeline(items, count)` | `nui::win32::draw_timeline(hdc, rc, items, count, theme)` | `NUI.createTimeline(items, opts)` | `NuiTimeline`, `NuiTimelineItem` |
| **`Callout`** | `.nui-callout`, `.nui-callout-<tone>`, `.nui-callout-title\|body` | `nui::gtk3::make_callout(title, body, tone)` | `nui::win32::draw_callout(hdc, rc, title, body, theme, tone)` | `NUI.createCallout(title, body, { tone })` | `NuiCallout` |
| **`SegmentedControl`** | `.nui-segmented`, `.nui-segmented-item`, `.nui-segmented-active`, `.nui-segmented-sm` | `nui::gtk3::make_segmented(...)` / `set_segmented_active(...)` | `nui::win32::draw_segmented(hdc, rc, labels, count, active_idx, theme, small, disabled)` | `NUI.createSegmented(items, { activeIndex, size, onChange })` | `NuiSegmented`, `NuiSegmentedOption` |
| **`Tag`** | `.nui-tag`, `.nui-tag-<tone>`, `.nui-tag-label`, `.nui-tag-remove` | `nui::gtk3::make_tag(label, tone, removable, out_btn)` | `nui::win32::draw_tag(hdc, rc, label, theme, tone, removable)` | `NUI.createTag(label, { tone, removable, onRemove })` | `NuiTag` |
| **`CopyButton`** | `.nui-copy-btn`, `.nui-copy-btn-sm`, `.nui-copy-btn-copied` | `nui::gtk3::make_copy_button(text, label, copied_label)` | `nui::win32::draw_copy_button(hdc, rc, label, copied, theme, disabled)` | `NUI.createCopyButton(text, opts)` | `NuiCopyButton`, `NuiCopyButtonSize` |

All Studio consumers (`nflow-studio`, `nbase-studio`, `nhub-studio`) integrate these primitives with standalone non-`nui` fallbacks guarded by `*_HAS_NUI`.
