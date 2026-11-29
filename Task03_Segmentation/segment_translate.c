#include <stdio.h>
#define SEGMENTS 4
typedef struct { unsigned base, limit; const char *name; } Segment;
static Segment table[SEGMENTS] = {
    {10000, 4000, "code"}, {20000, 2500, "data"},
    {30000, 1800, "heap"}, {50000, 3000, "stack"}
};
int main(void) {
    struct { int seg; unsigned off; } tests[] = {
        {0,0},{0,3999},{0,4000},{1,120},{1,2499},{2,1800},{3,2999},{4,10}
    };
    for (unsigned i=0;i<sizeof tests/sizeof tests[0];i++) {
        int s=tests[i].seg; unsigned off=tests[i].off;
        printf("(%d, %u) -> ",s,off);
        if (s<0 || s>=SEGMENTS) puts("invalid segment");
        else if (off>=table[s].limit) printf("protection fault: %s limit=%u\n",table[s].name,table[s].limit);
        else printf("physical address %u (%s)\n",table[s].base+off,table[s].name);
    }
    return 0;
}
