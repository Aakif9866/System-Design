import type { Metadata } from "next";
import { ProjectsBoard } from "@/components/Boards";
import { allTopics, meta, TRACKS } from "@/lib/content";

export const metadata: Metadata = { title: "Hands-on projects" };

export default function Projects() {
  const projects = allTopics().filter((t) => t.kind === "project").map(meta);
  return (
    <>
      <div className="section-title" data-tone="project"><span className="chip">⚒</span><div><h1 className="h2">Hands-on projects</h1><p>Every project has a stack, libraries, a milestone checklist (saved as you tick it) and a definition of done.</p></div></div>
      <ProjectsBoard projects={projects} trackNames={Object.fromEntries(Object.entries(TRACKS).map(([k, v]) => [k, v.short]))} />
    </>
  );
}
