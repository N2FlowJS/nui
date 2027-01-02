import React, { useCallback, useEffect, useRef, useState } from "react";
import {
  type NuiTheme,
  applyNuiTheme,
  readInitialNuiTheme,
  toggleNuiThemeValue,
} from "./theme";

export function useNuiTheme(initial?: NuiTheme) {
  const [theme, setThemeState] = useState<NuiTheme>(() =>
    initial === "dark" || initial === "light" ? initial : readInitialNuiTheme()
  );

  useEffect(() => {
    applyNuiTheme(theme);
  }, [theme]);

  const setTheme = useCallback((next: NuiTheme) => {
    setThemeState(applyNuiTheme(next));
  }, []);

  const toggleTheme = useCallback(() => {
    setThemeState((prev) => applyNuiTheme(toggleNuiThemeValue(prev)));
  }, []);

  return { theme, isDark: theme === "dark", setTheme, toggleTheme };
}

export function NuiStripe({ className = "" }: { className?: string }) {
  return (
    <div
      className={`nui-stripe ${className}`.trim()}
      aria-hidden="true"
    />
  );
}

export function NuiHeader({
  title,
  subtitle,
  actions,
  className = "",
}: {
  title: React.ReactNode;
  subtitle?: React.ReactNode;
  actions?: React.ReactNode;
  className?: string;
}) {
  return (
    <header className={`nui-header ${className}`.trim()}>
      <div className="nui-header-text">
        <div className="nui-header-title nui-accent-text">{title}</div>
        {subtitle && <div className="nui-header-sub nui-text-muted">{subtitle}</div>}
      </div>
      {actions && <div className="nui-header-actions">{actions}</div>}
    </header>
  );
}

export function NuiCard({
  title,
  actions,
  children,
  className = "",
}: {
  title?: React.ReactNode;
  actions?: React.ReactNode;
  children: React.ReactNode;
  className?: string;
}) {
  return (
    <section className={`nui-card ${className}`.trim()}>
      {(title || actions) && (
        <div className="nui-card-head">
          {title && <h3 className="nui-card-title">{title}</h3>}
          {actions && <div className="nui-card-actions">{actions}</div>}
        </div>
      )}
      {children}
    </section>
  );
}

export function NuiKpiCard({
  label,
  value,
  sub,
  className = "",
}: {
  label: string;
  value: string | number;
  sub?: string;
  className?: string;
}) {
  return (
    <div className={`nui-card nui-kpi-card ${className}`.trim()}>
      <div className="nui-kpi-label nui-text-muted">{label}</div>
      <div className="nui-kpi-value">{String(value)}</div>
      {sub && <div className="nui-kpi-sub nui-text-muted">{sub}</div>}
    </div>
  );
}

export type NuiTone = "ok" | "warn" | "err" | "neutral";

export function NuiBadge({
  tone = "ok",
  children,
  className = "",
}: {
  tone?: NuiTone;
  children: React.ReactNode;
  className?: string;
}) {
  const toneClass = `nui-badge-${tone}`;
  return <span className={`${toneClass} ${className}`.trim()}>{children}</span>;
}

export type NuiButtonVariant = "primary" | "secondary" | "danger";

export function NuiButton({
  variant = "secondary",
  type = "button",
  className = "",
  ...props
}: React.ButtonHTMLAttributes<HTMLButtonElement> & {
  variant?: NuiButtonVariant;
}) {
  const variantCls =
    variant === "primary"
      ? "nui-btn nui-btn-primary"
      : variant === "danger"
        ? "nui-btn nui-btn-danger"
        : "nui-btn nui-btn-secondary";
  const cls = `${variantCls} ${className}`.trim();
  return <button type={type} className={cls} {...props} />;
}

export function NuiProgressBar({
  label,
  valueLabel,
  percent,
  className = "",
}: {
  label: string;
  valueLabel?: string;
  percent: number;
  className?: string;
}) {
  const clamped = Math.max(0, Math.min(100, Number.isFinite(percent) ? percent : 0));
  return (
    <div className={`nui-progress ${className}`.trim()}>
      <div className="nui-progress-head nui-text-muted">
        <span>{label}</span>
        <span className="nui-progress-val">{valueLabel ?? `${Math.round(clamped)}%`}</span>
      </div>
      <div
        className="nui-progress-track"
        role="progressbar"
        aria-label={label}
        aria-valuenow={Math.round(clamped)}
        aria-valuemin={0}
        aria-valuemax={100}
      >
        <div className="nui-progress-fill" style={{ width: `${clamped}%` }} />
      </div>
    </div>
  );
}

export function NuiThemeToggle({
  theme,
  onToggle,
  className = "",
}: {
  theme: NuiTheme;
  onToggle: () => void;
  className?: string;
}) {
  const nextLabel = theme === "dark" ? "Light" : "Dark";
  return (
    <NuiButton
      variant="secondary"
      onClick={onToggle}
      aria-label={`Switch to ${nextLabel} theme`}
      className={className}
    >
      {nextLabel}
    </NuiButton>
  );
}

export interface NuiTabItem {
  id: string;
  label: React.ReactNode;
  badge?: React.ReactNode;
}

export function NuiTabs({
  items,
  activeId,
  onChange,
  ariaLabel = "Sections",
  className = "",
}: {
  items: NuiTabItem[];
  activeId: string;
  onChange: (id: string) => void;
  ariaLabel?: string;
  className?: string;
}) {
  return (
    <nav className={`nui-tabs ${className}`.trim()} role="tablist" aria-label={ariaLabel}>
      {items.map((item) => {
        const active = item.id === activeId;
        return (
          <button
            key={item.id}
            type="button"
            role="tab"
            aria-selected={active}
            className={active ? "nui-tab nui-tab-active" : "nui-tab"}
            onClick={() => onChange(item.id)}
          >
            <span>{item.label}</span>
            {item.badge != null && <span className="nui-tab-badge">{item.badge}</span>}
          </button>
        );
      })}
    </nav>
  );
}

