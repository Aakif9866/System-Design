import type { Metadata } from "next";
import Link from "next/link";
import { notFound } from "next/navigation";
import { ViewTransition } from "react";
import { CopyButton, DoneButton } from "@/components/ProgressBits";
import { ProseEnhancer, ReadingProgress, Toc, TopicKeys } from "@/components/TopicExtras";
import { allTopics, headingsOf, isTrack, readingMinutes, topicsOf, TRACKS } from "@/lib/content";
import { highlight, renderMarkdown } from "@/lib/markdown";

export const dynamicParams = false;
export const generateStaticParams = () => allTopics().map((t) => ({ track: t.track, slug: t.slug }));

const find = (track: string, slug: string) => (isTrack(track) ? topicsOf(track).find((t) => t.slug === slug) : undefined);
const LANG_LABEL: Record<string, string> = { cpp: "C++ program", typescript: "TypeScript", python: "Python", yaml: "Config (YAML)", hcl: "Terraform" };
const RUN: Record<string, (f: string) => string> = {
  cpp: (f) => `g++ -std=c++17 "${f}" -o run && ./run`,
  python: (f) => `uv run "${f}"`,
  typescript: (f) => `npx tsx "${f}"`,
};

export async function generateMetadata(props: PageProps<"/[track]/[slug]">): Promise<Metadata> {
  const { track, slug } = await props.params;
  const t = find(track, slug);
  return t ? { title: t.title, description: t.tagline } : {};
}

export default async function TopicPage(props: PageProps<"/[track]/[slug]">) {
  const { track, slug } = await props.params;
  const t = find(track, slug);
  if (!t) notFound();
  const list = topicsOf(t.track);
  const idx = list.indexOf(t);
  const prev = list[idx - 1], next = list[idx + 1];
  const [html, codeHtml] = await Promise.all([renderMarkdown(t.md), t.code ? highlight(t.code, t.codeLang) : null]);
  const num = String(t.num).padStart(2, "0");
  const fileName = t.codeFile.split("/").pop() ?? "";

  return (
    <div className="topic-layout">
      <ReadingProgress />
      <TopicKeys prev={prev?.href} next={next?.href} />
      <article className="topic" data-tone={t.tone}>
        <div className="crumbs"><Link href={`/${t.track}/`}>{TRACKS[t.track].short}</Link> / {t.group} / {num} · {readingMinutes(t.md)} min read</div>
        <header className="topic-head reveal">
          <ViewTransition name={`chip-${t.id}`} share="morph" default="none">
            <span className="chip">{num}</span>
          </ViewTransition>
          <div>
            <div className="badges">
              <span className="badge">{t.difficulty ?? t.level ?? t.group}</span>
              {t.stack && <span className="badge">{t.stack}</span>}
            </div>
            <h1>{t.title}</h1>
            <p className="tag">{t.tagline}</p>
            {t.source && <p className="source">▶ {t.source}</p>}
          </div>
        </header>

        <section id="prose" className="card prose reveal" style={{ ["--i" as string]: 1 }} dangerouslySetInnerHTML={{ __html: html }} />
        <ProseEnhancer topicId={t.id} containerId="prose" />

        {codeHtml && (
          <section className="block reveal" style={{ ["--i" as string]: 2 }}>
            <h2>{LANG_LABEL[t.codeLang] ?? "Code"}</h2>
            <div className="code-wrap">
              <CopyButton text={t.code} />
              <div dangerouslySetInnerHTML={{ __html: codeHtml }} />
            </div>
            <p className="run-hint">{RUN[t.codeLang] ? `$ ${RUN[t.codeLang](fileName)} · ` : ""}{t.codeFile}</p>
          </section>
        )}

        <div className="topic-actions">
          <DoneButton id={t.id} />
          {next && <Link className="btn primary" href={next.href}>Next: {next.title} →</Link>}
        </div>

        <nav className="pager" aria-label="Previous and next topics">
          {prev ? <Link className="card" data-tone={prev.tone} href={prev.href}><small>← Previous</small><span>{prev.title}</span></Link> : <span />}
          {next && <Link className="card next" data-tone={next.tone} href={next.href}><small>Next →</small><span>{next.title}</span></Link>}
        </nav>
        <p className="kbd-hint">Tip: <kbd>←</kbd> <kbd>→</kbd> move between topics, <kbd>⌘K</kbd> searches everything.</p>
      </article>
      <aside className="topic-aside" data-tone={t.tone}><Toc items={headingsOf(t.md)} /></aside>
    </div>
  );
}
