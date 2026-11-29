"use client";
import Link from "next/link";
import { useState } from "react";
import type { TopicMeta } from "@/lib/content";
import { toggleDone, useDone, useTasks } from "@/lib/store";

export function DoneButton({ id }: { id: string }) {
  const done = useDone().has(id);
  return (
    <button className={`btn ${done ? "is-done" : ""}`} onClick={() => toggleDone(id)} aria-pressed={done}>
      {done ? "✓ Completed" : "Mark as completed"}
    </button>
  );
}

export function DoneCount({ ids }: { ids?: string[] }) {
  const done = useDone();
  return <>{ids ? ids.filter((i) => done.has(i)).length : done.size}</>;
}

export function DoneBadge({ id }: { id: string }) {
  return useDone().has(id) ? <span className="ok">✓ done</span> : null;
}

export function TaskMeter({ id, total }: { id: string; total: number }) {
  const n = (useTasks()[id] ?? []).length;
  if (!total) return null;
  const pct = Math.round((n / total) * 100);
  return (
    <div className="meter" title={`${n} of ${total} milestones`}>
      <div className="meter-bar"><span style={{ width: `${pct}%` }} /></div>
      <small>{n}/{total} milestones</small>
    </div>
  );
}

export function ContinueButton({ topics }: { topics: Pick<TopicMeta, "id" | "title" | "href">[] }) {
  const done = useDone();
  const next = topics.find((t) => !done.has(t.id)) ?? topics[0];
  return <Link className="btn primary" href={next.href}>{done.size ? "Continue" : "Start"}: {next.title} →</Link>;
}

export function CopyButton({ text }: { text: string }) {
  const [copied, setCopied] = useState(false);
  return (
    <button className="copy" onClick={() => navigator.clipboard?.writeText(text).then(() => { setCopied(true); setTimeout(() => setCopied(false), 1200); })}>
      {copied ? "copied" : "copy"}
    </button>
  );
}