export function NuiModal({
  open,
  title,
  onClose,
  children,
  footer,
  danger = false,
  className = "",
}: {
  open: boolean;
  title?: React.ReactNode;
  onClose: () => void;
  children: React.ReactNode;
  footer?: React.ReactNode;
  danger?: boolean;
  className?: string;
}) {
  useEffect(() => {
    if (!open || typeof window === "undefined") {
      return undefined;
    }
    const onKeyDown = (e: KeyboardEvent) => {
      if (e.key === "Escape") {
        onClose();
      }
    };
    window.addEventListener("keydown", onKeyDown);
    return () => window.removeEventListener("keydown", onKeyDown);
  }, [open, onClose]);

  if (!open) {
    return null;
  }

  const cls = ["nui-modal", danger ? "nui-modal-danger" : "", className].filter(Boolean).join(" ");

  return (
    <div
      className="nui-modal-backdrop"
      role="presentation"
      onClick={(e) => {
        if (e.target === e.currentTarget) {
          onClose();
        }
      }}
    >
      <div
        className={cls}
        role="dialog"
        aria-modal="true"
      >
        <div className="nui-modal-head">
          {title && <h2 className="nui-card-title">{title}</h2>}
          <NuiButton variant="secondary" aria-label="Close" onClick={onClose}>
            ×
          </NuiButton>
        </div>
        <div className="nui-modal-body">{children}</div>
        {footer != null && <div className="nui-modal-foot">{footer}</div>}
      </div>
    </div>
  );
}

export function NuiToast({
  message,
  tone = "ok",
  onDismiss,
  className = "",
}: {
  message: React.ReactNode;
  tone?: NuiTone;
  onDismiss?: () => void;
  className?: string;
}) {
  const toneClass = `nui-toast-${tone}`;
  return (
    <div
      className={`nui-toast ${toneClass} ${className}`.trim()}
      role={tone === "err" ? "alert" : "status"}
    >
      <span>{message}</span>
      {onDismiss && (
        <NuiButton variant="secondary" aria-label="Dismiss" onClick={onDismiss}>
          ×
        </NuiButton>
      )}
    </div>
  );
}

export function NuiAlert({
  title,
  description,
  tone = "neutral",
  action,
  className = "",
}: {
  title: React.ReactNode;
  description?: React.ReactNode;
  tone?: NuiTone;
  action?: React.ReactNode;
  className?: string;
}) {
  const toneClass = `nui-alert-${tone}`;
  return (
    <div
      className={`nui-alert ${toneClass} ${className}`.trim()}
      role={tone === "err" ? "alert" : "status"}
    >
      <div className="nui-alert-head">
        <div className="nui-alert-title">{title}</div>
        {action && <div className="nui-alert-actions">{action}</div>}
      </div>
      {description != null && description !== "" && (
        <div className="nui-alert-desc">{description}</div>
      )}
    </div>
  );
}

export function NuiEmptyState({
  title,
  description,
  action,
  className = "",
}: {
  title: React.ReactNode;
  description?: React.ReactNode;
  action?: React.ReactNode;
  className?: string;
}) {
  return (
    <div className={`nui-empty ${className}`.trim()}>
      <div className="nui-empty-title">{title}</div>
      {description && <div className="nui-empty-desc">{description}</div>}
      {action && <div className="nui-empty-actions">{action}</div>}
    </div>
  );
}

export function NuiField({
  label,
  htmlFor,
  error,
  children,
  className = "",
}: {
  label?: React.ReactNode;
  htmlFor?: string;
  error?: React.ReactNode;
  children: React.ReactNode;
  className?: string;
}) {
  return (
    <div className={`nui-field ${className}`.trim()}>
      {label && (
        <label className="nui-label" htmlFor={htmlFor}>
          {label}
        </label>
      )}
      {children}
      {error && (
        <div className="nui-field-error" role="alert">
          {error}
        </div>
      )}
    </div>
  );
}

export function NuiInput({
  label,
  error,
  id,
  className = "",
  ...props
}: React.InputHTMLAttributes<HTMLInputElement> & {
  label?: React.ReactNode;
  error?: React.ReactNode;
}) {
  const input = (
    <input
      id={id}
      className={`nui-input ${className}`.trim()}
      aria-invalid={error ? "true" : undefined}
      {...props}
    />
  );
  if (!label && !error) {
    return input;
  }
  return (
    <NuiField label={label} htmlFor={id} error={error}>
      {input}
    </NuiField>
  );
}

export function NuiTextarea({
  label,
  error,
  id,
  className = "",
  ...props
}: React.TextareaHTMLAttributes<HTMLTextAreaElement> & {
  label?: React.ReactNode;
  error?: React.ReactNode;
}) {
  const textarea = (
    <textarea
      id={id}
      className={`nui-textarea ${className}`.trim()}
      aria-invalid={error ? "true" : undefined}
      {...props}
    />
  );
  if (!label && !error) {
    return textarea;
  }
  return (
    <NuiField label={label} htmlFor={id} error={error}>
      {textarea}
    </NuiField>
  );
}

export type NuiSelectOption =
  | string
  | {
      value: string;
      label: React.ReactNode;
      disabled?: boolean;
    };

