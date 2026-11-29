#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include <unistd.h>

static double seconds(void) {
    struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t);
    return t.tv_sec+t.tv_nsec/1e9;
}
int main(int argc,char **argv) {
    size_t mib=argc>1?(size_t)strtoull(argv[1],NULL,10):128;
    int random_order=argc>2 && strcmp(argv[2],"random")==0;
    long page=sysconf(_SC_PAGESIZE);
    if(page<=0 || mib==0 || mib>4096){fprintf(stderr,"Use size 1..4096 MiB\n");return 1;}
    size_t bytes=mib*1024u*1024u, pages=(bytes+(size_t)page-1)/(size_t)page;
    unsigned char *mem=calloc(1,bytes);
    size_t *order=malloc(pages*sizeof *order);
    if(!mem||!order){perror("allocation");free(mem);free(order);return 1;}
    for(size_t i=0;i<pages;i++)order[i]=i;
    if(random_order) {
        unsigned seed=12345;
        for(size_t i=pages-1;i>0;i--){seed=1664525u*seed+1013904223u;size_t j=seed%(i+1);
            size_t tmp=order[i];order[i]=order[j];order[j]=tmp;}
    }
    double start=seconds();
    volatile unsigned long sum=0;
    for(size_t i=0;i<pages;i++){size_t off=order[i]*(size_t)page;if(off<bytes){mem[off]=(unsigned char)i;sum+=mem[off];}}
    printf("%s access: %zu MiB, %zu pages, %.6f seconds, checksum=%lu\n",
           random_order?"random":"sequential",mib,pages,seconds()-start,sum);
    free(order);free(mem);return 0;
}
