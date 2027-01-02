"use strict";

const assert = require("assert");
const fs = require("fs");
const path = require("path");

const root = path.join(__dirname, "..");
const css = fs.readFileSync(path.join(root, "css", "nui.css"), "utf8");
const themeTs = fs.readFileSync(path.join(root, "web", "react", "theme.ts"), "utf8");
const compTsx = fs.readFileSync(path.join(root, "web", "react", "components.tsx"), "utf8");
const chartsTsx = fs.readFileSync(path.join(root, "web", "react", "charts.tsx"), "utf8");
const indexTs = fs.readFileSync(path.join(root, "web", "react", "index.ts"), "utf8");

/* 1. Verify all expected React components & hooks are implemented and exported */
const expectedExports = [
  "NuiTheme",
  "NUI_THEME_STORAGE_KEY",
  "applyNuiTheme",
  "readInitialNuiTheme",
  "toggleNuiThemeValue",
  "useNuiTheme",
  "NuiStripe",
  "NuiHeader",
  "NuiCard",
  "NuiKpiCard",
  "NuiTone",
  "NuiBadge",
  "NuiButtonVariant",
  "NuiButton",
  "NuiProgressBar",
  "NuiThemeToggle",
  "NuiTabItem",
  "NuiTabs",
  "NuiModal",
  "NuiToast",
  "NuiAlert",
  "NuiEmptyState",
  "NuiField",
  "NuiInput",
  "NuiTextarea",
  "NuiSelectOption",
  "NuiSelect",
  "NuiCheckbox",
  "NuiSwitch",
  "NuiStatusDot",
  "NuiAccordion",
  "NuiSkeletonVariant",
  "NuiSkeleton",
  "NuiBreadcrumbItem",
  "NuiBreadcrumbs",
  "NuiStepState",
  "NuiStepperItem",
  "NuiStepper",
  "NuiSpinnerSize",
  "NuiSpinner",
  "NuiTooltipPlacement",
  "NuiTooltip",
  "NuiKbdSize",
  "NuiKbd",
  "NuiCopyButtonSize",
  "NuiCopyButton",
  "NuiTag",
  "NuiAvatarSize",
  "NuiAvatar",
  "NuiTimelineItem",
  "NuiTimeline",
  "NuiCallout",
  "NuiSegmentedOption",
  "NuiSegmented",
  "NuiCodeBlock",
  "NuiTableColumn",
  "NuiTable",
  "NuiDivider",
  "NuiToolbar",
  "NuiListItem",
  "NuiPagination",
  "NuiSearchInput",
  "NuiChipItem",
  "NuiChip",
  "NuiChipGroup",
  "NuiBarItem",
  "NuiDonutSegment",
  "NuiBarChart",
  "NuiDonutChart",
  "NuiSparkline",
  "NuiKeyValueGrid",
  "NuiJsonTable",
  "NuiJsonViewer",
];
for (const sym of expectedExports) {
  assert.ok(indexTs.includes(sym), `Missing export in web/react/index.ts: ${sym}`);
  assert.ok(
    themeTs.includes(sym) || compTsx.includes(sym) || chartsTsx.includes(sym),
    `Missing implementation for exported symbol: ${sym}`
  );
}

/* 2. Verify zero external UI dependencies (only React peer import) */
const compImports = Array.from(
  compTsx.matchAll(/import\s[\s\S]*?from\s+["']([^"']+)["']/g),
  (m) => m[1]
);
assert.ok(compImports.length >= 2, "Expected react and ./theme imports in components.tsx");
for (const spec of compImports) {
  assert.ok(
    spec === "react" || spec === "./theme",
    `Unexpected dependency import in components.tsx: ${spec}`
  );
}
const chartsImports = Array.from(
  chartsTsx.matchAll(/import\s[\s\S]*?from\s+["']([^"']+)["']/g),
  (m) => m[1]
);
assert.ok(chartsImports.length >= 1, "Expected react import in charts.tsx");
for (const spec of chartsImports) {
  assert.ok(spec === "react", `Unexpected dependency import in charts.tsx: ${spec}`);
}

