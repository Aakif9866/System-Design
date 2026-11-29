"use client";
import { useMemo, useState } from "react";
import { Btn, fnv, Lab, PALETTE } from "./shared";

/* ---------------- Consistent hashing ring ---------------- */
const KEYS = Array.from({ length: 48 }, (_, i) => `key-${i}`);
const MAX = 2 ** 32;
function owners(nodes: string[], vnodes: number) {
  const ring = nodes.flatMap((n) => Array.from({ length: vnodes }, (_, v) => ({ pos: fnv(`${n}#${v}`), node: n }))).sort((a, b) => a.pos - b.pos);
  const own = (k: string) => { const h = fnv(k); return (ring.find((r) => r.pos >= h) ?? ring[0])?.node; };
  return { ring, map: Object.fromEntries(KEYS.map((k) => [k, own(k)])) as Record<string, string> };
}
export function HashRingLab() {
  const [nodes, setNodes] = useState(["S1", "S2", "S3"]);
  const [vnodes, setVnodes] = useState(3);
  const [moved, setMoved] = useState<{ ring: number; modulo: number } | null>(null);
  const { ring, map } = useMemo(() => owners(nodes, vnodes), [nodes, vnodes]);
  const change = (next: string[]) => {
    const after = owners(next, vnodes).map;
    const ringMoved = KEYS.filter((k) => after[k] !== map[k]).length;
    const modMoved = KEYS.filter((k) => fnv(k) % nodes.length !== fnv(k) % next.length).length;
    setMoved({ ring: ringMoved, modulo: modMoved });
    setNodes(next);
  };
  const color = (n: string) => PALETTE[(Number(n.slice(1)) - 1) % PALETTE.length];
  const xy = (pos: number, r: number) => { const a = (pos / MAX) * 2 * Math.PI - Math.PI / 2; return [160 + r * Math.cos(a), 160 + r * Math.sin(a)]; };
  return (
    <Lab title="Consistent hashing ring" controls={<>
      <Btn onClick={() => nodes.length < 6 && change([...nodes, `S${Math.max(...nodes.map((n) => +n.slice(1))) + 1}`])}>+ server</Btn>
      <Btn onClick={() => nodes.length > 1 && change(nodes.slice(0, -1))}>− server</Btn>
      <label>vnodes {vnodes}<input type="range" min={1} max={20} value={vnodes} onChange={(e) => { setVnodes(+e.target.value); setMoved(null); }} /></label>
    </>} note={moved ? <>Last change moved <b>{moved.ring}/{KEYS.length}</b> keys on the ring vs <b>{moved.modulo}/{KEYS.length}</b> with <code>hash % N</code>.</> : "Add or remove a server and compare how many keys move. Raise vnodes to even out the load."}>
      <svg className="sq" viewBox="0 0 320 320" role="img" aria-label={`${nodes.length} servers, ${vnodes} virtual nodes each`}>
        <circle cx={160} cy={160} r={120} fill="none" stroke="var(--border-strong)" strokeWidth={2} />
        {KEYS.map((k) => { const [x, y] = xy(fnv(k), 104); return <circle key={k} cx={x} cy={y} r={3.5} fill={color(map[k])} />; })}
        {ring.map((r, i) => { const [x, y] = xy(r.pos, 120); return <rect key={i} x={x - 6} y={y - 6} width={12} height={12} rx={2} fill={color(r.node)} stroke="var(--bg)" strokeWidth={2} />; })}
        <text x={160} y={156} textAnchor="middle" fill="var(--heading)" fontSize={14}>{nodes.length} servers</text>
        <text x={160} y={176} textAnchor="middle" fill="var(--muted)" fontSize={11}>{KEYS.length} keys</text>
      </svg>
      <div className="viz-stats">{nodes.map((n) => <span key={n}><b style={{ color: color(n) }}>■ {n}</b> {Object.values(map).filter((o) => o === n).length} keys</span>)}</div>
    </Lab>
  );
}

