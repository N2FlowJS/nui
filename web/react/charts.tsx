import React, { useEffect, useRef, useState } from "react";

export interface NuiBarItem {
  label: string;
  value: number;
  sub?: string;
  tone?: "primary" | "ok" | "err" | "warn";
}

export function NuiBarChart({
  title,
  items,
  maxItems = 8,
  valueSuffix = "",
  className = "",
}: {
  title?: React.ReactNode;
  items: NuiBarItem[];
  maxItems?: number;
  valueSuffix?: string;
  className?: string;
}) {
  const slice = items.slice(0, maxItems);
  const maxVal = Math.max(1, ...slice.map((i) => (Number.isFinite(i.value) ? i.value : 0)));

  return (
    <div className={`nui-card nui-chart-card ${className}`.trim()}>
      {title && <h3 className="nui-card-title nui-chart-title">{title}</h3>}
      {slice.length === 0 ? (
        <div className="nui-text-muted nui-chart-empty">Chưa có dữ liệu.</div>
      ) : (
        <div className="nui-bar-list">
          {slice.map((item, idx) => {
            const val = Number.isFinite(item.value) ? item.value : 0;
            const pct = Math.max(0, Math.min(100, (val / maxVal) * 100));
            const toneClass =
              item.tone === "ok"
                ? "nui-bar-ok"
                : item.tone === "err"
                  ? "nui-bar-err"
                  : item.tone === "warn"
                    ? "nui-bar-warn"
                    : "nui-bar-primary";
            return (
              <div key={`${item.label}-${idx}`} className="nui-bar-row">
                <div className="nui-bar-meta">
                  <span className="nui-bar-label">{item.label}</span>
                  <span className="nui-bar-val">
                    {val.toLocaleString("vi-VN")}
                    {valueSuffix}
                    {item.sub ? <span className="nui-text-muted"> · {item.sub}</span> : null}
                  </span>
                </div>
                <div className="nui-bar-track">
                  <div className={`nui-bar-fill ${toneClass}`} style={{ width: `${pct}%` }} />
                </div>
              </div>
            );
          })}
        </div>
      )}
    </div>
  );
}

export interface NuiDonutSegment {
  label: string;
  value: number;
  color?: string;
}

const DEFAULT_DONUT_COLORS = ["#0369a1", "#10b981", "#f59e0b", "#dc2626", "#8b5cf6", "#64748b"];

export function NuiDonutChart({
  title,
  segments,
  centerValue,
  centerLabel,
  size = 132,
  className = "",
}: {
  title?: React.ReactNode;
  segments: NuiDonutSegment[];
  centerValue?: string | number;
  centerLabel?: string;
  size?: number;
  className?: string;
}) {
  const safe = segments.filter((s) => Number.isFinite(s.value) && s.value > 0);
  const total = safe.reduce((acc, s) => acc + s.value, 0);
  const stroke = 16;
  const radius = (size - stroke) / 2;
  const circ = 2 * Math.PI * radius;
  let offset = 0;

  return (
    <div className={`nui-card nui-chart-card ${className}`.trim()}>
      {title && <h3 className="nui-card-title nui-chart-title">{title}</h3>}
      <div className="nui-donut-wrap">
        <div className="nui-donut-svg-box" style={{ width: size, height: size }}>
          <svg
            width={size}
            height={size}
            viewBox={`0 0 ${size} ${size}`}
            role="img"
            aria-label={typeof title === "string" ? title : "Donut chart"}
          >
            <circle
              cx={size / 2}
              cy={size / 2}
              r={radius}
              fill="none"
              stroke="var(--nui-border)"
              strokeWidth={stroke}
            />
            {total > 0 &&
              safe.map((seg, i) => {
                const len = (seg.value / total) * circ;
                const dash = `${len} ${circ - len}`;
                const dashOffset = -offset;
                offset += len;
                return (
                  <circle
                    key={`${seg.label}-${i}`}
                    cx={size / 2}
                    cy={size / 2}
                    r={radius}
                    fill="none"
                    stroke={seg.color ?? DEFAULT_DONUT_COLORS[i % DEFAULT_DONUT_COLORS.length]}
                    strokeWidth={stroke}
                    strokeDasharray={dash}
                    strokeDashoffset={dashOffset}
                    transform={`rotate(-90 ${size / 2} ${size / 2})`}
                  />
                );
              })}
          </svg>
          {(centerValue !== undefined || centerLabel) && (
            <div className="nui-donut-center">
              {centerValue !== undefined && <div className="nui-donut-val">{String(centerValue)}</div>}
              {centerLabel && <div className="nui-donut-lbl nui-text-muted">{centerLabel}</div>}
            </div>
          )}
        </div>
        <div className="nui-donut-legend">
          {segments.map((seg, i) => {
            const pct = total > 0 ? Math.round((seg.value / total) * 100) : 0;
            return (
              <div key={`${seg.label}-${i}`} className="nui-donut-item">
                <span
                  className="nui-donut-dot"
                  style={{ background: seg.color ?? DEFAULT_DONUT_COLORS[i % DEFAULT_DONUT_COLORS.length] }}
                />
                <span className="nui-donut-name">{seg.label}</span>
                <span className="nui-donut-num">
                  {seg.value.toLocaleString("vi-VN")} ({pct}%)
                </span>
              </div>
            );
          })}
        </div>
      </div>
    </div>
  );
}

