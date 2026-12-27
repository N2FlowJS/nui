/* N2FlowJS Shared Web UI Helpers (zero-dependency) */
(function (global) {
  "use strict";

  var STORAGE_KEY = "nui-theme";

  function applyTheme(theme) {
    var dark = theme === "dark";
    var root = document.documentElement;
    root.setAttribute("data-theme", dark ? "dark" : "light");
    if (dark) {
      root.classList.add("nui-dark");
    } else {
      root.classList.remove("nui-dark");
    }
    try {
      global.localStorage.setItem(STORAGE_KEY, dark ? "dark" : "light");
    } catch (_e) {
      /* ignore storage errors */
    }
    return dark ? "dark" : "light";
  }

  function initTheme() {
    var saved = null;
    try {
      saved = global.localStorage.getItem(STORAGE_KEY);
    } catch (_e) {
      saved = null;
    }
    if (saved === "dark" || saved === "light") {
      return applyTheme(saved);
    }
    var prefersDark =
      typeof global.matchMedia === "function" &&
      global.matchMedia("(prefers-color-scheme: dark)").matches;
    return applyTheme(prefersDark ? "dark" : "light");
  }

  function toggleTheme() {
    var current = document.documentElement.getAttribute("data-theme");
    return applyTheme(current === "dark" ? "light" : "dark");
  }

  function createStripe() {
    var el = document.createElement("div");
    el.className = "nui-stripe";
    el.setAttribute("aria-hidden", "true");
    return el;
  }

  function createBadge(text, ok) {
    var el = document.createElement("span");
    el.className = ok ? "nui-badge-ok" : "nui-badge-err";
    el.textContent = text == null ? "" : String(text);
    return el;
  }

  function createCard(title, bodyNode) {
    var el = document.createElement("section");
    el.className = "nui-card";
    if (title) {
      var h = document.createElement("h3");
      h.style.margin = "0 0 8px 0";
      h.style.fontSize = "14px";
      h.textContent = title;
      el.appendChild(h);
    }
    if (bodyNode) {
      el.appendChild(bodyNode);
    }
    return el;
  }

  global.NUI = {
    initTheme: initTheme,
    setTheme: applyTheme,
    toggleTheme: toggleTheme,
    createStripe: createStripe,
    createBadge: createBadge,
    createCard: createCard
  };
})(typeof window !== "undefined" ? window : globalThis);
