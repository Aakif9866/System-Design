"use client";
import { useRouter } from "next/navigation";
import { useEffect, useState } from "react";
import { createPortal } from "react-dom";
import { setTask, useTasks } from "@/lib/store";
import { LABS } from "./labs";

// Sticky table of contents with scrollspy
export function Toc({ items }: { items: { id: string; text: string }[] }) {
  const [active, setActive] = useState(items[0]?.id);
  useEffect(() => {
    const els = items.map((i) => document.getElementById(i.id)).filter(Boolean) as HTMLElement[];
    const io = new IntersectionObserver(
      (entries) => { for (const e of entries) if (e.isIntersecting) setActive(e.target.id); },
      { rootMargin: "-80px 0px -70% 0px" },
    );
    els.forEach((el) => io.observe(el));
    return () => io.disconnect();
  }, [items]);
  if (items.length < 3) return null;
  return (
    <nav className="toc" aria-label="On this page">
      <p>On this page</p>
      <ul>{items.map((i) => <li key={i.id}><a href={`#${i.id}`} className={active === i.id ? "on" : ""}>{i.text.replace(/`/g, "")}</a></li>)}</ul>
    </nav>
  );
}

export function ReadingProgress() {
  const [p, setP] = useState(0);
  useEffect(() => {
    const on = () => { const h = document.documentElement; setP(h.scrollTop / Math.max(1, h.scrollHeight - h.clientHeight)); };
    on();
    window.addEventListener("scroll", on, { passive: true });
    return () => window.removeEventListener("scroll", on);
  }, []);
  return <div className="read-progress" style={{ transform: `scaleX(${p})` }} aria-hidden="true" />;
}

// ← / → for previous / next topic
export function TopicKeys({ prev, next }: { prev?: string; next?: string }) {
  const router = useRouter();
  useEffect(() => {
    const on = (e: KeyboardEvent) => {
      if (e.metaKey || e.ctrlKey || e.altKey || (e.target as HTMLElement | null)?.closest?.("input, textarea, [contenteditable], .viz")) return;
      if (e.key === "ArrowLeft" && prev) router.push(prev);
      if (e.key === "ArrowRight" && next) router.push(next);
    };
    window.addEventListener("keydown", on);
    return () => window.removeEventListener("keydown", on);
  }, [prev, next, router]);
  return null;
}

// Turns markdown "- [ ]" items into persistent checkboxes, and mounts interactive labs into ```viz``` placeholders.
export function ProseEnhancer({ topicId, containerId }: { topicId: string; containerId: string }) {
  const tasks = useTasks()[topicId];
  const [mounts, setMounts] = useState<{ el: Element; id: string }[]>([]);

  useEffect(() => {
    const root = document.getElementById(containerId);
    if (!root) return;
    root.querySelectorAll<HTMLInputElement>('input[type="checkbox"]').forEach((box, i) => {
      box.disabled = false;
      box.dataset.index = String(i);
      box.setAttribute("aria-label", box.parentElement?.textContent?.trim() ?? `task ${i + 1}`);
      box.onchange = () => setTask(topicId, i, box.checked);
    });
    setMounts([...root.querySelectorAll(".viz-mount")].map((el) => ({ el, id: (el as HTMLElement).dataset.viz ?? "" })));
  }, [topicId, containerId]);

  useEffect(() => {
    const checked = new Set(tasks ?? []);
    document.getElementById(containerId)?.querySelectorAll<HTMLInputElement>('input[type="checkbox"]').forEach((box, i) => {
      box.checked = checked.has(i);
      box.closest("li")?.classList.toggle("task-done", box.checked);
    });
  }, [tasks, containerId]);

  return <>{mounts.map(({ el, id }) => { const Lab = LABS[id]; return createPortal(Lab ? <Lab /> : <p className="empty">Unknown lab “{id}”</p>, el, id); })}</>;
}
