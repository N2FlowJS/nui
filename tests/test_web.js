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

  const kpi = NUI.createKpiCard("Vectors", 1024, "active");
  assert.strictEqual(kpi.className, "nui-card");
  assert.strictEqual(kpi.children.length, 3);
  assert.strictEqual(kpi.children[0].className, "nui-kpi-label nui-text-muted");
  assert.strictEqual(kpi.children[0].textContent, "Vectors");
  assert.strictEqual(kpi.children[1].className, "nui-kpi-value");
  assert.strictEqual(kpi.children[1].textContent, "1024");
  assert.strictEqual(kpi.children[2].className, "nui-kpi-sub nui-text-muted");
  assert.strictEqual(kpi.children[2].textContent, "active");

  const kpiEmpty = NUI.createKpiCard("Empty", null);
  assert.strictEqual(kpiEmpty.children.length, 2);
  assert.strictEqual(kpiEmpty.children[1].textContent, "-");

  const pb = NUI.createProgressBar("Upload <x>", 74.6);
  assert.strictEqual(pb.children.length, 2);
  assert.strictEqual(pb.children[0].className, "nui-progress-head");
  assert.strictEqual(pb.children[0].children[0].textContent, "Upload <x>");
  assert.strictEqual(pb.children[0].children[1].className, "nui-progress-val");
  assert.strictEqual(pb.children[0].children[1].textContent, "75%");
  assert.strictEqual(pb.children[1].className, "nui-progress-track");
  assert.strictEqual(pb.children[1].getAttribute("role"), "progressbar");
  assert.strictEqual(pb.children[1].getAttribute("aria-valuenow"), "75");
  assert.strictEqual(pb.children[1].children[0].style.width, "75%");

  const pbLow = NUI.createProgressBar("Low", -15);
  assert.strictEqual(pbLow.children[1].getAttribute("aria-valuenow"), "0");
  assert.strictEqual(pbLow.children[1].children[0].style.width, "0%");

  const pbHigh = NUI.createProgressBar("High", 250);
  assert.strictEqual(pbHigh.children[1].getAttribute("aria-valuenow"), "100");
  assert.strictEqual(pbHigh.children[1].children[0].style.width, "100%");

  const pbNaN = NUI.createProgressBar("Invalid", Number.NaN);
  assert.strictEqual(pbNaN.children[1].getAttribute("aria-valuenow"), "0");
  assert.strictEqual(pbNaN.children[1].children[0].style.width, "0%");

  const kv = NUI.createKvGrid({
    host: "127.0.0.1",
    tls: true,
    empty: null,
    tags: ["a", "b"],
    xss: "<img onerror=1>",
  });
  assert.strictEqual(kv.className, "nui-kv-grid");
  assert.strictEqual(kv.children.length, 5);
  assert.strictEqual(kv.children[0].className, "nui-kv-item");
  assert.strictEqual(kv.children[0].children[0].textContent, "host");
  assert.strictEqual(kv.children[0].children[1].textContent, "127.0.0.1");
  assert.strictEqual(kv.children[1].children[1].textContent, "TRUE");
  assert.strictEqual(kv.children[2].children[1].textContent, "\u2014");
  assert.strictEqual(kv.children[3].children[1].textContent, '["a","b"]');
  assert.strictEqual(kv.children[4].children[1].textContent, "<img onerror=1>");

  const kvEmpty = NUI.createKvGrid(null);
  assert.strictEqual(kvEmpty.className, "nui-kv-grid");
  assert.strictEqual(kvEmpty.children.length, 0);

  const bNeu = NUI.createBadgeTone("IDLE", "neutral");
  assert.strictEqual(bNeu.className, "nui-badge-neutral");
  assert.strictEqual(bNeu.textContent, "IDLE");
  assert.strictEqual(NUI.createBadgeTone("BAD", "weird").className, "nui-badge-neutral");
  assert.strictEqual(NUI.createBadgeTone("OK", "ok").className, "nui-badge-ok");
  assert.strictEqual(NUI.createBadgeTone("ERR", "err").className, "nui-badge-err");

  const tOk = NUI.createToast("Saved", "ok");
  assert.strictEqual(tOk.className, "nui-toast nui-toast-ok");
  assert.strictEqual(tOk.getAttribute("role"), "status");
  assert.strictEqual(tOk.textContent, "Saved");

  const tErr = NUI.createToast("Failed <x>", "err");
  assert.strictEqual(tErr.className, "nui-toast nui-toast-err");
  assert.strictEqual(tErr.getAttribute("role"), "alert");
  assert.strictEqual(tErr.textContent, "Failed <x>");

  const tNeu = NUI.createToast(null);
  assert.strictEqual(tNeu.className, "nui-toast nui-toast-neutral");
  assert.strictEqual(tNeu.getAttribute("role"), "status");
  assert.strictEqual(tNeu.textContent, "");

  const actBtn = NUI.createBadgeTone("Retry", "neutral");
  const emp = NUI.createEmptyState("No collections <script>", "Create one first", actBtn);
  assert.strictEqual(emp.className, "nui-empty");
  assert.strictEqual(emp.children.length, 3);
  assert.strictEqual(emp.children[0].className, "nui-empty-title");
  assert.strictEqual(emp.children[0].textContent, "No collections <script>");
  assert.strictEqual(emp.children[1].className, "nui-empty-desc");
  assert.strictEqual(emp.children[1].textContent, "Create one first");
  assert.strictEqual(emp.children[2].className, "nui-empty-actions");
  assert.strictEqual(emp.children[2].children[0], actBtn);

  const empMin = NUI.createEmptyState("Empty");
  assert.strictEqual(empMin.children.length, 1);
  assert.strictEqual(empMin.children[0].textContent, "Empty");

  const inp = NUI.createInput({
    type: "text",
    placeholder: "Enter host",
    value: "127.0.0.1",
    ariaLabel: "Gateway host",
  });
  assert.strictEqual(inp.tagName, "INPUT");
  assert.strictEqual(inp.className, "nui-input");
  assert.strictEqual(inp.type, "text");
  assert.strictEqual(inp.getAttribute("placeholder"), "Enter host");
  assert.strictEqual(inp.value, "127.0.0.1");
  assert.strictEqual(inp.getAttribute("aria-label"), "Gateway host");

  const fld = NUI.createField("Host <script>", inp, "Invalid host <x>");
  assert.strictEqual(fld.className, "nui-field");
  assert.strictEqual(fld.children.length, 3);
  assert.strictEqual(fld.children[0].className, "nui-label");
  assert.strictEqual(fld.children[0].textContent, "Host <script>");
  assert.strictEqual(fld.children[1], inp);
  assert.strictEqual(fld.children[2].className, "nui-field-error");
  assert.strictEqual(fld.children[2].getAttribute("role"), "alert");
  assert.strictEqual(fld.children[2].textContent, "Invalid host <x>");

  const copyBtn = NUI.createBadgeTone("Copy", "neutral");
  const cb = NUI.createCodeBlock(".mcp.json <script>", '{"port":1307}', copyBtn);
  assert.strictEqual(cb.className, "nui-code-block");
  assert.strictEqual(cb.children.length, 2);
  assert.strictEqual(cb.children[0].className, "nui-code-head");
  assert.strictEqual(cb.children[0].children[0].className, "nui-code-title");
  assert.strictEqual(cb.children[0].children[0].textContent, ".mcp.json <script>");
  assert.strictEqual(cb.children[0].children[1], copyBtn);
  assert.strictEqual(cb.children[1].tagName, "PRE");
  assert.strictEqual(cb.children[1].className, "nui-code-pre");
  assert.strictEqual(cb.children[1].textContent, '{"port":1307}');

  const cbMin = NUI.createCodeBlock(null, null);
  assert.strictEqual(cbMin.children.length, 1);
  assert.strictEqual(cbMin.children[0].textContent, "");

  const sel = NUI.createSelect(
    ["bm25", { value: "hybrid", label: "Hybrid <RRF>" }, { value: "locked", label: "Locked", disabled: true }],
    { id: "mode-sel", name: "mode", value: "hybrid", ariaLabel: "Search mode" }
  );
  assert.strictEqual(sel.tagName, "SELECT");
  assert.strictEqual(sel.className, "nui-select");
  assert.strictEqual(sel.id, "mode-sel");
  assert.strictEqual(sel.name, "mode");
  assert.strictEqual(sel.value, "hybrid");
  assert.strictEqual(sel.getAttribute("aria-label"), "Search mode");
  assert.strictEqual(sel.children.length, 3);
  assert.strictEqual(sel.children[0].tagName, "OPTION");
  assert.strictEqual(sel.children[0].value, "bm25");
  assert.strictEqual(sel.children[0].textContent, "bm25");
  assert.strictEqual(sel.children[1].value, "hybrid");
  assert.strictEqual(sel.children[1].textContent, "Hybrid <RRF>");
  assert.strictEqual(sel.children[2].disabled, true);

  const retryBtn = env.sandbox.document.createElement("button");
  retryBtn.className = "nui-btn";
  retryBtn.textContent = "Retry";
  const alertErr = NUI.createAlert("Sync Failed", "Disk <full>", "err", retryBtn);
  assert.strictEqual(alertErr.className, "nui-alert nui-alert-err");
  assert.strictEqual(alertErr.getAttribute("role"), "alert");
  assert.strictEqual(alertErr.children.length, 2);
  assert.strictEqual(alertErr.children[0].className, "nui-alert-head");
  assert.strictEqual(alertErr.children[0].children[0].className, "nui-alert-title");
  assert.strictEqual(alertErr.children[0].children[0].textContent, "Sync Failed");
  assert.strictEqual(alertErr.children[0].children[1].className, "nui-alert-actions");
  assert.strictEqual(alertErr.children[0].children[1].children[0], retryBtn);
  assert.strictEqual(alertErr.children[1].className, "nui-alert-desc");
  assert.strictEqual(alertErr.children[1].textContent, "Disk <full>");

  const alertFallback = NUI.createAlert("Idle", null, "unknown");
  assert.strictEqual(alertFallback.className, "nui-alert nui-alert-neutral");
  assert.strictEqual(alertFallback.getAttribute("role"), "status");
  assert.strictEqual(alertFallback.children.length, 1);
  assert.strictEqual(alertFallback.children[0].children.length, 1);
  assert.strictEqual(alertFallback.children[0].children[0].textContent, "Idle");

  let changedTo = null;
  const tabs = NUI.createTabs(
    [
      "overview",
      { id: "vectors", label: "Vectors <script>", badge: "42" },
    ],
    {
      activeId: "vectors",
      ariaLabel: "Studio Sections",
      onChange(id, idx) {
        changedTo = `${id}:${idx}`;
      },
    }
  );
  assert.strictEqual(tabs.tagName, "NAV");
  assert.strictEqual(tabs.className, "nui-tabs");
  assert.strictEqual(tabs.getAttribute("role"), "tablist");
  assert.strictEqual(tabs.getAttribute("aria-label"), "Studio Sections");
  assert.strictEqual(tabs.children.length, 2);
  assert.strictEqual(tabs.children[0].className, "nui-tab");
  assert.strictEqual(tabs.children[0].getAttribute("aria-selected"), "false");
  assert.strictEqual(tabs.children[0].children[0].textContent, "overview");
  assert.strictEqual(tabs.children[1].className, "nui-tab nui-tab-active");
  assert.strictEqual(tabs.children[1].getAttribute("aria-selected"), "true");
  assert.strictEqual(tabs.children[1].children[0].textContent, "Vectors <script>");
  assert.strictEqual(tabs.children[1].children[1].className, "nui-tab-badge");
  assert.strictEqual(tabs.children[1].children[1].textContent, "42");

  tabs.children[0].onclick();
  assert.strictEqual(changedTo, "overview:0");
  assert.strictEqual(tabs.children[0].className, "nui-tab nui-tab-active");
  assert.strictEqual(tabs.children[0].getAttribute("aria-selected"), "true");
  assert.strictEqual(tabs.children[1].className, "nui-tab");
  assert.strictEqual(tabs.children[1].getAttribute("aria-selected"), "false");

  const emptyTabs = NUI.createTabs(null);
  assert.strictEqual(emptyTabs.className, "nui-tabs");
  assert.strictEqual(emptyTabs.children.length, 0);

  let checkedState = null;
  const chk = NUI.createCheckbox("Semantic Cache", {
    id: "chk-sem",
    name: "semantic",
    checked: true,
    description: "Use <vector> similarity",
    ariaLabel: "Toggle semantic cache",
    onChange(next) {
      checkedState = next;
    },
  });
  assert.strictEqual(chk.tagName, "LABEL");
  assert.strictEqual(chk.className, "nui-check");
  assert.strictEqual(chk.children[0].tagName, "INPUT");
  assert.strictEqual(chk.children[0].type, "checkbox");
  assert.strictEqual(chk.children[0].className, "nui-check-input");
  assert.strictEqual(chk.children[0].id, "chk-sem");
  assert.strictEqual(chk.children[0].name, "semantic");
  assert.strictEqual(chk.children[0].checked, true);
  assert.strictEqual(chk.children[0].getAttribute("aria-label"), "Toggle semantic cache");
  assert.strictEqual(chk.children[1].className, "nui-check-body");
  assert.strictEqual(chk.children[1].children[0].className, "nui-check-label");
  assert.strictEqual(chk.children[1].children[0].textContent, "Semantic Cache");
  assert.strictEqual(chk.children[1].children[1].className, "nui-check-desc");
  assert.strictEqual(chk.children[1].children[1].textContent, "Use <vector> similarity");
  chk.children[0].checked = false;
  chk.children[0].onchange();
  assert.strictEqual(checkedState, false);

  const chkMin = NUI.createCheckbox(null);
  assert.strictEqual(chkMin.children[0].checked, false);
  assert.strictEqual(chkMin.children[1].children.length, 1);
  assert.strictEqual(chkMin.children[1].children[0].textContent, "");

  const ta = NUI.createTextarea({
    id: "ta-prompt",
    name: "prompt",
    placeholder: "Enter prompt...",
    value: "SELECT <x>",
    rows: 5.9,
    ariaLabel: "Prompt editor",
    readOnly: true,
    disabled: true,
  });
  assert.strictEqual(ta.tagName, "TEXTAREA");
  assert.strictEqual(ta.className, "nui-textarea");
  assert.strictEqual(ta.id, "ta-prompt");
  assert.strictEqual(ta.name, "prompt");
  assert.strictEqual(ta.getAttribute("placeholder"), "Enter prompt...");
  assert.strictEqual(ta.value, "SELECT <x>");
  assert.strictEqual(ta.getAttribute("rows"), "5");
  assert.strictEqual(ta.getAttribute("aria-label"), "Prompt editor");
  assert.strictEqual(ta.readOnly, true);
  assert.strictEqual(ta.disabled, true);

  const taMin = NUI.createTextarea(null);
  assert.strictEqual(taMin.tagName, "TEXTAREA");
  assert.strictEqual(taMin.className, "nui-textarea");
  assert.strictEqual(taMin.getAttribute("rows"), null);

  let btnClicks = 0;
  const btnPrimary = NUI.createButton("Save <b>Now</b>", {
    variant: "primary",
    id: "btn-save",
    ariaLabel: "Save settings",
    onClick() {
      btnClicks += 1;
    },
  });
  assert.strictEqual(btnPrimary.tagName, "BUTTON");
  assert.strictEqual(btnPrimary.type, "button");
  assert.strictEqual(btnPrimary.className, "nui-btn nui-btn-primary");
  assert.strictEqual(btnPrimary.textContent, "Save <b>Now</b>");
  assert.strictEqual(btnPrimary.id, "btn-save");
  assert.strictEqual(btnPrimary.getAttribute("aria-label"), "Save settings");
  btnPrimary.onclick();
  assert.strictEqual(btnClicks, 1);

  const btnDanger = NUI.createButton("Purge", {
    variant: "danger",
    type: "submit",
    disabled: true,
  });
  assert.strictEqual(btnDanger.className, "nui-btn nui-btn-danger");
  assert.strictEqual(btnDanger.type, "submit");
  assert.strictEqual(btnDanger.disabled, true);

  const btnSec = NUI.createButton(null);
  assert.strictEqual(btnSec.className, "nui-btn nui-btn-secondary");
  assert.strictEqual(btnSec.type, "button");
  assert.strictEqual(btnSec.textContent, "");

  let clickedRow = -1;
  const tbl = NUI.createTable(
    [{ key: "id", label: "App <ID>" }, { key: "port", label: "Port" }],
    [
      { id: "nbase<1>", port: 1307 },
      { id: "nflow", port: null },
    ],
    {
      caption: "Services <dev>",
      selectedIndex: 0,
      onRowClick(idx) {
        clickedRow = idx;
      },
    }
  );
  assert.strictEqual(tbl.className, "nui-table-wrap");
  const tableEl = tbl.children[0];
  assert.strictEqual(tableEl.tagName, "TABLE");
  assert.strictEqual(tableEl.className, "nui-table");
  assert.strictEqual(tableEl.children[0].tagName, "CAPTION");
  assert.strictEqual(tableEl.children[0].textContent, "Services <dev>");
  const thead = tableEl.children[1];
  const thCells = thead.children[0].children;
  assert.strictEqual(thCells.length, 2);
  assert.strictEqual(thCells[0].textContent, "App <ID>");
  assert.strictEqual(thCells[0].getAttribute("scope"), "col");
  const tbody = tableEl.children[2];
  assert.strictEqual(tbody.children.length, 2);
  assert.strictEqual(tbody.children[0].className, "nui-table-row-selected");
  assert.strictEqual(tbody.children[0].children[0].textContent, "nbase<1>");
  assert.strictEqual(tbody.children[1].children[1].textContent, "\u2014");
  tbody.children[1].onclick();
  assert.strictEqual(clickedRow, 1);

  const tblEmpty = NUI.createTable(["Name", "Value"], [], { emptyText: "Empty!" });
  const emptyCell = tblEmpty.children[0].children[1].children[0].children[0];
  assert.strictEqual(emptyCell.className, "nui-table-empty");
  assert.strictEqual(emptyCell.getAttribute("colspan"), "2");
  assert.strictEqual(emptyCell.textContent, "Empty!");

  const divPlain = NUI.createDivider();
  assert.strictEqual(divPlain.tagName, "HR");
  assert.strictEqual(divPlain.className, "nui-divider");

  const divLbl = NUI.createDivider("Metrics <v1>");
  assert.strictEqual(divLbl.tagName, "DIV");
  assert.strictEqual(divLbl.className, "nui-divider-label");
  assert.strictEqual(divLbl.getAttribute("role"), "separator");
  assert.strictEqual(divLbl.children[0].textContent, "Metrics <v1>");

  const tb = NUI.createToolbar(
    [NUI.createBadge("OK", true)],
    [NUI.createButton("Refresh", { variant: "secondary" })]
  );
  assert.strictEqual(tb.className, "nui-toolbar");
  assert.strictEqual(tb.children.length, 2);
  assert.strictEqual(tb.children[0].className, "nui-toolbar-group");
  assert.strictEqual(tb.children[1].className, "nui-toolbar-group");
  assert.strictEqual(tb.children[0].children[0].textContent, "OK");
  assert.strictEqual(tb.children[1].children[0].textContent, "Refresh");

  let itemClicked = false;
  const liClick = NUI.createListItem("openai-gpt <primary>", {
    subtitle: "https://api.openai.com/v1",
    badge: "HEALTHY",
    tone: "ok",
    selected: true,
    onClick() {
      itemClicked = true;
    },
  });
  assert.strictEqual(liClick.tagName, "BUTTON");
  assert.strictEqual(liClick.type, "button");
  assert.strictEqual(liClick.getAttribute("aria-pressed"), "true");
  assert.ok(liClick.className.includes("nui-list-item-clickable"));
  assert.ok(liClick.className.includes("nui-list-item-selected"));
  assert.strictEqual(liClick.children[0].children[0].textContent, "openai-gpt <primary>");
  assert.strictEqual(liClick.children[0].children[1].textContent, "https://api.openai.com/v1");
  assert.strictEqual(liClick.children[1].children[0].textContent, "HEALTHY");
  assert.strictEqual(liClick.children[1].children[0].className, "nui-badge-ok");
  liClick.onclick();
  assert.strictEqual(itemClicked, true);

  const liStatic = NUI.createListItem("Static Row");
  assert.strictEqual(liStatic.tagName, "DIV");
  assert.strictEqual(liStatic.className, "nui-list-item");
  assert.strictEqual(liStatic.children.length, 1);
  assert.strictEqual(liStatic.children[0].children[0].textContent, "Static Row");

  let pagedDir = "";
  const pg = NUI.createPagination({
    page: 2,
    totalPages: 5,
    onPrev() {
      pagedDir = "prev";
    },
    onNext() {
      pagedDir = "next";
    },
  });
  assert.strictEqual(pg.tagName, "NAV");
  assert.strictEqual(pg.className, "nui-pagination");
  assert.strictEqual(pg.getAttribute("aria-label"), "Pagination");
  assert.strictEqual(pg.children[0].className, "nui-pagination-info");
  assert.strictEqual(pg.children[0].textContent, "Page 2 of 5");
  const pgBtns = pg.children[1].children;
  assert.strictEqual(pgBtns[0].disabled, undefined);
  assert.strictEqual(pgBtns[1].disabled, undefined);
  pgBtns[0].onclick();
  assert.strictEqual(pagedDir, "prev");
  pgBtns[1].onclick();
  assert.strictEqual(pagedDir, "next");

  const pgEnd = NUI.createPagination({ info: "Showing <1-20>", page: 1, totalPages: 1 });
  assert.strictEqual(pgEnd.children[0].textContent, "Showing <1-20>");
  assert.strictEqual(pgEnd.children[1].children[0].disabled, true);
  assert.strictEqual(pgEnd.children[1].children[1].disabled, true);

  let modalClosed = 0;
  const confirmBtn = NUI.createButton("Purge", { variant: "danger" });
  const modal = NUI.createModal("Delete <Index>", {
    body: "Cannot <undo>",
    danger: true,
    closeLabel: "Dismiss",
    footer: [confirmBtn],
    onClose() {
      modalClosed += 1;
    },
  });
  assert.strictEqual(modal.className, "nui-modal-backdrop");
  assert.strictEqual(modal.getAttribute("role"), "presentation");
  const dlg = modal.children[0];
  assert.strictEqual(dlg.className, "nui-modal nui-modal-danger");
  assert.strictEqual(dlg.getAttribute("role"), "dialog");
  assert.strictEqual(dlg.getAttribute("aria-modal"), "true");
  assert.strictEqual(dlg.children[0].className, "nui-modal-head");
  assert.strictEqual(dlg.children[0].children[0].textContent, "Delete <Index>");
  const closeBtn = dlg.children[0].children[1];
  assert.strictEqual(closeBtn.getAttribute("aria-label"), "Dismiss");
  closeBtn.onclick();
  assert.strictEqual(modalClosed, 1);
  modal.onclick({ target: modal });
  assert.strictEqual(modalClosed, 2);
  modal.onclick({ target: dlg });
  assert.strictEqual(modalClosed, 2);
  assert.strictEqual(dlg.children[1].className, "nui-modal-body");
  assert.strictEqual(dlg.children[1].children[0].textContent, "Cannot <undo>");
  assert.strictEqual(dlg.children[2].className, "nui-modal-foot");
  assert.strictEqual(dlg.children[2].children[0], confirmBtn);

  const modalMin = NUI.createModal(null);
  assert.strictEqual(modalMin.children[0].className, "nui-modal");
  assert.strictEqual(modalMin.children[0].children.length, 2);
  assert.strictEqual(modalMin.children[0].children[0].children.length, 1);

  const searchEvents = [];
  let searchClears = 0;
  const search = NUI.createSearchInput({
    id: "q-apps",
    name: "query",
    placeholder: "Search <apps>...",
    value: "nbase",
    ariaLabel: "Search apps",
    clearLabel: "Reset search",
    onInput(v) {
      searchEvents.push(v);
    },
    onClear() {
      searchClears += 1;
    },
  });
  assert.strictEqual(search.className, "nui-search");
  assert.strictEqual(search.children[0].className, "nui-search-icon");
  assert.strictEqual(search.children[0].getAttribute("aria-hidden"), "true");
  const sInput = search.children[1];
  const sClear = search.children[2];
  assert.strictEqual(sInput.tagName, "INPUT");
  assert.strictEqual(sInput.type, "search");
  assert.strictEqual(sInput.className, "nui-search-input");
  assert.strictEqual(sInput.id, "q-apps");
  assert.strictEqual(sInput.name, "query");
  assert.strictEqual(sInput.getAttribute("placeholder"), "Search <apps>...");
  assert.strictEqual(sInput.value, "nbase");
  assert.strictEqual(sInput.getAttribute("aria-label"), "Search apps");
  assert.strictEqual(sClear.tagName, "BUTTON");
  assert.strictEqual(sClear.type, "button");
  assert.strictEqual(sClear.className, "nui-search-clear");
  assert.strictEqual(sClear.getAttribute("aria-label"), "Reset search");
  assert.strictEqual(sClear.hidden, false);
  sClear.onclick();
  assert.strictEqual(sInput.value, "");
  assert.strictEqual(sClear.hidden, true);
  assert.strictEqual(searchClears, 1);
  sInput.value = "nflow";
  sInput.oninput();
  assert.strictEqual(sClear.hidden, false);
  assert.deepStrictEqual(searchEvents, ["nflow"]);

  const searchMin = NUI.createSearchInput(null);
  assert.strictEqual(searchMin.children[1].value, "");
  assert.strictEqual(searchMin.children[2].hidden, true);

  const wBadge = NUI.createBadgeTone("DEGRADED", "warn");
  assert.strictEqual(wBadge.className, "nui-badge-warn");
  assert.strictEqual(wBadge.textContent, "DEGRADED");

  const wToast = NUI.createToast("Near daily cap", "warn");
  assert.strictEqual(wToast.className, "nui-toast nui-toast-warn");
  assert.strictEqual(wToast.getAttribute("role"), "status");

  const wAlert = NUI.createAlert("WAL Uncheckpointed", "Run checkpoint soon.", "warn");
  assert.strictEqual(wAlert.className, "nui-alert nui-alert-warn");
  assert.strictEqual(wAlert.getAttribute("role"), "status");

  let chipClicks = 0;
  const chip = NUI.createChip("BM25 <tag>", {
    active: true,
    count: 12,
    id: "chip-bm25",
    ariaLabel: "Filter BM25",
    onClick() {
      chipClicks += 1;
    },
  });
  assert.strictEqual(chip.tagName, "BUTTON");
  assert.strictEqual(chip.type, "button");
  assert.strictEqual(chip.className, "nui-chip nui-chip-active");
  assert.strictEqual(chip.getAttribute("aria-pressed"), "true");
  assert.strictEqual(chip.children[0].textContent, "BM25 <tag>");
  assert.strictEqual(chip.children[1].className, "nui-chip-count");
  assert.strictEqual(chip.children[1].textContent, "12");
  chip.onclick();
  assert.strictEqual(chipClicks, 1);

  const chipGroupSel = [];
  const cg = NUI.createChipGroup(
    [
      { id: "all", label: "All", count: 4 },
      { id: "running", label: "Running", count: 2 },
    ],
    {
      activeId: "all",
      ariaLabel: "App filter",
      onChange(id, idx) {
        chipGroupSel.push(`${id}:${idx}`);
      },
    }
  );
  assert.strictEqual(cg.className, "nui-chip-group");
  assert.strictEqual(cg.getAttribute("role"), "group");
  assert.strictEqual(cg.children.length, 2);
  assert.strictEqual(cg.children[0].getAttribute("aria-pressed"), "true");
  assert.strictEqual(cg.children[1].getAttribute("aria-pressed"), "false");
  cg.children[1].onclick();
  assert.strictEqual(cg.children[0].className, "nui-chip");
  assert.strictEqual(cg.children[0].getAttribute("aria-pressed"), "false");
  assert.strictEqual(cg.children[1].className, "nui-chip nui-chip-active");
  assert.strictEqual(cg.children[1].getAttribute("aria-pressed"), "true");
  assert.deepStrictEqual(chipGroupSel, ["running:1"]);

  let switchVal = null;
  const sw = NUI.createSwitch("Semantic Cache <v2>", {
    checked: false,
    description: "Embed and match prompts",
    id: "sw-sem",
    onChange(next) {
      switchVal = next;
    },
  });
  assert.strictEqual(sw.tagName, "LABEL");
  assert.strictEqual(sw.className, "nui-switch");
  const swBtn = sw.children[0];
  assert.strictEqual(swBtn.tagName, "BUTTON");
  assert.strictEqual(swBtn.getAttribute("role"), "switch");
  assert.strictEqual(swBtn.getAttribute("aria-checked"), "false");
  assert.strictEqual(swBtn.className, "nui-switch-btn");
  assert.strictEqual(sw.children[1].children[0].textContent, "Semantic Cache <v2>");
  assert.strictEqual(sw.children[1].children[1].textContent, "Embed and match prompts");
  swBtn.onclick();
  assert.strictEqual(swBtn.getAttribute("aria-checked"), "true");
  assert.strictEqual(swBtn.className, "nui-switch-btn nui-switch-checked");
  assert.strictEqual(switchVal, true);

  const swDisabled = NUI.createSwitch("Locked", { checked: true, disabled: true });
  assert.strictEqual(swDisabled.children[0].disabled, true);
  swDisabled.children[0].onclick();
  assert.strictEqual(swDisabled.children[0].getAttribute("aria-checked"), "true");

  /* Status dot primitives */
  const stOk = NUI.createStatusDot("Gateway <online>", "ok");
  assert.ok(stOk.className.includes("nui-status") && stOk.className.includes("nui-status-ok"));
  assert.strictEqual(stOk.children[0].className, "nui-status-dot");
  assert.strictEqual(stOk.children[0].getAttribute("aria-hidden"), "true");
  assert.strictEqual(stOk.children[1].className, "nui-status-label");
  assert.strictEqual(stOk.children[1].textContent, "Gateway <online>");

  const stWarn = NUI.createStatusDot("Degraded", "warn");
  assert.ok(stWarn.className.includes("nui-status-warn"));
  const stErr = NUI.createStatusDot("Offline", "err");
  assert.ok(stErr.className.includes("nui-status-err"));
  const stFallback = NUI.createStatusDot("", "bad");
  assert.ok(stFallback.className.includes("nui-status-neutral"));
  assert.strictEqual(stFallback.children.length, 1);

  /* Accordion / collapsible section primitives */
  let accToggled = null;
  const accBody = env.sandbox.document.createElement("pre");
  accBody.textContent = "{\"ok\":true}";
  const acc = NUI.createAccordion("<script>Raw JSON</script>", accBody, {
    expanded: false,
    summary: "1 key",
    onToggle(open) {
      accToggled = open;
    },
  });
  assert.strictEqual(acc.className, "nui-accordion");
  assert.strictEqual(acc.children[0].getAttribute("aria-expanded"), "false");
  assert.strictEqual(acc.children[0].children[0].textContent, "<script>Raw JSON</script>");
  assert.strictEqual(acc.children[0].children[1].textContent, "1 key");
  assert.strictEqual(acc.children[0].children[2].getAttribute("aria-hidden"), "true");
  assert.strictEqual(acc.children[1].className, "nui-accordion-panel");
  assert.strictEqual(acc.children[1].hidden, true);
  assert.strictEqual(acc.children[0].getAttribute("aria-controls"), acc.children[1].getAttribute("id"));
  acc.children[0].onclick();
  assert.strictEqual(acc.children[0].getAttribute("aria-expanded"), "true");
  assert.strictEqual(acc.children[1].hidden, false);
  assert.strictEqual(accToggled, true);

  /* Skeleton / loading placeholder primitives */
  const skLines = NUI.createSkeleton({ lines: 3 });
  assert.strictEqual(skLines.className, "nui-skeleton-group");
  assert.strictEqual(skLines.getAttribute("aria-busy"), "true");
  assert.strictEqual(skLines.getAttribute("aria-hidden"), "true");
  assert.strictEqual(skLines.children.length, 3);
  assert.strictEqual(skLines.children[0].className, "nui-skeleton nui-skeleton-line nui-skeleton-animated");
  assert.strictEqual(skLines.children[2].style.width, "65%");

  const skCard = NUI.createSkeleton({ variant: "card", lines: 20, animated: false, label: "Loading <rows>" });
  assert.strictEqual(skCard.className, "nui-skeleton-card nui-skeleton-group");
  assert.strictEqual(skCard.getAttribute("role"), "status");
  assert.strictEqual(skCard.getAttribute("aria-label"), "Loading <rows>");
  assert.strictEqual(skCard.children.length, 12);
  assert.strictEqual(skCard.children[0].className, "nui-skeleton nui-skeleton-line");

  const skCircle = NUI.createSkeleton({ variant: "circle", width: 48, height: 48 });
  assert.strictEqual(skCircle.tagName, "SPAN");
  assert.strictEqual(skCircle.className, "nui-skeleton nui-skeleton-circle nui-skeleton-animated");
  assert.strictEqual(skCircle.style.width, "48px");
  assert.strictEqual(skCircle.style.height, "48px");

  /* Breadcrumb navigation primitives + unsafe href sanitization */
  let bcClicked = null;
  const bc = NUI.createBreadcrumbs([
    { label: "Collections", onClick(it, idx) { bcClicked = `${it.label}:${idx}`; } },
    { label: "Docs <v2>", href: "https://n2flowjs.github.io/nbase/" },
    { label: "Bad Link", href: "javascript:alert(1)" },
    { label: "chunks_hnsw" },
  ]);
  assert.strictEqual(bc.tagName, "NAV");
  assert.strictEqual(bc.className, "nui-breadcrumbs");
  assert.strictEqual(bc.getAttribute("aria-label"), "Breadcrumb");
  const bcList = bc.children[0];
  assert.strictEqual(bcList.tagName, "OL");
  assert.strictEqual(bcList.children.length, 4);
  assert.strictEqual(bcList.children[0].children[0].tagName, "BUTTON");
  bcList.children[0].children[0].onclick();
  assert.strictEqual(bcClicked, "Collections:0");
  assert.strictEqual(bcList.children[1].children[0].getAttribute("aria-hidden"), "true");
  assert.strictEqual(bcList.children[1].children[1].tagName, "A");
  assert.strictEqual(bcList.children[1].children[1].textContent, "Docs <v2>");
  assert.strictEqual(bcList.children[1].children[1].getAttribute("href"), "https://n2flowjs.github.io/nbase/");
  assert.strictEqual(bcList.children[2].children[1].tagName, "SPAN");
  assert.strictEqual(bcList.children[2].children[1].getAttribute("href"), null);
  assert.strictEqual(bcList.children[3].children[1].className, "nui-breadcrumbs-current");
  assert.strictEqual(bcList.children[3].children[1].getAttribute("aria-current"), "page");

  /* Stepper / multi-step progress primitives + state/empty/invalid handling */
  const stp = NUI.createStepper(
    [
      { label: "<script>Connect</script>", state: "done" },
      { label: "Configure", state: "active" },
      { label: "Deploy", state: "pending" },
    ],
    { ariaLabel: "Setup steps" }
  );
  assert.strictEqual(stp.tagName, "OL");
  assert.strictEqual(stp.className, "nui-stepper");
  assert.strictEqual(stp.getAttribute("aria-label"), "Setup steps");
  assert.strictEqual(stp.children.length, 5);
  assert.strictEqual(stp.children[0].className, "nui-stepper-item nui-stepper-done");
  assert.strictEqual(stp.children[0].getAttribute("aria-current"), null);
  assert.strictEqual(stp.children[0].children[0].className, "nui-stepper-dot");
  assert.strictEqual(stp.children[0].children[0].getAttribute("aria-hidden"), "true");
  assert.strictEqual(stp.children[0].children[0].textContent, "\u2713");
  assert.strictEqual(stp.children[0].children[1].textContent, "<script>Connect</script>");
  assert.strictEqual(stp.children[1].className, "nui-stepper-connector nui-stepper-connector-done");
  assert.strictEqual(stp.children[1].getAttribute("aria-hidden"), "true");
  assert.strictEqual(stp.children[2].className, "nui-stepper-item nui-stepper-active");
  assert.strictEqual(stp.children[2].getAttribute("aria-current"), "step");
  assert.strictEqual(stp.children[2].children[0].textContent, "2");
  assert.strictEqual(stp.children[2].children[1].textContent, "Configure");
  assert.strictEqual(stp.children[3].className, "nui-stepper-connector");
  assert.strictEqual(stp.children[4].className, "nui-stepper-item nui-stepper-pending");
  assert.strictEqual(stp.children[4].getAttribute("aria-current"), null);
  assert.strictEqual(stp.children[4].children[0].textContent, "3");

  const stpIdx = NUI.createStepper(["Step A", "Step B", "Step C"], { activeIndex: 1 });
  assert.strictEqual(stpIdx.getAttribute("aria-label"), "Progress");
  assert.strictEqual(stpIdx.children[0].className, "nui-stepper-item nui-stepper-done");
  assert.strictEqual(stpIdx.children[1].className, "nui-stepper-connector nui-stepper-connector-done");
  assert.strictEqual(stpIdx.children[2].className, "nui-stepper-item nui-stepper-active");
  assert.strictEqual(stpIdx.children[2].getAttribute("aria-current"), "step");
  assert.strictEqual(stpIdx.children[3].className, "nui-stepper-connector");
  assert.strictEqual(stpIdx.children[4].className, "nui-stepper-item nui-stepper-pending");

  const stpEmpty = NUI.createStepper([]);
  assert.strictEqual(stpEmpty.tagName, "OL");
  assert.strictEqual(stpEmpty.children.length, 0);
  const stpNull = NUI.createStepper(null);
  assert.strictEqual(stpNull.children.length, 0);

  const stpBad = NUI.createStepper(
    [{ label: null, state: "bogus" }, null],
    { activeIndex: NaN, ariaLabel: "" }
  );
  assert.strictEqual(stpBad.getAttribute("aria-label"), "Progress");
  assert.strictEqual(stpBad.children.length, 3);
  assert.strictEqual(stpBad.children[0].className, "nui-stepper-item nui-stepper-pending");
  assert.strictEqual(stpBad.children[0].children[0].textContent, "1");
  assert.strictEqual(stpBad.children[0].children[1].textContent, "");
  assert.strictEqual(stpBad.children[1].className, "nui-stepper-connector");
  assert.strictEqual(stpBad.children[2].className, "nui-stepper-item nui-stepper-pending");
  assert.strictEqual(stpBad.children[2].children[0].textContent, "2");
  assert.strictEqual(stpBad.children[2].children[1].textContent, "");

  /* Spinner / activity indicator primitives + a11y/size/paused/XSS guards */
  const spn = NUI.createSpinner("Syncing <HNSW>...", { size: "lg" });
  assert.strictEqual(spn.tagName, "SPAN");
  assert.strictEqual(spn.className, "nui-spinner nui-spinner-lg");
  assert.strictEqual(spn.getAttribute("role"), "status");
  assert.strictEqual(spn.getAttribute("aria-live"), "polite");
  assert.strictEqual(spn.getAttribute("aria-label"), null);
  assert.strictEqual(spn.children.length, 2);
  assert.strictEqual(spn.children[0].className, "nui-spinner-ring");
  assert.strictEqual(spn.children[0].getAttribute("aria-hidden"), "true");
  assert.strictEqual(spn.children[1].className, "nui-spinner-label");
  assert.strictEqual(spn.children[1].textContent, "Syncing <HNSW>...");

  const spnIdle = NUI.createSpinner(null, { size: "invalid", paused: true });
  assert.strictEqual(spnIdle.className, "nui-spinner nui-spinner-md nui-spinner-paused");
  assert.strictEqual(spnIdle.getAttribute("aria-label"), "Loading");
  assert.strictEqual(spnIdle.children.length, 1);

  const spnObj = NUI.createSpinner({ label: "", size: "sm", ariaLabel: "Checking updates" });
  assert.strictEqual(spnObj.className, "nui-spinner nui-spinner-sm");
  assert.strictEqual(spnObj.getAttribute("aria-label"), "Checking updates");
  assert.strictEqual(spnObj.children.length, 1);

  /* Tooltip / hint primitives + aria-describedby / placement / empty / XSS guards */
  const tip = NUI.createTooltip("Metric <L2>", { label: "Info", placement: "bottom" });
  assert.strictEqual(tip.tagName, "SPAN");
  assert.strictEqual(tip.className, "nui-tooltip nui-tooltip-bottom");
  assert.strictEqual(tip.children.length, 2);
  assert.strictEqual(tip.children[0].tagName, "BUTTON");
  assert.strictEqual(tip.children[0].getAttribute("type"), "button");
  assert.strictEqual(tip.children[0].className, "nui-tooltip-trigger");
  assert.strictEqual(tip.children[0].textContent, "Info");
  const tipId = tip.children[0].getAttribute("aria-describedby");
  assert.ok(tipId && tipId.startsWith("nui-tooltip-"));
  assert.strictEqual(tip.children[1].getAttribute("role"), "tooltip");
  assert.strictEqual(tip.children[1].getAttribute("id"), tipId);
  assert.strictEqual(tip.children[1].textContent, "Metric <L2>");

  const customBtn = NUI.createButton("Rebuild", { variant: "secondary" });
  const tipCustom = NUI.createTooltip("Rebuilds HNSW graph", { trigger: customBtn, placement: "bogus" });
  assert.strictEqual(tipCustom.className, "nui-tooltip nui-tooltip-top");
  assert.strictEqual(tipCustom.children[0], customBtn);
  assert.strictEqual(customBtn.getAttribute("aria-describedby"), tipCustom.children[1].getAttribute("id"));

  const tipEmpty = NUI.createTooltip("", { placement: "right" });
  assert.strictEqual(tipEmpty.className, "nui-tooltip nui-tooltip-right");
  assert.strictEqual(tipEmpty.children.length, 1);
  assert.strictEqual(tipEmpty.children[0].textContent, "?");
  assert.strictEqual(tipEmpty.children[0].getAttribute("aria-describedby"), null);

  /* Keycap / keyboard shortcut primitives + XSS/empty guards */
  const kbdSingle = NUI.createKbd("Esc", { size: "sm" });
  assert.strictEqual(kbdSingle.tagName, "KBD");
  assert.strictEqual(kbdSingle.className, "nui-kbd nui-kbd-sm");
  assert.strictEqual(kbdSingle.textContent, "Esc");

  const kbdCombo = NUI.createKbd(["Ctrl", "", "<K>", null], { separator: "+" });
  assert.strictEqual(kbdCombo.tagName, "SPAN");
  assert.strictEqual(kbdCombo.className, "nui-kbd-group");
  assert.strictEqual(kbdCombo.children.length, 3);
  assert.strictEqual(kbdCombo.children[0].tagName, "KBD");
  assert.strictEqual(kbdCombo.children[0].textContent, "Ctrl");
  assert.strictEqual(kbdCombo.children[1].className, "nui-kbd-sep");
  assert.strictEqual(kbdCombo.children[1].getAttribute("aria-hidden"), "true");
  assert.strictEqual(kbdCombo.children[1].textContent, "+");
  assert.strictEqual(kbdCombo.children[2].tagName, "KBD");
  assert.strictEqual(kbdCombo.children[2].textContent, "<K>");

  const kbdEmpty = NUI.createKbd([]);
  assert.strictEqual(kbdEmpty.tagName, "SPAN");
  assert.strictEqual(kbdEmpty.children.length, 0);

  /* CopyButton primitive + copied state + disabled guard */
  let copiedVal = null;
  const cbBtn = NUI.createCopyButton("<token>", {
    size: "sm",
    label: "Copy Token",
    copiedLabel: "Saved!",
    ariaLabel: "Copy API token",
    timeoutMs: 25,
    onCopy(v) {
      copiedVal = v;
    },
  });
  assert.strictEqual(cbBtn.tagName, "BUTTON");
  assert.strictEqual(cbBtn.type, "button");
  assert.strictEqual(cbBtn.className, "nui-copy-btn nui-copy-btn-sm");
  assert.strictEqual(cbBtn.textContent, "Copy Token");
  assert.strictEqual(cbBtn.getAttribute("data-copied"), "false");
  assert.strictEqual(cbBtn.getAttribute("aria-live"), "polite");
  assert.strictEqual(cbBtn.getAttribute("aria-label"), "Copy API token");
  cbBtn.onclick();
  assert.strictEqual(copiedVal, "<token>");
  assert.strictEqual(cbBtn.getAttribute("data-copied"), "true");
  assert.ok(cbBtn.className.includes("nui-copy-btn-copied"));
  assert.strictEqual(cbBtn.textContent, "Saved!");

  const cbDisabled = NUI.createCopyButton("secret", { disabled: true });
  assert.strictEqual(cbDisabled.disabled, true);
  cbDisabled.onclick();
  assert.strictEqual(cbDisabled.getAttribute("data-copied"), "false");

  /* Tag primitive + removable action + XSS guard */
  let removedTag = null;
  const tagEl = NUI.createTag("<beta>", {
    tone: "warn",
    removable: true,
    onRemove(v) {
      removedTag = v;
    },
  });
  assert.strictEqual(tagEl.className, "nui-tag nui-tag-warn");
  assert.strictEqual(tagEl.children.length, 2);
  assert.strictEqual(tagEl.children[0].className, "nui-tag-label");
  assert.strictEqual(tagEl.children[0].textContent, "<beta>");
  assert.strictEqual(tagEl.children[1].className, "nui-tag-remove");
  assert.strictEqual(tagEl.children[1].getAttribute("aria-label"), "Remove <beta>");
  tagEl.children[1].onclick();
  assert.strictEqual(removedTag, "<beta>");

  const tagPlain = NUI.createTag("ok-label", { tone: "invalid-tone" });
  assert.strictEqual(tagPlain.className, "nui-tag nui-tag-neutral");
  assert.strictEqual(tagPlain.children.length, 1);

  /* Avatar primitive + initials + tone/size fallback + a11y */
  const av = NUI.createAvatar("n2flow bot", { tone: "ok", size: "lg" });
  assert.strictEqual(av.className, "nui-avatar nui-avatar-lg nui-avatar-ok");
  assert.strictEqual(av.getAttribute("role"), "img");
  assert.strictEqual(av.getAttribute("aria-label"), "n2flow bot");
  assert.strictEqual(av.children[0].className, "nui-avatar-initials");
  assert.strictEqual(av.children[0].getAttribute("aria-hidden"), "true");
  assert.strictEqual(av.children[0].textContent, "NB");

  const avFallback = NUI.createAvatar("", { tone: "bad", size: "xl" });
  assert.strictEqual(avFallback.className, "nui-avatar nui-avatar-md nui-avatar-neutral");
  assert.strictEqual(avFallback.getAttribute("aria-label"), "Avatar");
  assert.strictEqual(avFallback.children[0].textContent, "?");

  /* Timeline primitive + semantic dots + optional meta/desc + a11y + XSS guard */
  const tl = NUI.createTimeline(
    [
      { title: "Build passed", tone: "ok", meta: "10:01", desc: "All checks green" },
      { title: "Latency warning", tone: "warn", meta: "10:05" },
      { title: "<script>alert(1)</script>", tone: "bad", desc: "escaped" },
    ],
    { ariaLabel: "Deploy events" }
  );
  assert.strictEqual(tl.className, "nui-timeline");
  assert.strictEqual(tl.getAttribute("role"), "list");
  assert.strictEqual(tl.getAttribute("aria-label"), "Deploy events");
  assert.strictEqual(tl.children.length, 3);
  assert.strictEqual(tl.children[0].className, "nui-timeline-item");
  assert.strictEqual(tl.children[0].getAttribute("role"), "listitem");
  assert.strictEqual(tl.children[0].children[0].className, "nui-timeline-dot nui-timeline-dot-ok");
  assert.strictEqual(tl.children[0].children[0].getAttribute("aria-hidden"), "true");
  assert.strictEqual(tl.children[0].children[1].className, "nui-timeline-body");
  assert.strictEqual(tl.children[0].children[1].children.length, 3);
  assert.strictEqual(tl.children[0].children[1].children[0].textContent, "Build passed");
  assert.strictEqual(tl.children[0].children[1].children[1].textContent, "10:01");
  assert.strictEqual(tl.children[0].children[1].children[2].textContent, "All checks green");
  assert.strictEqual(tl.children[1].children[0].className, "nui-timeline-dot nui-timeline-dot-warn");
  assert.strictEqual(tl.children[1].children[1].children.length, 2);
  assert.strictEqual(tl.children[2].children[0].className, "nui-timeline-dot nui-timeline-dot-neutral");
  assert.strictEqual(tl.children[2].children[1].children[0].textContent, "<script>alert(1)</script>");
  assert.strictEqual(tl.children[2].children[1].children[1].className, "nui-timeline-desc");

  const tlEmpty = NUI.createTimeline(null);
  assert.strictEqual(tlEmpty.getAttribute("role"), "list");
  assert.strictEqual(tlEmpty.getAttribute("aria-label"), "Timeline");
  assert.strictEqual(tlEmpty.children.length, 0);

  /* Callout primitive + semantic tones + a11y roles + tone fallback + XSS guard */
  const coNote = NUI.createCallout("Heads up", "Read <script>alert(1)</script> carefully");
  assert.strictEqual(coNote.className, "nui-callout nui-callout-neutral");
  assert.strictEqual(coNote.getAttribute("role"), "note");
  assert.strictEqual(coNote.children.length, 2);
  assert.strictEqual(coNote.children[0].className, "nui-callout-title");
  assert.strictEqual(coNote.children[0].textContent, "Heads up");
  assert.strictEqual(coNote.children[1].className, "nui-callout-body");
  assert.strictEqual(coNote.children[1].textContent, "Read <script>alert(1)</script> carefully");

  const coWarn = NUI.createCallout(null, "Disk almost full", { tone: "warn", ariaLabel: "Storage note" });
  assert.strictEqual(coWarn.className, "nui-callout nui-callout-warn");
  assert.strictEqual(coWarn.getAttribute("role"), "status");
  assert.strictEqual(coWarn.getAttribute("aria-label"), "Storage note");
  assert.strictEqual(coWarn.children.length, 1);
  assert.strictEqual(coWarn.children[0].className, "nui-callout-body");

  const coErr = NUI.createCallout("Failed", "Permission denied", { tone: "err" });
  assert.strictEqual(coErr.className, "nui-callout nui-callout-err");
  assert.strictEqual(coErr.getAttribute("role"), "alert");

  const coOk = NUI.createCallout("Synced", "", { tone: "ok" });
  assert.strictEqual(coOk.className, "nui-callout nui-callout-ok");
  assert.strictEqual(coOk.getAttribute("role"), "note");
  assert.strictEqual(coOk.children.length, 1);
  assert.strictEqual(coOk.children[0].className, "nui-callout-title");

  const coFallback = NUI.createCallout("Note", "Fallback check", { tone: "bogus" });
  assert.strictEqual(coFallback.className, "nui-callout nui-callout-neutral");
  assert.strictEqual(coFallback.getAttribute("role"), "note");

  /* SegmentedControl primitive + a11y radiogroup/radio + onChange + XSS + fallback */
  const segEvents = [];
  const seg = NUI.createSegmented(
    [
      { value: "day", label: "Day" },
      { value: "week", label: "<script>alert(1)</script>" },
      { value: "month", label: "Month", disabled: true }
    ],
    {
      value: "week",
      size: "sm",
      ariaLabel: "Range",
      onChange(idx, val) {
        segEvents.push([idx, val]);
      }
    }
  );
  assert.strictEqual(seg.className, "nui-segmented nui-segmented-sm");
  assert.strictEqual(seg.getAttribute("role"), "radiogroup");
  assert.strictEqual(seg.getAttribute("aria-label"), "Range");
  assert.strictEqual(seg.children.length, 3);
  assert.strictEqual(seg.children[0].getAttribute("role"), "radio");
  assert.strictEqual(seg.children[0].getAttribute("aria-checked"), "false");
  assert.strictEqual(seg.children[1].getAttribute("aria-checked"), "true");
  assert.strictEqual(seg.children[1].className, "nui-segmented-item nui-segmented-active");
  assert.strictEqual(seg.children[1].textContent, "<script>alert(1)</script>");
  assert.strictEqual(seg.children[2].disabled, true);
  seg.children[0].onclick();
  assert.deepStrictEqual(segEvents, [[0, "day"]]);
  assert.strictEqual(seg.children[0].getAttribute("aria-checked"), "true");
  assert.strictEqual(seg.children[1].getAttribute("aria-checked"), "false");
  seg.children[2].onclick();
  assert.deepStrictEqual(segEvents, [[0, "day"]]);

  /* Roving tabindex & WAI-ARIA arrow/Home/End keyboard navigation (skips disabled) */
  assert.strictEqual(seg.children[0].tabIndex, 0);
  assert.strictEqual(seg.children[1].tabIndex, -1);
  assert.strictEqual(seg.children[2].tabIndex, -1);
  let focusedIdx = -1;
  seg.children.forEach((b, i) => {
    b.focus = () => {
      focusedIdx = i;
    };
  });
  let prevented = 0;
  seg.children[0].onkeydown({ key: "ArrowRight", preventDefault() { prevented++; } });
  assert.strictEqual(prevented, 1);
  assert.strictEqual(focusedIdx, 1);
  assert.strictEqual(seg.children[1].tabIndex, 0);
  assert.strictEqual(seg.children[0].tabIndex, -1);
  assert.strictEqual(seg.children[1].getAttribute("aria-checked"), "true");
  assert.deepStrictEqual(segEvents, [[0, "day"], [1, "week"]]);
  /* ArrowRight from index 1 skips disabled index 2 and wraps to 0 */
  seg.children[1].onkeydown({ key: "ArrowRight", preventDefault() { prevented++; } });
  assert.strictEqual(focusedIdx, 0);
  assert.deepStrictEqual(segEvents, [[0, "day"], [1, "week"], [0, "day"]]);
  /* End jumps to last enabled item (index 1, skipping disabled index 2) */
  seg.children[0].onkeydown({ key: "End", preventDefault() { prevented++; } });
  assert.strictEqual(focusedIdx, 1);
  /* Home jumps to first enabled item (index 0) */
  seg.children[1].onkeydown({ key: "Home", preventDefault() { prevented++; } });
  assert.strictEqual(focusedIdx, 0);

  const segFallback = NUI.createSegmented(["A", "B"], { activeIndex: 99 });
  assert.strictEqual(segFallback.className, "nui-segmented");
  assert.strictEqual(segFallback.children[0].getAttribute("aria-checked"), "true");
  assert.strictEqual(segFallback.children[1].getAttribute("aria-checked"), "false");
  const segEmpty = NUI.createSegmented(null);
  assert.strictEqual(segEmpty.getAttribute("role"), "radiogroup");
  assert.strictEqual(segEmpty.children.length, 0);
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
