# nui — N2FlowJS Shared UI Design System

Shared design tokens, CSS stylesheet, typography (`Prompt` offline), Light/Dark color palettes, and lightweight native desktop theme headers (Win32 GDI & Linux GTK3) used across **N2FlowJS** applications (`nbase`, `nflow`, `nhub`).

## Structure

- `tokens/colors.json` — Single source of truth for Light & Dark palettes, stripes, status badges, and spacing.
- `css/nui.css` — Zero-dependency CSS variables & base component classes (`.nui-stripe`, `.nui-card`, `.nui-btn`, `.nui-badge`, `.nui-tab`).
- `include/nui_theme_win32.hpp` — Header-only C++17 Win32 GDI theme palette & stripe/button helpers.
- `include/nui_theme_gtk3.hpp` — Header-only C++17 GTK3 CSS provider & theme class helpers.
- `docs/` — Usage notes and component conventions.

## Design Rules

1. **Zero external runtime dependencies** (no CDN, no Google Fonts requests at runtime).
2. **Offline `Prompt` font** paired with system sans/monospace fallbacks.
3. **No large binary blobs embedded in Windows `.exe` binaries** — load fonts and icons from disk (`share/<app>/`).
4. **Consistent Service Admin identity**: navy `#0b3c78` + corporate red `#dc2626` top stripe, crisp bordered cards, accessible Light & Dark contrast.

## License

MIT License — © 2026 N2FlowJS
