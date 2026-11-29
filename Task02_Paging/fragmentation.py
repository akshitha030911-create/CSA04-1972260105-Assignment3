#!/usr/bin/env python3
import random
random.seed(2026)
sizes = [random.randint(1, 10_000_000) for _ in range(100)]
for page in (1024, 4096, 2 * 1024 * 1024):
    wasted = sum((-s) % page for s in sizes)
    print(f"page={page:>8} bytes  total_internal_waste={wasted:>12} bytes"
          f"  average={wasted/len(sizes):.1f} bytes/process")