/* ---------------- LRU cache ---------------- */
export function LruLab() {
  const cap = 4;
  const [list, setList] = useState<string[]>([]);
  const [last, setLast] = useState<{ key: string; hit: boolean; evicted?: string } | null>(null);
  const [stats, setStats] = useState({ hit: 0, miss: 0 });
  const get = (k: string) => {
    const hit = list.includes(k);
    let next = [k, ...list.filter((x) => x !== k)];
    const evicted = next.length > cap ? next[cap] : undefined;
    next = next.slice(0, cap);
    setList(next); setLast({ key: k, hit, evicted });
    setStats((s) => ({ hit: s.hit + (hit ? 1 : 0), miss: s.miss + (hit ? 0 : 1) }));
  };
  return (
    <Lab title="LRU cache (capacity 4)" controls={["A", "B", "C", "D", "E", "F"].map((k) => <Btn key={k} onClick={() => get(k)} label={`get ${k}`}>get {k}</Btn>)}
      note={last ? <>get <b>{last.key}</b> → {last.hit ? "HIT, moved to front" : "MISS, loaded from DB"}{last.evicted && <>, evicted <b>{last.evicted}</b> (least recently used)</>}</> : "Request keys. Most recently used is on the left; the right-most is evicted when full."}>
      <div className="viz-row" aria-live="polite">
        <span className="cell" style={{ border: 0, background: "none" }}>MRU</span>
        {Array.from({ length: cap }, (_, i) => <span key={i} className={`cell ${list[i] && list[i] === last?.key ? "hot" : ""}`}>{list[i] ?? "·"}</span>)}
        <span className="cell" style={{ border: 0, background: "none" }}>LRU</span>
      </div>
      <div className="viz-stats"><span>hits <b>{stats.hit}</b></span><span>misses <b>{stats.miss}</b></span><span>hit rate <b>{stats.hit + stats.miss ? Math.round((100 * stats.hit) / (stats.hit + stats.miss)) : 0}%</b></span></div>
    </Lab>
  );
}

/* ---------------- Bloom filter ---------------- */
const M = 32, K = 3;
const bitsOf = (w: string) => Array.from({ length: K }, (_, i) => (fnv(w) + i * (fnv(w + "#") | 1)) % M);
export function BloomLab() {
  const [bits, setBits] = useState<boolean[]>(Array(M).fill(false));
  const [added, setAdded] = useState<string[]>([]);
  const [word, setWord] = useState("aditya");
  const [result, setResult] = useState<string>("");
  const idx = bitsOf(word.toLowerCase());
  const add = () => { if (!word) return; const b = [...bits]; idx.forEach((i) => (b[i] = true)); setBits(b); setAdded((a) => [...new Set([...a, word.toLowerCase()])]); setResult(`added “${word}”`); };
  const check = () => {
    const maybe = idx.every((i) => bits[i]);
    const truly = added.includes(word.toLowerCase());
    setResult(!maybe ? `“${word}” is DEFINITELY NOT in the set` : truly ? `“${word}” is probably in the set (and it is)` : `“${word}” is probably in the set: FALSE POSITIVE`);
  };
  const n = added.length, fp = Math.pow(1 - Math.exp((-K * n) / M), K);
  return (
    <Lab title={`Bloom filter (m = ${M} bits, k = ${K})`} controls={<>
      <input className="filter-input" style={{ height: 36, flex: "0 1 160px" }} value={word} onChange={(e) => setWord(e.target.value)} aria-label="word" />
      <Btn onClick={add}>add</Btn><Btn onClick={check}>check</Btn>
      <Btn onClick={() => { setBits(Array(M).fill(false)); setAdded([]); setResult(""); }}>reset</Btn>
    </>} note={result || "Add a few names, then check names you never added. Watch the false-positive rate climb as bits fill up."}>
      <div className="viz-row">{bits.map((b, i) => <span key={i} className={`cell ${idx.includes(i) ? "hot" : ""}`} style={{ minWidth: 30, height: 34, background: b ? "var(--c)" : undefined, color: b ? "var(--bg)" : undefined }}>{i}</span>)}</div>
      <div className="viz-stats"><span>items <b>{n}</b></span><span>bits set <b>{bits.filter(Boolean).length}/{M}</b></span><span>est. false-positive rate <b>{(fp * 100).toFixed(1)}%</b></span><span>added: {added.join(", ") || "-"}</span></div>
    </Lab>
  );
}

