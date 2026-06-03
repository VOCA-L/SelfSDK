#include "utility/resource/include/resource.h"

#include <stdbool.h>

double getMemoryUsage()
{
#ifdef _WIN32
  MEMORYSTATUSEX memInfo;
  memInfo.dwLength = sizeof(MEMORYSTATUSEX);
  if (GlobalMemoryStatusEx(&memInfo))
  {
    // (Total physical memory - Available physical memory) / Total physical memory * 100
    double total = (double)memInfo.ullTotalPhys;
    double avail = (double)memInfo.ullAvailPhys;
    return ((total - avail) / total) * 100.0;
  }
  else
  {
    return -1.0;
  }
#elif __linux__
  FILE* fp = fopen("/proc/meminfo", "r");
  if (fp == NULL)
    return -1.0;

  char               buffer[256];
  unsigned long long total_mem = 0, avail_mem = 0;

  while (fgets(buffer, sizeof(buffer), fp))
  {
    if (strncmp(buffer, "MemTotal:", 9) == 0)
    {
      sscanf(buffer, "%*s %llu", &total_mem);
    }
    else if (strncmp(buffer, "MemAvailable:", 13) == 0)
    {
      sscanf(buffer, "%*s %llu", &avail_mem);
    }
  }
  fclose(fp);

  if (total_mem == 0)
    return -1.0;
  return ((double)(total_mem - avail_mem) / (double)total_mem) * 100.0;
#endif
}

double getCPUUsage()
{
#ifdef _WIN32
  static FILETIME prev_idle, prev_kernel, prev_user;
  static int      first_call = 1;
  FILETIME        idle, kernel, user;

  if (!GetSystemTimes(&idle, &kernel, &user))
    return -1.0;

  if (first_call)
  {
    prev_idle   = idle;
    prev_kernel = kernel;
    prev_user   = user;
    first_call  = 0;
    return 0.0;  // 첫 호출 시에는 비교할 이전 데이터가 없으므로 0 반환
  }

  // 시간 차이 계산을 위해 64비트 정수로 변환
  ULARGE_INTEGER sys_idle, sys_kernel, sys_user;
  ULARGE_INTEGER p_sys_idle, p_sys_kernel, p_sys_user;

  sys_idle.LowPart    = idle.dwLowDateTime;
  sys_idle.HighPart   = idle.dwHighDateTime;
  sys_kernel.LowPart  = kernel.dwLowDateTime;
  sys_kernel.HighPart = kernel.dwHighDateTime;
  sys_user.LowPart    = user.dwLowDateTime;
  sys_user.HighPart   = user.dwHighDateTime;

  p_sys_idle.LowPart    = prev_idle.dwLowDateTime;
  p_sys_idle.HighPart   = prev_idle.dwHighDateTime;
  p_sys_kernel.LowPart  = prev_kernel.dwLowDateTime;
  p_sys_kernel.HighPart = prev_kernel.dwHighDateTime;
  p_sys_user.LowPart    = prev_user.dwLowDateTime;
  p_sys_user.HighPart   = prev_user.dwHighDateTime;

  ULONGLONG diff_idle   = sys_idle.QuadPart - p_sys_idle.QuadPart;
  ULONGLONG diff_kernel = sys_kernel.QuadPart - p_sys_kernel.QuadPart;
  ULONGLONG diff_user   = sys_user.QuadPart - p_sys_user.QuadPart;

  ULONGLONG diff_total = diff_kernel + diff_user;

  prev_idle   = idle;
  prev_kernel = kernel;
  prev_user   = user;

  if (diff_total == 0)
    return 0.0;
  return ((double)(diff_total - diff_idle) / (double)diff_total) * 100.0;

#elif __linux__
  static unsigned long long p_user, p_nice, p_system, p_idle, p_iowait, p_irq, p_softirq, p_steal;
  static bool               first_call = true;
  unsigned long long        user, nice, system, idle, iowait, irq, softirq, steal;

  FILE* fp = fopen("/proc/stat", "r");
  if (fp == NULL)
    return -1.0;

  // CPU 전체의 수치 읽어오기
  fscanf(fp, "cpu %llu %llu %llu %llu %llu %llu %llu %llu",
         &user, &nice, &system, &idle, &iowait, &irq, &softirq, &steal);
  fclose(fp);

  if (first_call)
  {
    p_user     = user;
    p_nice     = nice;
    p_system   = system;
    p_idle     = idle;
    p_iowait   = iowait;
    p_irq      = irq;
    p_softirq  = softirq;
    p_steal    = steal;
    first_call = false;
    return 0.0;
  }

  unsigned long long prev_idle_total = p_idle + p_iowait;
  unsigned long long idle_total      = idle + iowait;

  unsigned long long prev_non_idle = p_user + p_nice + p_system + p_irq + p_softirq + p_steal;
  unsigned long long non_idle      = user + nice + system + irq + softirq + steal;

  unsigned long long prev_total = prev_idle_total + prev_non_idle;
  unsigned long long total      = idle_total + non_idle;

  unsigned long long total_diff = total - prev_total;
  unsigned long long idle_diff  = idle_total - prev_idle_total;

  p_user    = user;
  p_nice    = nice;
  p_system  = system;
  p_idle    = idle;
  p_iowait  = iowait;
  p_irq     = irq;
  p_softirq = softirq;
  p_steal   = steal;

  if (total_diff == 0)
    return 0.0;
  return ((double)(total_diff - idle_diff) / (double)total_diff) * 100.0;
#endif
}
