"use client";
import { useSyncExternalStore } from "react";

// Tiny localStorage-backed stores. The app still works if storage is blocked (private mode etc.).
function createStore<T>(key: string, empty: T) {
  let current: T | null = null;
  const listeners = new Set<() => void>();
  const load = (): T => { try { const v = localStorage.getItem(key); return v ? (JSON.parse(v) as T) : empty; } catch { return empty; } };
  const subscribe = (fn: () => void) => {
    listeners.add(fn);
    const onStorage = (e: StorageEvent) => { if (e.key === key) { current = load(); fn(); } };
    window.addEventListener("storage", onStorage);
    return () => { listeners.delete(fn); window.removeEventListener("storage", onStorage); };
  };
  const get = () => (current ??= load());
  const set = (next: T) => {
    current = next;
    try { localStorage.setItem(key, JSON.stringify(next)); } catch {}
    listeners.forEach((l) => l());
  };
  const use = () => useSyncExternalStore(subscribe, get, () => empty);
  return { get, set, use };
}

// Completed topics: list of topic ids
const doneStore = createStore<string[]>("sd-done", []);
export function useDone(): ReadonlySet<string> {
  const list = doneStore.use();
  return useMemoSet(list);
}
export function toggleDone(id: string) {
  const s = new Set(doneStore.get());
  s.has(id) ? s.delete(id) : s.add(id);
  doneStore.set([...s]);
}

// Checklist items per topic: { [topicId]: checked indexes }
const taskStore = createStore<Record<string, number[]>>("sd-tasks", {});
export const useTasks = taskStore.use;
export function setTask(topicId: string, index: number, checked: boolean) {
  const all = { ...taskStore.get() };
  const s = new Set(all[topicId] ?? []);
  checked ? s.add(index) : s.delete(index);
  all[topicId] = [...s];
  taskStore.set(all);
}
export const getTasks = (topicId: string) => taskStore.get()[topicId] ?? [];

// Cache Set objects per array identity so useSyncExternalStore consumers get stable values
const setCache = new WeakMap<string[], ReadonlySet<string>>();
function useMemoSet(list: string[]) {
  let s = setCache.get(list);
  if (!s) { s = new Set(list); setCache.set(list, s); }
  return s;
}
