#include "utility/resource/include/resource.h"

#include <stdio.h>
#include <thread>
#include <chrono>

int main()
{
  /* Resource check Logic*/
  for (int i = 0; i < 5; i++)
  {
    double memory_usage = getMemoryUsage();
    double cpu_usage    = getCPUUsage();

    printf("Memory Usage: %.2f%%\n", memory_usage);
    printf("CPU Usage: %.2f%%\n", cpu_usage);

    std::this_thread::sleep_for(std::chrono::seconds(1));
  }
}
