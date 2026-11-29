#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/mman.h>
#include <unistd.h>
#include <errno.h>

#define MIB 8
static unsigned char area[MIB*1024*1024];
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
static double touch_pages(long page){
    volatile unsigned long sum=0; double start=now();
    for(size_t i=0;i<sizeof area;i+=(size_t)page){area[i]++;sum+=area[i];}
    (void)sum; return now()-start;
}
int main(void){
    long page=sysconf(_SC_PAGESIZE);
    if(page<=0){fprintf(stderr,"Could not determine page size\n");return 1;}
    printf("page size=%ld bytes, test region=%d MiB\n",page,MIB);
    double before=touch_pages(page);
    printf("first page-touch pass: %.9f seconds\n",before);
    if(mlockall(MCL_CURRENT|MCL_FUTURE)==0){
        puts("mlockall succeeded");
        double after=touch_pages(page);
        printf("page-touch pass after locking: %.9f seconds\n",after);
        munlockall();
    } else {
        printf("mlockall unavailable: %s\n",strerror(errno));
        puts("Run without elevated privileges and record this limitation; do not assume locking succeeded.");
    }
    return 0;
}
