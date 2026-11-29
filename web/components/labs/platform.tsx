"use client";
import { useMemo, useState } from "react";
import { Btn, Lab, useInterval } from "./shared";

/* ---------------- RAG pipeline (toy bag-of-words embeddings) ---------------- */
const DOC = `Consistent hashing places servers and keys on a ring so adding a server moves only a small share of keys. Virtual nodes spread load evenly.
A cache stores hot data in memory. Cache-aside loads from the database on a miss and sets a TTL. Delete the cache key after every write.
Rate limiting protects APIs. A token bucket allows short bursts and refills tokens at a fixed rate. Return HTTP 429 when the bucket is empty.
Kafka topics are split into partitions. The same key always goes to the same partition, which keeps per-key ordering. Consumers in a group share partitions.
A circuit breaker opens after repeated failures and fails fast, then sends a trial request in the half-open state.`;
const STOP = new Set("a an the and or of to in on is are it its so after then which when with by at from for every same only small".split(" "));
const tokens = (s: string) => s.toLowerCase().match(/[a-z0-9]+/g)?.filter((w) => !STOP.has(w)) ?? [];
function embed(s: string) { const v = new Map<string, number>(); for (const t of tokens(s)) v.set(t, (v.get(t) ?? 0) + 1); return v; }
function cosine(a: Map<string, number>, b: Map<string, number>) {
  let dot = 0, na = 0, nb = 0;
  a.forEach((x, k) => { dot += x * (b.get(k) ?? 0); na += x * x; });
  b.forEach((x) => (nb += x * x));
  return na && nb ? dot / Math.sqrt(na * nb) : 0;
}
export function RagLab() {
  const [size, setSize] = useState(22);
  const [k, setK] = useState(2);
  const [query, setQuery] = useState("how do I keep order of events per key?");
  const chunks = useMemo(() => {
    const words = DOC.split(/\s+/), out: string[] = [];
    const overlap = Math.floor(size / 5);
    for (let i = 0; i < words.length; i += size - overlap) out.push(words.slice(i, i + size).join(" "));
    return out;
  }, [size]);
  const q = embed(query);
  const scored = chunks.map((c, i) => ({ i, c, s: cosine(q, embed(c)) })).sort((a, b) => b.s - a.s);
  const top = new Set(scored.slice(0, k).map((x) => x.i));
  return (
    <Lab title="RAG retrieval: chunk → embed → top-k" controls={<>
      <label>chunk {size} words<input type="range" min={8} max={60} value={size} onChange={(e) => setSize(+e.target.value)} /></label>
      <label>top-k {k}<input type="range" min={1} max={4} value={k} onChange={(e) => setK(+e.target.value)} /></label>
    </>} note="Toy embeddings (word counts + cosine similarity) stand in for a real embedding model. Watch how chunk size changes what gets retrieved: too small loses context, too big dilutes the match. Only the top-k chunks go into the LLM prompt.">
      <input className="filter-input" style={{ width: "100%", marginBottom: 12 }} value={query} onChange={(e) => setQuery(e.target.value)} aria-label="query" />
      {chunks.map((c, i) => {
        const s = scored.find((x) => x.i === i)!.s;
        return (
          <div key={i} className="bar-row" style={{ gridTemplateColumns: "minmax(0,3fr) minmax(60px,1fr) auto", opacity: top.has(i) ? 1 : 0.55 }}>
            <span style={{ fontSize: 12.5, color: top.has(i) ? "var(--heading)" : "var(--muted)" }}>{top.has(i) ? "→ " : ""}{c}</span>
            <div className="meter-bar"><span style={{ width: `${Math.round(s * 100)}%` }} /></div>
            <span className="bar-value">{s.toFixed(2)}</span>
          </div>
        );
      })}
    </Lab>
  );
}

