#include <stdio.h>

int main(void)
{
  volatile int temp = 0x12;
  int a = temp / 0;
  temp = 0x34;
  // volatile int a = 1 / 0; // divide by zero
  printf("Result: %d\n", a);
  return 0;
}
