#!/usr/bin/env python3

import json
import sys
from pathlib import Path

# Minimal starter: reads one or more latency.json files and prints a markdown table.

def main(paths):
    rows = []
    for p in paths:
        data = json.loads(Path(p).read_text())
        rows.append(data)

    rows.sort(key=lambda r: (r.get("kernel", ""), r.get("paths", 0)))

    print("| kernel | paths | samples | p50 (us) | p99 (us) | mean (us) | stdev (us) |")
    print("|---|---:|---:|---:|---:|---:|---:|")
    for r in rows:
        p50 = r["p50_ns"] / 1000.0
        p99 = r["p99_ns"] / 1000.0
        mean = r["mean_ns"] / 1000.0
        stdev = r["stdev_ns"] / 1000.0
        print(f"| {r['kernel']} | {r['paths']} | {r['samples']} | {p50:.2f} | {p99:.2f} | {mean:.2f} | {stdev:.2f} |")


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: plot_results.py latency_aos.json latency_soa.json", file=sys.stderr)
        raise SystemExit(2)
    main(sys.argv[1:])

