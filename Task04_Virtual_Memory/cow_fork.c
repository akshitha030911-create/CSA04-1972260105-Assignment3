#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MIB 32
static unsigned char area[MIB*1024*1024];
static void show_status(const char *label) {
    FILE *f=fopen("/proc/self/status","r");
    if(!f){perror("status");return;}
    char line[256]; printf("%s\n",label);
    while(fgets(line,sizeof line,f))
        if(!strncmp(line,"VmSize:",7)||!strncmp(line,"VmRSS:",6)||!strncmp(line,"RssAnon:",8)||!strncmp(line,"VmPTE:",6))
            fputs(line,stdout);
    fclose(f);
}
int main(void) {
    for(size_t i=0;i<sizeof area;i+=4096) area[i]=1;
    show_status("parent before fork");
    pid_t pid=fork();
    if(pid<0){perror("fork");return 1;}
    if(pid==0) {
        show_status("child immediately after fork");
        for(size_t i=0;i<sizeof area;i+=4096) area[i]=2;
        show_status("child after writing every page (COW copies)");
        _exit(0);
    }
    waitpid(pid,NULL,0);
    show_status("parent after child exits");
    return 0;
}
