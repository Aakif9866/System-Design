"use client";
import { useRef, useState } from "react";
import { Btn, Lab, PALETTE, useInterval } from "./shared";

/* ---------------- Rate limiter ---------------- */
type Algo = "token" | "fixed" | "sliding";
const LIMIT = 5, WINDOW = 3000;   // 5 requests per 3 seconds
export function RateLimiterLab() {
  const [algo, setAlgo] = useState<Algo>("token");
  const [history, setHistory] = useState<{ t: number; ok: boolean }[]>([]);
  const [, tick] = useState(0);
  const st = useRef({ tokens: LIMIT, last: Date.now(), windowStart: Date.now(), count: 0, log: [] as number[] });
  useInterval(() => tick((n) => n + 1), 200);

  const allow = (now: number) => {
    const s = st.current;
    if (algo === "token") {
      s.tokens = Math.min(LIMIT, s.tokens + ((now - s.last) / WINDOW) * LIMIT); s.last = now;
      if (s.tokens >= 1) { s.tokens -= 1; return true; } return false;
    }
    if (algo === "fixed") {
      if (now - s.windowStart >= WINDOW) { s.windowStart = now - ((now - s.windowStart) % WINDOW); s.count = 0; }
      return ++s.count <= LIMIT;
    }
    s.log = s.log.filter((t) => t > now - WINDOW);
    if (s.log.length >= LIMIT) return false;
    s.log.push(now); return true;
  };
  const send = (n: number) => {
    const now = Date.now();
    setHistory((h) => [...h, ...Array.from({ length: n }, () => ({ t: now, ok: allow(now) }))].slice(-30));
  };
  const reset = (a: Algo) => { setAlgo(a); setHistory([]); st.current = { tokens: LIMIT, last: Date.now(), windowStart: Date.now(), count: 0, log: [] }; };

  const s = st.current, now = Date.now();
  const level = algo === "token" ? Math.min(LIMIT, s.tokens + ((now - s.last) / WINDOW) * LIMIT) / LIMIT
    : algo === "fixed" ? Math.max(0, LIMIT - (now - s.windowStart >= WINDOW ? 0 : s.count)) / LIMIT
    : (LIMIT - s.log.filter((t) => t > now - WINDOW).length) / LIMIT;
  const okCount = history.filter((h) => h.ok).length;
  return (
    <Lab title="Rate limiter: 5 requests / 3 s" controls={<>
      {(["token", "fixed", "sliding"] as Algo[]).map((a) => <Btn key={a} on={algo === a} onClick={() => reset(a)}>{a === "token" ? "Token bucket" : a === "fixed" ? "Fixed window" : "Sliding log"}</Btn>)}
      <Btn onClick={() => send(1)}>send 1</Btn><Btn onClick={() => send(8)}>burst ×8</Btn>
    </>} note={algo === "token" ? "Tokens refill continuously; a full bucket allows a burst of 5, then about one request every 0.6 s." : algo === "fixed" ? "The counter resets at each window boundary. Burst at the end of one window and the start of the next to get 10 through." : "Exact: counts requests in the last 3 seconds. Uses memory per request."}>
      <div className="meter" style={{ marginBottom: 12 }}><div className="meter-bar" style={{ height: 12 }}><span style={{ width: `${level * 100}%` }} /></div><small>{algo === "token" ? `${(level * LIMIT).toFixed(1)} tokens` : `${Math.round(level * LIMIT)} left in window`}</small></div>
      <div className="viz-row" aria-live="polite">{history.map((h, i) => <span key={i} className={`cell ${h.ok ? "hot" : "bad"}`} style={{ minWidth: 30, height: 30 }}>{h.ok ? "✓" : "429"}</span>)}</div>
      <div className="viz-stats"><span>allowed <b>{okCount}</b></span><span>rejected <b>{history.length - okCount}</b></span></div>
    </Lab>
  );
}

/* ---------------- Load balancer ---------------- */
type LB = "rr" | "weighted" | "least" | "iphash";
export function LoadBalancerLab() {
  const servers = [{ name: "A", weight: 1 }, { name: "B", weight: 3 }, { name: "C", weight: 1 }];
  const [algo, setAlgo] = useState<LB>("rr");
  const [conns, setConns] = useState([0, 0, 0]);
  const [total, setTotal] = useState([0, 0, 0]);
  const [log, setLog] = useState<number[]>([]);
  const rr = useRef(0);
  useInterval(() => setConns((c) => c.map((x) => Math.max(0, x - 1))), 700);   // requests finish over time

  const pick = (client: number, live: number[]) => {
    if (algo === "rr") return rr.current++ % 3;
    if (algo === "weighted") { const slots = servers.flatMap((s, i) => Array(s.weight).fill(i)); return slots[rr.current++ % slots.length]; }
    if (algo === "least") return live.indexOf(Math.min(...live));
    return client % 3;                                            // ip hash: sticky per client
  };
  const send = (n: number) => {
    const live = [...conns], tot = [...total], picks: number[] = [];
    for (let i = 0; i < n; i++) {
      const client = Math.floor(Math.random() * 4);
      const s = pick(client, live);
      live[s] += 1 + (i % 3 === 0 ? 2 : 0); tot[s]++; picks.push(s);           // some requests are heavier
    }
    setConns(live); setTotal(tot); setLog((l) => [...l, ...picks].slice(-24));
  };
  return (
    <Lab title="Load balancer algorithms" controls={<>
      {([["rr", "Round robin"], ["weighted", "Weighted RR"], ["least", "Least conns"], ["iphash", "IP hash"]] as [LB, string][]).map(([a, l]) => (
        <Btn key={a} on={algo === a} onClick={() => { setAlgo(a); setTotal([0, 0, 0]); setLog([]); rr.current = 0; }}>{l}</Btn>
      ))}
      <Btn onClick={() => send(1)}>1 request</Btn><Btn onClick={() => send(10)}>10 requests</Btn>
    </>} note="B has weight 3 (a bigger machine). Active connections drain over time; least-connections reacts to that, the static algorithms don't.">
      {servers.map((s, i) => (
        <div key={s.name} className="bar-row">
          <span className="bar-label" style={{ color: PALETTE[i] }}>Server {s.name} (w{s.weight})</span>
          <div className="meter-bar" style={{ height: 12 }}><span style={{ width: `${Math.min(100, conns[i] * 8)}%`, background: PALETTE[i] }} /></div>
          <span className="bar-value">{conns[i]} active · {total[i]} total</span>
        </div>
      ))}
      <div className="viz-row" style={{ marginTop: 10 }}>{log.map((s, i) => <span key={i} className="cell" style={{ minWidth: 28, height: 28, color: PALETTE[s], borderColor: PALETTE[s] }}>{servers[s].name}</span>)}</div>
    </Lab>
  );
}

