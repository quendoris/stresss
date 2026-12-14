#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct { uint8_t cpu, mem, pc, reg, cell, halted; } State;
typedef enum { CPU_ON, CPU_OFF, MEM_ON, MEM_OFF, STEP, EVENT_COUNT } Event;
typedef enum { CHANGED, NOOP, NO_CPU, NO_MEM, HALTED, ADVANCED } Outcome;
/* Immutable fixture: INC; STORE; INC; LOAD; HALT. */
static Outcome apply(State *s, Event e) {
    switch (e) {
    case CPU_ON: if (s->cpu) return NOOP; s->cpu=1; return CHANGED;
    case CPU_OFF: if (!s->cpu) return NOOP; s->cpu=0; return CHANGED;
    case MEM_ON: if (s->mem) return NOOP; s->mem=1; s->cell=0; return CHANGED;
    case MEM_OFF: if (!s->mem) return NOOP; s->mem=0; s->cell=0; return CHANGED;
    case STEP:
        if (!s->cpu) return NO_CPU;
        if (s->halted) return HALTED;
        switch (s->pc) {
        case 0: case 2: s->reg=(uint8_t)(s->reg+1u); break;
        case 1: if (!s->mem) return NO_MEM; s->cell=s->reg; break;
        case 3: if (!s->mem) return NO_MEM; s->reg=s->cell; break;
        case 4: s->halted=1; return ADVANCED;
        default: abort();
        }
        ++s->pc; return ADVANCED;
    default: abort();
    }
}
static int equal(State a, State b) {
    return a.cpu==b.cpu && a.mem==b.mem && a.pc==b.pc && a.reg==b.reg && a.cell==b.cell && a.halted==b.halted;
}
static void require(int condition) { if (!condition) abort(); }
static void print_state(State s) {
    printf("cpu=%u mem=%u pc=%u reg=%u cell=%u halted=%u", (unsigned)s.cpu,(unsigned)s.mem,(unsigned)s.pc,(unsigned)s.reg,(unsigned)s.cell,(unsigned)s.halted);
}
static void example(const char *name, const Event *events, size_t n) {
    State s={0}; printf("%s\n",name);
    for (size_t i=0;i<n;++i) {
        Outcome o=apply(&s,events[i]);
        printf("  event=%u outcome=%u ",(unsigned)events[i],(unsigned)o); print_state(s); puts("");
    }
}
static uint64_t histories, edges, counts[6];
static void explore(State s, unsigned depth) {
    if (!depth) { ++histories; return; }
    for (unsigned e=0;e<EVENT_COUNT;++e) {
        State a=s,b=s; Outcome oa=apply(&a,(Event)e),ob=apply(&b,(Event)e);
        require(oa==ob && equal(a,b));
        require(a.cpu<=1 && a.mem<=1 && a.halted<=1 && a.pc<=4);
        require(a.mem || a.cell==0);
        if (oa==NOOP || oa==NO_CPU || oa==NO_MEM || oa==HALTED) require(equal(a,s));
        if (e!=STEP) require(a.pc==s.pc && a.reg==s.reg && a.halted==s.halted);
        if (e==STEP) require(a.cpu==s.cpu && a.mem==s.mem);
        ++edges; ++counts[oa]; explore(a,depth-1);
    }
}
int main(void) {
    const Event a[]={CPU_ON,MEM_ON,STEP,STEP,MEM_OFF,MEM_ON,STEP,STEP,STEP};
    const Event b[]={CPU_ON,MEM_ON,STEP,STEP,STEP,STEP,MEM_OFF,MEM_ON,STEP};
    const Event c[]={STEP,CPU_ON,STEP,STEP,MEM_ON,STEP,CPU_OFF,STEP,CPU_ON,STEP,STEP,STEP};
    puts("S000 simulated; event CPU_ON=0 CPU_OFF=1 MEM_ON=2 MEM_OFF=3 STEP=4");
    puts("outcome CHANGED=0 NOOP=1 NO_CPU=2 NO_MEM=3 HALTED=4 ADVANCED=5");
    example("A",a,sizeof a/sizeof a[0]); example("B",b,sizeof b/sizeof b[0]); example("C",c,sizeof c/sizeof c[0]);
    State x={0},y={0};
    for(size_t i=0;i<sizeof a/sizeof a[0];++i) apply(&x,a[i]);
    for(size_t i=0;i<sizeof b/sizeof b[0];++i) apply(&y,b[i]);
    require(x.halted && y.halted && x.reg==0 && y.reg==1 && x.cpu==y.cpu && x.mem==y.mem);
    explore((State){0},8);
    printf("depth=8 histories=%llu prefix_edges=%llu\n",(unsigned long long)histories,(unsigned long long)edges);
    for(unsigned i=0;i<6;++i) printf("outcome[%u]=%llu\n",i,(unsigned long long)counts[i]);
    return 0;
}
