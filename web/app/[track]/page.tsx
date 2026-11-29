import type { Metadata } from "next";
import { notFound } from "next/navigation";
import TrackOverview from "@/components/TrackOverview";
import { isTrack, TRACK_IDS, TRACKS } from "@/lib/content";

export const dynamicParams = false;
export const generateStaticParams = () => TRACK_IDS.map((track) => ({ track }));

export async function generateMetadata(props: PageProps<"/[track]">): Promise<Metadata> {
  const { track } = await props.params;
  return { title: isTrack(track) ? TRACKS[track].name : "Not found" };
}

export default async function TrackPage(props: PageProps<"/[track]">) {
  const { track } = await props.params;
  if (!isTrack(track)) notFound();
  return <TrackOverview track={track} full />;
}
