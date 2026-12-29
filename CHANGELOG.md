# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added
- **Cross-Platform KPI Card, Progress Bar, Header & Secondary Button Helpers (`include/nui_gtk3.hpp`, `include/nui_win32.hpp`, `web/components.js`, `docs/integration.md`, `tests/test_web.js`, `tests/test_nui.cpp`)**: Added `make_progress_bar()`, `set_progress_bar()`, `make_secondary_button()`, `clamp_percent()`, and Light/Dark `.nui-progress*` rules to `nui::gtk3`; added `draw_header()`, `draw_kpi_card()`, `draw_progress_bar()`, and `clamp_percent()` to `nui::win32`; added `NUI.createKpiCard()` and `NUI.createProgressBar()` (with `role="progressbar"`, `aria-valuenow`, clamping, and XSS-safe `textContent`) to `web/components.js`, with full CTest/GTK3/MinGW-w64 verification.

### Fixed
- **Chart/Sparkline Edge-Case & Clipboard Timer Hardening (`web/react/charts.tsx`, `css/nui.css`, `tests/test_react.js`)**: Guarded non-finite `NuiBarChart` values (`NaN`/`Infinity` -> `0`) before percentage width and locale formatting, added `.nui-bar-row` layout rule to `css/nui.css`, rendered single-point `NuiSparkline` series as a flat horizontal metric line, added `role="img"` and `aria-label` attributes to `NuiDonutChart` and `NuiSparkline` SVGs, checked `navigator.clipboard.writeText` availability/Promise resolution and added unmount timer cleanup (`copyTimerRef`) in `NuiJsonViewer`, and expanded `nui_react_components` (`tests/test_react.js`) to verify all 26 React exports and 78 CSS classes in `css/nui.css`.

### Changed
- **Dark Primary WCAG 2.1 AA Compliance (`tokens/colors.json`, `css/nui.css`, `include/nui_tokens.h`, `include/nui_theme_gtk3.hpp`, `tests/test_nui.cpp`)**: Darkened `dark.primary` from `#0284c7` (`4.10:1`) to `#0369a1` (`5.93:1` against `#ffffff`) so all **14/14** Light/Dark foreground/background pairs pass WCAG 2.1 AA `>= 4.5:1`.

