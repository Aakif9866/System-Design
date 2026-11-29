"use client";
import Link from "next/link";
import { usePathname } from "next/navigation";
import { useEffect, useState, ViewTransition, type ReactNode } from "react";
import type { TopicMeta, Track } from "@/lib/content";
import { useDone } from "@/lib/store";
import CommandPalette from "./CommandPalette";
import Sidebar, { type TrackTab } from "./Sidebar";
import VibePicker from "./VibePicker";

const LINKS = [
  { href: "/roadmap/", label: "Roadmap" },
  { href: "/projects/", label: "Projects" },
  { href: "/dashboard/", label: "Dashboard" },
];

export default function Shell({ topics, tracks, children }: { topics: TopicMeta[]; tracks: TrackTab[]; children: ReactNode }) {
  const [open, setOpen] = useState(false);
  const [paletteOpen, setPaletteOpen] = useState(false);
  const pathname = usePathname();
  const done = useDone();
  const pct = topics.length ? Math.round((done.size / topics.length) * 100) : 0;

  useEffect(() => setOpen(false), [pathname]);
  useEffect(() => {
    const onKey = (e: KeyboardEvent) => {
      const typing = (e.target as HTMLElement | null)?.closest?.("input, textarea, [contenteditable]");
      if ((e.key === "k" && (e.metaKey || e.ctrlKey)) || (e.key === "/" && !typing)) { e.preventDefault(); setPaletteOpen(true); }
      if (e.key === "Escape") setOpen(false);
    };
    window.addEventListener("keydown", onKey);
    return () => window.removeEventListener("keydown", onKey);
  }, []);

  return (
    <>
      <a className="skip" href="#main">Skip to content</a>
      <div className="strip" />
      <header className="top">
        <button className="icon-btn menu" aria-label="Open topic list" aria-expanded={open} onClick={() => setOpen(true)}>☰</button>
        <Link href="/" className="brand">
          <span className="brand-mark">SD</span>
          <span className="brand-name">System Design <b>Lab</b></span>
        </Link>
        <nav className="top-links" aria-label="Main">
          {LINKS.map((l) => (
            <Link key={l.href} href={l.href} aria-current={pathname === l.href ? "page" : undefined}>{l.label}</Link>
          ))}
        </nav>
        <button className="search" onClick={() => setPaletteOpen(true)} aria-label="Search all topics">
          <span aria-hidden="true">⌕</span><span className="search-label">Search topics, patterns, labs…</span><kbd>⌘K</kbd>
        </button>
        <VibePicker />
        <div className="prog" title={`${done.size} of ${topics.length} topics completed`}>
          <div className="ring-p" style={{ ["--p" as string]: pct }} />
          <span className="prog-txt">{done.size}/{topics.length}</span>
        </div>
      </header>
      <div className={`shell ${open ? "nav-open" : ""}`}>
        <aside className="side" aria-label="Topics">
          <nav className="side-links" aria-label="Main">{LINKS.map((l) => <Link key={l.href} href={l.href}>{l.label}</Link>)}</nav>
          <Sidebar topics={topics} tracks={tracks} />
        </aside>
        <div className="scrim" onClick={() => setOpen(false)} />
        <main className="main" id="main" tabIndex={-1}>
          <ViewTransition>{children}</ViewTransition>
        </main>
      </div>
      {paletteOpen && <CommandPalette onClose={() => setPaletteOpen(false)} />}
    </>
  );
}
export type { Track };
