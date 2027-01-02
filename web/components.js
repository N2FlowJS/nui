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

  function clampPercent(percent) {
    var num = Number(percent);
    if (!isFinite(num)) return 0;
    if (num < 0) return 0;
    if (num > 100) return 100;
    return Math.round(num);
  }

  function createKpiCard(label, value, subtitle) {
    var el = document.createElement("section");
    el.className = "nui-card";
    var lbl = document.createElement("div");
    lbl.className = "nui-kpi-label nui-text-muted";
    lbl.textContent = label == null ? "" : String(label);
    el.appendChild(lbl);

    var val = document.createElement("div");
    val.className = "nui-kpi-value";
    val.textContent = value == null || value === "" ? "-" : String(value);
    el.appendChild(val);

    if (subtitle != null && String(subtitle) !== "") {
      var sub = document.createElement("div");
      sub.className = "nui-kpi-sub nui-text-muted";
      sub.textContent = String(subtitle);
      el.appendChild(sub);
    }
    return el;
  }

  function createProgressBar(label, percent) {
    var clamped = clampPercent(percent);
    var wrap = document.createElement("div");

    var head = document.createElement("div");
    head.className = "nui-progress-head";
    var lbl = document.createElement("span");
    lbl.textContent = label == null ? "" : String(label);
    var val = document.createElement("span");
    val.className = "nui-progress-val";
    val.textContent = clamped + "%";
    head.appendChild(lbl);
    head.appendChild(val);

    var track = document.createElement("div");
    track.className = "nui-progress-track";
    track.setAttribute("role", "progressbar");
    track.setAttribute("aria-valuemin", "0");
    track.setAttribute("aria-valuemax", "100");
    track.setAttribute("aria-valuenow", String(clamped));
    if (label != null && String(label) !== "") {
      track.setAttribute("aria-label", String(label));
    }

    var fill = document.createElement("div");
    fill.className = "nui-progress-fill";
    fill.style.width = clamped + "%";
    track.appendChild(fill);

    wrap.appendChild(head);
    wrap.appendChild(track);
    return wrap;
  }

  function formatKvDisplay(val) {
    if (val === null || val === undefined) return "\u2014";
    if (typeof val === "boolean") return val ? "TRUE" : "FALSE";
    if (typeof val === "object") {
      try {
        return JSON.stringify(val);
      } catch (_e) {
        return String(val);
      }
    }
    return String(val);
  }

  function createKvGrid(data) {
    var grid = document.createElement("div");
    grid.className = "nui-kv-grid";
    if (!data || typeof data !== "object") return grid;
    var keys = Object.keys(data);
    for (var i = 0; i < keys.length; i++) {
      var k = keys[i];
      var item = document.createElement("div");
      item.className = "nui-kv-item";
      var keyEl = document.createElement("div");
      keyEl.className = "nui-kv-key nui-text-muted";
      keyEl.textContent = k;
      var valEl = document.createElement("div");
      valEl.className = "nui-kv-val";
      valEl.textContent = formatKvDisplay(data[k]);
      item.appendChild(keyEl);
      item.appendChild(valEl);
      grid.appendChild(item);
    }
    return grid;
  }

  function normalizeTone(tone) {
    if (tone === "ok" || tone === "warn" || tone === "err" || tone === "neutral") return tone;
    return "neutral";
  }

  function createBadgeTone(text, tone) {
    var t = normalizeTone(tone);
    var el = document.createElement("span");
    el.className = "nui-badge-" + t;
    el.textContent = text == null ? "" : String(text);
    return el;
  }

  function createToast(text, tone) {
    var t = normalizeTone(tone);
    var el = document.createElement("div");
    el.className = "nui-toast nui-toast-" + t;
    el.setAttribute("role", t === "err" ? "alert" : "status");
    el.textContent = text == null ? "" : String(text);
    return el;
  }

  function createEmptyState(title, description, actionEl) {
    var box = document.createElement("div");
    box.className = "nui-empty";

    var t = document.createElement("div");
    t.className = "nui-empty-title";
    t.textContent = title == null ? "" : String(title);
    box.appendChild(t);

    if (description != null && String(description) !== "") {
      var d = document.createElement("div");
      d.className = "nui-empty-desc";
      d.textContent = String(description);
      box.appendChild(d);
    }

    if (actionEl && typeof actionEl === "object") {
      var acts = document.createElement("div");
      acts.className = "nui-empty-actions";
      acts.appendChild(actionEl);
      box.appendChild(acts);
    }
    return box;
  }

  function createInput(opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var input = document.createElement("input");
    input.className = "nui-input";
    input.type = o.type ? String(o.type) : "text";
    if (o.placeholder != null && String(o.placeholder) !== "") {
      input.setAttribute("placeholder", String(o.placeholder));
    }
    if (o.value != null) {
      input.value = String(o.value);
    }
    if (o.ariaLabel != null && String(o.ariaLabel) !== "") {
      input.setAttribute("aria-label", String(o.ariaLabel));
    }
    if (o.disabled === true) {
      input.disabled = true;
    }
    return input;
  }

  function createSearchInput(opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var wrap = document.createElement("div");
    wrap.className = "nui-search";

    var icon = document.createElement("span");
    icon.className = "nui-search-icon";
    icon.setAttribute("aria-hidden", "true");
    icon.textContent = "/";
    wrap.appendChild(icon);

    var input = document.createElement("input");
    input.className = "nui-search-input";
    input.type = "search";
    if (o.id != null && String(o.id) !== "") {
      input.id = String(o.id);
    }
    if (o.name != null && String(o.name) !== "") {
      input.name = String(o.name);
    }
    if (o.placeholder != null && String(o.placeholder) !== "") {
      input.setAttribute("placeholder", String(o.placeholder));
    }
    input.value = o.value != null ? String(o.value) : "";
    if (o.ariaLabel != null && String(o.ariaLabel) !== "") {
      input.setAttribute("aria-label", String(o.ariaLabel));
    }
    if (o.disabled === true) {
      input.disabled = true;
    }
    wrap.appendChild(input);

    var clearBtn = document.createElement("button");
    clearBtn.type = "button";
    clearBtn.className = "nui-search-clear";
    clearBtn.textContent = "\u00D7";
    clearBtn.setAttribute(
      "aria-label",
      o.clearLabel != null && String(o.clearLabel) !== "" ? String(o.clearLabel) : "Clear search"
    );

    function syncClear() {
      clearBtn.hidden = input.value === "" || input.disabled === true;
    }
    syncClear();

    input.oninput = function () {
      syncClear();
      if (typeof o.onInput === "function") {
        o.onInput(input.value);
      }
    };
    clearBtn.onclick = function () {
      if (input.disabled === true) return;
      input.value = "";
      syncClear();
      if (typeof o.onClear === "function") {
        o.onClear();
      } else if (typeof o.onInput === "function") {
        o.onInput("");
      }
    };
    wrap.appendChild(clearBtn);
    return wrap;
  }

  function createTextarea(opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var ta = document.createElement("textarea");
    ta.className = "nui-textarea";
    if (o.id != null && String(o.id) !== "") {
      ta.id = String(o.id);
    }
    if (o.name != null && String(o.name) !== "") {
      ta.name = String(o.name);
    }
    if (o.placeholder != null && String(o.placeholder) !== "") {
      ta.setAttribute("placeholder", String(o.placeholder));
    }
    if (o.value != null) {
      ta.value = String(o.value);
    }
    if (typeof o.rows === "number" && isFinite(o.rows) && o.rows > 0) {
      ta.setAttribute("rows", String(Math.floor(o.rows)));
    }
    if (o.ariaLabel != null && String(o.ariaLabel) !== "") {
      ta.setAttribute("aria-label", String(o.ariaLabel));
    }
    if (o.readOnly === true) {
      ta.readOnly = true;
    }
    if (o.disabled === true) {
      ta.disabled = true;
    }
    return ta;
  }

  function createField(labelText, controlEl, errorText) {
    var wrap = document.createElement("div");
    wrap.className = "nui-field";
    if (labelText != null && String(labelText) !== "") {
      var lbl = document.createElement("label");
      lbl.className = "nui-label";
      lbl.textContent = String(labelText);
      wrap.appendChild(lbl);
    }
    if (controlEl && typeof controlEl === "object") {
      wrap.appendChild(controlEl);
    }
    if (errorText != null && String(errorText) !== "") {
      var err = document.createElement("div");
      err.className = "nui-field-error";
      err.setAttribute("role", "alert");
      err.textContent = String(errorText);
      wrap.appendChild(err);
    }
    return wrap;
  }

  function createCodeBlock(title, code, actionEl) {
    var box = document.createElement("div");
    box.className = "nui-code-block";
    if ((title != null && String(title) !== "") || (actionEl && typeof actionEl === "object")) {
      var head = document.createElement("div");
      head.className = "nui-code-head";
      if (title != null && String(title) !== "") {
        var t = document.createElement("span");
        t.className = "nui-code-title";
        t.textContent = String(title);
        head.appendChild(t);
      }
      if (actionEl && typeof actionEl === "object") {
        head.appendChild(actionEl);
      }
      box.appendChild(head);
    }
    var pre = document.createElement("pre");
    pre.className = "nui-code-pre";
    pre.textContent = code == null ? "" : String(code);
    box.appendChild(pre);
    return box;
  }

  function createSelect(options, opts) {
    var o = opts || {};
    var sel = document.createElement("select");
    sel.className = "nui-select";
    if (o.id != null && String(o.id) !== "") {
      sel.id = String(o.id);
    }
    if (o.name != null && String(o.name) !== "") {
      sel.name = String(o.name);
    }
    if (o.ariaLabel != null && String(o.ariaLabel) !== "") {
      sel.setAttribute("aria-label", String(o.ariaLabel));
    }
    if (o.disabled === true) {
      sel.disabled = true;
    }
    if (Array.isArray(options)) {
      for (var i = 0; i < options.length; i++) {
        var item = options[i];
        var opt = document.createElement("option");
        if (item && typeof item === "object") {
          var val = item.value != null ? String(item.value) : String(item.label != null ? item.label : "");
          opt.value = val;
          opt.textContent = String(item.label != null ? item.label : val);
          if (item.disabled === true) {
            opt.disabled = true;
          }
        } else {
          var sval = item == null ? "" : String(item);
          opt.value = sval;
          opt.textContent = sval;
        }
        sel.appendChild(opt);
      }
    }
    if (o.value != null) {
      sel.value = String(o.value);
    }
    return sel;
  }

  function createAlert(title, description, tone, actionEl) {
    var t = normalizeTone(tone);
    var box = document.createElement("div");
    box.className = "nui-alert nui-alert-" + t;
    box.setAttribute("role", t === "err" ? "alert" : "status");

    var head = document.createElement("div");
    head.className = "nui-alert-head";
    var ttl = document.createElement("div");
    ttl.className = "nui-alert-title";
    ttl.textContent = title == null ? "" : String(title);
    head.appendChild(ttl);

    if (actionEl && typeof actionEl === "object") {
      var actions = document.createElement("div");
      actions.className = "nui-alert-actions";
      actions.appendChild(actionEl);
      head.appendChild(actions);
    }
    box.appendChild(head);

    if (description != null && String(description) !== "") {
      var desc = document.createElement("div");
      desc.className = "nui-alert-desc";
      desc.textContent = String(description);
      box.appendChild(desc);
    }
    return box;
  }

  function createTabs(items, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var nav = document.createElement("nav");
    nav.className = "nui-tabs";
    nav.setAttribute("role", "tablist");
    nav.setAttribute("aria-label", o.ariaLabel != null && String(o.ariaLabel) !== "" ? String(o.ariaLabel) : "Sections");

    var list = Array.isArray(items) ? items : [];
    var activeId = o.activeId != null ? String(o.activeId) : null;
    var buttons = [];
    var ids = [];

    function selectIndex(idx) {
      for (var j = 0; j < buttons.length; j++) {
        var isActive = j === idx;
        buttons[j].className = isActive ? "nui-tab nui-tab-active" : "nui-tab";
        buttons[j].setAttribute("aria-selected", isActive ? "true" : "false");
      }
      if (typeof o.onChange === "function" && idx >= 0 && idx < ids.length) {
        o.onChange(ids[idx], idx);
      }
    }

    for (var i = 0; i < list.length; i++) {
      var item = list[i];
      var id = "";
      var label = "";
      var badge = null;
      if (item && typeof item === "object") {
        id = item.id != null ? String(item.id) : String(item.label != null ? item.label : i);
        label = item.label != null ? String(item.label) : id;
        badge = item.badge != null && String(item.badge) !== "" ? String(item.badge) : null;
      } else {
        id = item == null ? String(i) : String(item);
        label = item == null ? "" : String(item);
      }
      var isInitialActive = activeId != null ? id === activeId : i === 0;
      var btn = document.createElement("button");
      btn.type = "button";
      btn.className = isInitialActive ? "nui-tab nui-tab-active" : "nui-tab";
      btn.setAttribute("role", "tab");
      btn.setAttribute("aria-selected", isInitialActive ? "true" : "false");
      btn.setAttribute("data-tab-id", id);

      var lblSpan = document.createElement("span");
      lblSpan.textContent = label;
      btn.appendChild(lblSpan);

      if (badge != null) {
        var badgeSpan = document.createElement("span");
        badgeSpan.className = "nui-tab-badge";
        badgeSpan.textContent = badge;
        btn.appendChild(badgeSpan);
      }

      (function (index) {
        btn.onclick = function () {
          selectIndex(index);
        };
      })(i);

      buttons.push(btn);
      ids.push(id);
      nav.appendChild(btn);
    }

    return nav;
  }

  function createCheckbox(label, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var wrap = document.createElement("label");
    wrap.className = "nui-check";

    var inp = document.createElement("input");
    inp.type = "checkbox";
    inp.className = "nui-check-input";
    if (o.id != null && String(o.id) !== "") {
      inp.id = String(o.id);
    }
    if (o.name != null && String(o.name) !== "") {
      inp.name = String(o.name);
    }
    if (o.ariaLabel != null && String(o.ariaLabel) !== "") {
      inp.setAttribute("aria-label", String(o.ariaLabel));
    }
    inp.checked = o.checked === true;
    if (o.disabled === true) {
      inp.disabled = true;
    }
    if (typeof o.onChange === "function") {
      inp.onchange = function () {
        o.onChange(Boolean(inp.checked));
      };
    }
    wrap.appendChild(inp);

    var body = document.createElement("span");
    body.className = "nui-check-body";
    var lbl = document.createElement("span");
    lbl.className = "nui-check-label";
    lbl.textContent = label == null ? "" : String(label);
    body.appendChild(lbl);

    if (o.description != null && String(o.description) !== "") {
      var desc = document.createElement("span");
      desc.className = "nui-check-desc";
      desc.textContent = String(o.description);
      body.appendChild(desc);
    }
    wrap.appendChild(body);
    return wrap;
  }

  function createButton(label, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var btn = document.createElement("button");
    var t = o.type === "submit" || o.type === "reset" ? o.type : "button";
    btn.type = t;
    if (o.variant === "primary") {
      btn.className = "nui-btn nui-btn-primary";
    } else if (o.variant === "danger") {
      btn.className = "nui-btn nui-btn-danger";
    } else {
      btn.className = "nui-btn nui-btn-secondary";
    }
    btn.textContent = label == null ? "" : String(label);
    if (o.id != null && String(o.id) !== "") {
      btn.id = String(o.id);
    }
    if (o.ariaLabel != null && String(o.ariaLabel) !== "") {
      btn.setAttribute("aria-label", String(o.ariaLabel));
    }
    if (o.disabled === true) {
      btn.disabled = true;
    }
    if (typeof o.onClick === "function") {
      btn.onclick = o.onClick;
    }
    return btn;
  }

  function createTable(columns, rows, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var cols = Array.isArray(columns) ? columns : [];
    var dataRows = Array.isArray(rows) ? rows : [];

    var wrap = document.createElement("div");
    wrap.className = "nui-table-wrap";
    var table = document.createElement("table");
    table.className = "nui-table";

    if (o.caption != null && String(o.caption) !== "") {
      var cap = document.createElement("caption");
      cap.textContent = String(o.caption);
      table.appendChild(cap);
    }

    var thead = document.createElement("thead");
    var htr = document.createElement("tr");
    for (var i = 0; i < cols.length; i++) {
      var col = cols[i];
      var th = document.createElement("th");
      th.setAttribute("scope", "col");
      if (col && typeof col === "object") {
        th.textContent = col.label != null ? String(col.label) : (col.key != null ? String(col.key) : "");
      } else {
        th.textContent = col == null ? "" : String(col);
      }
      htr.appendChild(th);
    }
    thead.appendChild(htr);
    table.appendChild(thead);

    var tbody = document.createElement("tbody");
    if (dataRows.length === 0) {
      var etr = document.createElement("tr");
      var etd = document.createElement("td");
      etd.className = "nui-table-empty";
      if (cols.length > 1) {
        etd.setAttribute("colspan", String(cols.length));
      }
      etd.textContent = o.emptyText != null ? String(o.emptyText) : "No rows";
      etr.appendChild(etd);
      tbody.appendChild(etr);
    } else {
      for (var r = 0; r < dataRows.length; r++) {
        (function (rowIdx, rowItem) {
          var tr = document.createElement("tr");
          if (o.selectedIndex === rowIdx) {
            tr.className = "nui-table-row-selected";
          }
          if (typeof o.onRowClick === "function") {
            tr.onclick = function () {
              o.onRowClick(rowIdx, rowItem);
            };
          }
          for (var c = 0; c < cols.length; c++) {
            var td = document.createElement("td");
            var raw;
            if (Array.isArray(rowItem)) {
              raw = rowItem[c];
            } else if (rowItem && typeof rowItem === "object") {
              var cdef = cols[c];
              var key = cdef && typeof cdef === "object" ? cdef.key : String(cdef);
              raw = rowItem[key];
            } else {
              raw = c === 0 ? rowItem : "";
            }
            td.textContent = raw == null ? "\u2014" : (typeof raw === "object" ? JSON.stringify(raw) : String(raw));
            tr.appendChild(td);
          }
          tbody.appendChild(tr);
        })(r, dataRows[r]);
      }
    }
    table.appendChild(tbody);
    wrap.appendChild(table);
    return wrap;
  }

  function createDivider(label) {
    if (label == null || String(label) === "") {
      var hr = document.createElement("hr");
      hr.className = "nui-divider";
      return hr;
    }
    var box = document.createElement("div");
    box.className = "nui-divider-label";
    box.setAttribute("role", "separator");
    var span = document.createElement("span");
    span.textContent = String(label);
    box.appendChild(span);
    return box;
  }

  function appendGroupNodes(group, nodes) {
    if (!nodes) return;
    if (Array.isArray(nodes)) {
      for (var i = 0; i < nodes.length; i++) {
        if (nodes[i]) group.appendChild(nodes[i]);
      }
    } else {
      group.appendChild(nodes);
    }
  }

  function createToolbar(leftNodes, rightNodes) {
    var bar = document.createElement("div");
    bar.className = "nui-toolbar";
    var left = document.createElement("div");
    left.className = "nui-toolbar-group";
    appendGroupNodes(left, leftNodes);
    bar.appendChild(left);
    if (rightNodes) {
      var right = document.createElement("div");
      right.className = "nui-toolbar-group";
      appendGroupNodes(right, rightNodes);
      bar.appendChild(right);
    }
    return bar;
  }

  function createListItem(title, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var clickable = typeof o.onClick === "function";
    var item = document.createElement(clickable ? "button" : "div");
    var cls = "nui-list-item";
    if (clickable) {
      item.type = "button";
      cls += " nui-list-item-clickable";
      item.setAttribute("aria-pressed", o.selected === true ? "true" : "false");
      item.onclick = o.onClick;
    }
    if (o.selected === true) {
      cls += " nui-list-item-selected";
    }
    item.className = cls;

    var main = document.createElement("div");
    main.className = "nui-list-item-main";
    var tEl = document.createElement("div");
    tEl.className = "nui-list-item-title";
    tEl.textContent = title == null ? "" : String(title);
    main.appendChild(tEl);

    if (o.subtitle != null && String(o.subtitle) !== "") {
      var sEl = document.createElement("div");
      sEl.className = "nui-list-item-sub";
      sEl.textContent = String(o.subtitle);
      main.appendChild(sEl);
    }
    item.appendChild(main);

    if (o.badge != null && String(o.badge) !== "") {
      var meta = document.createElement("div");
      meta.className = "nui-list-item-meta";
      meta.appendChild(createBadgeTone(o.badge, o.tone || "neutral"));
      item.appendChild(meta);
    }
    return item;
  }

  function createPagination(opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var nav = document.createElement("nav");
    nav.className = "nui-pagination";
    nav.setAttribute("aria-label", o.ariaLabel != null ? String(o.ariaLabel) : "Pagination");

    var pageNum = typeof o.page === "number" && isFinite(o.page) ? Math.max(1, Math.floor(o.page)) : 1;
    var totalPages = typeof o.totalPages === "number" && isFinite(o.totalPages) ? Math.max(1, Math.floor(o.totalPages)) : 1;
    var info = document.createElement("span");
    info.className = "nui-pagination-info";
    info.textContent = o.info != null ? String(o.info) : ("Page " + pageNum + " of " + totalPages);
    nav.appendChild(info);

    var canPrev = typeof o.hasPrev === "boolean" ? o.hasPrev : pageNum > 1;
    var canNext = typeof o.hasNext === "boolean" ? o.hasNext : pageNum < totalPages;
    var actions = document.createElement("div");
    actions.className = "nui-pagination-actions";
    actions.appendChild(createButton(o.prevLabel != null ? String(o.prevLabel) : "Prev", {
      variant: "secondary",
      disabled: !canPrev,
      onClick: typeof o.onPrev === "function" ? o.onPrev : null
    }));
    actions.appendChild(createButton(o.nextLabel != null ? String(o.nextLabel) : "Next", {
      variant: "secondary",
      disabled: !canNext,
      onClick: typeof o.onNext === "function" ? o.onNext : null
    }));
    nav.appendChild(actions);
    return nav;
  }

  function createModal(title, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var backdrop = document.createElement("div");
    backdrop.className = "nui-modal-backdrop";
    backdrop.setAttribute("role", "presentation");

    var dialog = document.createElement("div");
    dialog.className = o.danger === true ? "nui-modal nui-modal-danger" : "nui-modal";
    dialog.setAttribute("role", "dialog");
    dialog.setAttribute("aria-modal", "true");
    if (o.ariaLabel != null && String(o.ariaLabel) !== "") {
      dialog.setAttribute("aria-label", String(o.ariaLabel));
    }

    var onClose = typeof o.onClose === "function" ? o.onClose : null;
    backdrop.onclick = function (e) {
      if (e && e.target === backdrop && onClose) {
        onClose();
      }
    };

    var head = document.createElement("div");
    head.className = "nui-modal-head";
    if (title != null && String(title) !== "") {
      var ttl = document.createElement("h2");
      ttl.className = "nui-card-title";
      ttl.textContent = String(title);
      head.appendChild(ttl);
    }
    var closeBtn = createButton("\u00D7", {
      variant: "secondary",
      ariaLabel: o.closeLabel != null ? String(o.closeLabel) : "Close",
      onClick: onClose
    });
    head.appendChild(closeBtn);
    dialog.appendChild(head);

    var body = document.createElement("div");
    body.className = "nui-modal-body";
    var bodyVal = o.body !== undefined ? o.body : o.content;
    if (bodyVal != null) {
      if (Array.isArray(bodyVal)) {
        appendGroupNodes(body, bodyVal);
      } else if (typeof bodyVal === "object" && bodyVal.nodeType) {
        body.appendChild(bodyVal);
      } else {
        var p = document.createElement("div");
        p.textContent = String(bodyVal);
        body.appendChild(p);
      }
    }
    dialog.appendChild(body);

    if (o.footer != null) {
      var foot = document.createElement("div");
      foot.className = "nui-modal-foot";
      appendGroupNodes(foot, o.footer);
      dialog.appendChild(foot);
    }

    backdrop.appendChild(dialog);
    return backdrop;
  }

  function createChip(label, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var active = o.active === true;
    var btn = document.createElement("button");
    btn.type = "button";
    btn.className = active ? "nui-chip nui-chip-active" : "nui-chip";
    btn.setAttribute("aria-pressed", active ? "true" : "false");
    if (o.id != null && String(o.id) !== "") {
      btn.id = String(o.id);
    }
    if (o.ariaLabel != null && String(o.ariaLabel) !== "") {
      btn.setAttribute("aria-label", String(o.ariaLabel));
    }
    if (o.disabled === true) {
      btn.disabled = true;
    }
    var textEl = document.createElement("span");
    textEl.textContent = label == null ? "" : String(label);
    btn.appendChild(textEl);
    if (o.count != null && String(o.count) !== "") {
      var cntEl = document.createElement("span");
      cntEl.className = "nui-chip-count";
      cntEl.textContent = String(o.count);
      btn.appendChild(cntEl);
    }
    if (typeof o.onClick === "function") {
      btn.onclick = o.onClick;
    }
    return btn;
  }

  function createChipGroup(items, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var list = Array.isArray(items) ? items : [];
    var activeId = o.activeId != null ? String(o.activeId) : (list[0] && list[0].id != null ? String(list[0].id) : "");

    var group = document.createElement("div");
    group.className = "nui-chip-group";
    group.setAttribute("role", "group");
    if (o.ariaLabel != null && String(o.ariaLabel) !== "") {
      group.setAttribute("aria-label", String(o.ariaLabel));
    }

    var chipEls = [];
    for (var i = 0; i < list.length; i++) {
      (function (item, idx) {
        var isObj = item && typeof item === "object";
        var id = isObj && item.id != null ? String(item.id) : String(idx);
        var lbl = isObj && item.label != null ? String(item.label) : String(item == null ? "" : item);
        var chip = createChip(lbl, {
          active: id === activeId,
          count: isObj ? item.count : undefined,
          disabled: isObj && item.disabled === true,
          onClick: function () {
            for (var j = 0; j < chipEls.length; j++) {
              var on = j === idx;
              chipEls[j].className = on ? "nui-chip nui-chip-active" : "nui-chip";
              chipEls[j].setAttribute("aria-pressed", on ? "true" : "false");
            }
            if (typeof o.onChange === "function") {
              o.onChange(id, idx, item);
            }
          }
        });
        chipEls.push(chip);
        group.appendChild(chip);
      })(list[i], i);
    }
    return group;
  }

  function createSwitch(label, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var isOn = o.checked === true;
    var wrap = document.createElement("label");
    wrap.className = "nui-switch";

    var btn = document.createElement("button");
    btn.type = "button";
    btn.setAttribute("role", "switch");
    btn.setAttribute("aria-checked", isOn ? "true" : "false");
    btn.className = isOn ? "nui-switch-btn nui-switch-checked" : "nui-switch-btn";
    if (o.id != null && String(o.id) !== "") {
      btn.id = String(o.id);
    }
    if (o.ariaLabel != null && String(o.ariaLabel) !== "") {
      btn.setAttribute("aria-label", String(o.ariaLabel));
    } else if (label != null && String(label) !== "") {
      btn.setAttribute("aria-label", String(label));
    }
    if (o.disabled === true) {
      btn.disabled = true;
    }
    var thumb = document.createElement("span");
    thumb.className = "nui-switch-thumb";
    thumb.setAttribute("aria-hidden", "true");
    btn.appendChild(thumb);

    btn.onclick = function () {
      if (btn.disabled) return;
      isOn = !isOn;
      btn.setAttribute("aria-checked", isOn ? "true" : "false");
      btn.className = isOn ? "nui-switch-btn nui-switch-checked" : "nui-switch-btn";
      if (typeof o.onChange === "function") {
        o.onChange(isOn);
      }
    };
    wrap.appendChild(btn);

    var body = document.createElement("span");
    body.className = "nui-switch-body";
    var lbl = document.createElement("span");
    lbl.className = "nui-switch-label";
    lbl.textContent = label == null ? "" : String(label);
    body.appendChild(lbl);
    if (o.description != null && String(o.description) !== "") {
      var desc = document.createElement("span");
      desc.className = "nui-switch-desc";
      desc.textContent = String(o.description);
      body.appendChild(desc);
    }
    wrap.appendChild(body);
    return wrap;
  }

  function createStatusDot(label, tone) {
    var t = normalizeTone(tone);
    var wrap = document.createElement("span");
    wrap.className = "nui-status nui-status-" + t;
    var dot = document.createElement("span");
    dot.className = "nui-status-dot";
    dot.setAttribute("aria-hidden", "true");
    wrap.appendChild(dot);
    if (label != null && String(label) !== "") {
      var lbl = document.createElement("span");
      lbl.className = "nui-status-label";
      lbl.textContent = String(label);
      wrap.appendChild(lbl);
    }
    return wrap;
  }

  var accordionCounter = 0;

  function createAccordion(title, contentEl, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var isOpen = o.expanded === true;
    var panelId = o.id != null && String(o.id) !== ""
      ? String(o.id)
      : "nui-acc-panel-" + (++accordionCounter);

    var wrap = document.createElement("div");
    wrap.className = "nui-accordion";

    var btn = document.createElement("button");
    btn.type = "button";
    btn.className = "nui-accordion-btn";
    btn.setAttribute("aria-expanded", isOpen ? "true" : "false");
    btn.setAttribute("aria-controls", panelId);

    var titleSpan = document.createElement("span");
    titleSpan.className = "nui-accordion-title";
    titleSpan.textContent = title == null ? "" : String(title);
    btn.appendChild(titleSpan);

    if (o.summary != null && String(o.summary) !== "") {
      var metaSpan = document.createElement("span");
      metaSpan.className = "nui-accordion-meta";
      metaSpan.textContent = String(o.summary);
      btn.appendChild(metaSpan);
    }

    var chev = document.createElement("span");
    chev.className = "nui-accordion-chevron";
    chev.setAttribute("aria-hidden", "true");
    chev.textContent = isOpen ? "\u25BC" : "\u25B6";
    btn.appendChild(chev);

    var panel = document.createElement("div");
    panel.className = "nui-accordion-panel";
    panel.setAttribute("id", panelId);
    panel.hidden = !isOpen;
    if (contentEl && typeof contentEl === "object") {
      panel.appendChild(contentEl);
    } else if (contentEl != null && String(contentEl) !== "") {
      panel.textContent = String(contentEl);
    }

    btn.onclick = function () {
      isOpen = !isOpen;
      btn.setAttribute("aria-expanded", isOpen ? "true" : "false");
      chev.textContent = isOpen ? "\u25BC" : "\u25B6";
      panel.hidden = !isOpen;
      if (typeof o.onToggle === "function") {
        o.onToggle(isOpen);
      }
    };

    wrap.appendChild(btn);
    wrap.appendChild(panel);
    return wrap;
  }

  function createSkeleton(opts) {
    var o = opts || {};
    var variant = (o.variant === "card" || o.variant === "circle") ? o.variant : "lines";
    var animated = o.animated !== false;
    var animCls = animated ? " nui-skeleton-animated" : "";
    var hasLabel = o.label != null && String(o.label) !== "";

    if (variant === "circle") {
      var circle = document.createElement("span");
      circle.className = "nui-skeleton nui-skeleton-circle" + animCls;
      circle.setAttribute("aria-busy", "true");
      if (hasLabel) {
        circle.setAttribute("role", "status");
        circle.setAttribute("aria-label", String(o.label));
      } else {
        circle.setAttribute("aria-hidden", "true");
      }
      if (o.width != null && String(o.width) !== "") {
        circle.style.width = typeof o.width === "number" ? o.width + "px" : String(o.width);
      }
      if (o.height != null && String(o.height) !== "") {
        circle.style.height = typeof o.height === "number" ? o.height + "px" : String(o.height);
      }
      return circle;
    }

    var rawLines = Number(o.lines);
    var count = (isFinite(rawLines) && rawLines >= 1) ? Math.min(12, Math.floor(rawLines)) : 3;
    var group = document.createElement("div");
    group.className = (variant === "card" ? "nui-skeleton-card " : "") + "nui-skeleton-group";
    group.setAttribute("aria-busy", "true");
    if (hasLabel) {
      group.setAttribute("role", "status");
      group.setAttribute("aria-label", String(o.label));
    } else {
      group.setAttribute("aria-hidden", "true");
    }

    for (var i = 0; i < count; i++) {
      var line = document.createElement("div");
      line.className = "nui-skeleton nui-skeleton-line" + animCls;
      if (o.height != null && String(o.height) !== "") {
        line.style.height = typeof o.height === "number" ? o.height + "px" : String(o.height);
      }
      if (o.width != null && String(o.width) !== "") {
        line.style.width = typeof o.width === "number" ? o.width + "px" : String(o.width);
      } else if (count > 1 && i === count - 1) {
        line.style.width = "65%";
      }
      group.appendChild(line);
    }
    return group;
  }

  function isSafeBreadcrumbHref(href) {
    if (typeof href !== "string") return false;
    var t = href.trim();
    if (!t) return false;
    return /^(\/(?!\/)|#|https?:\/\/)/i.test(t);
  }

  function createBreadcrumbs(items, opts) {
    var o = opts || {};
    var list = Array.isArray(items) ? items : [];
    var nav = document.createElement("nav");
    nav.className = "nui-breadcrumbs";
    nav.setAttribute("aria-label", (o.ariaLabel != null && String(o.ariaLabel) !== "") ? String(o.ariaLabel) : "Breadcrumb");
    var ol = document.createElement("ol");
    ol.className = "nui-breadcrumbs-list";

    for (var i = 0; i < list.length; i++) {
      var item = list[i] || {};
      var li = document.createElement("li");
      li.className = "nui-breadcrumbs-item";
      if (i > 0) {
        var sep = document.createElement("span");
        sep.className = "nui-breadcrumbs-sep";
        sep.setAttribute("aria-hidden", "true");
        sep.textContent = (o.separator != null && String(o.separator) !== "") ? String(o.separator) : "/";
        li.appendChild(sep);
      }
      var isCurrent = item.current === true || (item.current !== false && i === list.length - 1);
      var lblText = item.label == null ? "" : String(item.label);
      var el;
      if (isCurrent) {
        el = document.createElement("span");
        el.className = "nui-breadcrumbs-current";
        el.setAttribute("aria-current", "page");
      } else if (typeof item.onClick === "function") {
        el = document.createElement("button");
        el.type = "button";
        el.className = "nui-breadcrumbs-link";
        el.onclick = (function (it, idx) {
          return function () { it.onClick(it, idx); };
        })(item, i);
      } else if (isSafeBreadcrumbHref(item.href)) {
        el = document.createElement("a");
        el.className = "nui-breadcrumbs-link";
        el.setAttribute("href", String(item.href).trim());
      } else {
        el = document.createElement("span");
        el.className = "nui-breadcrumbs-link";
      }
      el.textContent = lblText;
      li.appendChild(el);
      ol.appendChild(li);
    }
    nav.appendChild(ol);
    return nav;
  }

  function normalizeStepState(state) {
    if (state === "done" || state === "active" || state === "pending") {
      return state;
    }
    return "pending";
  }

  function createStepper(items, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var list = Array.isArray(items) ? items : [];
    var ol = document.createElement("ol");
    ol.className = "nui-stepper";
    ol.setAttribute(
      "aria-label",
      o.ariaLabel != null && String(o.ariaLabel) !== "" ? String(o.ariaLabel) : "Progress"
    );

    var hasActiveIndex = typeof o.activeIndex === "number" && isFinite(o.activeIndex);
    var activeIdx = hasActiveIndex ? Math.floor(o.activeIndex) : -1;
    var prevDone = false;

    for (var i = 0; i < list.length; i++) {
      var raw = list[i];
      var item = raw && typeof raw === "object" ? raw : { label: raw };
      var st;
      if (item.state != null) {
        st = normalizeStepState(item.state);
      } else if (hasActiveIndex) {
        st = i < activeIdx ? "done" : (i === activeIdx ? "active" : "pending");
      } else {
        st = "pending";
      }

      if (i > 0) {
        var conn = document.createElement("li");
        conn.className = prevDone
          ? "nui-stepper-connector nui-stepper-connector-done"
          : "nui-stepper-connector";
        conn.setAttribute("aria-hidden", "true");
        ol.appendChild(conn);
      }

      var li = document.createElement("li");
      li.className = "nui-stepper-item nui-stepper-" + st;
      if (st === "active") {
        li.setAttribute("aria-current", "step");
      }

      var dot = document.createElement("span");
      dot.className = "nui-stepper-dot";
      dot.setAttribute("aria-hidden", "true");
      dot.textContent = st === "done" ? "\u2713" : String(i + 1);
      li.appendChild(dot);

      var lbl = document.createElement("span");
      lbl.className = "nui-stepper-label";
      lbl.textContent = item.label == null ? "" : String(item.label);
      li.appendChild(lbl);

      ol.appendChild(li);
      prevDone = st === "done";
    }
    return ol;
  }

  function normalizeSpinnerSize(size) {
    if (size === "sm" || size === "md" || size === "lg") {
      return size;
    }
    return "md";
  }

  function createSpinner(label, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var rawLabel = label;
    if (label && typeof label === "object" && !opts) {
      o = label;
      rawLabel = o.label;
    }
    var sz = normalizeSpinnerSize(o.size);
    var paused = Boolean(o.paused);
    var wrap = document.createElement("span");
    wrap.className = "nui-spinner nui-spinner-" + sz + (paused ? " nui-spinner-paused" : "");
    wrap.setAttribute("role", "status");
    wrap.setAttribute("aria-live", "polite");

    var txt = rawLabel == null ? "" : String(rawLabel);
    var explicitAria = o.ariaLabel != null && String(o.ariaLabel) !== "" ? String(o.ariaLabel) : "";
    if (explicitAria) {
      wrap.setAttribute("aria-label", explicitAria);
    } else if (!txt) {
      wrap.setAttribute("aria-label", "Loading");
    }

    var ring = document.createElement("span");
    ring.className = "nui-spinner-ring";
    ring.setAttribute("aria-hidden", "true");
    wrap.appendChild(ring);

    if (txt !== "") {
      var lbl = document.createElement("span");
      lbl.className = "nui-spinner-label";
      lbl.textContent = txt;
      wrap.appendChild(lbl);
    }
    return wrap;
  }

  var nextTooltipId = 0;

  function normalizeTooltipPlacement(placement) {
    if (placement === "top" || placement === "bottom" || placement === "left" || placement === "right") {
      return placement;
    }
    return "top";
  }

  function createTooltip(content, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var placement = normalizeTooltipPlacement(o.placement);
    var wrap = document.createElement("span");
    wrap.className = "nui-tooltip nui-tooltip-" + placement;

    var trigger;
    if (o.trigger && typeof o.trigger === "object" && typeof o.trigger.setAttribute === "function") {
      trigger = o.trigger;
    } else {
      trigger = document.createElement("button");
      trigger.setAttribute("type", "button");
      trigger.className = "nui-tooltip-trigger";
      trigger.textContent = o.label != null && String(o.label) !== "" ? String(o.label) : "?";
    }
    wrap.appendChild(trigger);

    var text = content == null ? "" : String(content);
    if (text !== "") {
      nextTooltipId += 1;
      var tipId = "nui-tooltip-" + String(nextTooltipId);
      trigger.setAttribute("aria-describedby", tipId);

      var bubble = document.createElement("span");
      bubble.className = "nui-tooltip-bubble";
      bubble.setAttribute("role", "tooltip");
      bubble.setAttribute("id", tipId);
      bubble.textContent = text;
      wrap.appendChild(bubble);
    }
    return wrap;
  }

  function normalizeKbdSize(size) {
    return size === "sm" ? "sm" : "md";
  }

  function buildSingleKbd(label, sizeCls) {
    var el = document.createElement("kbd");
    el.className = sizeCls === "sm" ? "nui-kbd nui-kbd-sm" : "nui-kbd";
    el.textContent = label == null ? "" : String(label);
    return el;
  }

  function createKbd(keys, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var sz = normalizeKbdSize(o.size);
    if (!Array.isArray(keys)) {
      return buildSingleKbd(keys, sz);
    }
    var sepText = o.separator != null && String(o.separator) !== "" ? String(o.separator) : "+";
    var wrap = document.createElement("span");
    wrap.className = "nui-kbd-group";
    var added = 0;
    for (var i = 0; i < keys.length; i++) {
      var val = keys[i] == null ? "" : String(keys[i]);
      if (val === "") continue;
      if (added > 0) {
        var sep = document.createElement("span");
        sep.className = "nui-kbd-sep";
        sep.setAttribute("aria-hidden", "true");
        sep.textContent = sepText;
        wrap.appendChild(sep);
      }
      wrap.appendChild(buildSingleKbd(val, sz));
      added += 1;
    }
    return wrap;
  }

  function normalizeCopyButtonSize(size) {
    return size === "sm" ? "sm" : "md";
  }

  function createCopyButton(text, opts) {
    var o = opts || {};
    var sz = normalizeCopyButtonSize(o.size);
    var idleLabel = o.label != null && String(o.label) !== "" ? String(o.label) : "Copy";
    var copiedLabel = o.copiedLabel != null && String(o.copiedLabel) !== "" ? String(o.copiedLabel) : "Copied!";
    var timeoutMs = typeof o.timeoutMs === "number" && o.timeoutMs > 0 ? o.timeoutMs : 1500;
    var payload = text == null ? "" : String(text);

    var btn = document.createElement("button");
    btn.type = "button";
    var baseCls = sz === "sm" ? "nui-copy-btn nui-copy-btn-sm" : "nui-copy-btn";
    btn.className = baseCls;
    btn.textContent = idleLabel;
    btn.setAttribute("data-copied", "false");
    btn.setAttribute("aria-live", "polite");
    if (o.ariaLabel) {
      btn.setAttribute("aria-label", String(o.ariaLabel));
    }
    if (o.disabled) {
      btn.disabled = true;
    }

    var timerId = null;
    function setCopiedState() {
      btn.className = baseCls + " nui-copy-btn-copied";
      btn.textContent = copiedLabel;
      btn.setAttribute("data-copied", "true");
      if (timerId !== null && typeof clearTimeout === "function") {
        clearTimeout(timerId);
      }
      if (typeof setTimeout === "function") {
        timerId = setTimeout(function () {
          timerId = null;
          btn.className = baseCls;
          btn.textContent = idleLabel;
          btn.setAttribute("data-copied", "false");
        }, timeoutMs);
      }
    }

    btn.onclick = function () {
      if (btn.disabled) return;
      if (
        typeof navigator !== "undefined" &&
        navigator &&
        navigator.clipboard &&
        typeof navigator.clipboard.writeText === "function"
      ) {
        var res = navigator.clipboard.writeText(payload);
        if (res && typeof res.then === "function") {
          res.then(
            function () {
              setCopiedState();
              if (typeof o.onCopy === "function") o.onCopy(payload);
            },
            function () {}
          );
          return;
        }
      }
      setCopiedState();
      if (typeof o.onCopy === "function") o.onCopy(payload);
    };

    return btn;
  }

  function createTag(label, opts) {
    var o = opts || {};
    var tone = normalizeTone(o.tone);
    var text = label == null ? "" : String(label);
    var tag = document.createElement("span");
    tag.className = "nui-tag nui-tag-" + tone;

    var lbl = document.createElement("span");
    lbl.className = "nui-tag-label";
    lbl.textContent = text;
    tag.appendChild(lbl);

    if (o.removable) {
      var rm = document.createElement("button");
      rm.type = "button";
      rm.className = "nui-tag-remove";
      rm.textContent = "\u00D7";
      rm.setAttribute(
        "aria-label",
        o.removeLabel ? String(o.removeLabel) : ("Remove " + (text || "tag"))
      );
      rm.onclick = function () {
        if (typeof o.onRemove === "function") {
          o.onRemove(text);
        }
      };
      tag.appendChild(rm);
    }

    return tag;
  }

  function avatarInitials(label) {
    var s = label == null ? "" : String(label).trim();
    if (!s) return "?";
    var parts = s.split(/[\s\-_]+/).filter(Boolean);
    var out = "";
    for (var i = 0; i < parts.length && out.length < 2; i++) {
      out += parts[i].charAt(0).toUpperCase();
    }
    return out || "?";
  }

  function normalizeAvatarSize(size) {
    return size === "sm" || size === "lg" ? size : "md";
  }

  function createAvatar(label, opts) {
    var o = opts || {};
    var tone = normalizeTone(o.tone);
    var size = normalizeAvatarSize(o.size);
    var text = label == null ? "" : String(label);
    var el = document.createElement("span");
    el.className = "nui-avatar nui-avatar-" + size + " nui-avatar-" + tone;
    el.setAttribute("role", "img");
    el.setAttribute("aria-label", o.ariaLabel ? String(o.ariaLabel) : (text || "Avatar"));
    var span = document.createElement("span");
    span.className = "nui-avatar-initials";
    span.setAttribute("aria-hidden", "true");
    span.textContent = avatarInitials(text);
    el.appendChild(span);
    return el;
  }

  function createTimeline(items, opts) {
    var o = opts || {};
    var list = document.createElement("div");
    list.className = "nui-timeline";
    list.setAttribute("role", "list");
    list.setAttribute("aria-label", o.ariaLabel ? String(o.ariaLabel) : "Timeline");

    var arr = Array.isArray(items) ? items : [];
    for (var i = 0; i < arr.length; i++) {
      var it = arr[i] || {};
      var tone = normalizeTone(it.tone);
      var row = document.createElement("div");
      row.className = "nui-timeline-item";
      row.setAttribute("role", "listitem");

      var dot = document.createElement("span");
      dot.className = "nui-timeline-dot nui-timeline-dot-" + tone;
      dot.setAttribute("aria-hidden", "true");
      row.appendChild(dot);

      var body = document.createElement("div");
      body.className = "nui-timeline-body";

      var title = document.createElement("div");
      title.className = "nui-timeline-title";
      title.textContent = it.title == null ? "" : String(it.title);
      body.appendChild(title);

      if (it.meta != null && String(it.meta) !== "") {
        var meta = document.createElement("div");
        meta.className = "nui-timeline-meta";
        meta.textContent = String(it.meta);
        body.appendChild(meta);
      }

      if (it.desc != null && String(it.desc) !== "") {
        var desc = document.createElement("div");
        desc.className = "nui-timeline-desc";
        desc.textContent = String(it.desc);
        body.appendChild(desc);
      }

      row.appendChild(body);
      list.appendChild(row);
    }
    return list;
  }

  function createCallout(title, body, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var tone = normalizeTone(o.tone);
    var el = document.createElement("div");
    el.className = "nui-callout nui-callout-" + tone;
    var role = tone === "err" ? "alert" : (tone === "warn" ? "status" : "note");
    el.setAttribute("role", role);
    if (o.ariaLabel != null && String(o.ariaLabel) !== "") {
      el.setAttribute("aria-label", String(o.ariaLabel));
    }

    if (title != null && String(title) !== "") {
      var t = document.createElement("div");
      t.className = "nui-callout-title";
      t.textContent = String(title);
      el.appendChild(t);
    }

    if (body != null && String(body) !== "") {
      var b = document.createElement("div");
      b.className = "nui-callout-body";
      b.textContent = String(body);
      el.appendChild(b);
    }

    return el;
  }

  function createSegmented(items, opts) {
    var o = opts && typeof opts === "object" ? opts : {};
    var list = Array.isArray(items) ? items : [];
    var group = document.createElement("div");
    var isSm = o.size === "sm";
    group.className = isSm ? "nui-segmented nui-segmented-sm" : "nui-segmented";
    group.setAttribute("role", "radiogroup");
    if (o.ariaLabel != null && String(o.ariaLabel) !== "") {
      group.setAttribute("aria-label", String(o.ariaLabel));
    }

    var activeIdx = 0;
    if (typeof o.activeIndex === "number" && isFinite(o.activeIndex)) {
      activeIdx = Math.floor(o.activeIndex);
    } else if (o.value != null) {
      var found = -1;
      for (var k = 0; k < list.length; k++) {
        var rawItem = list[k];
        var v = (rawItem && typeof rawItem === "object" && rawItem.value != null)
          ? String(rawItem.value)
          : String(rawItem != null ? rawItem : "");
        if (v === String(o.value)) {
          found = k;
          break;
        }
      }
      activeIdx = found >= 0 ? found : 0;
    }
    if (list.length > 0 && (activeIdx < 0 || activeIdx >= list.length)) {
      activeIdx = 0;
    }

    var buttons = [];
    var values = [];
    var disabledFlags = [];
    function updateSelection(idx) {
      activeIdx = idx;
      for (var j = 0; j < buttons.length; j++) {
        var isActive = j === activeIdx;
        buttons[j].className = isActive ? "nui-segmented-item nui-segmented-active" : "nui-segmented-item";
        buttons[j].setAttribute("aria-checked", isActive ? "true" : "false");
        buttons[j].tabIndex = isActive ? 0 : -1;
      }
    }

    function findEnabledIndex(startIdx, step) {
      var len = buttons.length;
      if (len === 0) return -1;
      for (var offset = 1; offset <= len; offset++) {
        var cand = (startIdx + step * offset + len * 2) % len;
        if (!disabledFlags[cand] && !buttons[cand].disabled) {
          return cand;
        }
      }
      return -1;
    }

    function moveToIndex(nextIdx) {
      if (nextIdx < 0 || nextIdx >= buttons.length) return;
      if (disabledFlags[nextIdx] || buttons[nextIdx].disabled) return;
      updateSelection(nextIdx);
      if (typeof buttons[nextIdx].focus === "function") {
        buttons[nextIdx].focus();
      }
      if (typeof o.onChange === "function") {
        o.onChange(nextIdx, values[nextIdx]);
      }
    }

    for (var i = 0; i < list.length; i++) {
      var item = list[i];
      var isObj = item != null && typeof item === "object";
      var val = isObj ? String(item.value != null ? item.value : (item.label != null ? item.label : "")) : String(item != null ? item : "");
      var label = isObj ? String(item.label != null ? item.label : val) : val;
      var itemDisabled = Boolean(o.disabled || (isObj && item.disabled));

      var btn = document.createElement("button");
      btn.type = "button";
      btn.setAttribute("role", "radio");
      var isActive = i === activeIdx;
      btn.className = isActive ? "nui-segmented-item nui-segmented-active" : "nui-segmented-item";
      btn.setAttribute("aria-checked", isActive ? "true" : "false");
      btn.tabIndex = isActive ? 0 : -1;
      btn.disabled = itemDisabled;
      btn.textContent = label;

      (function (targetBtn, idx, value, disabledFlag) {
        targetBtn.onclick = function () {
          if (disabledFlag || targetBtn.disabled) return;
          updateSelection(idx);
          if (typeof o.onChange === "function") {
            o.onChange(idx, value);
          }
        };
        targetBtn.onkeydown = function (e) {
          if (!e) return;
          var key = e.key;
          var nextIdx = -1;
          if (key === "ArrowRight" || key === "ArrowDown") {
            nextIdx = findEnabledIndex(idx, 1);
          } else if (key === "ArrowLeft" || key === "ArrowUp") {
            nextIdx = findEnabledIndex(idx, -1);
          } else if (key === "Home") {
            nextIdx = findEnabledIndex(-1, 1);
          } else if (key === "End") {
            nextIdx = findEnabledIndex(buttons.length, -1);
          } else {
            return;
          }
          if (typeof e.preventDefault === "function") {
            e.preventDefault();
          }
          moveToIndex(nextIdx);
        };
      })(btn, i, val, itemDisabled);

      buttons.push(btn);
      values.push(val);
      disabledFlags.push(itemDisabled);
      group.appendChild(btn);
    }

    return group;
  }

  global.NUI = {
    initTheme: initTheme,
    setTheme: applyTheme,
    toggleTheme: toggleTheme,
    createStripe: createStripe,
    createBadge: createBadge,
    createBadgeTone: createBadgeTone,
    createTag: createTag,
    createAvatar: createAvatar,
    createTimeline: createTimeline,
    createCallout: createCallout,
    createSegmented: createSegmented,
    createButton: createButton,
    createCopyButton: createCopyButton,
    createChip: createChip,
    createChipGroup: createChipGroup,
    createDivider: createDivider,
    createToolbar: createToolbar,
    createListItem: createListItem,
    createPagination: createPagination,
    createModal: createModal,
    createToast: createToast,
    createAlert: createAlert,
    createEmptyState: createEmptyState,
    createInput: createInput,
    createSearchInput: createSearchInput,
    createTextarea: createTextarea,
    createField: createField,
    createSelect: createSelect,
    createCheckbox: createCheckbox,
    createSwitch: createSwitch,
    createStatusDot: createStatusDot,
    createAccordion: createAccordion,
    createSkeleton: createSkeleton,
    createBreadcrumbs: createBreadcrumbs,
    createStepper: createStepper,
    createSpinner: createSpinner,
    createTooltip: createTooltip,
    createKbd: createKbd,
    createCodeBlock: createCodeBlock,
    createTabs: createTabs,
    createTable: createTable,
    createCard: createCard,
    createKpiCard: createKpiCard,
    createProgressBar: createProgressBar,
    createKvGrid: createKvGrid
  };
})(typeof window !== "undefined" ? window : globalThis);
