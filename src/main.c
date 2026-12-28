#include <stdio.h>
#include <string.h>
#include <sys/utsname.h>
#include <unistd.h>
#include <sys/statvfs.h>


void get_os_info(void);
void get_kernel_info(void);
void get_hostname(void);
void get_architecture(void);
void get_cpu_info(void);
void get_memory_info(void);

struct cpu_stats
{
  unsigned long user, nice, system, idle, iowait, irq, softirq, steal, guest, guest_nice;
};
int read_cpu_stats(struct cpu_stats *stats);
void get_cpu_usage(void);

void get_disk_info(void);


int main(void)
{
  printf("\033[32m========================================\n");
  printf("\t\tSYSCOPE\t\t\n");
  printf("========================================\n");
  printf("\n   Linux System Information Utility\n");
  printf("\n========================================\n\n\033[0m");
  
  get_os_info();
  get_kernel_info();
  get_hostname();
  get_architecture();
  get_cpu_info();
  get_cpu_usage();  // in percentage
  get_memory_info();
  get_disk_info();

  printf("\n");
  return 0;
}


void get_os_info(void)
{
  // open file in read mode
  FILE *fp = fopen("/etc/os-release", "r");
  
  // check if file could not be opened
  if (fp == NULL)
  {
    perror("fopen /etc/os-release");
    return;
  }
  
  // read file contents
  char lines[100];
  
  int found = 0;
  while(fgets(lines, sizeof(lines), fp) != NULL)    // read till end of file
  {
    if (strncmp(lines, "PRETTY_NAME=", 12) == 0)    // if the line starts with "PRETTY_NAME="
    {
      found = 1;
      int start_index = 13;   // start the line after "PRETTY_NAME="

      char unwanted_character[] = "\"";
      int unwanted_index = strcspn(lines + start_index, unwanted_character);  // find the index of the unwanted_character
      lines[start_index + unwanted_index] = '\0';            // terminate the string at that unwanted character

      printf("\033[32mOS: \033[0m%s\n", lines + start_index);   // print the OS info
    }
  }

  // if OS name not found
  if (!found)
  {
    printf("OS name not found!\n");
  }
  
  // close the file
  fclose(fp);
}


void get_kernel_info(void)
{
  // open file in read mode
  FILE *fp = fopen("/proc/version", "r");
  
  // check if file could not be opened
  if (fp == NULL)
  {
    perror("fopen /proc/version");
    return;
  }
  
  // read file contents
  char lines[100];
  
  int found = 0;
  while(fgets(lines, sizeof(lines), fp) != NULL)    // read till end of the file
  {
    if (strncmp(lines, "Linux version ", 14) == 0)  // if the line starts with "Linux version "
    {
      found = 1;

      char end[] = " ";   // the kernel version ends just before a whitespace
      int end_index = strcspn(lines+14, end);  // find the index of the whitespace where the kernel version ends
      lines[14 + end_index] = '\0';   // terminate the string at that whitespace

      printf("\033[32mKernel: \033[0m%s\n", lines+14);   // print the kernel version
    }
  }
  
  // if kernel version not found
  if (!found)
  {
    printf("Kernel release not found\n");
  }
  
  // close the file
  fclose(fp);
}


void get_hostname(void)
{
  // open file in read mode
  FILE *fp = fopen("/etc/hostname", "r");
  
  // check if file could not be opened
  if (fp == NULL)
  {
    perror("fopen /etc/hostname");
    return;
  }
  
  // read file contents
  char lines[100];
  while(fgets(lines, sizeof(lines), fp) != NULL)    // read till end of the file
  {
    printf("\033[32mHostname: \033[0m%s", lines);
  }
  
  // close the file
  fclose(fp);
}


void get_architecture(void)
{
  struct utsname sys_info;
  
  // if uname() not successfull
  if (uname(&sys_info) == -1)
  {
    perror("uname architecture");
    return;
  }
  
  // if uname() successful
  printf("\033[32mArchitecture: \033[0m%s\n\n", sys_info.machine);
}


void get_cpu_info(void)
{
  // open file in read mode
  FILE *fp = fopen("/proc/cpuinfo", "r");

  // check if file could not be opened
  if (fp == NULL)
  {
    perror("fopen /proc/cpuinfo");
    return;
  }

  // read file contents
  char lines[512];

  char target_1[] = "model name";
  int found_1 = 0;

  char target_2[] = "cpu cores";
  int found_2 = 0;

  char target_3[] = "siblings";
  int found_3 = 0;
  
  while(fgets(lines, sizeof(lines), fp) != NULL)    // read till end of the file
  {
    // if the line starts with "model name"
    if (strncmp(lines, target_1, strlen(target_1)) == 0)
    {
      found_1 = 1;
      int start_index = strcspn(lines, ":") + 2;    // returns the index of ":" + 2 i.e. from where the CPU model name starts
      printf("\033[32mCPU: \033[0m%s", lines + start_index);
    }

    // if the line starts with "cpu cores"
    if (strncmp(lines, target_2, strlen(target_2)) == 0)
    {
      found_2 = 1;
      int start_index = strcspn(lines, ":") + 2;    // returns the index of ":" + 2 i.e. from where the CPU core count starts
      printf("\033[32mCPU Cores: \033[0m%s", lines + start_index);
    }

    // if the line starts with "siblings"
    if (strncmp(lines, target_3, strlen(target_3)) == 0)
    {
      found_3 = 1;
      int start_index = strcspn(lines, ":") + 2;    // returns the index of ":" + 2 i.e. from where the CPU siblings count starts
      printf("\033[32mLogical Processors: \033[0m%s", lines + start_index);
    }

    // if CPU model, cores and siblings are found then break the loop
    if (found_1 && found_2 && found_3)
    {
      break;
    }
  }

  // if CPU model name not found
  if (!found_1)
  {
    printf("CPU info not found.\n");
  }

  // if CPU cores info not found
  if (!found_2)
  {
    printf("CPU cores info not found.\n");
  }

  // if CPU siblings not found
  if (!found_3)
  {
    printf("Logical processors info not found.\n");
  }

  // close the file
  fclose(fp);
}