/* ---------------- Quorum (N, W, R) ---------------- */
export function QuorumLab() {
  const N = 5;
  const [w, setW] = useState(3), [r, setR] = useState(3);
  const [down, setDown] = useState<boolean[]>(Array(N).fill(false));
  const [ver, setVer] = useState<number[]>(Array(N).fill(1));
  const [latest, setLatest] = useState(1);
  const [msg, setMsg] = useState("");
  const [touched, setTouched] = useState<number[]>([]);
  const up = down.map((d, i) => (d ? -1 : i)).filter((i) => i >= 0);
  const write = () => {
    if (up.length < w) { setMsg(`write FAILED: only ${up.length} replicas up, need W=${w}`); setTouched([]); return; }
    const v = latest + 1, targets = up.slice(0, w);
    setVer(ver.map((x, i) => (targets.includes(i) ? v : x))); setLatest(v); setTouched(targets);
    setMsg(`write v${v} acknowledged by ${targets.map((i) => `R${i + 1}`).join(", ")}`);
  };
  const read = () => {
    if (up.length < r) { setMsg(`read FAILED: only ${up.length} replicas up, need R=${r}`); setTouched([]); return; }
    const targets = [...up].reverse().slice(0, r);                  // read from a different subset on purpose
    const best = Math.max(...targets.map((i) => ver[i]));
    setTouched(targets);
    setMsg(`read from ${targets.map((i) => `R${i + 1}`).join(", ")} → v${best} ${best === latest ? "(latest ✓)" : `(STALE, latest is v${latest})`}`);
  };
  return (
    <Lab title={`Quorum: N = ${N}`} controls={<>
      <label>W {w}<input type="range" min={1} max={N} value={w} onChange={(e) => setW(+e.target.value)} /></label>
      <label>R {r}<input type="range" min={1} max={N} value={r} onChange={(e) => setR(+e.target.value)} /></label>
      <Btn onClick={write}>write</Btn><Btn onClick={read}>read</Btn>
    </>} note={<><b style={{ color: w + r > N ? "var(--tone-creational)" : "#f87171" }}>R + W = {w + r} {w + r > N ? ">" : "≤"} N</b>: {w + r > N ? "every read overlaps the last write, so reads are strongly consistent." : "reads may miss the latest write (eventual consistency). Try W=1, R=1."} Click a replica to take it down. {msg && <><br />{msg}</>}</>}>
      <div className="viz-row">
        {ver.map((v, i) => (
          <button key={i} className={`cell ${touched.includes(i) ? "hot" : ""} ${down[i] ? "bad" : ""}`} style={{ minWidth: 72, height: 56, cursor: "pointer", flexDirection: "column" }}
            onClick={() => setDown(down.map((d, j) => (j === i ? !d : d)))} aria-label={`replica ${i + 1} ${down[i] ? "down" : "up"}, version ${v}`}>
            <span>R{i + 1}</span><small>{down[i] ? "DOWN" : `v${v}`}</small>
          </button>
        ))}
      </div>
    </Lab>
  );
}

/* ---------------- Kafka partitions & consumer groups ---------------- */
export function KafkaLab() {
  const P = 3;
  const [logs, setLogs] = useState<string[][]>(Array.from({ length: P }, () => []));
  const [offsets, setOffsets] = useState<number[]>(Array(P).fill(0));
  const [consumers, setConsumers] = useState(2);
  const [last, setLast] = useState("");
  const produce = (key: string) => {
    const p = fnv(key) % P;
    setLogs(logs.map((l, i) => (i === p ? [...l, key] : l)));
    setLast(`produced ${key} → partition ${p} (hash(key) % ${P})`);
  };
  const owner = (p: number) => (p % consumers);
  const consume = () => { setOffsets(logs.map((l) => l.length)); setLast(`each consumer read its partitions up to the end and committed offsets`); };
  return (
    <Lab title={`Kafka topic “orders” · ${P} partitions`} controls={<>
      {["order-1", "order-2", "order-3", "order-4"].map((k) => <Btn key={k} onClick={() => produce(k)}>{k}</Btn>)}
      <label>consumers {consumers}<input type="range" min={1} max={4} value={consumers} onChange={(e) => setConsumers(+e.target.value)} /></label>
      <Btn onClick={consume}>consume</Btn>
    </>} note={<>{last || "Produce events: the same key always lands in the same partition, so per-key order is kept."} {consumers > P && <b> With {consumers} consumers and {P} partitions, {consumers - P} consumer(s) sit idle.</b>}</>}>
      {logs.map((l, p) => (
        <div key={p} className="viz-row" style={{ alignItems: "center", marginBottom: 8 }}>
          <span className="cell" style={{ minWidth: 70, borderColor: PALETTE[owner(p)] }}>P{p} → C{owner(p) + 1}</span>
          {l.map((m, i) => <span key={i} className={`cell ${i >= offsets[p] ? "hot" : ""}`} title={`offset ${i}`} style={{ minWidth: 64 }}>{m}</span>)}
          {!l.length && <span className="muted" style={{ fontSize: 12 }}>empty</span>}
        </div>
      ))}
      <div className="viz-stats">{offsets.map((o, p) => <span key={p}>P{p} committed offset <b>{o}</b> / lag <b>{logs[p].length - o}</b></span>)}</div>
    </Lab>
  );
}
