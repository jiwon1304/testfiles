#include <iostream>

int main()
{
try
{
  std::cout << "Attempting to divide by zero...\n";
  int a = 1/0;
  std::cout << "Result: " << a << "\n";
}
catch(std::exception& e)
{
  std::cerr << "Divide By Zero exception caught!\n";
  return -1;
}
  return 0;
}