#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAXF 16
#define LEN 100000

static int find_page(const int f[], int n, int page) {
    for(int i=0;i<n;i++) if(f[i]==page) return i;
    return -1;
}
static int fifo(const int ref[],int len,int frames) {
    int f[MAXF],used=0,next=0,faults=0;
    for(int i=0;i<len;i++){
        if(find_page(f,used,ref[i])>=0) continue;
        faults++;
        if(used<frames) f[used++]=ref[i];
        else {f[next]=ref[i];next=(next+1)%frames;}
    }
    return faults;
}
static int lru(const int ref[],int len,int frames) {
    int f[MAXF],last[MAXF],used=0,faults=0;
    for(int i=0;i<len;i++){
        int k=find_page(f,used,ref[i]);
        if(k>=0){last[k]=i;continue;}
        faults++;
        if(used<frames){k=used++;f[k]=ref[i];}
        else {
            k=0;
            for(int j=1;j<frames;j++) if(last[j]<last[k]) k=j;
            f[k]=ref[i];
        }
        last[k]=i;
    }
    return faults;
}
static int optimal(const int ref[],int len,int frames) {
    int f[MAXF],used=0,faults=0;
    for(int i=0;i<len;i++){
        if(find_page(f,used,ref[i])>=0)continue;
        faults++;
        if(used<frames){f[used++]=ref[i];continue;}
        int victim=0,farthest=-1;
        for(int j=0;j<frames;j++){
            int next=len;
            for(int t=i+1;t<len;t++) if(ref[t]==f[j]){next=t;break;}
            if(next>farthest){farthest=next;victim=j;}
        }
        f[victim]=ref[i];
    }
    return faults;
}
static int clock_alg(const int ref[],int len,int frames) {
    int f[MAXF],bit[MAXF]={0},used=0,hand=0,faults=0;
    for(int i=0;i<len;i++){
        int k=find_page(f,used,ref[i]);
        if(k>=0){bit[k]=1;continue;}
        faults++;
        if(used<frames){f[used]=ref[i];bit[used]=1;used++;}
        else {
            while(bit[hand]){bit[hand]=0;hand=(hand+1)%frames;}
            f[hand]=ref[i];bit[hand]=1;hand=(hand+1)%frames;
        }
    }
    return faults;
}
static void run_given(void) {
    int ref[]={7,0,1,2,0,3,0,4,2,3,0,3,2,1,2,0,1,7,0,1};
    int b[]={1,2,3,4,1,2,5,1,2,3,4,5};
    int len=(int)(sizeof ref/sizeof ref[0]);
    for(int fr=3;fr<=4;fr++)
        printf("%d frames: FIFO %d, LRU %d, Optimal %d\n",fr,
               fifo(ref,len,fr),lru(ref,len,fr),optimal(ref,len,fr));
    printf("Belady string, FIFO: 3 frames %d faults, 4 frames %d faults\n",
           fifo(b,12,3),fifo(b,12,4));
}
static void benchmark(void) {
    int *local=malloc(LEN*sizeof *local),*random=malloc(LEN*sizeof *random);
    if(!local||!random){perror("malloc");exit(1);}
    unsigned x=98765;
    for(int i=0;i<LEN;i++){
        x=1664525u*x+1013904223u;
        local[i]=(i%10<8)?(int)((x>>16)%12):(int)((x>>16)%100);
        random[i]=(int)((x>>16)%100);
    }
    puts("pattern,frames,FIFO,LRU,Optimal,Clock");
    for(int f=3;f<=10;f++){
        printf("locality,%d,%d,%d,%d,%d\n",f,fifo(local,LEN,f),lru(local,LEN,f),optimal(local,LEN,f),clock_alg(local,LEN,f));
        printf("random,%d,%d,%d,%d,%d\n",f,fifo(random,LEN,f),lru(random,LEN,f),optimal(random,LEN,f),clock_alg(random,LEN,f));
    }
    clock_t a=clock(); volatile int v=fifo(local,LEN,6); (void)v;
    clock_t b=clock(); volatile int w=lru(local,LEN,6); (void)w;
    clock_t c=clock(); volatile int z=clock_alg(local,LEN,6); (void)z;
    printf("CPU seconds at 6 frames: FIFO %.6f LRU %.6f Clock %.6f\n",
           (double)(b-a)/CLOCKS_PER_SEC,(double)(c-b)/CLOCKS_PER_SEC,(double)(clock()-c)/CLOCKS_PER_SEC);
    free(local);free(random);
}
int main(int argc,char **argv) {
    if(argc>1 && strcmp(argv[1],"--benchmark")==0) benchmark();
    else run_given();
    return 0;
}
