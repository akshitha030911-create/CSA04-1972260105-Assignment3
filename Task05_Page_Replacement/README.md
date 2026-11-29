# Task 5 – Page-Replacement Techniques (8 marks)

## Algorithms
- FIFO evicts the page that entered memory earliest. It is simple but can show Belady's anomaly.
- LRU evicts the page whose most recent use was furthest in the past. It uses the stack property and does not show Belady's anomaly, but exact LRU needs timestamps/list updates or hardware support.
- Optimal evicts the page whose next use is furthest in the future (or never occurs). It is a theoretical lower bound because future references are not known at runtime.
- Clock/second-chance stores a reference bit per frame. On eviction, the hand clears set bits and advances; the first zero-bit frame is selected. It approximates LRU with low per-reference overhead.

Compile/run:
```bash
gcc -std=c11 -Wall -Wextra page_replacement.c -o page_replacement
./page_replacement
```
The program completes the supplied LRU TODO and reports FIFO/LRU/Optimal faults for 3 and 4 frames, and the FIFO Belady string.

## Experimental investigation
```bash
gcc -std=c11 -O2 -Wall -Wextra page_replacement.c -o page_replacement
./page_replacement --benchmark
```
The benchmark generates a repeatable locality-biased reference string and a random string, compares algorithms for 3–10 frames and reports elapsed CPU time. Run at least 100,000 references as specified. For graphs, save the output as CSV and plot faults against frame count in a spreadsheet or Python. Do not claim measurements until you have run it.

## Complexity
For a reference string of length L and F frames:
- FIFO: O(L) time with a circular queue, O(F) space.
- LRU in this educational implementation: O(LF) time because finding a page and oldest timestamp scans frames; O(F) space. A hash map plus linked list can give O(L) expected time.
- Optimal: O(L²F) in this straightforward look-ahead implementation; O(F) space. It is an offline benchmark, not an implementable online policy.
- Clock: O(L + total hand advances), O(F) space; a single eviction can scan up to O(F) frames.

## Evaluation
With strong locality, LRU and clock often perform well because recently used pages are likely to be reused. For random access, locality is weak and all online policies may incur many faults. Recommend clock or a practical LRU approximation for a general web server, validated with the actual workload. Explain why the theoretical Optimal result is only a comparison bound.
