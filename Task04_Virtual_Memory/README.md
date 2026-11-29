# Task 4 – Virtual Memory and Demand Paging (8 marks)

## Demand paging
When a process accesses a page that is not resident, the CPU raises a page-fault exception. The kernel checks whether the address is valid and permitted, locates the page on disk or creates a zero-filled page, obtains a frame (evicting a victim if needed), reads/initializes the page, updates the page table/TLB, and restarts the faulting instruction. Invalid accesses are reported to the process rather than serviced.

For a 24 GB virtual working set on a 16 GB RAM laptop, demand paging can run the program if its active working set fits available physical memory and inactive pages can be backed by storage. If the active working set exceeds RAM, frequent faults and thrashing can make it unusably slow. Virtual address size is not the same as required resident RAM.

## EAT calculation
Memory access M=100 ns; page-fault service F=8 ms=8,000,000 ns. With page-fault probability p:
EAT=(1-p)M+pF.
Calculate for p=1/1000, 1/100000, 1/1000000 in the included script:
```bash
python3 eat_calculator.py
```
For a 10% slowdown limit, solve (1-p)100 + p*8,000,000 <= 110 ns. State the resulting maximum p.

## Copy-on-write and working set
After `fork()`, parent and child can initially map the same physical pages read-only. A write triggers a protection fault; the OS copies the page and maps the writer to the private copy. This avoids copying all pages at fork time. The working-set model estimates the pages a process has referenced in a recent window. If the sum of working sets exceeds available frames, the OS may thrash. Equal allocation gives each process a similar frame count; proportional allocation uses process size or working-set estimates.

## Experiments
`memory_access.c` touches a configurable memory region sequentially or in pseudo-random page order and reports elapsed time. Run with small sizes first:
```bash
gcc -std=c11 -Wall -Wextra memory_access.c -o memory_access
./memory_access 256 sequential
./memory_access 256 random
/usr/bin/time -v ./memory_access 512 random
```
Argument is MiB. Do not allocate more than your machine can safely handle. To study memory pressure, use a disposable VM or cgroup/ulimit limit; do not intentionally destabilize your primary computer. Record minor/major faults from `/usr/bin/time -v`.

`cow_fork.c` prints process memory statistics from `/proc/self/status` before and after the child writes to a private buffer. Measurements are approximate and OS-dependent:
```bash
gcc -std=c11 -Wall -Wextra cow_fork.c -o cow_fork
./cow_fork
```
The page-fault plot can be made with the page-replacement program in Task 5 for a chosen reference string and frame counts.

## Engineering conclusion
For an interactive imaging workflow, adding RAM can reduce page faults when the active working set truly exceeds available memory. Improving locality and processing images in tiles can often reduce the working set and improve performance without hardware cost. The best choice should be based on measured resident memory, major faults and elapsed time, not virtual size alone.

## Alternative: 32 GB RAM
A 32 GB system may hold more of the 24 GB working set in RAM and avoid much of the storage-backed paging, but it costs more and still cannot guarantee zero faults. Compare EAT using your measured p. The break-even argument should include purchase cost, expected workload duration and the performance penalty of paging.
