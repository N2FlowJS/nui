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
GtkWidget *header = nui::gtk3::make_header("nhub", "N2FlowJS Hub & Updater", badge);
GtkWidget *kpi    = nui::gtk3::make_kpi_card("Managed Apps", "2");
nui::gtk3::set_dark_mode(window, is_dark);
```

## 3. Windows Win32 GDI (`nui/include/nui_win32.hpp`)

```cpp
#include "nui_win32.hpp"

nui::win32::Win32Theme theme;
theme.init("nhub");  // Loads Prompt TTF from disk if present, falls back to Segoe UI
theme.set_dark(is_dark);

nui::draw_stripe(hdc, client_width, theme.palette);
nui::win32::draw_card(hdc, card_rc, theme.palette);
nui::win32::draw_badge(hdc, badge_rc, L"RUNNING", theme.font_bold, theme.palette, true);
theme.destroy();
```

## 4. Web (`nui/css/nui.css` + `nui/web/components.js`)

```html
<link rel="stylesheet" href="nui.css" />
<script src="components.js"></script>
<script>
  NUI.initTheme();
  document.body.prepend(NUI.createStripe());
</script>
```

## 5. Pure C11 / C++17 Tokens (`nui/include/nui_tokens.h`)

Use `nui_palette_light()` / `nui_palette_dark()` anywhere you need exact RGB parity with `tokens/colors.json`.
