"use client";
import Link from "next/link";
import { usePathname } from "next/navigation";
import { useEffect, useState } from "react";
import type { TopicMeta, Track } from "@/lib/content";
import { useDone } from "@/lib/store";

export type TrackTab = { id: Track; short: string; name: string; tone: string; groups: string[] };

export default function Sidebar({ topics, tracks }: { topics: TopicMeta[]; tracks: TrackTab[] }) {
  const pathname = usePathname();
  const done = useDone();
  const fromPath = tracks.find((t) => pathname.startsWith(`/${t.id}/`))?.id ?? "lld";
  const [track, setTrack] = useState<Track>(fromPath);
  const [closed, setClosed] = useState<Set<string>>(new Set());

  useEffect(() => setTrack(fromPath), [fromPath]);
  useEffect(() => { document.querySelector(".nav-item.active")?.scrollIntoView({ block: "nearest" }); }, [pathname]);

  const info = tracks.find((t) => t.id === track)!;
  const list = topics.filter((t) => t.track === track);
  const toggle = (k: string) => setClosed((s) => { const n = new Set(s); n.has(k) ? n.delete(k) : n.add(k); return n; });

  return (
    <nav aria-label={`${info.name} topics`}>
      <div className="track-tabs" role="tablist" aria-label="Tracks">
        {tracks.map((t) => (
          <button key={t.id} role="tab" aria-selected={t.id === track} data-tone={t.tone} className="track-tab" onClick={() => setTrack(t.id)} title={t.name}>
            {t.short}
          </button>
        ))}
      </div>
      <Link href={`/${track}/`} className="nav-track" data-tone={info.tone}>{info.name} →</Link>
      {info.groups.map((g) => {
        const items = list.filter((t) => t.group === g);
        if (!items.length) return null;
        const key = track + g;
        const isClosed = closed.has(key);
        return (
          <div key={key} className={`nav-group ${isClosed ? "closed" : ""}`} data-tone={items[0].tone}>
            <button className="nav-head" onClick={() => toggle(key)} aria-expanded={!isClosed}>
              <span>{g}</span>
              <span className="count">{items.filter((t) => done.has(t.id)).length}/{items.length}</span>
              <span className="chev" aria-hidden="true">▾</span>
            </button>
            <ul className="nav-list">
              {items.map((t) => (
                <li key={t.id}>
                  <Link href={t.href} aria-current={pathname === t.href ? "page" : undefined}
                    className={`nav-item ${pathname === t.href ? "active" : ""} ${done.has(t.id) ? "done" : ""}`}>
                    <span className="n">{String(t.num).padStart(2, "0")}</span>
                    <span className="t">{t.title}</span>
                    <span className="d" aria-label={done.has(t.id) ? "completed" : "not completed"} />
                  </Link>
                </li>
              ))}
            </ul>
          </div>
        );
      })}
    </nav>
  );
}
