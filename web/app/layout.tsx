import type { Metadata } from "next";
import { Inter, JetBrains_Mono } from "next/font/google";
import Shell from "@/components/Shell";
import { allTopics, groupsOf, navMeta, TRACK_IDS, TRACKS } from "@/lib/content";
import "./globals.css";

const inter = Inter({ variable: "--font-inter", subsets: ["latin"] });
const mono = JetBrains_Mono({ variable: "--font-mono", subsets: ["latin"] });

export const metadata: Metadata = {
  title: { default: "System Design Lab", template: "%s · System Design Lab" },
  description: "LLD in C++, HLD, AI and DevOps system design: clear notes, runnable code, interactive labs, hands-on projects and a capstone.",
};

// Runs before first paint so the saved vibe/theme never flashes.
const themeScript = `try{var d=document.documentElement,v=localStorage.getItem("sd-vibe"),t=localStorage.getItem("sd-theme");if(v)d.dataset.vibe=v;if(t)d.dataset.theme=t;else if(matchMedia("(prefers-color-scheme: light)").matches)d.dataset.theme="light"}catch(e){}`;

export default function RootLayout({ children }: LayoutProps<"/">) {
  const tracks = TRACK_IDS.map((id) => ({ id, short: TRACKS[id].short, name: TRACKS[id].name, tone: TRACKS[id].tone, groups: groupsOf(id).map(([g]) => g) }));
  return (
    <html lang="en" className={`${inter.variable} ${mono.variable}`} data-vibe="spectrum" data-theme="dark" suppressHydrationWarning>
      <head>
        <script dangerouslySetInnerHTML={{ __html: themeScript }} />
      </head>
      <body>
        <Shell topics={allTopics().map(navMeta)} tracks={tracks}>{children}</Shell>
      </body>
    </html>
  );
}
