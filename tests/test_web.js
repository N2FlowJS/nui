"use strict";

const assert = require("assert");
const fs = require("fs");
const path = require("path");
const vm = require("vm");

function createMockDom(initialPrefersDark) {
  const attrs = {};
  const classes = new Set();
  const storage = {};

  function makeEl(tag) {
    return {
      tagName: tag.toUpperCase(),
      className: "",
      textContent: "",
      style: {},
      children: [],
      attributes: {},
      setAttribute(k, v) {
        this.attributes[k] = String(v);
      },
      getAttribute(k) {
        return Object.prototype.hasOwnProperty.call(this.attributes, k) ? this.attributes[k] : null;
      },
      appendChild(child) {
        this.children.push(child);
        return child;
      },
    };
  }

  const documentElement = {
    setAttribute(k, v) {
      attrs[k] = String(v);
    },
    getAttribute(k) {
      return Object.prototype.hasOwnProperty.call(attrs, k) ? attrs[k] : null;
    },
    classList: {
      add(c) {
        classes.add(c);
      },
      remove(c) {
        classes.delete(c);
      },
      contains(c) {
        return classes.has(c);
      },
    },
  };

  const sandbox = {
    document: {
      documentElement,
      createElement: makeEl,
    },
    localStorage: {
      getItem(k) {
        return Object.prototype.hasOwnProperty.call(storage, k) ? storage[k] : null;
      },
      setItem(k, v) {
        storage[k] = String(v);
      },
    },
    matchMedia(q) {
      return { matches: initialPrefersDark && q.includes("dark") };
    },
  };
  sandbox.window = sandbox;
  sandbox.globalThis = sandbox;
  return { sandbox, classes, storage, makeEl };
}

const srcPath = path.join(__dirname, "..", "web", "components.js");
const src = fs.readFileSync(srcPath, "utf8");

/* 1. System dark preference fallback when localStorage is empty */
{
  const env = createMockDom(true);
  vm.runInNewContext(src, env.sandbox);
  assert.strictEqual(env.sandbox.NUI.initTheme(), "dark");
  assert.strictEqual(env.sandbox.document.documentElement.getAttribute("data-theme"), "dark");
  assert.strictEqual(env.classes.has("nui-dark"), true);
  assert.strictEqual(env.storage["nui-theme"], "dark");

  /* toggleTheme switches dark -> light */
  assert.strictEqual(env.sandbox.NUI.toggleTheme(), "light");
  assert.strictEqual(env.sandbox.document.documentElement.getAttribute("data-theme"), "light");
  assert.strictEqual(env.classes.has("nui-dark"), false);
  assert.strictEqual(env.storage["nui-theme"], "light");
}

/* 2. Stored theme overrides prefers-color-scheme and invalid values default to light */
{
  const env = createMockDom(true);
  vm.runInNewContext(src, env.sandbox);
  env.sandbox.localStorage.setItem("nui-theme", "light");
  assert.strictEqual(env.sandbox.NUI.initTheme(), "light");
  assert.strictEqual(env.sandbox.NUI.setTheme("unknown"), "light");
}

/* 3. DOM component builders & XSS-safe textContent */
{
  const env = createMockDom(false);
  vm.runInNewContext(src, env.sandbox);
  const { NUI } = env.sandbox;

  const stripe = NUI.createStripe();
  assert.strictEqual(stripe.className, "nui-stripe");
  assert.strictEqual(stripe.getAttribute("aria-hidden"), "true");

  const okBadge = NUI.createBadge("READY <script>", true);
  assert.strictEqual(okBadge.className, "nui-badge-ok");
  assert.strictEqual(okBadge.textContent, "READY <script>");

  const errBadge = NUI.createBadge(null, false);
  assert.strictEqual(errBadge.className, "nui-badge-err");
  assert.strictEqual(errBadge.textContent, "");

  const body = env.makeEl("p");
  const card = NUI.createCard("Metrics", body);
  assert.strictEqual(card.className, "nui-card");
  assert.strictEqual(card.children.length, 2);
  assert.strictEqual(card.children[0].tagName, "H3");
  assert.strictEqual(card.children[0].textContent, "Metrics");
  assert.strictEqual(card.children[1], body);
}

/* 4. Private Mode: localStorage throws and matchMedia is unavailable */
{
  const env = createMockDom(false);
  env.sandbox.localStorage = {
    getItem() {
      throw new Error("SecurityError");
    },
    setItem() {
      throw new Error("QuotaExceededError");
    },
  };
  delete env.sandbox.matchMedia;
  vm.runInNewContext(src, env.sandbox);
  assert.strictEqual(env.sandbox.NUI.initTheme(), "light");
  assert.strictEqual(env.sandbox.NUI.toggleTheme(), "dark");
  assert.strictEqual(env.classes.has("nui-dark"), true);
}

console.log("nui web components test passed (theme, toggle, private mode, DOM builders verified)");
