import type { Metadata } from "next";
import { Dashboard } from "@/components/Boards";
import { allTopics, groupsOf, TRACK_IDS, TRACKS } from "@/lib/content";

export const metadata: Metadata = { title: "Dashboard" };

export default function DashboardPage() {
  const tracks = TRACK_IDS.map((id) => ({
    id, name: TRACKS[id].name, tone: TRACKS[id].tone,
    groups: groupsOf(id).map(([g, list]) => ({ name: g, ids: list.map((t) => t.id) })),
  }));
  const projects = allTopics().filter((t) => t.tasks > 0).map((t) => ({ id: t.id, title: t.title, href: t.href, tone: t.tone, total: t.tasks }));
  return (
    <>
      <div className="section-title" data-tone="concept"><span className="chip">▤</span><div><h1 className="h2">Your progress</h1><p>Saved in this browser. Mark topics complete and tick project milestones to fill it in.</p></div></div>
      <Dashboard tracks={tracks} projects={projects} />
    </>
  );
}
