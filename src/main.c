#include <stdio.h>
#include <string.h>
#include <sys/utsname.h>

void get_os_info(void);
void get_kernel_info(void);
void get_hostname(void);
void get_architecture(void);
void get_cpu_info(void);
void get_memory_info(void);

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
  get_memory_info();
  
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
  printf("\033[32mArchitecture: \033[0m%s\n", sys_info.machine);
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

    // RAM Used
    if (found_1 && found_2)
    {
      unsigned long ram_used = ram_total - ram_available;
      printf("\033[32mRAM Used: \033[0m%.2f GiB\n", (double) ram_used/(1024*1024));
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