/* 3. Verify every nui-* class referenced by React components & charts exists in css/nui.css */
const requiredClasses = [
  ".nui-stripe",
  ".nui-header",
  ".nui-header-text",
  ".nui-header-title",
  ".nui-header-sub",
  ".nui-header-actions",
  ".nui-card",
  ".nui-card-head",
  ".nui-card-title",
  ".nui-card-actions",
  ".nui-kpi-label",
  ".nui-kpi-value",
  ".nui-kpi-sub",
  ".nui-badge-ok",
  ".nui-badge-warn",
  ".nui-badge-err",
  ".nui-badge-neutral",
  ".nui-btn",
  ".nui-btn-primary",
  ".nui-btn-secondary",
  ".nui-btn-danger",
  ".nui-progress-head",
  ".nui-progress-val",
  ".nui-progress-track",
  ".nui-progress-fill",
  ".nui-accent-text",
  ".nui-text-muted",
  ".nui-tabs",
  ".nui-tab",
  ".nui-tab-active",
  ".nui-tab-badge",
  ".nui-modal-backdrop",
  ".nui-modal",
  ".nui-modal-head",
  ".nui-modal-body",
  ".nui-toast",
  ".nui-toast-ok",
  ".nui-toast-err",
  ".nui-toast-neutral",
  ".nui-alert",
  ".nui-alert-ok",
  ".nui-alert-err",
  ".nui-alert-neutral",
  ".nui-alert-head",
  ".nui-alert-title",
  ".nui-alert-desc",
  ".nui-alert-actions",
  ".nui-empty",
  ".nui-empty-title",
  ".nui-empty-desc",
  ".nui-empty-actions",
  ".nui-field",
  ".nui-label",
  ".nui-input",
  ".nui-select",
  ".nui-check",
  ".nui-check-input",
  ".nui-check-body",
  ".nui-check-label",
  ".nui-check-desc",
  ".nui-textarea",
  ".nui-field-error",
  ".nui-code-block",
  ".nui-code-head",
  ".nui-code-title",
  ".nui-code-pre",
  ".nui-chart-card",
  ".nui-chart-title",
  ".nui-chart-empty",
  ".nui-bar-list",
  ".nui-bar-row",
  ".nui-bar-meta",
  ".nui-bar-label",
  ".nui-bar-val",
  ".nui-bar-track",
  ".nui-bar-fill",
  ".nui-bar-primary",
  ".nui-bar-ok",
  ".nui-bar-warn",
  ".nui-bar-err",
  ".nui-donut-wrap",
  ".nui-donut-svg-box",
  ".nui-donut-center",
  ".nui-donut-val",
  ".nui-donut-lbl",
  ".nui-donut-legend",
  ".nui-donut-item",
  ".nui-donut-dot",
  ".nui-donut-name",
  ".nui-donut-num",
  ".nui-spark-head",
  ".nui-spark-latest",
  ".nui-spark-svg",
  ".nui-spark-foot",
  ".nui-kv-grid",
  ".nui-kv-item",
  ".nui-kv-key",
  ".nui-kv-val",
  ".nui-json-pre",
  ".nui-json-visual",
  ".nui-json-list",
  ".nui-json-table-wrap",
  ".nui-json-table",
  ".nui-table-wrap",
  ".nui-table",
  ".nui-table-row-selected",
  ".nui-table-empty",
  ".nui-divider",
  ".nui-divider-label",
  ".nui-toolbar",
  ".nui-toolbar-group",
  ".nui-list",
  ".nui-list-item",
  ".nui-list-item-clickable",
  ".nui-list-item-selected",
  ".nui-list-item-main",
  ".nui-list-item-title",
  ".nui-list-item-sub",
  ".nui-list-item-meta",
  ".nui-pagination",
  ".nui-pagination-info",
  ".nui-pagination-actions",
  ".nui-modal-backdrop",
  ".nui-modal",
  ".nui-modal-danger",
  ".nui-modal-head",
  ".nui-modal-body",
  ".nui-modal-foot",
  ".nui-toast-warn",
  ".nui-alert-warn",
  ".nui-search",
  ".nui-search-icon",
  ".nui-search-input",
  ".nui-search-clear",
  ".nui-chip-group",
  ".nui-chip",
  ".nui-chip-active",
  ".nui-chip-count",
  ".nui-switch",
  ".nui-switch-btn",
  ".nui-switch-checked",
  ".nui-switch-thumb",
  ".nui-switch-body",
  ".nui-switch-label",
  ".nui-switch-desc",
  ".nui-status",
  ".nui-status-dot",
  ".nui-status-ok",
  ".nui-status-warn",
  ".nui-status-err",
  ".nui-status-neutral",
  ".nui-status-label",
  ".nui-accordion",
  ".nui-accordion-btn",
  ".nui-accordion-title",
  ".nui-accordion-meta",
  ".nui-accordion-chevron",
  ".nui-accordion-panel",
  ".nui-skeleton-group",
  ".nui-skeleton-card",
  ".nui-skeleton",
  ".nui-skeleton-line",
  ".nui-skeleton-circle",
  ".nui-skeleton-animated",
  ".nui-breadcrumbs",
  ".nui-breadcrumbs-list",
  ".nui-breadcrumbs-item",
  ".nui-breadcrumbs-sep",
  ".nui-breadcrumbs-link",
  ".nui-breadcrumbs-current",
  ".nui-stepper",
  ".nui-stepper-item",
  ".nui-stepper-dot",
  ".nui-stepper-label",
  ".nui-stepper-done",
  ".nui-stepper-active",
  ".nui-stepper-pending",
  ".nui-stepper-connector",
  ".nui-stepper-connector-done",
  ".nui-spinner",
  ".nui-spinner-ring",
  ".nui-spinner-sm",
  ".nui-spinner-md",
  ".nui-spinner-lg",
  ".nui-spinner-paused",
  ".nui-spinner-label",
  ".nui-tooltip",
  ".nui-tooltip-trigger",
  ".nui-tooltip-bubble",
  ".nui-tooltip-top",
  ".nui-tooltip-bottom",
  ".nui-tooltip-left",
  ".nui-tooltip-right",
  ".nui-kbd-group",
  ".nui-kbd-sep",
  ".nui-kbd",
  ".nui-kbd-sm",
  ".nui-copy-btn",
  ".nui-copy-btn-sm",
  ".nui-copy-btn-copied",
  ".nui-tag",
  ".nui-tag-ok",
  ".nui-tag-warn",
  ".nui-tag-err",
  ".nui-tag-neutral",
  ".nui-tag-label",
  ".nui-tag-remove",
  ".nui-avatar",
  ".nui-avatar-sm",
  ".nui-avatar-md",
  ".nui-avatar-lg",
  ".nui-avatar-ok",
  ".nui-avatar-warn",
  ".nui-avatar-err",
  ".nui-avatar-neutral",
  ".nui-avatar-initials",
  ".nui-timeline",
  ".nui-timeline-item",
  ".nui-timeline-dot",
  ".nui-timeline-dot-ok",
  ".nui-timeline-dot-warn",
  ".nui-timeline-dot-err",
  ".nui-timeline-dot-neutral",
  ".nui-timeline-body",
  ".nui-timeline-title",
  ".nui-timeline-meta",
  ".nui-timeline-desc",
  ".nui-callout",
  ".nui-callout-ok",
  ".nui-callout-warn",
  ".nui-callout-err",
  ".nui-callout-neutral",
  ".nui-callout-title",
  ".nui-callout-body",
  ".nui-segmented",
  ".nui-segmented-item",
  ".nui-segmented-active",
  ".nui-segmented-sm",
  ".nui-json-num",
  ".nui-json-str",
  ".nui-json-nested",
  ".nui-json-nested-sum",
  ".nui-json-nested-body",
];
for (const cls of requiredClasses) {
  assert.ok(css.includes(cls), `Missing CSS class in css/nui.css: ${cls}`);
}

