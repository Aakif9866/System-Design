import fs from "node:fs";
import path from "node:path";

// Content lives next to this app (../lld, ../hld, ../aiSD, ../devopsSD, ../capstone).
// A topic is NN-slug.md (+ optional NN-slug.{cpp,ts,py,yaml,tf}). Files not named NN-*.md are ignored,
// so personal practice files inside those folders never show up.
const ROOT = path.join(process.cwd(), "..");

type TrackInfo = { dir: string; name: string; short: string; tone: string; blurb: string; groupOrder?: string[] };
export const TRACKS = {
  lld: { dir: "lld", name: "Low-Level Design", short: "LLD", tone: "behavioral",
    blurb: "OOP, UML, SOLID, design patterns, C++ essentials, concurrency and machine-coding problems, each with a runnable C++ program.",
    groupOrder: ["Foundations", "C++ Essentials", "Concurrency", "Creational Patterns", "Structural Patterns", "Behavioral Patterns", "Projects", "Machine Coding"] },
  hld: { dir: "hld", name: "High-Level Design", short: "HLD", tone: "hld",
    blurb: "Scaling, data, caching, queues, microservices, security, 30 case studies and 12 hands-on web projects." },
  ai: { dir: "aiSD", name: "AI System Design", short: "AI", tone: "project",
    blurb: "The scope of AI in system design: LLM apps, RAG, serving, agents, evals, safety, classic ML systems and hands-on labs." },
  devops: { dir: "devopsSD", name: "DevOps System Design", short: "OPS", tone: "structural",
    blurb: "Containers, CI/CD, Kubernetes, infrastructure as code, observability, SRE practices and platform case studies." },
  capstone: { dir: "capstone", name: "Capstone: SD Tutor", short: "CAP", tone: "creational",
    blurb: "One full-stack Next.js project that uses every track, planned phase by phase from requirements to launch." },
} satisfies Record<string, TrackInfo>;
export type Track = keyof typeof TRACKS;
export const TRACK_IDS = Object.keys(TRACKS) as Track[];
export const isTrack = (s: string): s is Track => s in TRACKS;

const LANG_BY_EXT: Record<string, string> = { cpp: "cpp", ts: "typescript", py: "python", yaml: "yaml", tf: "hcl" };

export type TopicMeta = {
  id: string; track: Track; num: number; slug: string; href: string;
  title: string; group: string; tone: string; level: string; tagline: string; source?: string;
  kind: string; difficulty?: string; stack?: string;
  codeLang: string;        // "" when the topic has no code file
  tasks: number;           // number of "- [ ]" checklist items (projects / capstone phases)
};
export type Topic = TopicMeta & { md: string; code: string; file: string; codeFile: string };

function parse(full: string, track: Track): Topic | null {
  const m = path.basename(full).match(/^(\d+)-(.+)\.md$/);
  if (!m) return null;
  const raw = fs.readFileSync(full, "utf8");
  const fm = raw.match(/^---\n([\s\S]*?)\n---\n?/);
  if (!fm) throw new Error(`Missing frontmatter: ${full}`);
  const meta: Record<string, string> = {};
  for (const line of fm[1].split("\n")) {
    const i = line.indexOf(":");
    if (i > 0) meta[line.slice(0, i).trim()] = line.slice(i + 1).trim().replace(/^"(.*)"$/, "$1");
  }
  for (const k of ["title", "group", "tone"]) if (!meta[k]) throw new Error(`Missing "${k}" in ${full}`);
  const base = full.slice(0, -3);
  const ext = Object.keys(LANG_BY_EXT).find((e) => fs.existsSync(`${base}.${e}`));
  const md = raw.slice(fm[0].length);
  const slug = `${m[1]}-${m[2]}`;
  return {
    id: `${track}-${slug}`, track, num: Number(m[1]), slug, href: `/${track}/${slug}/`,
    title: meta.title, group: meta.group, tone: meta.tone, level: meta.level ?? "", tagline: meta.tagline ?? "",
    source: meta.source, kind: meta.kind ?? "concept", difficulty: meta.difficulty, stack: meta.stack,
    codeLang: ext ? LANG_BY_EXT[ext] : "",
    tasks: (md.match(/^\s*[-*] \[ \]/gm) ?? []).length,
    md,
    code: ext ? fs.readFileSync(`${base}.${ext}`, "utf8") : "",
    file: path.relative(ROOT, full),
    codeFile: ext ? path.relative(ROOT, `${base}.${ext}`) : "",
  };
}

function walk(dir: string, track: Track, out: Topic[]) {
  if (!fs.existsSync(dir)) return;
  for (const name of fs.readdirSync(dir)) {
    const full = path.join(dir, name);
    if (fs.statSync(full).isDirectory()) walk(full, track, out);
    else { const t = parse(full, track); if (t) out.push(t); }
  }
}

let cache: Topic[] | null = null;
export function allTopics(): Topic[] {
  if (cache) return cache;
  const out: Topic[] = [];
  for (const id of TRACK_IDS) walk(path.join(ROOT, TRACKS[id].dir), id, out);
  out.sort((a, b) => (a.track === b.track ? a.num - b.num : TRACK_IDS.indexOf(a.track) - TRACK_IDS.indexOf(b.track)));
  return (cache = out);
}

export const meta = ({ md, code, file, codeFile, ...m }: Topic): TopicMeta => m; // light version for client components

// Minimal shape for the sidebar/header, which render on every page (keeps every page's payload small)
export type NavTopic = Pick<TopicMeta, "id" | "track" | "num" | "title" | "group" | "tone" | "href">;
export const navMeta = ({ id, track, num, title, group, tone, href }: Topic): NavTopic => ({ id, track, num, title, group, tone, href });

export const topicsOf = (track: Track) => allTopics().filter((t) => t.track === track);

// Groups in order: explicit groupOrder if the track has one, else order of first appearance (by topic number).
export function groupsOf(track: Track): [string, Topic[]][] {
  const map = new Map<string, Topic[]>();
  for (const t of topicsOf(track)) {
    if (!map.has(t.group)) map.set(t.group, []);
    map.get(t.group)!.push(t);
  }
  const order: string[] | undefined = (TRACKS[track] as TrackInfo).groupOrder;
  const entries = [...map.entries()];
  if (order) entries.sort((a, b) => rank(order, a[0]) - rank(order, b[0]));
  return entries;
}
const rank = (order: string[], g: string) => (order.includes(g) ? order.indexOf(g) : order.length);

// h2 headings for the table of contents (ignores "## " inside code fences).
export function headingsOf(md: string) {
  const out: { id: string; text: string }[] = [];
  let inFence = false;
  for (const line of md.split("\n")) {
    if (line.startsWith("```")) inFence = !inFence;
    else if (!inFence && line.startsWith("## ")) { const text = line.slice(3).trim(); out.push({ id: slugify(text), text }); }
  }
  return out;
}
export const slugify = (s: string) => s.toLowerCase().replace(/<[^>]+>|`/g, "").replace(/[^a-z0-9]+/g, "-").replace(/^-|-$/g, "");

export function readRepoFile(rel: string) {
  const p = path.join(ROOT, rel);
  return fs.existsSync(p) ? fs.readFileSync(p, "utf8") : "";
}

export const readingMinutes = (md: string) => Math.max(1, Math.round(md.split(/\s+/).length / 220));