### Added
- **React Data Visualization & JSON Inspector Components (`web/react/charts.tsx`, `web/react/index.ts`, `css/nui.css`, `docs/integration.md`, `tests/test_react.js`)**: Added zero-dependency `NuiBarChart`, `NuiDonutChart`, `NuiSparkline`, `NuiKeyValueGrid`, `NuiJsonTable`, and `NuiJsonViewer` (with tree/raw toggle, inline SVG icons, and clipboard copy) plus `--nui-*` chart/table/JSON styling in `css/nui.css`.
- **Reusable React / TypeScript Components (`web/react/`, `css/nui.css`, `tests/test_react.js`, `CMakeLists.txt`, `docs/integration.md`)**: Added zero-extra-dependency React component kit (`useNuiTheme`, `NuiStripe`, `NuiHeader`, `NuiCard`, `NuiKpiCard`, `NuiBadge`, `NuiButton`, `NuiProgressBar`, `NuiThemeToggle`, `NuiTabs`, `NuiModal`, `NuiToast`) plus `theme.ts` (`applyNuiTheme`, `readInitialNuiTheme`, `toggleNuiThemeValue`), matching `--nui-*` CSS classes in `css/nui.css`, accessibility attributes (`tablist`/`tab`, `dialog`/`aria-modal` + Escape key, `alert`/`status`, `progressbar`, `aria-hidden`, `aria-label`, `type="button"`), and CTest suite `nui_react_components`.
- **Mobile Responsive Rules & Private Mode Web Test (`css/nui.css`, `tests/test_web.js`, `tests/test_nui.cpp`)**: Added `@media (max-width: 640px)` touch-friendly padding/height (`min-height: 40px`) for `.nui-card` and `.nui-btn` (useful for Android/mobile WebView), verified by `nui_tokens_parity`, and Private Mode test verifying `web/components.js` handles throwing `localStorage` and missing `matchMedia` gracefully.
- **Block-Level CSS Variable & Class Symmetry Checks (`tests/test_nui.cpp`)**: Strengthened `nui_tokens_parity` to verify exact Light (`:root`) and Dark (`[data-theme="dark"]`) CSS variables (`--nui-bg`, `--nui-surface`, `--nui-primary`, `--nui-text`, `--nui-ok-text`, `--nui-err-text`) plus all 8 Light & `window.nui-dark` shared utility classes across `css/nui.css` and `include/nui_theme_gtk3.hpp`.
- **Web Components Unit Test (`tests/test_web.js`, `CMakeLists.txt`, `.github/workflows/ci.yml`)**: Added zero-dependency Node.js VM DOM test suite `nui_web_components` covering `NUI.initTheme()`, `setTheme()`, `toggleTheme()`, `localStorage`/`matchMedia` fallbacks, and `createStripe()`/`createBadge()`/`createCard()` XSS-safe `textContent` output; updated CI workflow to build and run all CTest suites (`nui_tokens_parity`, `nui_tokens_c11`, `nui_web_components`).
- **Pure C11 Token Test & WCAG 2.1 AA Documentation (`tests/test_nui_c.c`, `CMakeLists.txt`, `docs/integration.md`)**: Added strict C11 CTest target `nui_tokens_c11` verifying `include/nui_tokens.h` compiles cleanly under pure C11 (`-Wall -Wextra -Wpedantic -Wshadow -Werror`) and documented the verified 14/14 WCAG 2.1 AA contrast ratio table.
- **WCAG Contrast Ratio Tests (`tests/test_nui.cpp`)**: Added relative luminance & contrast ratio checks across 14 Light/Dark foreground/background token pairs (`text`/`bg`, `text`/`surface`, `text_muted`/`surface`, `primary_text`/`primary`, `accent_text`/`surface`, `ok_text`/`ok_bg`, `err_text`/`err_bg`).
- **Multi-Platform Reusable UI Component Layers (`include/nui_gtk3.hpp`, `include/nui_win32.hpp`, `web/components.js`, `docs/integration.md`)**:
  - **Linux GTK3 (`nui::gtk3`)**: disk-based Fontconfig `Prompt` font registration (`register_disk_fonts`), Light/Dark Studio stylesheet (`studio_css_stylesheet`, `apply_studio_theme`), and reusable builders (`make_stripe`, `make_header`, `make_badge`, `make_card`, `make_kpi_card`, `make_primary_button`, `set_dark_mode`, `open_url_safe`).
  - **Windows Win32 GDI (`nui::win32`)**: `Win32Theme` with dynamic Light/Dark brush switching and disk-based `Prompt` font fallback (`load_disk_font`), `draw_card`, `draw_badge`, `copy_utf8_to_clipboard`, and `open_url_safe`.
  - **Web (`web/components.js`)**: zero-dependency `window.NUI` theme manager (`initTheme`, `setTheme`, `toggleTheme`) and DOM builders (`createStripe`, `createBadge`, `createCard`).
  - **Integration Guide & Tests**: added `docs/integration.md`, expanded `tests/test_nui.cpp`, and updated `.github/workflows/ci.yml` to syntax-check all GTK3 and MinGW-w64 Win32 headers.
- **Shared C11/C++17 Design Tokens Header (`include/nui_tokens.h`)**: Added zero-dependency `nui_rgb_t`, `nui_palette_rgb_t`, `nui_palette_light()`, and `nui_palette_dark()` covering full Light/Dark palettes including `accent_text`, `ok_*`, and `err_*` badge colors.
- **Win32 & GTK3 Native Theme Parity (`include/nui_theme_win32.hpp`, `include/nui_theme_gtk3.hpp`, `css/nui.css`)**: Added status badge colors (`ok_bg`/`ok_border`/`ok_text`, `err_bg`/`err_border`/`err_text`) to `nui::Palette` backed by `nui_tokens.h`; added `.nui-btn`, `.nui-badge-ok`, `.nui-badge-err`, `.nui-surface-muted`, `.nui-text-muted`, `.nui-accent-text`, `gtk3_css_stylesheet()`, and `set_dark_mode()` to GTK3; added `--nui-accent-text` and utility classes to `css/nui.css`.
- **CMake & Parity Tests (`CMakeLists.txt`, `tests/test_nui.cpp`)**: Added header-only `nui` CMake target and strict C++17 token parity test (`-Wall -Wextra -Wpedantic -Wshadow -Werror`) verifying `tokens/colors.json`, `css/nui.css`, GTK3, and Win32 headers stay in sync.
- **GitHub Actions CI (`.github/workflows/ci.yml`)**: Added `linux-parity-and-headers` workflow running CMake `nui_tokens_parity` in `/tmp/nui-ci` plus strict `-std=c++17 -Wall -Wextra -Wpedantic -Werror` syntax checks for `nui_theme_gtk3.hpp` (GTK3) and `nui_theme_win32.hpp` (MinGW-w64).

## [0.1.0] - 2026-12-27

### Added
- Initial `nui` scaffold (`tokens/colors.json`, `css/nui.css`, `include/nui_theme_win32.hpp`, `include/nui_theme_gtk3.hpp`).
