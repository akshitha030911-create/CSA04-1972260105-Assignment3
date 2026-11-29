#!/usr/bin/env python3
import random
random.seed(37)
# One-dimensional free-list simulator; first-fit allocation and coalescing on free.
TOTAL = 100_000
free = [(0, TOTAL)]
allocated = {}
sizes = [random.randint(500, 9000) for _ in range(20)]
def alloc(key, size):
    global free
    for i, (start, length) in enumerate(free):
        if length >= size:
            allocated[key] = (start, size)
            if length == size: free.pop(i)
            else: free[i] = (start + size, length - size)
            return True
    return False
def release(key):
    global free
    start, size = allocated.pop(key)
    free.append((start, size)); free.sort()
    merged=[]
    for a,n in free:
        if merged and merged[-1][0]+merged[-1][1] == a:
            merged[-1]=(merged[-1][0], merged[-1][1]+n)
        else: merged.append((a,n))
    free=merged
for i,s in enumerate(sizes):
    print(f"allocate segment {i}: {s} -> {'ok' if alloc(i,s) else 'failed'}")
for i in range(0,20,2):
    if i in allocated: release(i)
total_free=sum(n for _,n in free)
largest=max((n for _,n in free),default=0)
print(f"after freeing every second segment: total free={total_free}, largest hole={largest}")
print("External fragmentation indicator (total free - largest hole):", total_free-largest)
