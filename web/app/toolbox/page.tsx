import type { Metadata } from "next";
import TopicTile from "@/components/TopicTile";
import { allTopics, meta } from "@/lib/content";

export const metadata: Metadata = { title: "Toolbox" };

export default function Toolbox() {
  const list = allTopics().filter((t) => t.kind === "toolbox");
  return (
    <>
      <div className="section-title" data-tone="creational"><span className="chip">⚙</span><div><h1 className="h2">Toolbox</h1><p>Libraries and tools to implement the projects, grouped by concern.</p></div></div>
      <div className="grid g3">{list.map((t, i) => <TopicTile key={t.id} t={meta(t)} i={i} />)}</div>
    </>
  );
}
