# File Directory Simulator

A menu-driven C program that represents a directory hierarchy using a **binary tree**. It lets users create directory nodes, view the hierarchy, search for a directory, and display the three standard tree traversals.

> **Note:** This is an educational simulation. It stores directory names in memory; it does not create folders or files on the computer.

## How the directory tree works

Each directory is stored as a node. A node contains its name and two pointers: `left` and `right`.

```text
                 ROOT
                /    \
          DOCUMENTS  IMAGES
           /    \       \
       COLLEGE PROJECTS  PHOTOS
```

Because this project uses a binary tree, each directory can have **at most two child directories**. The left and right positions are selected when a directory is created.

## Features

| Option | Feature | Description |
|---|---|---|
| 1 | Create Directory | Adds a directory under an existing parent, in its left or right position. |
| 2 | Display Hierarchy | Prints the tree with indentation to show parent-child relationships. |
| 3 | Search Directory | Searches the tree by directory name. |
| 4 | Tree Traversals | Displays preorder, inorder and postorder traversal. |
| 5 | Exit | Frees the allocated nodes and closes the program. |

The program also checks for common input errors, such as an invalid menu choice, a missing parent, a duplicate directory name, or an occupied child position.

## Concepts used

- **Structures:** `struct Directory` groups a directory name and its child pointers.
- **Pointers:** `left` and `right` store the addresses of child nodes.
- **Dynamic memory:** `malloc()` creates nodes while the program is running; `free()` releases them.
- **Recursion:** Used to search, count, display, traverse and release the tree.
- **String handling:** `strcmp()` compares names and `strcpy()` copies a name into a new node.

## How it is implemented

### 1. Directory node

```c
struct Directory {
    char name[50];
    struct Directory *left;
    struct Directory *right;
};
```

`name` stores the directory name. `left` and `right` point to its child nodes. A `NULL` pointer means that child position is empty.

### 2. Creating a node

`createDirectory()` allocates memory for one node, copies the name into it, sets both child pointers to `NULL`, and returns the node's address.

```c
struct Directory *newNode = malloc(sizeof(struct Directory));
strcpy(newNode->name, name);
newNode->left = NULL;
newNode->right = NULL;
```

The function checks whether `malloc()` returned `NULL` before using the allocated memory.

### 3. Adding a directory

`addDirectory()` asks for the parent name, the new directory name, and the position (`L` or `R`). It searches for the parent and checks that the new name is not already used. It also checks that the selected child position is empty.

The new node is connected to its parent with one of these assignments:

```c
parent->left = createDirectory(childName);  // Left child
parent->right = createDirectory(childName); // Right child
```

### 4. Searching and counting

`search()` checks the current node, then searches the left subtree and the right subtree. It returns the matching node's address, or `NULL` if the name is not found.

`countNodes()` counts the current node and recursively counts both subtrees:

```c
return 1 + countNodes(root->left) + countNodes(root->right);
```

### 5. Displaying and traversing

`displayTree()` prints each node with indentation based on its level in the tree.

The traversal functions visit every node in different orders:

| Traversal | Visiting order |
|---|---|
| Preorder | Root → Left → Right |
| Inorder | Left → Root → Right |
| Postorder | Left → Right → Root |

### 6. Releasing memory

`freeTree()` visits and frees the left subtree, then the right subtree, and finally the current node. This frees child nodes before their parent.

## Build and run

You need a C compiler such as GCC.

**Windows (Command Prompt or PowerShell):**

```bash
gcc main.c -o directory.exe
directory.exe
```

**Linux / macOS:**

```bash
gcc main.c -o directory
./directory
```

Replace `main.c` with the name of your C source file if it is different.

## Example run

Create the following directories using option **1**:

| Parent | New directory | Position |
|---|---|---|
| ROOT | DOCUMENTS | L |
| ROOT | IMAGES | R |
| DOCUMENTS | COLLEGE | L |
| DOCUMENTS | PROJECTS | R |
| IMAGES | PHOTOS | R |

Option **2** displays:

```text
ROOT
    |-- DOCUMENTS
        |-- COLLEGE
        |-- PROJECTS
    |-- IMAGES
        |-- PHOTOS
```

Option **3** can then be used to search for a name such as `COLLEGE`.

For the same tree, option **4** displays:

```text
Preorder  : ROOT DOCUMENTS COLLEGE PROJECTS IMAGES PHOTOS
Inorder   : COLLEGE DOCUMENTS PROJECTS ROOT IMAGES PHOTOS
Postorder : COLLEGE PROJECTS DOCUMENTS PHOTOS IMAGES ROOT
```

## Input rules and limitations

- Directory names are single words of up to 49 characters; spaces are not supported.
- Directory names must be unique across the whole tree.
- Each directory can have no more than two child directories.
- A directory can only be added when its parent exists and the selected left or right position is empty.
- The hierarchy exists only while the program is running. It is not saved to disk.

## Complexity

Let `n` be the number of directory nodes.

| Operation | Time complexity |
|---|---:|
| Search | `O(n)` |
| Count nodes | `O(n)` |
| Display hierarchy | `O(n)` |
| Preorder, inorder and postorder | `O(n)` each |
| Free the tree | `O(n)` |
| Add directory | `O(n)` due to parent and duplicate-name searches |

The tree is not a Binary Search Tree, so searching does not use the `O(log n)` ordering property of a balanced search tree.

## Possible extensions

- Support more than two child directories by using a general tree or an N-ary tree.
- Allow directory names containing spaces.
- Save and load the directory hierarchy from a file.
- Add an option to delete a directory.