export function NuiSelect({
  label,
  error,
  id,
  options,
  children,
  className = "",
  ...props
}: React.SelectHTMLAttributes<HTMLSelectElement> & {
  label?: React.ReactNode;
  error?: React.ReactNode;
  options?: NuiSelectOption[];
}) {
  const selectEl = (
    <select
      id={id}
      className={`nui-select ${className}`.trim()}
      aria-invalid={error ? "true" : undefined}
      {...props}
    >
      {options &&
        options.map((opt, idx) =>
          typeof opt === "string" ? (
            <option key={`${idx}-${opt}`} value={opt}>
              {opt}
            </option>
          ) : (
            <option key={`${idx}-${opt.value}`} value={opt.value} disabled={opt.disabled}>
              {opt.label}
            </option>
          ),
        )}
      {children}
    </select>
  );
  if (!label && !error) {
    return selectEl;
  }
  return (
    <NuiField label={label} htmlFor={id} error={error}>
      {selectEl}
    </NuiField>
  );
}

export function NuiCodeBlock({
  title,
  code,
  copyable = true,
  className = "",
}: {
  title?: React.ReactNode;
  code: string;
  copyable?: boolean;
  className?: string;
}) {
  const [copied, setCopied] = useState(false);
  const copyTimerRef = useRef<ReturnType<typeof setTimeout> | null>(null);

  useEffect(() => {
    return () => {
      if (copyTimerRef.current !== null) {
        clearTimeout(copyTimerRef.current);
      }
    };
  }, []);

  const handleCopy = () => {
    if (typeof navigator === "undefined" || !navigator.clipboard?.writeText) {
      return;
    }
    navigator.clipboard.writeText(code).then(
      () => {
        setCopied(true);
        if (copyTimerRef.current !== null) {
          clearTimeout(copyTimerRef.current);
        }
        copyTimerRef.current = setTimeout(() => setCopied(false), 1500);
      },
      () => {},
    );
  };

  return (
    <div className={`nui-code-block ${className}`.trim()}>
      {(title || copyable) && (
        <div className="nui-code-head">
          {title && <span className="nui-code-title">{title}</span>}
          {copyable && (
            <NuiButton variant="secondary" aria-label="Copy code" onClick={handleCopy}>
              {copied ? "Copied" : "Copy"}
            </NuiButton>
          )}
        </div>
      )}
      <pre className="nui-code-pre">{code}</pre>
    </div>
  );
}

export function NuiCheckbox({
  label,
  description,
  id,
  className = "",
  ...props
}: {
  label: React.ReactNode;
  description?: React.ReactNode;
} & React.InputHTMLAttributes<HTMLInputElement>) {
  return (
    <label className={`nui-check ${className}`.trim()} htmlFor={id}>
      <input id={id} type="checkbox" className="nui-check-input" {...props} />
      <span className="nui-check-body">
        <span className="nui-check-label">{label}</span>
        {description != null && description !== "" && (
          <span className="nui-check-desc">{description}</span>
        )}
      </span>
    </label>
  );
}

export interface NuiTableColumn {
  key: string;
  label: string;
  align?: "left" | "right";
}

export function NuiTable({
  columns,
  rows,
  caption,
  selectedIndex,
  emptyText = "No records",
  onRowClick,
  className = "",
}: {
  columns: NuiTableColumn[];
  rows: Record<string, unknown>[];
  caption?: React.ReactNode;
  selectedIndex?: number;
  emptyText?: React.ReactNode;
  onRowClick?: (index: number, row: Record<string, unknown>) => void;
  className?: string;
}) {
  return (
    <div className={`nui-table-wrap ${className}`.trim()}>
      <table className="nui-table">
        {caption != null && caption !== "" && <caption>{caption}</caption>}
        <thead>
          <tr>
            {columns.map((col) => (
              <th
                key={col.key}
                scope="col"
                style={col.align === "right" ? { textAlign: "right" } : undefined}
              >
                {col.label}
              </th>
            ))}
          </tr>
        </thead>
        <tbody>
          {rows.length === 0 ? (
            <tr>
              <td className="nui-table-empty" colSpan={Math.max(1, columns.length)}>
                {emptyText}
              </td>
            </tr>
          ) : (
            rows.map((row, idx) => (
              <tr
                key={idx}
                className={selectedIndex === idx ? "nui-table-row-selected" : undefined}
                onClick={onRowClick ? () => onRowClick(idx, row) : undefined}
              >
                {columns.map((col) => {
                  const val = row[col.key];
                  const text =
                    val == null
                      ? "\u2014"
                      : typeof val === "object"
                        ? JSON.stringify(val)
                        : String(val);
                  return (
                    <td
                      key={col.key}
                      style={col.align === "right" ? { textAlign: "right" } : undefined}
                    >
                      {text}
                    </td>
                  );
                })}
              </tr>
            ))
          )}
        </tbody>
      </table>
    </div>
  );
}

export function NuiDivider({
  label,
  className = "",
}: {
  label?: React.ReactNode;
  className?: string;
}) {
  if (label == null || label === "") {
    return <hr className={`nui-divider ${className}`.trim()} />;
  }
  return (
    <div className={`nui-divider-label ${className}`.trim()} role="separator">
      <span>{label}</span>
    </div>
  );
}

export function NuiToolbar({
  left,
  right,
  children,
  className = "",
}: {
  left?: React.ReactNode;
  right?: React.ReactNode;
  children?: React.ReactNode;
  className?: string;
}) {
  return (
    <div className={`nui-toolbar ${className}`.trim()}>
      <div className="nui-toolbar-group">{left ?? children}</div>
      {right != null && <div className="nui-toolbar-group">{right}</div>}
    </div>
  );
}

