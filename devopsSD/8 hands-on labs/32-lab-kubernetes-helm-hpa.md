---
title: "Lab: Kubernetes Locally with kind, Helm & HPA"
group: Hands-on Labs
tone: project
level: Intermediate
difficulty: Intermediate
stack: kind · kubectl · Helm · metrics-server · k6
kind: project
tagline: Deploy your service to a local cluster with probes, resources, a Service, Ingress and an autoscaler, then load-test it.
---
## What you'll build
A local Kubernetes cluster running your app with proper probes and resources, exposed via Ingress, autoscaled by an HPA, and packaged as a Helm chart.

## What you'll learn
[Kubernetes architecture](/devops/10-kubernetes-architecture/) · [Workloads & networking](/devops/11-kubernetes-workloads-networking/) · [Autoscaling](/devops/12-autoscaling/) · [Scheduling](/devops/13-scheduling-bin-packing/)

## Stack & libraries
kind (Kubernetes in Docker), kubectl, Helm, ingress-nginx, metrics-server, k6, k9s (optional terminal UI).

## Milestones
- [ ] Create a kind cluster with an extra port mapping for ingress
- [ ] Load your image into kind (`kind load docker-image`)
- [ ] Apply the manifests below: Deployment with probes and resources, Service, HPA
- [ ] Install ingress-nginx and route `shortener.localtest.me` to the Service
- [ ] Install metrics-server; watch `kubectl get hpa -w`
- [ ] k6 load test; observe the HPA scale up, then down after cooldown
- [ ] Kill a Pod and a node container; watch self-healing
- [ ] Add a PodDisruptionBudget and topology spread constraints
- [ ] Convert the manifests to a Helm chart with values for dev and prod

## Done when
The app scales out under load and back in afterwards, survives Pod deletion with no failed requests, and deploys from a Helm chart.

## Stretch goals
KEDA scaling on a Redis/Kafka queue · NetworkPolicy default-deny · Prometheus + Grafana via kube-prometheus-stack.
