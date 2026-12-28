# SYSCOPE

**A lightweight Linux system information and monitoring utility written in C.**

SYSCOPE is a command-line utility that displays information about your Linux system, including CPU, memory, and disk statistics. It is built to explore Linux internals and understand how C interacts with the operating system.

## Features

### System Information

- Operating system name and version
- Kernel version
- Hostname
- System architecture
- CPU model
- Physical CPU cores
- Logical processors

### Resource Information

- CPU usage percentage
- Total, available, and used RAM
- RAM usage percentage
- Total, available, and used disk space
- Disk usage percentage

## Requirements

- Linux operating system
- GCC compiler
- C17 support

## Installation

Clone the repository:

```bash
git clone https://github.com/suryarajsubba/SYSCOPE.git
cd SYSCOPE
```

Compile the project:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g src/main.c -o syscope
```

## Usage

Run SYSCOPE:

```bash
./syscope
```

The program displays a snapshot of your system information and resource usage.

## Sample Output

```text
========================================
                SYSCOPE
========================================

   Linux System Information Utility

========================================

OS: Linux Mint 22.3
Kernel: 7.0.0-56-generic
Hostname: surya-ideapad
Architecture: x86_64

CPU: Intel(R) Core(TM) i3-10110U CPU @ 2.10GHz
Logical Processors: 4
CPU Cores: 2
CPU Usage: 10.23%

RAM Total: 7.50 GiB
RAM Available: 2.54 GiB
RAM Used: 4.96 GiB
RAM Usage: 66.13%

Disk Total: 78.20 GiB
Disk Used: 37.78 GiB
Disk Available: 36.41 GiB
Disk Usage: 50.93%
```

*Note: The values shown above are an example. Actual output will vary depending on the system.*

## Technologies

- **Language:** C (C17)
- **Compiler:** GCC
- **Platform:** Linux
- **Linux interfaces:** `/proc`, `/etc`, `uname()`, `statvfs()`

## Project Structure

```text
SYSCOPE/
├── src/
│   └── main.c
├── LICENSE
└── README.md
```

## Learning Goals

SYSCOPE is also a learning project focused on:

- C programming and memory management
- File handling and text parsing
- Structures, pointers, and functions
- Linux virtual filesystems (`/proc` and `/etc`)
- Linux system calls and system interfaces
- Understanding CPU, memory, and disk statistics

## License

SYSCOPE is licensed under the [MIT License](LICENSE).

You are free to use, modify, and distribute this software under the terms of the license.
