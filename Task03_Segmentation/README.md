# Task 3 – Segmentation (6 marks)

## Address translation
A logical address is (segment number, offset). The segment table stores a base and limit. If the segment number is invalid or offset is greater than/equal to its limit, the address is invalid and a protection fault is raised. Otherwise physical address = base + offset.

Compile/run:
```bash
gcc -std=c11 -Wall -Wextra segment_translate.c -o segment_translate
./segment_translate
```
The program translates eight sample addresses, including invalid offsets.

## Segmentation and protection
Segmentation matches a programmer's logical view: code, data, stack and other modules are distinct regions. Segment permissions can make code read-only and data writable; shared code segments can be mapped into multiple processes. Variable-sized segments can cause external fragmentation and may need compaction.

Pure paging avoids external fragmentation but can waste space inside the last page and does not naturally represent logical program units. Pure segmentation represents logical units but suffers external fragmentation. Segmentation with paging divides each segment into pages, combining logical protection with page-based physical allocation. Modern general-purpose systems rely mainly on paging because it supports efficient allocation, protection and virtual memory with fixed-size frames; x86 retains limited segmentation mechanisms, but 64-bit operating systems mostly use a flat address model.

## Linux evidence
Run a long-lived process and inspect it:
```bash
sleep 60 &
PID=$!
cat /proc/$PID/maps
kill "$PID"
```
Linux maps show virtual memory areas such as executable mappings, shared libraries, heap, stack and anonymous mappings. They are not a direct display of x86 logical segment-table entries.

## Fragmentation experiment
The included Python script simulates loading and removing 20 random-sized segments from a simple first-fit free-list model and reports total free space and largest free hole. It is a simplified educational model; record its assumptions.
```bash
python3 segment_fragmentation.py
```

## Alternative: pure paging
Pure paging removes external fragmentation, while internal waste remains at most one page minus one byte per allocation region. Page tables scale with mapped pages; address translation uses a TLB or page-table walk. Sharing/protection are implemented using page-table permissions and shared physical frames. Segment-level logical sharing may need to be represented through separate mapped regions and metadata.
