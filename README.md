TreeWalker (C, POSIX API)

A simple C utility that recursively scans directories and prints their structure,
showing file sizes and highlighting folders with colors.
The project demonstrates working with the POSIX directory API: opendir(), readdir(), and stat().

Features

- Recursively traverses directories and subdirectories
- Displays file and folder names with indentation
- Shows file sizes in bytes
- Uses ANSI color codes for visual clarity
- Demonstrates use of POSIX API for filesystem operations

Build

The project uses a simple Makefile.
To build and run:
make
make run

To clean up:
make clean

Usage
To run the program, provide a directory path as an argument:
./treewalker /path/to/directory

Example:
./treewalker /home/vorob

The program will recursively list all files and subdirectories, showing their sizes and marking directories and files with different colors for clarity.

Technical details

This project demonstrates the use of POSIX directory manipulation APIs in C.
It relies on the following system calls and structures:

- opendir() / readdir() / closedir() — to iterate over directory contents.
- stat() — to obtain file metadata, including size and type.
- struct dirent — represents directory entries returned by readdir().
- struct stat — contains file attributes returned by stat().
- ANSI escape sequences — used to colorize terminal output.

The program uses recursion to traverse the directory tree and display indentation that reflects the depth of each directory level.



