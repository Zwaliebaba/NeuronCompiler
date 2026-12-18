/* main.c — the ncc entry point. Everything else is in DriverMain, so that the tests can call it. */
#include "driver.h"

int main(int argc, char** argv)
{
  return DriverMain(argc - 1, (const char* const*)(argv + 1));
}
