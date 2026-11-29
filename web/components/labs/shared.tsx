"use client";
import { useEffect, useRef, type ReactNode } from "react";

export const PALETTE = ["var(--tone-concept)", "var(--tone-project)", "var(--tone-creational)", "var(--tone-structural)", "var(--tone-behavioral)", "var(--tone-hld)"];

export function fnv(s: string) {                       // FNV-1a 32-bit: tiny, deterministic hash
  let h = 0x811c9dc5;
  for (let i = 0; i < s.length; i++) { h ^= s.charCodeAt(i); h = Math.imul(h, 0x01000193); }
  return h >>> 0;
}

export function useInterval(fn: () => void, ms: number | null) {
  const ref = useRef(fn);
  ref.current = fn;
  useEffect(() => {
    if (ms === null) return;
    const id = setInterval(() => ref.current(), ms);
    return () => clearInterval(id);
  }, [ms]);
}

export function Lab({ title, controls, children, note }: { title: string; controls?: ReactNode; children: ReactNode; note?: ReactNode }) {
  return (
    <div className="viz" role="group" aria-label={`Interactive lab: ${title}`}>
      <div className="viz-head"><b>▶ {title}</b>{controls && <div className="viz-controls">{controls}</div>}</div>
      {children}
      {note && <p className="viz-note">{note}</p>}
    </div>
  );
}

export function Btn({ on, onClick, children, label }: { on?: boolean; onClick: () => void; children: ReactNode; label?: string }) {
  return <button className={`viz-btn ${on ? "on" : ""}`} onClick={onClick} aria-pressed={on} aria-label={label}>{children}</button>;
}
