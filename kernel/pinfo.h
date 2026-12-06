#include "types.h"

struct pinfo {
    int pid;
    int ppid;
    int state;
    int queue;
    uint64 sz;
    char name[16];
};