export function NuiListItem({
  title,
  subtitle,
  badge,
  tone = "neutral",
  selected = false,
  onClick,
  className = "",
}: {
  title: React.ReactNode;
  subtitle?: React.ReactNode;
  badge?: React.ReactNode;
  tone?: NuiTone;
  selected?: boolean;
  onClick?: () => void;
  className?: string;
}) {
  const cls = [
    "nui-list-item",
    onClick ? "nui-list-item-clickable" : "",
    selected ? "nui-list-item-selected" : "",
    className,
  ]
    .filter(Boolean)
    .join(" ");

  const body = (
    <>
      <div className="nui-list-item-main">
        <div className="nui-list-item-title">{title}</div>
        {subtitle != null && subtitle !== "" && (
          <div className="nui-list-item-sub">{subtitle}</div>
        )}
      </div>
      {badge != null && badge !== "" && (
        <div className="nui-list-item-meta">
          <NuiBadge tone={tone}>{badge}</NuiBadge>
        </div>
      )}
    </>
  );

  if (onClick) {
    return (
      <button
        type="button"
        className={cls}
        aria-pressed={selected ? "true" : "false"}
        onClick={onClick}
      >
        {body}
      </button>
    );
  }
  return <div className={cls}>{body}</div>;
}

export function NuiPagination({
  info,
  page = 1,
  totalPages = 1,
  hasPrev,
  hasNext,
  prevLabel = "Prev",
  nextLabel = "Next",
  onPrev,
  onNext,
  className = "",
}: {
  info?: React.ReactNode;
  page?: number;
  totalPages?: number;
  hasPrev?: boolean;
  hasNext?: boolean;
  prevLabel?: React.ReactNode;
  nextLabel?: React.ReactNode;
  onPrev?: () => void;
  onNext?: () => void;
  className?: string;
}) {
  const safePage = Number.isFinite(page) ? Math.max(1, Math.floor(page)) : 1;
  const safeTotal = Number.isFinite(totalPages) ? Math.max(1, Math.floor(totalPages)) : 1;
  const canPrev = typeof hasPrev === "boolean" ? hasPrev : safePage > 1;
  const canNext = typeof hasNext === "boolean" ? hasNext : safePage < safeTotal;

  return (
    <nav className={`nui-pagination ${className}`.trim()} aria-label="Pagination">
      <span className="nui-pagination-info">
        {info ?? `Page ${safePage} of ${safeTotal}`}
      </span>
      <div className="nui-pagination-actions">
        <NuiButton variant="secondary" disabled={!canPrev} onClick={onPrev}>
          {prevLabel}
        </NuiButton>
        <NuiButton variant="secondary" disabled={!canNext} onClick={onNext}>
          {nextLabel}
        </NuiButton>
      </div>
    </nav>
  );
}

export function NuiSearchInput({
  value = "",
  onChange,
  onClear,
  label,
  error,
  id,
  disabled = false,
  clearLabel = "Clear search",
  className = "",
  ...props
}: Omit<React.InputHTMLAttributes<HTMLInputElement>, "type" | "value" | "onChange"> & {
  value?: string;
  onChange?: (next: string) => void;
  onClear?: () => void;
  label?: React.ReactNode;
  error?: React.ReactNode;
  clearLabel?: string;
}) {
  const showClear = value.length > 0 && !disabled;
  const search = (
    <div className={`nui-search ${className}`.trim()}>
      <span className="nui-search-icon" aria-hidden="true">
        /
      </span>
      <input
        id={id}
        type="search"
        className="nui-search-input"
        value={value}
        disabled={disabled}
        aria-invalid={error ? "true" : undefined}
        onChange={(e) => {
          onChange?.(e.target.value);
        }}
        {...props}
      />
      {showClear && (
        <button
          type="button"
          className="nui-search-clear"
          aria-label={clearLabel}
          onClick={() => {
            onClear?.();
            onChange?.("");
          }}
        >
          ×
        </button>
      )}
    </div>
  );
  if (!label && !error) {
    return search;
  }
  return (
    <NuiField label={label} htmlFor={id} error={error}>
      {search}
    </NuiField>
  );
}

export interface NuiChipItem {
  id: string;
  label: React.ReactNode;
  count?: React.ReactNode;
  disabled?: boolean;
}

export function NuiChip({
  active = false,
  count,
  type = "button",
  className = "",
  children,
  ...props
}: React.ButtonHTMLAttributes<HTMLButtonElement> & {
  active?: boolean;
  count?: React.ReactNode;
}) {
  const cls = ["nui-chip", active ? "nui-chip-active" : "", className].filter(Boolean).join(" ");
  return (
    <button
      type={type}
      className={cls}
      aria-pressed={active ? "true" : "false"}
      {...props}
    >
      <span>{children}</span>
      {count != null && count !== "" && <span className="nui-chip-count">{count}</span>}
    </button>
  );
}

export function NuiChipGroup({
  items,
  activeId,
  onChange,
  ariaLabel = "Filters",
  className = "",
}: {
  items: NuiChipItem[];
  activeId: string;
  onChange: (id: string) => void;
  ariaLabel?: string;
  className?: string;
}) {
  return (
    <div className={`nui-chip-group ${className}`.trim()} role="group" aria-label={ariaLabel}>
      {items.map((item) => (
        <NuiChip
          key={item.id}
          active={item.id === activeId}
          count={item.count}
          disabled={item.disabled}
          onClick={() => onChange(item.id)}
        >
          {item.label}
        </NuiChip>
      ))}
    </div>
  );
}

export function NuiSwitch({
  checked,
  onChange,
  label,
  description,
  disabled = false,
  id,
  ariaLabel,
  className = "",
}: {
  checked: boolean;
  onChange: (next: boolean) => void;
  label?: React.ReactNode;
  description?: React.ReactNode;
  disabled?: boolean;
  id?: string;
  ariaLabel?: string;
  className?: string;
}) {
  const btnCls = ["nui-switch-btn", checked ? "nui-switch-checked" : ""].filter(Boolean).join(" ");
  const resolvedAria = ariaLabel ?? (typeof label === "string" ? label : "Toggle setting");
  return (
    <label className={`nui-switch ${className}`.trim()} htmlFor={id}>
      <button
        id={id}
        type="button"
        role="switch"
        aria-checked={checked ? "true" : "false"}
        aria-label={resolvedAria}
        disabled={disabled}
        className={btnCls}
        onClick={() => onChange(!checked)}
      >
        <span className="nui-switch-thumb" aria-hidden="true" />
      </button>
      {(label != null || (description != null && description !== "")) && (
        <span className="nui-switch-body">
          {label != null && <span className="nui-switch-label">{label}</span>}
          {description != null && description !== "" && (
            <span className="nui-switch-desc">{description}</span>
          )}
        </span>
      )}
    </label>
  );
}

