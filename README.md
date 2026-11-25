# File Directory Simulator

A simple, menu-driven C project that represents a directory hierarchy using a binary tree.

## Features
- Create directories
- Display the directory hierarchy
- Search for a directory
- Perform preorder, inorder, and postorder traversals

## Compile and Run

```bash
gcc -Wall -Wextra -std=c11 directory_simulator.c -o directory_simulator
./directory_simulator
```

On Windows PowerShell, run:

```powershell
.\directory_simulator.exe
```

## Concepts Used
- Binary trees
- Recursion and tree traversal
- Pointers
- Dynamic memory allocation (`malloc` and `free`)

## Note
This project is an in-memory simulation. It does not create or modify actual folders on your computer. Each directory node can have up to two child directories.