/* 4. Accessibility & safety checks */
assert.ok(compTsx.includes('aria-hidden="true"'), "NuiStripe should be aria-hidden");
assert.ok(compTsx.includes('role="progressbar"'), "NuiProgressBar should expose progressbar role");
assert.ok(compTsx.includes('aria-valuenow='), "NuiProgressBar should expose aria-valuenow");
assert.ok(compTsx.includes('type = "button"'), "NuiButton should default to type='button'");
assert.ok(compTsx.includes("aria-label={`Switch to ${nextLabel} theme`}"), "NuiThemeToggle needs aria-label");
assert.ok(compTsx.includes('role="tablist"') && compTsx.includes('role="tab"'), "NuiTabs needs tablist/tab roles");
assert.ok(compTsx.includes('role="dialog"') && compTsx.includes('aria-modal="true"'), "NuiModal needs dialog role");
assert.ok(compTsx.includes(".nui-modal-foot") || compTsx.includes("nui-modal-foot"), "NuiModal should render footer slot when provided");
assert.ok(compTsx.includes("nui-modal-danger"), "NuiModal should support danger accent styling");
assert.ok(compTsx.includes('"Escape"'), "NuiModal should close on Escape key");
assert.ok(compTsx.includes('role={tone === "err" ? "alert" : "status"}'), "NuiToast needs alert/status role");
assert.ok(compTsx.includes('aria-invalid={error ? "true" : undefined}'), "NuiInput/NuiTextarea should set aria-invalid on error");
assert.ok(compTsx.includes("<textarea"), "NuiTextarea must render native textarea");
assert.ok(compTsx.includes('type="checkbox"'), "NuiCheckbox must render native checkbox input");
assert.ok(compTsx.includes('type="search"'), "NuiSearchInput must render native search input");
assert.ok(compTsx.includes("nui-search-clear") && compTsx.includes("onClear"), "NuiSearchInput should render clear button");
assert.ok(compTsx.includes('role="group"') && compTsx.includes("nui-chip-active"), "NuiChipGroup needs group role & active class");
assert.ok(compTsx.includes('role="switch"') && compTsx.includes("nui-switch-checked"), "NuiSwitch needs switch role & checked class");
assert.ok(compTsx.includes("nui-status-dot") && compTsx.includes("aria-hidden"), "NuiStatusDot needs dot class & aria-hidden");
assert.ok(compTsx.includes("aria-expanded") && compTsx.includes("nui-accordion-panel"), "NuiAccordion needs aria-expanded & panel class");
assert.ok(compTsx.includes('aria-busy="true"') && compTsx.includes("nui-skeleton-card"), "NuiSkeleton needs aria-busy & card class");
assert.ok(compTsx.includes('aria-current="page"') && compTsx.includes("isSafeBreadcrumbHref"), "NuiBreadcrumbs needs aria-current & safe href check");
assert.ok(
  compTsx.includes("normalizeStepState") &&
    compTsx.includes('aria-current={st === "active" ? "step" : undefined}') &&
    compTsx.includes("nui-stepper-connector-done") &&
    compTsx.includes("Array.isArray(items)") &&
    compTsx.includes("Number.isFinite(activeIndex)"),
  "NuiStepper needs state normalization, aria-current='step', connector-done, and empty/invalid guards"
);
assert.ok(
  compTsx.includes("normalizeSpinnerSize") &&
    compTsx.includes('role="status"') &&
    compTsx.includes('aria-live="polite"') &&
    compTsx.includes("nui-spinner-paused") &&
    compTsx.includes('"Loading"'),
  "NuiSpinner needs size normalization, status/polite live region, paused class, and fallback aria-label"
);
assert.ok(
  compTsx.includes("normalizeTooltipPlacement") &&
    compTsx.includes("React.useId()") &&
    compTsx.includes('role="tooltip"') &&
    compTsx.includes("aria-describedby={describedBy}"),
  "NuiTooltip needs placement normalization, React.useId, role='tooltip', and aria-describedby"
);
assert.ok(
  compTsx.includes("normalizeKbdSize") &&
    compTsx.includes("<kbd") &&
    compTsx.includes("nui-kbd-group") &&
    compTsx.includes("nui-kbd-sep"),
  "NuiKbd needs size normalization, <kbd> semantic tag, group class, and aria-hidden separator"
);
assert.ok(
  compTsx.includes("normalizeCopyButtonSize") &&
    compTsx.includes("nui-copy-btn-copied") &&
    compTsx.includes('data-copied={copied ? "true" : "false"}') &&
    compTsx.includes('aria-live="polite"') &&
    compTsx.includes("clearTimeout(copyTimerRef.current)"),
  "NuiCopyButton needs size normalization, copied class, data-copied attr, aria-live='polite', and timer cleanup"
);
assert.ok(
  compTsx.includes("nui-tag-label") &&
    compTsx.includes("nui-tag-remove") &&
    compTsx.includes("aria-label={rmAria}"),
  "NuiTag needs label/remove classes and aria-label on remove button"
);
assert.ok(
  compTsx.includes("normalizeAvatarSize") &&
    compTsx.includes("nui-avatar-initials") &&
    compTsx.includes('className="nui-avatar-initials" aria-hidden="true"') &&
    compTsx.includes('role="img"'),
  "NuiAvatar needs size normalization, aria-hidden initials span, and role='img'"
);
assert.ok(
  compTsx.includes("nui-timeline-item") &&
    compTsx.includes('role="list"') &&
    compTsx.includes('role="listitem"') &&
    compTsx.includes("nui-timeline-dot-"),
  "NuiTimeline needs list/listitem roles and semantic dot classes"
);
assert.ok(
  compTsx.includes("nui-callout-title") &&
    compTsx.includes("nui-callout-body") &&
    compTsx.includes('safeTone === "err" ? "alert" : safeTone === "warn" ? "status" : "note"'),
  "NuiCallout needs title/body classes and note/status/alert role mapping"
);
assert.ok(
  compTsx.includes("nui-segmented-item") &&
    compTsx.includes('role="radiogroup"') &&
    compTsx.includes('role="radio"') &&
    compTsx.includes("aria-checked={isActive}") &&
    compTsx.includes("tabIndex={isActive ? 0 : -1}") &&
    compTsx.includes("onKeyDown") &&
    compTsx.includes('"ArrowRight"') &&
    compTsx.includes('"ArrowLeft"') &&
    compTsx.includes('"Home"') &&
    compTsx.includes('"End"'),
  "NuiSegmented needs radiogroup/radio roles, aria-checked, roving tabIndex, and arrow/Home/End keyboard navigation"
);
assert.ok(themeTs.includes("try {") && themeTs.includes("catch"), "theme.ts must guard localStorage errors");
assert.ok(!compTsx.includes("dangerouslySetInnerHTML"), "No dangerouslySetInnerHTML allowed in components.tsx");
assert.ok(!chartsTsx.includes("dangerouslySetInnerHTML"), "No dangerouslySetInnerHTML allowed in charts.tsx");
assert.ok(chartsTsx.includes("const val = Number.isFinite(item.value)"), "NuiBarChart must sanitize non-finite values");
assert.ok(chartsTsx.includes('aria-label={typeof title === "string" ? title : "Donut chart"}'), "NuiDonutChart svg needs aria-label");
assert.ok(chartsTsx.includes('aria-label={typeof title === "string" ? title : "Sparkline"}'), "NuiSparkline svg needs aria-label");
assert.ok(chartsTsx.includes("clearTimeout(copyTimerRef.current)"), "NuiJsonViewer must clean up copy timeout");
assert.ok(compTsx.includes("clearTimeout(copyTimerRef.current)"), "NuiCodeBlock must clean up copy timeout");

console.log(`nui React components test passed (${expectedExports.length} exports, ${requiredClasses.length} CSS classes, a11y & zero-dep verified)`);
