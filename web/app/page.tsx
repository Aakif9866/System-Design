import Link from "next/link";
import { ContinueButton, DoneCount } from "@/components/ProgressBits";
import TopicTile from "@/components/TopicTile";
import { allTopics, meta, topicsOf, TRACK_IDS, TRACKS } from "@/lib/content";

export default function Home() {
  const all = allTopics();
  const labs = all.filter((t) => t.md.includes("```viz "));
  const projects = all.filter((t) => t.kind === "project");
  return (
    <>
      <section className="card hero reveal">
        <span className="badge">LLD · HLD · AI · DevOps · Capstone</span>
        <h1>Learn <span className="grad-word">System Design</span> the clear way.</h1>
        <p>Beginner-friendly notes, runnable C++ for every LLD idea, interactive labs, {projects.length} hands-on web projects and one capstone planned to the last step. Merged from Coder Army, Piyush Garg and Shrayansh, then expanded.</p>
        <div className="actions">
          <ContinueButton topics={all.map(({ id, title, href }) => ({ id, title, href }))} />
          <Link className="btn" href="/roadmap/">See the roadmap</Link>
          <Link className="btn" href="/projects/" data-tone="project">Hands-on projects</Link>
        </div>
      </section>

      <div className="tracks-grid">
        {TRACK_IDS.map((id, i) => {
          const list = topicsOf(id);
          return (
            <Link key={id} href={`/${id}/`} className="card track-card tile reveal" data-tone={TRACKS[id].tone} style={{ ["--i" as string]: i }}>
              <div className="row"><span className="chip">{TRACKS[id].short}</span><h3>{TRACKS[id].name}</h3></div>
              <p>{TRACKS[id].blurb}</p>
              <div className="meta"><span>{list.length} topics · {list.filter((t) => t.codeLang).length} with code</span><span className="ok"><DoneCount ids={list.map((t) => t.id)} /> done</span></div>
            </Link>
          );
        })}
      </div>

      {labs.length > 0 && (
        <section>
          <div className="section-title" data-tone="hld"><span className="chip">▶</span><div><h2>Interactive labs</h2><p>Play with the algorithm instead of just reading about it.</p></div></div>
          <div className="grid g3">{labs.slice(0, 6).map((t, i) => <TopicTile key={t.id} t={meta(t)} i={i} />)}</div>
        </section>
      )}

      <section>
        <div className="section-title" data-tone="project"><span className="chip">⚒</span><div><h2>Build something</h2><p>Projects with a stack, libraries, milestones and a definition of done.</p></div></div>
        <div className="grid g3">{projects.slice(0, 6).map((t, i) => <TopicTile key={t.id} t={meta(t)} i={i} />)}</div>
        <Link className="more" href="/projects/">All {projects.length} projects →</Link>
      </section>
    </>
  );
}
