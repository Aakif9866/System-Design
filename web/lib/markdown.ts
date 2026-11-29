import { Marked } from "marked";
import { createHighlighter, type Highlighter } from "shiki";
import { slugify } from "./content";

const LANGS = ["cpp", "typescript", "javascript", "python", "yaml", "hcl", "dockerfile", "go", "bash", "json", "sql", "html"];
const ALIAS: Record<string, string> = { ts: "typescript", js: "javascript", py: "python", sh: "bash", shell: "bash", yml: "yaml", tf: "hcl", terraform: "hcl", docker: "dockerfile" };
const THEME = "github-dark-default";
let hl: Promise<Highlighter> | null = null;
const highlighter = () => (hl ??= createHighlighter({ themes: [THEME], langs: LANGS }));
const norm = (lang: string) => { const l = ALIAS[lang] ?? lang; return LANGS.includes(l) ? l : "text"; };

export async function highlight(code: string, lang = "cpp") {
  return (await highlighter()).codeToHtml(code, { lang: norm(lang), theme: THEME });
}

// Notes are our own repo files (trusted), rendered at build time.
export async function renderMarkdown(md: string) {
  const h = await highlighter();
  const marked = new Marked({
    gfm: true,
    renderer: {
      heading({ tokens, depth }) {
        const html = this.parser.parseInline(tokens);
        if (depth !== 2) return `<h${depth}>${html}</h${depth}>\n`;
        const text = tokens.map((t) => ("text" in t ? t.text : t.raw)).join("");
        return `<h2 id="${slugify(text)}">${html}</h2>\n`;
      },
      code({ text, lang }) {
        const l = (lang ?? "").trim();
        if (l.startsWith("viz ")) return `<div class="viz-mount" data-viz="${escapeHtml(l.slice(4).trim())}"></div>`;
        if (!l || l === "text") return `<pre class="diagram"><code>${escapeHtml(text)}</code></pre>`;
        return `<div class="code-block" data-lang="${escapeHtml(norm(l))}">${h.codeToHtml(text, { lang: norm(l), theme: THEME })}</div>`;
      },
    },
  });
  return marked.parse(md) as string;
}

const escapeHtml = (s: string) => s.replace(/[&<>"]/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" })[c]!);