export function NuiStatusDot({
  tone = "neutral",
  label,
  className = "",
  children,
}: {
  tone?: NuiTone;
  label?: React.ReactNode;
  className?: string;
  children?: React.ReactNode;
}) {
  const content = label ?? children;
  return (
    <span className={`nui-status nui-status-${tone} ${className}`.trim()}>
      <span className="nui-status-dot" aria-hidden="true" />
      {content != null && content !== "" && (
        <span className="nui-status-label">{content}</span>
      )}
    </span>
  );
}

let accordionSeq = 0;

export function NuiAccordion({
  title,
  summary,
  open,
  defaultOpen = false,
  onToggle,
  className = "",
  children,
}: {
  title: React.ReactNode;
  summary?: React.ReactNode;
  open?: boolean;
  defaultOpen?: boolean;
  onToggle?: (next: boolean) => void;
  className?: string;
  children?: React.ReactNode;
}) {
  const [internalOpen, setInternalOpen] = useState<boolean>(defaultOpen);
  const [panelId] = useState<string>(() => `nui-acc-panel-${++accordionSeq}`);
  const isControlled = open !== undefined;
  const isOpen = isControlled ? Boolean(open) : internalOpen;

  const handleToggle = () => {
    const next = !isOpen;
    if (!isControlled) setInternalOpen(next);
    onToggle?.(next);
  };

  return (
    <div className={`nui-accordion ${className}`.trim()}>
      <button
        type="button"
        className="nui-accordion-btn"
        aria-expanded={isOpen ? "true" : "false"}
        aria-controls={panelId}
        onClick={handleToggle}
      >
        <span className="nui-accordion-title">{title}</span>
        {summary != null && summary !== "" && (
          <span className="nui-accordion-meta">{summary}</span>
        )}
        <span className="nui-accordion-chevron" aria-hidden="true">
          {isOpen ? "\u25BC" : "\u25B6"}
        </span>
      </button>
      <div id={panelId} className="nui-accordion-panel" hidden={!isOpen}>
        {children}
      </div>
    </div>
  );
}

export type NuiSkeletonVariant = "lines" | "card" | "circle";

export function NuiSkeleton({
  variant = "lines",
  lines = 3,
  width,
  height,
  animated = true,
  label,
  className = "",
}: {
  variant?: NuiSkeletonVariant;
  lines?: number;
  width?: number | string;
  height?: number | string;
  animated?: boolean;
  label?: string;
  className?: string;
}) {
  const animCls = animated ? "nui-skeleton-animated" : "";
  const resolvedLabel = label != null && label !== "" ? label : undefined;

  if (variant === "circle") {
    return (
      <span
        className={`nui-skeleton nui-skeleton-circle ${animCls} ${className}`.trim()}
        aria-busy="true"
        role={resolvedLabel ? "status" : undefined}
        aria-label={resolvedLabel}
        aria-hidden={resolvedLabel ? undefined : "true"}
        style={{
          ...(width !== undefined ? { width } : {}),
          ...(height !== undefined ? { height } : {}),
        }}
      />
    );
  }

  const count = Number.isFinite(lines) && lines >= 1 ? Math.min(12, Math.floor(lines)) : 3;
  const wrapCls = [
    variant === "card" ? "nui-skeleton-card" : "",
    "nui-skeleton-group",
    className,
  ]
    .filter(Boolean)
    .join(" ");

  return (
    <div
      className={wrapCls}
      aria-busy="true"
      role={resolvedLabel ? "status" : undefined}
      aria-label={resolvedLabel}
      aria-hidden={resolvedLabel ? undefined : "true"}
    >
      {Array.from({ length: count }, (_, idx) => {
        const lineWidth =
          width !== undefined ? width : count > 1 && idx === count - 1 ? "65%" : undefined;
        return (
          <div
            key={idx}
            className={`nui-skeleton nui-skeleton-line ${animCls}`.trim()}
            style={{
              ...(lineWidth !== undefined ? { width: lineWidth } : {}),
              ...(height !== undefined ? { height } : {}),
            }}
          />
        );
      })}
    </div>
  );
}

export interface NuiBreadcrumbItem {
  id?: string;
  label: React.ReactNode;
  href?: string;
  current?: boolean;
  onClick?: () => void;
}

