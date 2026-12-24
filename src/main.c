#include <stdio.h>
#include <string.h>

void get_os_info(void);
void get_kernel_info(void);
void get_hostname(void);

int main(void)
{
  printf("========================================\n");
  printf("\t\tSYSCOPE\t\t\n");
  printf("========================================\n");
  printf("\n   Linux System Information Utility\n");
  printf("\n========================================\n\n");
  
  get_os_info();
  get_kernel_info();
  get_hostname();
  
  return 0;
}

void get_os_info(void)
{
  // open file in read mode
  FILE *fp = fopen("/etc/os-release", "r");
  
  // check if file could not be opened
  if (fp == NULL)
  {
    printf("Could not open /etc/os-release file.\n");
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
      char unwanted_characters[] = "\"";
      int unwanted_index = strcspn(lines+13, unwanted_characters);  // find the index of the unwanted_character
      lines[13 + unwanted_index] = '\0';            // remove the unwanted character
      printf("Operating System: %s\n", lines+13);   // print the OS info
    }
  }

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
    printf("Could not open /proc/version file.\n");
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
      char end[] = " ";   // the kernel release ends just before a whitespace
      int end_index = strcspn(lines+14, end);       // find the index of the whitespace where the kernel release ends
      lines[14 + end_index] = '\0';       // terminate the string at that whitespace
      printf("Kernel: %s\n", lines+14);   // print the kernel release
    }
  }
  
  if (!found)
  {
    printf("Kernel info not found\n");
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
    printf("Could not open /etc/hostname file.\n");
    return;
  }

  // read file contents
  char lines[100];
  while(fgets(lines, sizeof(lines), fp) != NULL)
  {
    printf("Hostname: %s", lines);
  }

  // close the file
  fclose(fp);
}