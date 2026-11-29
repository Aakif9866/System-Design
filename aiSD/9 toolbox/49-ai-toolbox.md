---
title: AI Toolbox — Models, Libraries & Infrastructure
group: Toolbox
tone: creational
level: Intermediate
kind: toolbox
tagline: What to reach for when building AI systems: model APIs, embeddings, vector stores, serving engines, agents, evals and observability.
---
## Model APIs (pick by quality, latency, cost, data terms)
| Tier | Example (Anthropic's current line) | Use for |
|---|---|---|
| Most capable | `claude-opus-5-5` | hard reasoning, agents, synthesis, establishing quality |
| Balanced | `claude-sonnet-5-5` | high-volume everyday tasks once evals show it holds |
| Fast & cheap | `claude-haiku-5-5` | classification, routing, query rewriting, judges |
Prices change; always check the provider's current pricing page and re-run your eval when switching models.

## SDKs and frameworks
| Need | Libraries |
|---|---|
| Model calls | official SDKs: `@anthropic-ai/sdk` (TS), `anthropic` (Python) — streaming, tool use, structured outputs, prompt caching |
| Agents | write the loop on the Messages API, an SDK tool runner, or a managed agent service; frameworks (LangGraph, etc.) when you need complex graphs |
| Tools & integrations | MCP SDKs (`@modelcontextprotocol/sdk`, `mcp` for Python) |
| Frontend streaming | Next.js route handlers + SSE |

## Retrieval
| Need | Options |
|---|---|
| Embeddings | Voyage AI, open models (BGE, E5, sentence-transformers) |
| Vector store | pgvector (start here), Qdrant, Weaviate, Milvus, Pinecone, FAISS/hnswlib (library) |
| Keyword search | Postgres full-text, OpenSearch/Elasticsearch, Meilisearch |
| Reranking | Voyage/Cohere rerank APIs, bge-reranker |
| Parsing | `unstructured`, PyMuPDF, `pdfjs`, Readability |

## Self-hosted serving
vLLM, TGI, TensorRT-LLM (GPU serving with continuous batching) · llama.cpp / Ollama (local, quantised) · Ray Serve / KServe (orchestration).

## Quality, safety, observability
| Need | Options |
|---|---|
| Evals | promptfoo, deepeval, Braintrust, Langfuse datasets, your own harness (lab 45) |
| Tracing | OpenTelemetry (GenAI conventions), Langfuse, LangSmith, Arize Phoenix |
| PII | Microsoft Presidio, regex + classifiers |
| Guardrails | input/output classifiers, schema validation, policy checks in tool code |

## Classic ML
pandas/polars, scikit-learn, LightGBM/XGBoost, PyTorch, `implicit` (recommenders), Feast (feature store), MLflow (tracking/registry), Airflow/Dagster (pipelines).

## Python environment rule for this repo
Use `uv`: `uv init`, `uv add <pkg>`, `uv run python script.py`. Commit `pyproject.toml` and `uv.lock`.

## Takeaway
Start with a capable hosted model + pgvector + Postgres full-text + an eval harness + tracing; add serving engines, vector DBs and frameworks only when measurements demand them.
