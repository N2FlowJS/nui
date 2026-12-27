# nui — N2FlowJS Shared UI Design System

Shared design tokens, CSS stylesheet, typography (`Prompt` offline), Light/Dark color palettes, and lightweight native desktop theme headers (Win32 GDI & Linux GTK3) used across **N2FlowJS** applications (`nbase`, `nflow`, `nhub`).

## Structure

- `tokens/colors.json` — Single source of truth for Light & Dark palettes, stripes, status badges, and spacing.
- `css/nui.css` — Zero-dependency CSS variables & base component classes (`.nui-stripe`, `.nui-card`, `.nui-btn`, `.nui-badge-ok`, `.nui-badge-err`).
- `web/components.js` — Zero-dependency Web theme manager & DOM component builders (`NUI.initTheme`, `createStripe`, `createBadge`, `createCard`).
- `include/nui_tokens.h` — Pure C11/C++17 RGB palette token structs & helpers (`nui_palette_light()`, `nui_palette_dark()`).
- `include/nui_theme_gtk3.hpp` & `include/nui_gtk3.hpp` — Header-only C++17 Linux GTK3 theme CSS, disk font loader, and reusable components (`make_stripe`, `make_header`, `make_badge`, `make_card`, `make_kpi_card`, `make_primary_button`).
- `include/nui_theme_win32.hpp` & `include/nui_win32.hpp` — Header-only C++17 Windows Win32 GDI theme manager (`Win32Theme`), disk font loader, `draw_stripe`, `draw_card`, `draw_badge`, and Unicode clipboard helper.
- `docs/integration.md` — Integration guide for `nbase`, `nflow`, and `nhub`.
- `tests/test_nui.cpp` — C++17 token & multi-platform header parity tests.

## Design Rules

1. **Zero external runtime dependencies** (no CDN, no Google Fonts requests at runtime).
2. **Offline `Prompt` font** paired with system sans/monospace fallbacks.
3. **No large binary blobs embedded in Windows `.exe` binaries** — load fonts and icons from disk (`share/<app>/`).
4. **Consistent Service Admin identity**: navy `#0b3c78` + corporate red `#dc2626` top stripe, crisp bordered cards, accessible Light & Dark contrast.

## License

MIT License — © 2026 N2FlowJS
