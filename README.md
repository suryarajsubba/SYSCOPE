# SYSCOPE

**A lightweight Linux system information utility written in C.**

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

![SYSCOPE running in the terminal](screenshots/syscope.png)

## Technologies

- **Language:** C (C17)
- **Compiler:** GCC
- **Platform:** Linux
- **Linux interfaces:** `/proc`, `/etc`, `uname()`, `statvfs()`

## Project Structure

```text
SYSCOPE/
├── screenshots/
│   └── syscope.png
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