export function NuiSparkline({
  title,
  values,
  color = "var(--nui-accent-text)",
  unit = "",
  height = 76,
  className = "",
}: {
  title?: React.ReactNode;
  values: number[];
  color?: string;
  unit?: string;
  height?: number;
  className?: string;
}) {
  const w = 280;
  const pts = values.filter((v) => Number.isFinite(v));
  const min = pts.length ? Math.min(...pts) : 0;
  const max = pts.length ? Math.max(...pts) : 1;
  const span = Math.max(1, max - min);
  const latest = pts.length ? pts[pts.length - 1] : 0;

  const coords = pts.map((v, i) => {
    const x = pts.length <= 1 ? w : (i / (pts.length - 1)) * w;
    const y = height - 6 - ((v - min) / span) * (height - 14);
    return `${x.toFixed(1)},${y.toFixed(1)}`;
  });

  const linePath =
    coords.length === 1
      ? `M 0,${coords[0].split(",")[1]} L ${w},${coords[0].split(",")[1]}`
      : coords.length > 1
        ? `M ${coords.join(" L ")}`
        : "";
  const areaPath = linePath ? `${linePath} L ${w},${height} L 0,${height} Z` : "";

  return (
    <div className={`nui-card nui-chart-card ${className}`.trim()}>
      <div className="nui-spark-head">
        {title && <h3 className="nui-card-title">{title}</h3>}
        <span className="nui-spark-latest">
          {latest.toLocaleString("vi-VN")}
          {unit}
        </span>
      </div>
      <svg
        viewBox={`0 0 ${w} ${height}`}
        preserveAspectRatio="none"
        className="nui-spark-svg"
        style={{ height }}
        role="img"
        aria-label={typeof title === "string" ? title : "Sparkline"}
      >
        {areaPath && <path d={areaPath} fill={color} fillOpacity="0.14" />}
        {linePath && <path d={linePath} fill="none" stroke={color} strokeWidth="2.2" />}
      </svg>
      <div className="nui-spark-foot nui-text-muted">
        <span>Min: {min.toLocaleString("vi-VN")}{unit}</span>
        <span>Max: {max.toLocaleString("vi-VN")}{unit}</span>
      </div>
    </div>
  );
}

export function NuiKeyValueGrid({
  data,
  className = "",
}: {
  data: Record<string, unknown>;
  className?: string;
}) {
  const entries = Object.entries(data);
  return (
    <div className={`nui-kv-grid ${className}`.trim()}>
      {entries.map(([k, v]) => {
        const display =
          v === null || v === undefined
            ? "—"
            : typeof v === "boolean"
              ? v ? "TRUE" : "FALSE"
              : typeof v === "object"
                ? JSON.stringify(v)
                : String(v);
        return (
          <div key={k} className="nui-kv-item">
            <div className="nui-kv-key nui-text-muted">{k}</div>
            <div className="nui-kv-val">{display}</div>
          </div>
        );
      })}
    </div>
  );
}

export function NuiJsonTable({ rows }: { rows: Record<string, unknown>[] }) {
  if (rows.length === 0) return <div className="nui-text-muted nui-chart-empty">Danh sách trống.</div>;
  const cols = Array.from(new Set(rows.flatMap((r) => Object.keys(r))));
  return (
    <div className="nui-json-table-wrap">
      <table className="nui-json-table">
        <thead>
          <tr>
            {cols.map((c) => (
              <th key={c}>{c}</th>
            ))}
          </tr>
        </thead>
        <tbody>
          {rows.map((row, idx) => (
            <tr key={idx}>
              {cols.map((c) => (
                <td key={c}>
                  <NuiJsonPrimitive value={row[c]} />
                </td>
              ))}
            </tr>
          ))}
        </tbody>
      </table>
    </div>
  );
}

function NuiJsonPrimitive({ value }: { value: unknown }) {
  if (value === null || value === undefined) return <span className="nui-text-muted">—</span>;
  if (typeof value === "boolean") {
    return (
      <span className={value ? "nui-badge-ok" : "nui-badge-err"}>
        {value ? "TRUE" : "FALSE"}
      </span>
    );
  }
  if (typeof value === "number") {
    return <span className="nui-json-num">{value.toLocaleString("vi-VN")}</span>;
  }
  if (typeof value === "object") {
    return <span className="nui-text-muted">{JSON.stringify(value)}</span>;
  }
  return <span className="nui-json-str">{String(value)}</span>;
}