/* ---------------- Circuit breaker ---------------- */
type CB = "CLOSED" | "OPEN" | "HALF-OPEN";
export function CircuitBreakerLab() {
  const [healthy, setHealthy] = useState(true);
  const [state, setState] = useState<CB>("CLOSED");
  const [failures, setFailures] = useState(0);
  const [openedAt, setOpenedAt] = useState(0);
  const [running, setRunning] = useState(true);
  const [events, setEvents] = useState<{ r: string; ok: boolean }[]>([]);
  const THRESHOLD = 3, COOLDOWN = 4000;
  const push = (r: string, ok: boolean) => setEvents((e) => [...e, { r, ok }].slice(-18));

  useInterval(() => {
    const now = Date.now();
    if (state === "OPEN") {
      if (now - openedAt < COOLDOWN) { push("fast-fail", false); return; }
      setState("HALF-OPEN");
      return;
    }
    const ok = healthy && Math.random() > 0.1;
    if (ok) { push("200", true); setFailures(0); if (state === "HALF-OPEN") setState("CLOSED"); return; }
    push("timeout", false);
    if (state === "HALF-OPEN" || failures + 1 >= THRESHOLD) { setState("OPEN"); setOpenedAt(now); setFailures(0); }
    else setFailures(failures + 1);
  }, running ? 700 : null);

  const nodes: [CB, number][] = [["CLOSED", 70], ["OPEN", 250], ["HALF-OPEN", 430]];
  const cool = state === "OPEN" ? Math.min(1, (Date.now() - openedAt) / COOLDOWN) : 0;
  return (
    <Lab title="Circuit breaker" controls={<>
      <Btn on={!healthy} onClick={() => setHealthy(!healthy)}>{healthy ? "break payment-service" : "fix payment-service"}</Btn>
      <Btn onClick={() => setRunning(!running)}>{running ? "pause" : "resume"}</Btn>
    </>} note={`After ${THRESHOLD} failures the breaker OPENS and fails fast for ${COOLDOWN / 1000}s. Then it lets one trial request through (HALF-OPEN): success closes it, failure re-opens it.`}>
      <svg viewBox="0 0 500 120" role="img" aria-label={`breaker state ${state}`}>
        <path d="M110 50 H210 M290 50 H390" stroke="var(--border-strong)" strokeWidth={2} markerEnd="url(#arr)" />
        <path d="M430 80 Q250 140 70 80" fill="none" stroke="var(--border-strong)" strokeWidth={2} markerEnd="url(#arr)" />
        <defs><marker id="arr" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="6" markerHeight="6" orient="auto"><path d="M0 0 L10 5 L0 10z" fill="var(--muted)" /></marker></defs>
        {nodes.map(([n, x]) => (
          <g key={n}>
            <rect x={x - 48} y={28} width={96} height={44} rx={10} fill={state === n ? "var(--accent-soft)" : "var(--surface)"} stroke={state === n ? "var(--c)" : "var(--border-strong)"} strokeWidth={2} />
            <text x={x} y={55} textAnchor="middle" fontSize={12} fill={state === n ? "var(--c)" : "var(--muted)"}>{n}</text>
          </g>
        ))}
        {state === "OPEN" && <rect x={202} y={78} width={96 * cool} height={4} fill="var(--c)" />}
        <text x={160} y={42} textAnchor="middle" fontSize={10} fill="var(--muted)">{THRESHOLD} fails</text>
        <text x={340} y={42} textAnchor="middle" fontSize={10} fill="var(--muted)">cool-down</text>
        <text x={250} y={112} textAnchor="middle" fontSize={10} fill="var(--muted)">trial succeeds</text>
      </svg>
      <div className="viz-row" aria-live="polite">{events.map((e, i) => <span key={i} className={`cell ${e.ok ? "hot" : "bad"}`} style={{ minWidth: 48, height: 28, fontSize: 10 }}>{e.r}</span>)}</div>
      <div className="viz-stats"><span>state <b>{state}</b></span><span>consecutive failures <b>{failures}</b></span><span>dependency <b>{healthy ? "healthy" : "down"}</b></span></div>
    </Lab>
  );
}
