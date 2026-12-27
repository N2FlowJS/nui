import React, { useCallback, useEffect, useState } from "react";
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

export function NuiBadge({
  tone = "ok",
  children,
  className = "",
}: {
  tone?: "ok" | "err" | "neutral";
  children: React.ReactNode;
  className?: string;
}) {
  const toneClass =
    tone === "err"
      ? "nui-badge-err"
      : tone === "neutral"
        ? "nui-badge-neutral"
        : "nui-badge-ok";
  return <span className={`${toneClass} ${className}`.trim()}>{children}</span>;
}

export function NuiButton({
  variant = "secondary",
  type = "button",
  className = "",
  ...props
}: React.ButtonHTMLAttributes<HTMLButtonElement> & {
  variant?: "primary" | "secondary";
}) {
  const cls =
    variant === "primary"
      ? `nui-btn nui-btn-primary ${className}`.trim()
      : `nui-btn ${className}`.trim();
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
