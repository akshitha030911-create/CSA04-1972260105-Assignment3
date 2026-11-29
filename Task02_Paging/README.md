# Task 2 – Paging (8 marks)

## Core ideas
Contiguous allocation can leave external fragmentation: free memory is split into separated holes, so a large contiguous request can fail even when total free memory is sufficient. Paging divides virtual memory into fixed-size pages and physical memory into frames; any page can occupy any free frame, eliminating external fragmentation for ordinary page allocation. The final page of a process may be only partly used, so internal fragmentation remains.

The completed `page_translate.c` splits logical address `a` into `page=a/PAGE_SIZE` and `offset=a%PAGE_SIZE`. It checks table bounds, checks whether the page is resident, and calculates `frame*PAGE_SIZE+offset`.

Compile/run:
```bash
gcc -std=c11 -Wall -Wextra page_translate.c -o page_translate
./page_translate
```
Then change `PAGE_SIZE` to 2048 and rerun. Recalculate each page, offset and physical address by hand first.

## Page-table size calculations
With 4 KB pages, offset bits = 12.
- 32-bit virtual address: 20 VPN bits, 2^20 entries in a single-level table. At 4 bytes per PTE: 4 MiB per process.
- 48-bit virtual address: 36 VPN bits, 2^36 entries. At 8 bytes per PTE: 512 GiB for a flat table. Real systems use multi-level/sparse structures; do not allocate this flat table.

State your PTE-size assumption because hardware and OS formats differ.

## Effective access time
For memory access time M and TLB hit ratio h, assuming a TLB lookup costs ε and a hit needs one memory access while a miss needs a page-table memory access plus data access:
EAT = h(ε+M) + (1-h)(ε+2M). If ε is treated as negligible, EAT = hM + (1-h)2M. State your assumptions.

## Page-size evaluation
- 1 KB: lower average internal waste, but more PTEs and potentially more TLB pressure.
- 4 KB: common compromise and the page size returned by many Linux systems.
- 2 MB huge pages: fewer translations and can help large sequential workloads, but increase internal waste and make fine-grained allocation less flexible.

Multi-level page tables allocate lower levels only for populated address regions. Hashed page tables use a hash of the virtual page number to find a mapping, useful for large address spaces. Inverted page tables keep one entry per physical frame, reducing table size relative to virtual address size but making lookup more involved. Protection bits control read/write/execute permissions; shared mappings let processes map the same physical page (for example shared libraries) at different virtual addresses.

## Experimental commands
```bash
getconf PAGESIZE
/usr/bin/time -v ./page_translate
```
For a 100-process internal-fragmentation experiment, the included `fragmentation.py` uses a fixed random seed for repeatability and compares 1 KB, 4 KB and 2 MB pages. It reports aggregate wasted bytes and average waste. For TLB hit ratios 80%, 95%, 99%, use the formula above and show your assumed TLB lookup time.

## Alternative: inverted page table
An inverted page table has roughly one entry per physical frame, so storage scales with physical memory rather than each process's virtual address space. Translation may use a hash lookup over (PID, virtual page number), with expected O(1) lookup under a good hash function but collision handling and synchronization overhead. A multi-level page table uses a walk of levels (O(levels), usually a small fixed number) and can be faster with TLB hits, but its total allocated entries scale with mapped virtual regions.