/* ---------------- LLM serving: batching vs latency, KV-cache memory ---------------- */
export function LlmServingLab() {
  const [batch, setBatch] = useState(8);
  const [ctx, setCtx] = useState(2000);
  const [out, setOut] = useState(300);
  // Toy 8B model, fp16, 32 layers, 8 KV heads × 128 dims (GQA), one 80 GB GPU with ~2 TB/s memory bandwidth
  const weightsGB = 16, gpuGB = 80, bwGBs = 2000;
  const kvPerTokenMB = (2 * 32 * 8 * 128 * 2) / 1e6;                 // K and V, all layers, fp16 ≈ 0.13 MB
  const kvGB = (kvPerTokenMB * (ctx + out) * batch) / 1000;
  const stepMs = (weightsGB / bwGBs) * 1000 + 0.35 * batch + (kvGB / bwGBs) * 1000;   // memory-bound decode step
  const tokPerSec = (batch / stepMs) * 1000;
  const prefillMs = ctx * 0.08;                                        // time to first token grows with prompt length
  const latencyS = (prefillMs + out * stepMs) / 1000;
  const fits = weightsGB + kvGB <= gpuGB;
  return (
    <Lab title="LLM serving: batch size vs throughput and latency" controls={<>
      <label>batch {batch}<input type="range" min={1} max={128} value={batch} onChange={(e) => setBatch(+e.target.value)} /></label>
      <label>prompt {ctx} tok<input type="range" min={200} max={32000} step={200} value={ctx} onChange={(e) => setCtx(+e.target.value)} /></label>
      <label>output {out} tok<input type="range" min={50} max={2000} step={50} value={out} onChange={(e) => setOut(+e.target.value)} /></label>
    </>} note="Decoding is memory-bound: each step reads all the weights once, whatever the batch size. Bigger batches give much more throughput for slightly slower steps, until the KV cache no longer fits in GPU memory. Toy numbers for an 8B fp16 model on one 80 GB GPU.">
      <div className="bar-row"><span className="bar-label">GPU memory</span><div className="meter-bar" style={{ height: 14 }}><span style={{ width: `${Math.min(100, ((weightsGB + kvGB) / gpuGB) * 100)}%`, background: fits ? "var(--c)" : "#f87171" }} /></div><span className="bar-value">{(weightsGB + kvGB).toFixed(1)}/{gpuGB} GB</span></div>
      <div className="viz-stats">
        <span>weights <b>{weightsGB} GB</b></span><span>KV cache <b>{kvGB.toFixed(1)} GB</b></span>
        <span>decode step <b>{stepMs.toFixed(1)} ms</b></span><span>throughput <b>{Math.round(tokPerSec).toLocaleString()} tok/s</b></span>
        <span>time to first token <b>{(prefillMs / 1000).toFixed(2)} s</b></span><span>full response <b>{latencyS.toFixed(1)} s</b></span>
      </div>
      {!fits && <p className="viz-note" style={{ color: "#f87171" }}>⚠ Out of memory: lower the batch or context, quantize the model, or use paged attention / more GPUs.</p>}
    </Lab>
  );
}

/* ---------------- Deployment strategies ---------------- */
type Strat = "rolling" | "bluegreen" | "canary";
const STEPS: Record<Strat, number[]> = { rolling: [0, 20, 40, 60, 80, 100], bluegreen: [0, 0, 100], canary: [0, 5, 25, 50, 100] };
export function DeployLab() {
  const [strat, setStrat] = useState<Strat>("canary");
  const [step, setStep] = useState(0);
  const [buggy, setBuggy] = useState(false);
  const [rolledBack, setRolledBack] = useState(false);
  const pct = rolledBack ? 0 : STEPS[strat][step];
  const pods = 10, v2Pods = strat === "bluegreen" ? (step >= 1 ? 10 : 0) : Math.round((pct / 100) * pods);
  const v1Pods = strat === "bluegreen" ? 10 : pods - v2Pods;
  const errorRate = buggy ? (pct / 100) * 30 : 0.5;
  const next = () => {
    if (rolledBack || step >= STEPS[strat].length - 1) return;
    if (buggy && strat === "canary" && pct > 0) { setRolledBack(true); return; }   // metrics check fails → automatic rollback
    setStep(step + 1);
  };
  const reset = (s: Strat) => { setStrat(s); setStep(0); setRolledBack(false); };
  return (
    <Lab title="Deployment strategies" controls={<>
      {(["rolling", "bluegreen", "canary"] as Strat[]).map((s) => <Btn key={s} on={strat === s} onClick={() => reset(s)}>{s === "bluegreen" ? "Blue-green" : s[0].toUpperCase() + s.slice(1)}</Btn>)}
      <Btn on={buggy} onClick={() => setBuggy(!buggy)}>{buggy ? "v2 has a bug" : "v2 is healthy"}</Btn>
      <Btn onClick={next}>next step →</Btn><Btn onClick={() => reset(strat)}>reset</Btn>
    </>} note={rolledBack ? "Canary analysis saw the error rate jump on 5% of traffic and rolled back automatically: most users never saw the bug." :
      strat === "rolling" ? "Pods are replaced a few at a time. No extra capacity needed, but v1 and v2 run side by side and rollback is slow." :
      strat === "bluegreen" ? "A full v2 (green) stack is started next to v1 (blue), then traffic flips at once. Instant rollback, but double the capacity." :
      "A small share of traffic goes to v2 first; metrics decide whether to continue. Toggle the bug to see an automatic rollback."}>
      <div className="viz-row" style={{ marginBottom: 10 }}>
        {Array.from({ length: v1Pods }, (_, i) => <span key={`a${i}`} className="cell" style={{ minWidth: 40 }}>v1</span>)}
        {Array.from({ length: v2Pods }, (_, i) => <span key={`b${i}`} className={`cell hot ${buggy ? "bad" : ""}`} style={{ minWidth: 40 }}>v2</span>)}
      </div>
      <div className="bar-row"><span className="bar-label">traffic to v2</span><div className="meter-bar" style={{ height: 12 }}><span style={{ width: `${pct}%` }} /></div><span className="bar-value">{pct}%</span></div>
      <div className="viz-stats"><span>step <b>{step + 1}/{STEPS[strat].length}</b></span><span>error rate <b style={{ color: errorRate > 2 ? "#f87171" : undefined }}>{errorRate.toFixed(1)}%</b></span><span>pods running <b>{v1Pods + v2Pods}</b></span></div>
    </Lab>
  );
}

