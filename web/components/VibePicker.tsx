"use client";
import { useEffect, useRef, useState } from "react";

const VIBES = [
  { id: "spectrum", name: "Spectrum", note: "pitch black, colour per area" },
  { id: "colorful", name: "Colorful Life", note: "tinted cards, aurora glow" },
  { id: "minimal", name: "Minimal", note: "quiet grey, no gradients" },
  { id: "midnight", name: "Midnight", note: "blackest, borders only" },
  { id: "classic", name: "Klyro Classic", note: "one teal accent" },
];

// Initial values are applied before paint by the inline script in app/layout.tsx.
export default function VibePicker() {
  const [open, setOpen] = useState(false);
  const [vibe, setVibe] = useState("spectrum");
  const [theme, setTheme] = useState("dark");
  const ref = useRef<HTMLDivElement>(null);

  useEffect(() => {
    setVibe(document.documentElement.dataset.vibe ?? "spectrum");
    setTheme(document.documentElement.dataset.theme ?? "dark");
    const close = (e: MouseEvent) => { if (!ref.current?.contains(e.target as Node)) setOpen(false); };
    document.addEventListener("mousedown", close);
    return () => document.removeEventListener("mousedown", close);
  }, []);

  const apply = (key: "vibe" | "theme", value: string) => {
    document.documentElement.dataset[key] = value;
    try { localStorage.setItem(`sd-${key}`, value); } catch {}
    key === "vibe" ? setVibe(value) : setTheme(value);
  };

  return (
    <div className="vibe" ref={ref}>
      <button className="icon-btn always" aria-label="Theme and vibe" aria-expanded={open} onClick={() => setOpen((o) => !o)}>◐</button>
      {open && (
        <div className="vibe-menu" role="menu">
          <div className="vibe-mode">
            {["dark", "light"].map((m) => (
              <button key={m} role="menuitemradio" aria-checked={theme === m} className={theme === m ? "on" : ""} onClick={() => apply("theme", m)}>
                {m === "dark" ? "● Dark" : "○ Light"}
              </button>
            ))}
          </div>
          {VIBES.map((v) => (
            <button key={v.id} role="menuitemradio" aria-checked={vibe === v.id} className={`vibe-item ${vibe === v.id ? "on" : ""}`} onClick={() => apply("vibe", v.id)}>
              <span className={`swatch sw-${v.id}`} aria-hidden="true" />
              <span><b>{v.name}</b><small>{v.note}</small></span>
            </button>
          ))}
        </div>
      )}
    </div>
  );
}
