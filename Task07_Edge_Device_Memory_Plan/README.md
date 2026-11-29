# Task 7 – Design a Memory-Management Plan from First Principles (10 marks)

## Stage 1 – Requirements
Device: 2 GB RAM, no swap. Tasks:
- Real-time control: must meet a strict deadline and must never incur a demand page fault in its critical loop.
- Machine-learning task: needs approximately 1.5 GB; may tolerate slower execution, but must not starve the control task.
- Logging task: can tolerate buffering and delayed writes; should use bounded memory and avoid blocking the control loop.

Measurable requirements to complete with your actual system:
1. Control-loop worst-case execution time (WCET) must be below its specified deadline [insert deadline].
2. All control-loop code/data/stack pages must be resident and prefaulted before entering real-time operation.
3. The ML task must have a memory budget that leaves headroom for kernel, drivers, control and logging.
4. Logging uses a bounded queue; when full it applies a defined back-pressure/drop policy.

## Stage 2 – Mechanism comparison
| Mechanism | Control task | ML task | Logging |
|---|---|---|---|
| Contiguous allocation | predictable placement but inflexible | difficult to grow | fixed buffer possible |
| Paging | lock/prefault critical pages; avoid faults in critical phase | flexible; can page under pressure | flexible |
| Segmentation | logical code/data/stack protection | useful logical regions, but external fragmentation | separate regions |
| Demand paging | unsuitable in hard real-time critical loop | useful when working set is smaller than virtual size | acceptable with buffering |

Recommended Linux plan: reserve CPU and memory budget for control, lock and prefault its critical pages (`mlockall`/`mlock` subject to privileges and limits), avoid allocation and filesystem I/O in the control loop, and use bounded queues. Limit ML memory and use tiled/batched processing. Keep logging asynchronous and bounded. `mlock()` does not by itself make Linux a hard real-time OS; scheduler latency, interrupts, drivers and kernel configuration still matter.

## Stage 3 – Implement and verify
Compile:
```bash
gcc -std=c11 -Wall -Wextra -O2 -pthread lock_memory.c -o lock_memory
./lock_memory
```
The program compares a page-touch loop before and after attempting `mlockall(MCL_CURRENT|MCL_FUTURE)`. It reports whether locking succeeded. The process may need an increased memlock limit; do not change system-wide settings without permission. The loop is only an educational microbenchmark, not a proof of worst-case real-time guarantees.

Run the page-replacement simulator from Task 5 with a combined reference trace representing control, ML and logging. Record the assumptions and show the fault count. Verify the control trace has no simulated faults when its working set is pinned within available frames.

## Stage 4 – Defend the design
If a fourth 500 MB task is added, the device's nominal RAM budget is exceeded once kernel, drivers, control, ML, logging and the new task are counted. The design must reject/defer the new task, reduce the ML working set/model, stream data in chunks, or upgrade RAM. Do not simply assume paging can protect hard deadlines.

Remaining limitation: standard Linux with memory locking is not a hard real-time guarantee. A certified/preempt-RT or dedicated RTOS design may be required for strict deterministic deadlines, with a reduced feature set and more integration effort.

## Alternative: RTOS without virtual memory
A real-time OS with statically allocated memory can provide predictable address translation and avoid demand page faults. It can improve WCET predictability, but the 2 GB budget still constrains the ML task and future expansion. Adding tasks requires careful static memory planning and may require redesign/rebuild. Compare measured control-loop latency and memory availability rather than claiming an RTOS automatically makes all tasks faster.
