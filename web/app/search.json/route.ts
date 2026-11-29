import { allTopics, TRACKS } from "@/lib/content";

export const dynamic = "force-static";

// Full-text index for the ⌘K palette, generated at build time.
export function GET() {
  const strip = (md: string) => md.replace(/```[\s\S]*?```/g, " ").replace(/[#>*_`|\-[\]()]/g, " ").replace(/\s+/g, " ").toLowerCase();
  return Response.json(allTopics().map((t) => ({
    id: t.id, title: t.title, tagline: t.tagline, group: t.group, tone: t.tone, href: t.href,
    track: TRACKS[t.track].short, text: strip(`${t.title} ${t.tagline} ${t.md}`).slice(0, 6000),
  })));
}
