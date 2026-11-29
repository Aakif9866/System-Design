import Link from "next/link";
import { groupsOf, meta, TRACKS, type Track } from "@/lib/content";
import TopicTile from "./TopicTile";

export default function TrackOverview({ track, full = false }: { track: Track; full?: boolean }) {
  const info = TRACKS[track];
  let i = 0;
  return (
    <section>
      <div className="section-title" data-tone={info.tone}>
        <span className="chip">{info.short}</span>
        <div><h2>{info.name}</h2><p>{info.blurb}</p></div>
      </div>
      {groupsOf(track).map(([g, list]) => (
        <div key={g} data-tone={list[0].tone}>
          <h3 className="group-title"><span className="badge">{g} · {list.length}</span></h3>
          <div className="grid g3">
            {(full ? list : list.slice(0, 3)).map((t) => <TopicTile key={t.id} t={meta(t)} i={i++} />)}
          </div>
          {!full && list.length > 3 && <Link className="more" href={`/${track}/`}>+ {list.length - 3} more in {g}</Link>}
        </div>
      ))}
    </section>
  );
}
