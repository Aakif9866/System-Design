import Link from "next/link";
import { ViewTransition } from "react";
import type { TopicMeta } from "@/lib/content";
import { DoneBadge, TaskMeter } from "./ProgressBits";

const LANG_LABEL: Record<string, string> = { cpp: "C++", typescript: "TS", python: "Python", yaml: "YAML", hcl: "Terraform" };

export default function TopicTile({ t, i }: { t: TopicMeta; i: number }) {
  return (
    <Link className="card tile reveal" style={{ ["--i" as string]: Math.min(i, 12) }} data-tone={t.tone} href={t.href}>
      <div className="row">
        <ViewTransition name={`chip-${t.id}`} share="morph" default="none">
          <span className="chip">{String(t.num).padStart(2, "0")}</span>
        </ViewTransition>
        <h3>{t.title}</h3>
      </div>
      <p>{t.tagline}</p>
      {t.tasks > 0 && <TaskMeter id={t.id} total={t.tasks} />}
      <div className="meta">
        <span>{[t.difficulty ?? t.level, t.stack, LANG_LABEL[t.codeLang]].filter(Boolean).join(" · ")}</span>
        <DoneBadge id={t.id} />
      </div>
    </Link>
  );
}