function NuiJsonVisual({ data }: { data: unknown }) {
  if (Array.isArray(data)) {
    const allObjs = data.length > 0 && data.every((x) => x !== null && typeof x === "object" && !Array.isArray(x));
    if (allObjs) return <NuiJsonTable rows={data as Record<string, unknown>[]} />;
    return (
      <div className="nui-json-list">
        {data.map((item, i) => (
          <div key={i} className="nui-kv-item">
            <span className="nui-kv-key nui-text-muted">#{i + 1} </span>
            <NuiJsonPrimitive value={item} />
          </div>
        ))}
      </div>
    );
  }
  if (data !== null && typeof data === "object") {
    const entries = Object.entries(data as Record<string, unknown>);
    const nested = entries.filter(([, v]) => v !== null && typeof v === "object");
    const flat = Object.fromEntries(entries.filter(([, v]) => v === null || typeof v !== "object"));
    return (
      <div className="nui-json-visual">
        {Object.keys(flat).length > 0 && <NuiKeyValueGrid data={flat} />}
        {nested.map(([k, v]) => (
          <details key={k} open className="nui-json-nested">
            <summary className="nui-json-nested-sum">
              <span>{k}</span>
              <span className="nui-text-muted">
                {Array.isArray(v) ? `${v.length} mục` : `${Object.keys(v as object).length} trường`}
              </span>
            </summary>
            <div className="nui-json-nested-body">
              <NuiJsonVisual data={v} />
            </div>
          </details>
        ))}
      </div>
    );
  }
  return <NuiJsonPrimitive value={data} />;
}

const IcoCopy = () => (
  <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round" aria-hidden="true">
    <rect x="9" y="9" width="13" height="13" rx="2" /><path d="M5 15H4a2 2 0 0 1-2-2V4a2 2 0 0 1 2-2h9a2 2 0 0 1 2 2v1" />
  </svg>
);
const IcoCheck = () => (
  <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2.4" strokeLinecap="round" strokeLinejoin="round" aria-hidden="true">
    <polyline points="20 6 9 17 4 12" />
  </svg>
);
const IcoCode = () => (
  <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round" aria-hidden="true">
    <polyline points="16 18 22 12 16 6" /><polyline points="8 6 2 12 8 18" />
  </svg>
);
const IcoGrid = () => (
  <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round" aria-hidden="true">
    <rect x="3" y="3" width="7" height="7" /><rect x="14" y="3" width="7" height="7" /><rect x="14" y="14" width="7" height="7" /><rect x="3" y="14" width="7" height="7" />
  </svg>
);

export function NuiJsonViewer({
  title,
  data,
  defaultRaw = false,
  className = "",
}: {
  title?: React.ReactNode;
  data: unknown;
  defaultRaw?: boolean;
  className?: string;
}) {
  const [showRaw, setShowRaw] = useState(defaultRaw);
  const [copied, setCopied] = useState(false);
  const copyTimerRef = useRef<ReturnType<typeof setTimeout> | null>(null);

  useEffect(() => {
    return () => {
      if (copyTimerRef.current !== null) clearTimeout(copyTimerRef.current);
    };
  }, []);

  const markCopied = () => {
    setCopied(true);
    if (copyTimerRef.current !== null) clearTimeout(copyTimerRef.current);
    copyTimerRef.current = setTimeout(() => {
      copyTimerRef.current = null;
      setCopied(false);
    }, 1200);
  };

  const rawText = JSON.stringify(data, null, 2) ?? "null";

  const onCopy = () => {
    try {
      if (typeof navigator === "undefined" || !navigator.clipboard || typeof navigator.clipboard.writeText !== "function") {
        return;
      }
      const res = navigator.clipboard.writeText(rawText);
      if (res && typeof (res as Promise<void>).then === "function") {
        (res as Promise<void>).then(markCopied, () => {
          /* ignore rejected clipboard permission */
        });
      } else {
        markCopied();
      }
    } catch {
      /* ignore clipboard error on insecure origin */
    }
  };

  return (
    <div className={`nui-card ${className}`.trim()}>
      <div className="nui-card-head">
        {title && <h3 className="nui-card-title">{title}</h3>}
        <div className="nui-card-actions">
          <button
            type="button"
            className="nui-btn"
            onClick={onCopy}
            title={copied ? "Đã sao chép JSON" : "Sao chép JSON"}
            aria-label={copied ? "Đã sao chép JSON" : "Sao chép JSON"}
          >
            {copied ? <IcoCheck /> : <IcoCopy />}
          </button>
          <button
            type="button"
            className="nui-btn"
            onClick={() => setShowRaw((prev) => !prev)}
            title={showRaw ? "Xem trực quan" : "Xem JSON thô"}
            aria-label={showRaw ? "Xem trực quan" : "Xem JSON thô"}
          >
            {showRaw ? <IcoGrid /> : <IcoCode />}
          </button>
        </div>
      </div>
      {showRaw ? (
        <pre className="nui-json-pre">{rawText}</pre>
      ) : (
        <NuiJsonVisual data={data} />
      )}
    </div>
  );
}
