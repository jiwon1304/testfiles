#include <iostream>

int main()
{
try
{
  int* Ptr = 0;
  *Ptr = 1; // null pointer dereference
}
catch(std::exception& e)
{
  std::cerr << "Null Pointer exception caught!\n";
  return -1;
}
  return 0;
}
