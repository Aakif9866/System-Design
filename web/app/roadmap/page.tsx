import type { Metadata } from "next";
import { WeekProgress } from "@/components/Boards";
import { allTopics, readRepoFile } from "@/lib/content";
import { renderMarkdown } from "@/lib/markdown";

export const metadata: Metadata = { title: "Roadmap" };

// roadmap.md at the repo root: "## Week N · Title" sections with links to topics.
export default async function Roadmap() {
  const md = readRepoFile("roadmap.md");
  const [intro, ...weeks] = md.split(/^## /m);
  const byHref = new Map(allTopics().map((t) => [t.href, t.id]));
  const sections = await Promise.all(weeks.map(async (w) => {
    const [title, ...body] = w.split("\n");
    const text = body.join("\n");
    const ids = [...text.matchAll(/\]\((\/[^)]+)\)/g)].map((m) => byHref.get(m[1].endsWith("/") ? m[1] : m[1] + "/")).filter(Boolean) as string[];
    return { title: title.trim(), html: await renderMarkdown(text), ids };
  }));
  return (
    <div className="roadmap">
      <div className="section-title" data-tone="behavioral"><span className="chip">↗</span><div><h1 className="h2">Roadmap</h1><div className="prose-lite" dangerouslySetInnerHTML={{ __html: await renderMarkdown(intro) }} /></div></div>
      <ol className="timeline">
        {sections.map((s, i) => (
          <li key={s.title} className="card week reveal" style={{ ["--i" as string]: Math.min(i, 12) }} data-tone={toneFor(s.title)}>
            <div className="week-head"><h2>{s.title}</h2><WeekProgress ids={s.ids} /></div>
            <div className="prose-lite" dangerouslySetInnerHTML={{ __html: s.html }} />
          </li>
        ))}
      </ol>
    </div>
  );
}

function toneFor(title: string) {
  const t = title.toLowerCase();
  if (t.includes("capstone")) return "creational";
  if (t.includes("devops")) return "structural";
  if (t.includes("ai")) return "project";
  if (t.includes("hld")) return "hld";
  if (t.includes("interview")) return "concept";
  return "behavioral";
}