void get_memory_info(void)
{
  // open file in read mode
  FILE *fp = fopen("/proc/meminfo", "r");

  // check if file could not be opened
  if (fp == NULL)
  {
    perror("fopen /proc/meminfo");
    return;
  }

  // read file contents
  char lines[512];

  char target_1[] = "MemTotal:";
  unsigned long ram_total;
  int found_1 = 0;

  char target_2[] = "MemAvailable:";
  unsigned long ram_available;
  int found_2 = 0;

  while(fgets(lines, sizeof(lines), fp) != NULL)
  {
    // RAM Total
    if (strncmp(lines, target_1, strlen(target_1)) == 0)
    {
      if (sscanf(lines, "MemTotal: %lu", &ram_total) == 1)
      {
        found_1 = 1;
        printf("\033[32mRAM Total: \033[0m%.2f GiB\n", (double)ram_total/(1024*1024));
      }
    }
    
    // RAM Available
    if (strncmp(lines, target_2, strlen(target_2)) == 0)
    {
      if (sscanf(lines, "MemAvailable: %lu", &ram_available) == 1)
      {
        found_2 = 1;
        printf("\033[32mRAM Available: \033[0m%.2f GiB\n", (double)ram_available/(1024*1024));
      }
    }

    // RAM Used and RAM Usage %
    if (found_1 && found_2)
    {
      unsigned long ram_used = ram_total - ram_available;
      
      printf("\033[32mRAM Used: \033[0m%.2f GiB\n", (double) ram_used/(1024*1024));
      printf("\033[32mRAM Usage: \033[0m%.2f%%\n", (double) ram_used * 100 / ram_total);

      break;
    }
  }

  if (!found_1)
  {
    printf("MemTotal not found.\n");
  }

  if (!found_2)
  {
    printf("MemAvailable not found.\n");
  }

  // close the file
  fclose(fp);
}


int read_cpu_stats(struct cpu_stats *stats)
{
  FILE *fp = fopen("/proc/stat", "r");

  if (fp == NULL)
  {
    perror("fopen /proc/stat");
    return 0;
  }

  char cpu[16];

  // success
  if (fscanf(fp, "%15s %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu",
        cpu, &stats->user, &stats->nice, &stats->system, &stats->idle,
         &stats->iowait, &stats->irq, &stats->softirq, &stats->steal, 
         &stats->guest, &stats->guest_nice) == 11
         && strcmp(cpu, "cpu") == 0)
  {
    fclose(fp);
    return 1;
  }
  // failure
  else
  {
    fprintf(stderr, "read_cpu_stats failure.\n");
    fclose(fp);
    return 0;
  }
}


void get_cpu_usage(void)
{
  struct cpu_stats previous;
  struct cpu_stats current;

  if (!read_cpu_stats(&previous))
  {
    return;
  }
  
  sleep(1);
  
  if (!read_cpu_stats(&current))
  {
    return;
  }

  unsigned long previous_total = previous.user + previous.nice + previous.system + previous.idle
                                +  previous.iowait + previous.irq + previous.softirq + previous.steal;
                                
  unsigned long current_total = current.user + current.nice + current.system + current.idle
                                +  current.iowait + current.irq + current.softirq + current.steal;
           
  unsigned long total_delta = current_total - previous_total;
  unsigned long idle_delta = (current.idle + current.iowait) - (previous.idle + previous.iowait);
  unsigned long busy_delta = total_delta - idle_delta;

  if (total_delta > 0)
  {
    double cpu_usage = (double) busy_delta * 100 / total_delta;
    printf("\033[32mCPU Usage: \033[0m%.2f%%\n\n", cpu_usage); 
  }
  else
  {
    fprintf(stderr, "Unable to calculate CPU usage: no CPU time elapsed.\n");
  }
}


void get_disk_info(void)
{
  struct statvfs disk;
  if (statvfs("/", &disk) == -1)
  {
    perror("statvfs");
    return;
  }

  unsigned long total = disk.f_blocks * disk.f_frsize; 
  unsigned long available = disk.f_bavail * disk.f_frsize;
  unsigned long free = disk.f_bfree * disk.f_frsize;
  unsigned long used = total - free;

  printf("\n\033[32mDisk Total: \033[0m%.2f GiB\n", (double) total/(1024*1024*1024));
  printf("\033[32mDisk Used: \033[0m%.2f GiB\n", (double) used / (1024*1024*1024));
  printf("\033[32mDisk Available: \033[0m%.2f GiB\n", (double) available / (1024*1024*1024));
  printf("\033[32mDisk Usage: \033[0m%.2f%%\n", (double) used * 100 / (used + available));
}