function isSafeBreadcrumbHref(href?: string): boolean {
  if (typeof href !== "string") return false;
  const trimmed = href.trim();
  if (trimmed === "") return false;
  return /^(\/(?!\/)|#|https?:\/\/)/i.test(trimmed);
}

export function NuiBreadcrumbs({
  items,
  separator = "/",
  ariaLabel = "Breadcrumb",
  className = "",
}: {
  items: NuiBreadcrumbItem[];
  separator?: string;
  ariaLabel?: string;
  className?: string;
}) {
  return (
    <nav className={`nui-breadcrumbs ${className}`.trim()} aria-label={ariaLabel}>
      <ol className="nui-breadcrumbs-list">
        {items.map((item, idx) => {
          const isCurrent =
            item.current === true || (item.current !== false && idx === items.length - 1);
          const safeHref = !isCurrent && isSafeBreadcrumbHref(item.href) ? item.href!.trim() : undefined;
          return (
            <li key={item.id ?? `${idx}`} className="nui-breadcrumbs-item">
              {idx > 0 && (
                <span className="nui-breadcrumbs-sep" aria-hidden="true">
                  {separator}
                </span>
              )}
              {isCurrent ? (
                <span className="nui-breadcrumbs-current" aria-current="page">
                  {item.label}
                </span>
              ) : item.onClick ? (
                <button type="button" className="nui-breadcrumbs-link" onClick={item.onClick}>
                  {item.label}
                </button>
              ) : safeHref ? (
                <a className="nui-breadcrumbs-link" href={safeHref}>
                  {item.label}
                </a>
              ) : (
                <span className="nui-breadcrumbs-link">{item.label}</span>
              )}
            </li>
          );
        })}
      </ol>
    </nav>
  );
}

export type NuiStepState = "pending" | "active" | "done";

export interface NuiStepperItem {
  id?: string;
  label: React.ReactNode;
  state?: NuiStepState;
}

function normalizeStepState(state?: string): NuiStepState {
  if (state === "done" || state === "active" || state === "pending") {
    return state;
  }
  return "pending";
}

export function NuiStepper({
  items,
  activeIndex,
  ariaLabel = "Progress",
  className = "",
}: {
  items: NuiStepperItem[];
  activeIndex?: number;
  ariaLabel?: string;
  className?: string;
}) {
  const safeItems = Array.isArray(items) ? items : [];
  const hasActiveIdx = typeof activeIndex === "number" && Number.isFinite(activeIndex);
  const resolvedActiveIdx = hasActiveIdx ? Math.floor(activeIndex) : -1;

  const resolvedStates: NuiStepState[] = safeItems.map((item, idx) => {
    if (item && item.state !== undefined) {
      return normalizeStepState(item.state);
    }
    if (hasActiveIdx) {
      if (idx < resolvedActiveIdx) return "done";
      if (idx === resolvedActiveIdx) return "active";
      return "pending";
    }
    return "pending";
  });

  return (
    <ol
      className={`nui-stepper ${className}`.trim()}
      aria-label={ariaLabel !== "" ? ariaLabel : "Progress"}
    >
      {safeItems.map((item, idx) => {
        const st = resolvedStates[idx];
        const prevDone = idx > 0 && resolvedStates[idx - 1] === "done";
        return (
          <React.Fragment key={item?.id ?? `${idx}`}>
            {idx > 0 && (
              <li
                className={
                  prevDone
                    ? "nui-stepper-connector nui-stepper-connector-done"
                    : "nui-stepper-connector"
                }
                aria-hidden="true"
              />
            )}
            <li
              className={`nui-stepper-item nui-stepper-${st}`}
              aria-current={st === "active" ? "step" : undefined}
            >
              <span className="nui-stepper-dot" aria-hidden="true">
                {st === "done" ? "\u2713" : idx + 1}
              </span>
              <span className="nui-stepper-label">{item?.label ?? ""}</span>
            </li>
          </React.Fragment>
        );
      })}
    </ol>
  );
}

export type NuiSpinnerSize = "sm" | "md" | "lg";

function normalizeSpinnerSize(size?: string): NuiSpinnerSize {
  if (size === "sm" || size === "md" || size === "lg") {
    return size;
  }
  return "md";
}

export function NuiSpinner({
  label,
  size = "md",
  paused = false,
  ariaLabel,
  className = "",
}: {
  label?: React.ReactNode;
  size?: NuiSpinnerSize;
  paused?: boolean;
  ariaLabel?: string;
  className?: string;
}) {
  const sz = normalizeSpinnerSize(size);
  const hasLabel = label !== undefined && label !== null && label !== "";
  const resolvedAriaLabel =
    typeof ariaLabel === "string" && ariaLabel !== ""
      ? ariaLabel
      : hasLabel
        ? undefined
        : "Loading";

  return (
    <span
      className={`nui-spinner nui-spinner-${sz}${paused ? " nui-spinner-paused" : ""}${className ? ` ${className}` : ""}`}
      role="status"
      aria-live="polite"
      aria-label={resolvedAriaLabel}
    >
      <span className="nui-spinner-ring" aria-hidden="true" />
      {hasLabel && <span className="nui-spinner-label">{label}</span>}
    </span>
  );
}

export type NuiTooltipPlacement = "top" | "bottom" | "left" | "right";

function normalizeTooltipPlacement(placement?: string): NuiTooltipPlacement {
  if (placement === "top" || placement === "bottom" || placement === "left" || placement === "right") {
    return placement;
  }
  return "top";
}

export function NuiTooltip({
  content,
  children,
  placement = "top",
  className = "",
}: {
  content: React.ReactNode;
  children?: React.ReactNode;
  placement?: NuiTooltipPlacement;
  className?: string;
}) {
  const tooltipId = React.useId();
  const pos = normalizeTooltipPlacement(placement);
  const hasContent = content !== undefined && content !== null && content !== "";
  const describedBy = hasContent ? tooltipId : undefined;

  return (
    <span className={`nui-tooltip nui-tooltip-${pos}${className ? ` ${className}` : ""}`}>
      {children !== undefined ? (
        <span className="nui-tooltip-trigger" tabIndex={0} aria-describedby={describedBy}>
          {children}
        </span>
      ) : (
        <button type="button" className="nui-tooltip-trigger" aria-describedby={describedBy}>
          ?
        </button>
      )}
      {hasContent && (
        <span id={tooltipId} className="nui-tooltip-bubble" role="tooltip">
          {content}
        </span>
      )}
    </span>
  );
}

export type NuiKbdSize = "sm" | "md";

function normalizeKbdSize(size?: string): NuiKbdSize {
  return size === "sm" ? "sm" : "md";
}

export function NuiKbd({
  keys,
  size = "md",
  separator = "+",
  className = "",
}: {
  keys: string | string[];
  size?: NuiKbdSize;
  separator?: string;
  className?: string;
}) {
  const sz = normalizeKbdSize(size);
  const kbdCls = sz === "sm" ? "nui-kbd nui-kbd-sm" : "nui-kbd";
  if (!Array.isArray(keys)) {
    return (
      <kbd className={`${kbdCls}${className ? ` ${className}` : ""}`}>
        {keys ?? ""}
      </kbd>
    );
  }
  const list = keys.filter((k) => typeof k === "string" && k !== "");
  const sep = typeof separator === "string" && separator !== "" ? separator : "+";

  return (
    <span className={`nui-kbd-group${className ? ` ${className}` : ""}`}>
      {list.map((k, idx) => (
        <React.Fragment key={`${k}-${idx}`}>
          {idx > 0 && (
            <span className="nui-kbd-sep" aria-hidden="true">
              {sep}
            </span>
          )}
          <kbd className={kbdCls}>{k}</kbd>
        </React.Fragment>
      ))}
    </span>
  );
}

export type NuiCopyButtonSize = "sm" | "md";

function normalizeCopyButtonSize(size?: string): NuiCopyButtonSize {
  return size === "sm" ? "sm" : "md";
}

export function NuiCopyButton({
  text,
  label = "Copy",
  copiedLabel = "Copied!",
  size = "md",
  disabled = false,
  timeoutMs = 1500,
  ariaLabel,
  className = "",
  onCopy,
}: {
  text: string;
  label?: string;
  copiedLabel?: string;
  size?: NuiCopyButtonSize;
  disabled?: boolean;
  timeoutMs?: number;
  ariaLabel?: string;
  className?: string;
  onCopy?: (value: string) => void;
}) {
  const [copied, setCopied] = React.useState(false);
  const copyTimerRef = React.useRef<ReturnType<typeof setTimeout> | null>(null);

  React.useEffect(() => {
    return () => {
      if (copyTimerRef.current !== null) {
        clearTimeout(copyTimerRef.current);
      }
    };
  }, []);

  const sz = normalizeCopyButtonSize(size);
  const ms = Number.isFinite(timeoutMs) && timeoutMs > 0 ? timeoutMs : 1500;
  const cls = [
    "nui-copy-btn",
    sz === "sm" ? "nui-copy-btn-sm" : "",
    copied ? "nui-copy-btn-copied" : "",
    className,
  ]
    .filter(Boolean)
    .join(" ");

  function markCopied() {
    setCopied(true);
    if (copyTimerRef.current !== null) {
      clearTimeout(copyTimerRef.current);
    }
    copyTimerRef.current = setTimeout(() => {
      copyTimerRef.current = null;
      setCopied(false);
    }, ms);
    if (onCopy) onCopy(text);
  }

  function handleClick() {
    if (disabled) return;
    if (typeof navigator !== "undefined" && navigator.clipboard && navigator.clipboard.writeText) {
      navigator.clipboard.writeText(text).then(markCopied, () => {});
      return;
    }
    markCopied();
  }

  return (
    <button
      type="button"
      className={cls}
      disabled={disabled}
      data-copied={copied ? "true" : "false"}
      aria-live="polite"
      aria-label={ariaLabel}
      onClick={handleClick}
    >
      {copied ? copiedLabel : label}
    </button>
  );
}

export function NuiTag({
  label,
  tone = "neutral",
  removable = false,
  onRemove,
  removeLabel,
  className = "",
}: {
  label: string;
  tone?: NuiTone;
  removable?: boolean;
  onRemove?: (label: string) => void;
  removeLabel?: string;
  className?: string;
}) {
  const safeTone: NuiTone =
    tone === "ok" || tone === "warn" || tone === "err" ? tone : "neutral";
  const cls = ["nui-tag", `nui-tag-${safeTone}`, className].filter(Boolean).join(" ");
  const rmAria = removeLabel || `Remove ${label || "tag"}`;

  return (
    <span className={cls}>
      <span className="nui-tag-label">{label}</span>
      {removable && (
        <button
          type="button"
          className="nui-tag-remove"
          aria-label={rmAria}
          onClick={() => {
            if (onRemove) onRemove(label);
          }}
        >
          {"\u00D7"}
        </button>
      )}
    </span>
  );
}

export type NuiAvatarSize = "sm" | "md" | "lg";

function normalizeAvatarSize(size?: NuiAvatarSize): NuiAvatarSize {
  return size === "sm" || size === "lg" ? size : "md";
}

function avatarInitials(label: string): string {
  const parts = label.trim().split(/[\s\-_]+/).filter(Boolean);
  let out = "";
  for (let i = 0; i < parts.length && out.length < 2; i++) {
    out += parts[i].charAt(0).toUpperCase();
  }
  return out || "?";
}

export function NuiAvatar({
  label,
  tone = "neutral",
  size = "md",
  ariaLabel,
  className = "",
}: {
  label: string;
  tone?: NuiTone;
  size?: NuiAvatarSize;
  ariaLabel?: string;
  className?: string;
}) {
  const safeTone: NuiTone =
    tone === "ok" || tone === "warn" || tone === "err" ? tone : "neutral";
  const safeSize = normalizeAvatarSize(size);
  const cls = ["nui-avatar", `nui-avatar-${safeSize}`, `nui-avatar-${safeTone}`, className]
    .filter(Boolean)
    .join(" ");
  return (
    <span className={cls} role="img" aria-label={ariaLabel || label || "Avatar"}>
      <span className="nui-avatar-initials" aria-hidden="true">{avatarInitials(label)}</span>
    </span>
  );
}

export interface NuiTimelineItem {
  id?: string;
  title: string;
  desc?: string;
  meta?: string;
  tone?: NuiTone;
}

export function NuiTimeline({
  items,
  ariaLabel = "Timeline",
  className = "",
}: {
  items: NuiTimelineItem[];
  ariaLabel?: string;
  className?: string;
}) {
  const safeItems = Array.isArray(items) ? items : [];
  const cls = ["nui-timeline", className].filter(Boolean).join(" ");
  return (
    <div className={cls} role="list" aria-label={ariaLabel}>
      {safeItems.map((it, idx) => {
        const safeTone: NuiTone =
          it.tone === "ok" || it.tone === "warn" || it.tone === "err"
            ? it.tone
            : "neutral";
        return (
          <div
            key={it.id ?? `${it.title}-${idx}`}
            className="nui-timeline-item"
            role="listitem"
          >
            <span
              className={`nui-timeline-dot nui-timeline-dot-${safeTone}`}
              aria-hidden="true"
            />
            <div className="nui-timeline-body">
              <div className="nui-timeline-title">{it.title}</div>
              {it.meta ? <div className="nui-timeline-meta">{it.meta}</div> : null}
              {it.desc ? <div className="nui-timeline-desc">{it.desc}</div> : null}
            </div>
          </div>
        );
      })}
    </div>
  );
}

export function NuiCallout({
  title,
  body,
  children,
  tone = "neutral",
  ariaLabel,
  className = "",
}: {
  title?: React.ReactNode;
  body?: React.ReactNode;
  children?: React.ReactNode;
  tone?: NuiTone;
  ariaLabel?: string;
  className?: string;
}) {
  const safeTone: NuiTone =
    tone === "ok" || tone === "warn" || tone === "err" ? tone : "neutral";
  const role = safeTone === "err" ? "alert" : safeTone === "warn" ? "status" : "note";
  const cls = ["nui-callout", `nui-callout-${safeTone}`, className].filter(Boolean).join(" ");
  const content = body ?? children;
  return (
    <div className={cls} role={role} aria-label={ariaLabel}>
      {title != null && title !== "" && <div className="nui-callout-title">{title}</div>}
      {content != null && content !== "" && <div className="nui-callout-body">{content}</div>}
    </div>
  );
}

export interface NuiSegmentedOption {
  value: string;
  label?: React.ReactNode;
  disabled?: boolean;
}

export function NuiSegmented({
  items,
  value,
  activeIndex,
  onChange,
  size = "md",
  disabled = false,
  ariaLabel,
  className = "",
}: {
  items: ReadonlyArray<string | NuiSegmentedOption>;
  value?: string;
  activeIndex?: number;
  onChange?: (index: number, value: string) => void;
  size?: "md" | "sm";
  disabled?: boolean;
  ariaLabel?: string;
  className?: string;
}) {
  const itemRefs = useRef<Array<HTMLButtonElement | null>>([]);
  const safeItems = Array.isArray(items) ? items : [];
  let resolvedActive = 0;
  if (typeof activeIndex === "number" && Number.isFinite(activeIndex)) {
    resolvedActive = Math.floor(activeIndex);
  } else if (value !== undefined) {
    const found = safeItems.findIndex((it) => {
      const v = typeof it === "object" && it !== null ? String(it.value) : String(it ?? "");
      return v === value;
    });
    resolvedActive = found >= 0 ? found : 0;
  }
  if (safeItems.length > 0 && (resolvedActive < 0 || resolvedActive >= safeItems.length)) {
    resolvedActive = 0;
  }
  const cls = ["nui-segmented", size === "sm" ? "nui-segmented-sm" : "", className]
    .filter(Boolean)
    .join(" ");

  const resolvedMeta = safeItems.map((it) => {
    const isObj = typeof it === "object" && it !== null;
    const val = isObj ? String(it.value) : String(it ?? "");
    const label = isObj ? (it.label ?? val) : val;
    const isDisabled = Boolean(disabled || (isObj && it.disabled));
    return { val, label, isDisabled };
  });

  const findEnabledIndex = (startIdx: number, step: number): number => {
    const len = resolvedMeta.length;
    if (len === 0) return -1;
    for (let offset = 1; offset <= len; offset++) {
      const cand = (startIdx + step * offset + len * 2) % len;
      if (!resolvedMeta[cand].isDisabled) {
        return cand;
      }
    }
    return -1;
  };

  const handleKeyDown = (e: React.KeyboardEvent<HTMLButtonElement>, idx: number) => {
    let nextIdx = -1;
    if (e.key === "ArrowRight" || e.key === "ArrowDown") {
      nextIdx = findEnabledIndex(idx, 1);
    } else if (e.key === "ArrowLeft" || e.key === "ArrowUp") {
      nextIdx = findEnabledIndex(idx, -1);
    } else if (e.key === "Home") {
      nextIdx = findEnabledIndex(-1, 1);
    } else if (e.key === "End") {
      nextIdx = findEnabledIndex(resolvedMeta.length, -1);
    } else {
      return;
    }
    e.preventDefault();
    if (nextIdx >= 0 && nextIdx < resolvedMeta.length) {
      itemRefs.current[nextIdx]?.focus();
      onChange?.(nextIdx, resolvedMeta[nextIdx].val);
    }
  };

  return (
    <div className={cls} role="radiogroup" aria-label={ariaLabel}>
      {resolvedMeta.map(({ val, label, isDisabled }, idx) => {
        const isActive = idx === resolvedActive;
        const btnCls = isActive ? "nui-segmented-item nui-segmented-active" : "nui-segmented-item";
        return (
          <button
            key={`${val}-${idx}`}
            ref={(el) => {
              itemRefs.current[idx] = el;
            }}
            type="button"
            role="radio"
            aria-checked={isActive}
            tabIndex={isActive ? 0 : -1}
            disabled={isDisabled}
            className={btnCls}
            onKeyDown={(e) => handleKeyDown(e, idx)}
            onClick={() => {
              if (!isDisabled && onChange) {
                onChange(idx, val);
              }
            }}
          >
            {label}
          </button>
        );
      })}
    </div>
  );
}
