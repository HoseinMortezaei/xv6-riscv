
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define TEST_TICKS 400

int
main(void)
{
  int p1, p2;

  printf("CFS CPU share test started\n");

  p1 = fork();
  if (p1 < 0)
    exit(1);

  if (p1 == 0) {
    volatile unsigned long x = 0;


    int start = uptime();

    while (uptime() - start < TEST_TICKS)
      x++;

    printf("nice=0 CPU ticks: %d , %lu\n",
           (int)getcputicks(),x);
    exit(0);
  }

  if (setnice(p1, 0) < 0)
    printf("setnice p1 failed\n");

  p2 = fork();
  if (p2 < 0)
    exit(1);

  if (p2 == 0) {
    volatile unsigned long x = 0;

    int start = uptime();

    while (uptime() - start < TEST_TICKS)
      x++;

    printf("nice=5 CPU ticks: %d , %lu\n",
           (int)getcputicks(),x);
    exit(0);
  }

  if (setnice(p2, 5) < 0)
    printf("setnice p2 failed\n");

  wait(0);
  wait(0);

  printf("CFS CPU share test finished\n");
  exit(0);
}
