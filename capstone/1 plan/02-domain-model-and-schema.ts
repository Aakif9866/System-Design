// SD Tutor domain layer sketch: plain TypeScript, no frameworks, easy to unit test.

export type InterviewStatus = "DRAFT" | "SUBMITTED" | "GRADING" | "GRADED" | "FAILED";

export interface RubricCriterion { id: string; description: string; weight: number }
export interface Grade { score: number; perCriterion: Record<string, number>; feedback: string; grader: string }

// ---------- Strategy: graders are swappable ----------
export interface Grader {
  readonly name: string;
  grade(question: string, answer: string, rubric: RubricCriterion[]): Promise<Grade>;
}

export class KeywordGrader implements Grader {        // cheap fallback, no LLM
  readonly name = "keyword";
  constructor(private readonly keywords: Record<string, string[]>) {}
  async grade(_q: string, answer: string, rubric: RubricCriterion[]): Promise<Grade> {
    const text = answer.toLowerCase();
    const perCriterion: Record<string, number> = {};
    let total = 0;
    for (const c of rubric) {
      const words = this.keywords[c.id] ?? [];
      const hit = words.length === 0 ? 0 : words.filter((w) => text.includes(w)).length / words.length;
      perCriterion[c.id] = Math.round(hit * 5);
      total += hit * c.weight;
    }
    const weights = rubric.reduce((s, c) => s + c.weight, 0) || 1;
    return { score: Math.round((total / weights) * 100), perCriterion, feedback: "Keyword coverage only.", grader: this.name };
  }
}

// ---------- State: valid interview transitions live in one place ----------
const transitions: Record<InterviewStatus, InterviewStatus[]> = {
  DRAFT: ["SUBMITTED"],
  SUBMITTED: ["GRADING"],
  GRADING: ["GRADED", "FAILED"],
  GRADED: [],
  FAILED: ["GRADING"],                                 // retry
};

export class InterviewSession {
  status: InterviewStatus = "DRAFT";
  answer = "";
  grade?: Grade;
  version = 0;                                         // optimistic locking in the DB
  constructor(readonly id: string, readonly userId: string, readonly question: string, readonly rubric: RubricCriterion[]) {}

  private moveTo(next: InterviewStatus) {
    if (!transitions[this.status].includes(next)) throw new Error(`Invalid transition ${this.status} -> ${next}`);
    this.status = next;
    this.version++;
  }
  submit(answer: string) {
    if (answer.trim().length < 50) throw new Error("Answer too short to grade");
    this.answer = answer;
    this.moveTo("SUBMITTED");
  }
  async runGrading(grader: Grader) {
    this.moveTo("GRADING");
    try {
      this.grade = await grader.grade(this.question, this.answer, this.rubric);
      this.moveTo("GRADED");
    } catch {
      this.moveTo("FAILED");
    }
  }
}

// ---------- Observer: progress events ----------
export type ProgressEvent = { type: "topic_completed"; userId: string; topicId: string };
export class ProgressEvents {
  private listeners: ((e: ProgressEvent) => void)[] = [];
  subscribe(fn: (e: ProgressEvent) => void) { this.listeners.push(fn); }
  publish(e: ProgressEvent) { for (const l of this.listeners) l(e); }
}

// ---------- DIP: domain depends on a repository interface ----------
export interface InterviewRepository {
  save(session: InterviewSession, expectedVersion: number): Promise<void>;   // throws on version conflict
  get(id: string): Promise<InterviewSession | undefined>;
}

// ---------- Factory: question types ----------
export type QuestionKind = "design" | "concept";
export function createQuestion(kind: QuestionKind, topicTitle: string): { question: string; rubric: RubricCriterion[] } {
  if (kind === "design") {
    return {
      question: `Design ${topicTitle}. Cover requirements, estimates, APIs, architecture, data model, scaling and trade-offs.`,
      rubric: [
        { id: "requirements", description: "Clarifies functional and non-functional requirements", weight: 2 },
        { id: "architecture", description: "Sensible components and data flow", weight: 3 },
        { id: "scaling", description: "Identifies bottlenecks and scaling strategies", weight: 3 },
        { id: "tradeoffs", description: "States trade-offs and alternatives", weight: 2 },
      ],
    };
  }
  return {
    question: `Explain ${topicTitle} to a junior engineer, with an example and one pitfall.`,
    rubric: [
      { id: "correctness", description: "Technically correct", weight: 3 },
      { id: "clarity", description: "Clear and well structured", weight: 2 },
      { id: "example", description: "Includes a concrete example", weight: 1 },
    ],
  };
}

// Tiny self-check (run with: npx tsx 02-domain-model-and-schema.ts)
async function demo() {
  const { question, rubric } = createQuestion("design", "a URL shortener");
  const s = new InterviewSession("s1", "u1", question, rubric);
  s.submit("Requirements: shorten and redirect. Architecture: API, Postgres, Redis cache, base62 ids. Scaling: cache hot codes, shard by code. Tradeoffs: 301 vs 302 for analytics.");
  await s.runGrading(new KeywordGrader({ requirements: ["requirements"], architecture: ["redis", "postgres"], scaling: ["cache", "shard"], tradeoffs: ["tradeoff", "vs"] }));
  if (s.status !== "GRADED" || !s.grade) throw new Error("grading failed");
  console.log(`status=${s.status} score=${s.grade.score} version=${s.version}`);
}
demo();