/* ---------------- Autoscaler control loop (HPA) ---------------- */
export function AutoscalerLab() {
  const [target, setTarget] = useState(60);
  const [maxR, setMaxR] = useState(10);
  const [running, setRunning] = useState(true);
  const [t, setT] = useState(0);
  const [hist, setHist] = useState<{ load: number; replicas: number; util: number }[]>([]);
  const [replicas, setReplicas] = useState(2);
  const load = (x: number) => 120 + 90 * Math.sin(x / 9) + (x % 60 > 40 && x % 60 < 48 ? 260 : 0);   // daily wave + spikes; 100 = one replica at 100%
  useInterval(() => {
    const l = load(t), util = Math.min(100, (l / (replicas * 100)) * 100);
    // HPA formula: desired = ceil(current × currentUtil / targetUtil), scale down only one step at a time (stabilisation)
    const desired = Math.min(maxR, Math.max(1, Math.ceil((replicas * (l / (replicas * 100)) * 100) / target)));
    const nextR = desired > replicas ? desired : Math.max(desired, replicas - 1);
    setHist((h) => [...h, { load: l, replicas, util }].slice(-80));
    setReplicas(nextR); setT(t + 1);
  }, running ? 250 : null);
  const W = 520, H = 160, maxLoad = 520;
  const x = (i: number) => (i / 79) * W, y = (v: number) => H - (v / maxLoad) * H;
  const last = hist[hist.length - 1];
  return (
    <Lab title="Autoscaler (HPA) control loop" controls={<>
      <label>target CPU {target}%<input type="range" min={30} max={90} value={target} onChange={(e) => setTarget(+e.target.value)} /></label>
      <label>max replicas {maxR}<input type="range" min={2} max={20} value={maxR} onChange={(e) => setMaxR(+e.target.value)} /></label>
      <Btn onClick={() => setRunning(!running)}>{running ? "pause" : "play"}</Btn>
    </>} note="Every tick the autoscaler compares average CPU with the target and resizes: desired = ceil(replicas × utilisation / target). It scales up fast and down slowly to avoid flapping. Spikes beyond max replicas saturate (red).">
      <svg viewBox={`0 0 ${W} ${H + 20}`} role="img" aria-label="load and capacity over time">
        <polyline fill="none" stroke="var(--muted)" strokeWidth={2} points={hist.map((h, i) => `${x(i)},${y(h.load)}`).join(" ")} />
        <polyline fill="none" stroke="var(--c)" strokeWidth={2.5} points={hist.map((h, i) => `${x(i)},${y(h.replicas * 100)}`).join(" ")} />
        {hist.map((h, i) => h.util >= 99 && <rect key={i} x={x(i) - 2} y={H + 6} width={4} height={8} fill="#f87171" />)}
        <text x={6} y={14} fontSize={11} fill="var(--muted)">grey: load · coloured: capacity (replicas × 100)</text>
      </svg>
      <div className="viz-stats"><span>replicas <b>{replicas}</b></span><span>load <b>{Math.round(last?.load ?? 0)}</b></span><span>avg CPU <b>{Math.round(last?.util ?? 0)}%</b></span></div>
    </Lab>
  );
}
