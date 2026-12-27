export type NuiTheme = "light" | "dark";

export const NUI_THEME_STORAGE_KEY = "nui-theme";

export function applyNuiTheme(theme: NuiTheme): NuiTheme {
  const mode: NuiTheme = theme === "dark" ? "dark" : "light";
  if (typeof document !== "undefined" && document.documentElement) {
    const root = document.documentElement;
    root.setAttribute("data-theme", mode);
    if (mode === "dark") {
      root.classList.add("nui-dark");
    } else {
      root.classList.remove("nui-dark");
    }
  }
  try {
    if (typeof localStorage !== "undefined") {
      localStorage.setItem(NUI_THEME_STORAGE_KEY, mode);
    }
  } catch {
    /* ignore storage errors (e.g. Private Mode) */
  }
  return mode;
}

export function readInitialNuiTheme(): NuiTheme {
  try {
    if (typeof localStorage !== "undefined") {
      const saved = localStorage.getItem(NUI_THEME_STORAGE_KEY);
      if (saved === "dark" || saved === "light") {
        return saved;
      }
    }
  } catch {
    /* ignore storage errors */
  }
  if (
    typeof window !== "undefined" &&
    typeof window.matchMedia === "function" &&
    window.matchMedia("(prefers-color-scheme: dark)").matches
  ) {
    return "dark";
  }
  return "light";
}

export function toggleNuiThemeValue(current: NuiTheme): NuiTheme {
  return current === "dark" ? "light" : "dark";
}
