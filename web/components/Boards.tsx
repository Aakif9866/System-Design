"use client";
import Link from "next/link";
import { useMemo, useState } from "react";
import type { TopicMeta } from "@/lib/content";
import { useDone, useTasks } from "@/lib/store";
import { TaskMeter } from "./ProgressBits";

function Bar({ label, value, total, href }: { label: string; value: number; total: number; href?: string }) {
  const pct = total ? Math.round((value / total) * 100) : 0;
  const name = href ? <Link href={href}>{label}</Link> : label;
  return (
    <div className="bar-row">
      <span className="bar-label">{name}</span>
      <div className="meter-bar" role="img" aria-label={`${label}: ${value} of ${total}`}><span style={{ width: `${pct}%` }} /></div>
      <span className="bar-value">{value}/{total}</span>
    </div>
  );
}

export function WeekProgress({ ids }: { ids: string[] }) {
  const done = useDone();
  if (!ids.length) return null;
  const n = ids.filter((i) => done.has(i)).length;
  return <span className={`week-progress ${n === ids.length ? "complete" : ""}`}>{n === ids.length ? "✓ " : ""}{n}/{ids.length} topics</span>;
}

export function Dashboard({ tracks, projects }: {
  tracks: { id: string; name: string; tone: string; groups: { name: string; ids: string[] }[] }[];
  projects: { id: string; title: string; href: string; tone: string; total: number }[];
}) {
  const done = useDone();
  const tasks = useTasks();
  const count = (ids: string[]) => ids.filter((i) => done.has(i)).length;
  const allIds = tracks.flatMap((t) => t.groups.flatMap((g) => g.ids));
  const started = projects.filter((p) => (tasks[p.id] ?? []).length > 0);

  return (
    <>
      <div className="stats">
        <div className="card stat" data-tone="behavioral"><span className="chip">✓</span><div><b>{count(allIds)}</b><span>of {allIds.length} topics</span></div></div>
        <div className="card stat" data-tone="project"><span className="chip">⚒</span><div><b>{started.length}</b><span>projects started</span></div></div>
        <div className="card stat" data-tone="creational"><span className="chip">☑</span><div><b>{Object.values(tasks).reduce((a, l) => a + l.length, 0)}</b><span>milestones ticked</span></div></div>
        <div className="card stat" data-tone="hld"><span className="chip">%</span><div><b>{allIds.length ? Math.round((count(allIds) / allIds.length) * 100) : 0}%</b><span>overall</span></div></div>
      </div>
      <div className="grid g2">
        {tracks.map((t) => {
          const ids = t.groups.flatMap((g) => g.ids);
          return (
            <section key={t.id} className="card" data-tone={t.tone}>
              <h2 className="card-h">{t.name} <small>{count(ids)}/{ids.length}</small></h2>
              {t.groups.map((g) => <Bar key={g.name} label={g.name} value={count(g.ids)} total={g.ids.length} />)}
            </section>
          );
        })}
        <section className="card" data-tone="project">
          <h2 className="card-h">Project milestones</h2>
          {(started.length ? started : projects.slice(0, 6)).map((p) => (
            <Bar key={p.id} label={p.title} href={p.href} value={(tasks[p.id] ?? []).length} total={p.total} />
          ))}
          {!started.length && <p className="muted">No milestones ticked yet. Open a project and tick its checklist.</p>}
        </section>
      </div>
    </>
  );
}

export function ProjectsBoard({ projects, trackNames }: { projects: TopicMeta[]; trackNames: Record<string, string> }) {
  const [track, setTrack] = useState("all");
  const [level, setLevel] = useState("all");
  const [q, setQ] = useState("");
  const levels = [...new Set(projects.map((p) => p.difficulty).filter(Boolean))] as string[];
  const shown = useMemo(() => projects.filter((p) =>
    (track === "all" || p.track === track) && (level === "all" || p.difficulty === level) &&
    (!q || `${p.title} ${p.tagline} ${p.stack}`.toLowerCase().includes(q.toLowerCase()))), [projects, track, level, q]);

  return (
    <>
      <div className="filters" role="group" aria-label="Filter projects">
        <div className="seg">
          {["all", ...new Set(projects.map((p) => p.track))].map((t) => (
            <button key={t} aria-pressed={track === t} className={track === t ? "on" : ""} onClick={() => setTrack(t)}>{t === "all" ? "All tracks" : trackNames[t]}</button>
          ))}
        </div>
        <div className="seg">
          {["all", ...levels].map((l) => (
            <button key={l} aria-pressed={level === l} className={level === l ? "on" : ""} onClick={() => setLevel(l)}>{l === "all" ? "Any level" : l}</button>
          ))}
        </div>
        <input className="filter-input" type="search" placeholder="Filter by name or stack…" value={q} onChange={(e) => setQ(e.target.value)} aria-label="Filter by name or stack" />
      </div>
      <div className="grid g3">
        {shown.map((p, i) => (
          <Link key={p.id} href={p.href} className="card tile reveal" data-tone={p.tone} style={{ ["--i" as string]: Math.min(i, 12) }}>
            <div className="row"><span className="chip">{trackNames[p.track]}</span><h3>{p.title}</h3></div>
            <p>{p.tagline}</p>
            <TaskMeter id={p.id} total={p.tasks} />
            <div className="meta"><span>{[p.difficulty, p.stack].filter(Boolean).join(" · ")}</span></div>
          </Link>
        ))}
      </div>
      {!shown.length && <p className="empty">No projects match these filters.</p>}
    </>
  );
}
