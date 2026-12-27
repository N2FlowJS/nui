# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added
- **Shared C11/C++17 Design Tokens Header (`include/nui_tokens.h`)**: Added zero-dependency `nui_rgb_t`, `nui_palette_rgb_t`, `nui_palette_light()`, and `nui_palette_dark()` covering full Light/Dark palettes including `accent_text`, `ok_*`, and `err_*` badge colors.
- **Win32 & GTK3 Native Theme Parity (`include/nui_theme_win32.hpp`, `include/nui_theme_gtk3.hpp`, `css/nui.css`)**: Added status badge colors (`ok_bg`/`ok_border`/`ok_text`, `err_bg`/`err_border`/`err_text`) to `nui::Palette` backed by `nui_tokens.h`; added `.nui-btn`, `.nui-badge-ok`, `.nui-badge-err`, `.nui-surface-muted`, `.nui-text-muted`, `.nui-accent-text`, `gtk3_css_stylesheet()`, and `set_dark_mode()` to GTK3; added `--nui-accent-text` and utility classes to `css/nui.css`.
- **CMake & Parity Tests (`CMakeLists.txt`, `tests/test_nui.cpp`)**: Added header-only `nui` CMake target and strict C++17 token parity test (`-Wall -Wextra -Wpedantic -Wshadow -Werror`) verifying `tokens/colors.json`, `css/nui.css`, GTK3, and Win32 headers stay in sync.
- **GitHub Actions CI (`.github/workflows/ci.yml`)**: Added `linux-parity-and-headers` workflow running CMake `nui_tokens_parity` in `/tmp/nui-ci` plus strict `-std=c++17 -Wall -Wextra -Wpedantic -Werror` syntax checks for `nui_theme_gtk3.hpp` (GTK3) and `nui_theme_win32.hpp` (MinGW-w64).

## [0.1.0] - 2026-12-27

### Added
- Initial `nui` scaffold (`tokens/colors.json`, `css/nui.css`, `include/nui_theme_win32.hpp`, `include/nui_theme_gtk3.hpp`).
