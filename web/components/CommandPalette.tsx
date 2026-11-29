"use client";
import { useRouter } from "next/navigation";
import { useEffect, useMemo, useRef, useState } from "react";

type Entry = { id: string; title: string; tagline: string; group: string; track: string; tone: string; href: string; text: string };
let indexPromise: Promise<Entry[]> | null = null;
const loadIndex = () => (indexPromise ??= fetch("/search.json").then((r) => r.json()));

function score(e: Entry, terms: string[]) {
  let s = 0;
  const title = e.title.toLowerCase(), tag = e.tagline.toLowerCase(), group = e.group.toLowerCase(), text = e.text;
  for (const t of terms) {
    const inTitle = title.includes(t), inTag = tag.includes(t), inGroup = group.includes(t), inText = text.includes(t);
    if (!inTitle && !inTag && !inGroup && !inText) return 0;          // every term must match somewhere
    s += (inTitle ? 10 : 0) + (title.startsWith(t) ? 5 : 0) + (inTag ? 4 : 0) + (inGroup ? 2 : 0) + (inText ? 1 + Math.min(4, text.split(t).length - 2) : 0);
  }
  return s;
}

function snippet(text: string, term: string) {
  const i = text.indexOf(term);
  if (i < 0) return "";
  const start = Math.max(0, i - 50);
  return (start ? "…" : "") + text.slice(start, i + 90).replace(/\s+/g, " ") + "…";
}

export default function CommandPalette({ onClose }: { onClose: () => void }) {
  const [entries, setEntries] = useState<Entry[]>([]);
  const [q, setQ] = useState("");
  const [active, setActive] = useState(0);
  const input = useRef<HTMLInputElement>(null);
  const router = useRouter();

  useEffect(() => { loadIndex().then(setEntries); input.current?.focus(); }, []);

  const terms = q.toLowerCase().split(/\s+/).filter(Boolean);
  const results = useMemo(() => {
    if (!terms.length) return [];
    return entries.map((e) => ({ e, s: score(e, terms) })).filter((r) => r.s > 0).sort((a, b) => b.s - a.s).slice(0, 30).map((r) => r.e);
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [q, entries]);

  useEffect(() => setActive(0), [q]);
  useEffect(() => { document.getElementById(`pal-${active}`)?.scrollIntoView({ block: "nearest" }); }, [active]);

  const go = (e: Entry) => { onClose(); router.push(e.href); };
  const onKey = (ev: React.KeyboardEvent) => {
    if (ev.key === "ArrowDown") { ev.preventDefault(); setActive((a) => Math.min(a + 1, results.length - 1)); }
    else if (ev.key === "ArrowUp") { ev.preventDefault(); setActive((a) => Math.max(a - 1, 0)); }
    else if (ev.key === "Enter" && results[active]) go(results[active]);
    else if (ev.key === "Escape") onClose();
    else if (ev.key === "Tab") ev.preventDefault();                   // keep focus trapped in the dialog
  };

  return (
    <div className="palette-backdrop" onMouseDown={onClose}>
      <div className="palette" role="dialog" aria-modal="true" aria-label="Search topics" onMouseDown={(e) => e.stopPropagation()} onKeyDown={onKey}>
        <div className="palette-input">
          <span aria-hidden="true">⌕</span>
          <input ref={input} value={q} onChange={(e) => setQ(e.target.value)} placeholder="Search 250+ topics: “kafka”, “factory”, “kv cache”, “canary”…"
            role="combobox" aria-expanded={results.length > 0} aria-controls="pal-list" aria-activedescendant={results.length ? `pal-${active}` : undefined} />
          <kbd>esc</kbd>
        </div>
        <ul className="palette-list" id="pal-list" role="listbox">
          {results.map((e, i) => (
            <li key={e.id} id={`pal-${i}`} role="option" aria-selected={i === active} data-tone={e.tone}
              className={i === active ? "active" : ""} onMouseEnter={() => setActive(i)} onClick={() => go(e)}>
              <span className="pal-track">{e.track}</span>
              <div>
                <b>{e.title}</b>
                <small>{snippet(e.text, terms[0]) || e.tagline}</small>
              </div>
            </li>
          ))}
          {terms.length > 0 && results.length === 0 && <li className="palette-empty">{entries.length ? "No matches. Try fewer words." : "Loading index…"}</li>}
          {terms.length === 0 && <li className="palette-empty">Type to search titles and full note text. ↑↓ to move, ↵ to open.</li>}
        </ul>
      </div>
    </div>
  );
}
