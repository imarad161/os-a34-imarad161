#include "kernel/types.h"
#include "kernel/vmstat.h"
#include "user/user.h"

int
main(void)
{
  struct vmstat st;

  if (vmstat(&st) < 0) {
    printf("vmstat failed\n");
    exit(1);
  }

  printf("Size: %lu\n", st.sz);
  printf("Resident pages: %lu\n", st.resident);
  printf("Lazy pages: %lu\n", st.lazy);
  printf("Page table pages: %lu\n", st.ptpages);
  printf("Free pages: %lu\n", st.freepages);

  if (st.resident + st.lazy == (st.sz + 4095) / 4096)
    printf("PASS: Page counts are correct\n");
  else
    printf("FAIL: Page counts are incorrect\n");
  char *p = sbrklazy(8192);

  if (p == (char *)-1) {
    printf("Lazy allocation failed\n");
    exit(1);
  }

  vmstat(&st);
  printf("Before touching memory:\n");
  printf("Resident: %lu, Lazy: %lu\n",
         st.resident, st.lazy);

  p[0] = 'A';
  p[4096] = 'B';

  vmstat(&st);
  printf("After touching memory:\n");
  printf("Resident: %lu, Lazy: %lu\n",
         st.resident, st.lazy);

  exit(0);
}

