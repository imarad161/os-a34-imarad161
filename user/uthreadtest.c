#include "kernel/types.h"
#include "user/user.h"

void thread_init(void);
int thread_create(void (*fn)(void *), void *arg);
void thread_yield(void);
int thread_join(int tid);
int thread_self(void);

struct mutex {
  int locked;
};

void mutex_lock(struct mutex *m);
void mutex_unlock(struct mutex *m);

static struct mutex lock;
static int counter = 0;

void
worker(void *arg)
{
  for (int i = 0; i < 5; i++) {
    mutex_lock(&lock);

    int value = counter;
    thread_yield();
    counter = value + 1;

    printf("Thread %d: counter = %d\n",
           thread_self(), counter);

    mutex_unlock(&lock);
    thread_yield();
  }
}

int
main(void)
{
  thread_init();

  int t1 = thread_create(worker, 0);
  int t2 = thread_create(worker, 0);

  if (t1 < 0 || t2 < 0) {
    printf("FAIL: Thread creation\n");
    exit(1);
  }

  printf("Created threads %d and %d\n", t1, t2);

  if (thread_join(t1) != 0 ||
      thread_join(t2) != 0) {
    printf("FAIL: Thread join\n");
    exit(1);
  }

  printf("Final counter: %d\n", counter);

  if (counter == 10)
    printf("PASS: Threads and mutex\n");
  else
    printf("FAIL: Incorrect counter\n");

  int t3 = thread_create(worker, 0);

  if (t3 == t1 && thread_join(t3) == 0 &&
      counter == 15)
    printf("PASS: Thread slot reuse\n");
  else
    printf("FAIL: Thread slot reuse\n");

  exit(0);
}
