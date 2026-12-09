#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Directory {
    char name[50];
    struct Directory *left;
    struct Directory *right;
};

void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}


struct Directory* createDirectory(char name[]) {
    struct Directory *newNode = malloc(sizeof(struct Directory));

    if (newNode == NULL) {
        printf("\n  Memory allocation failed!\n");
        exit(1);
    }

    strcpy(newNode->name, name);
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}


struct Directory* search(struct Directory *root, char name[]) {
    if (root == NULL)
        return NULL;

    if (strcmp(root->name, name) == 0)
        return root;

    struct Directory *found = search(root->left, name);

    if (found != NULL)
        return found;

    return search(root->right, name);
}


int countNodes(struct Directory *root) {
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left) + countNodes(root->right);
}


void addDirectory(struct Directory *root) {
    char parentName[50], childName[50], position;
    struct Directory *parent;

    printf("\n  CREATE DIRECTORY\n\n");

    printf("  Parent directory: ");

    if (scanf("%49s", parentName) != 1)
        return;

    clearInputBuffer();

    parent = search(root, parentName);

    if (parent == NULL) {
        printf("\n  [ERROR] Parent directory not found.\n");
        return;
    }

    printf("  Directory name: ");

    if (scanf("%49s", childName) != 1)
        return;

    clearInputBuffer();

    if (search(root, childName) != NULL) {
        printf("\n  [ERROR] Directory already exists.\n");
        return;
    }

    printf("  Position (L/R): ");

    if (scanf(" %c", &position) != 1)
        return;

    clearInputBuffer();

    if (position == 'L' || position == 'l') {
        if (parent->left != NULL) {
            printf("\n  [ERROR] Left child already exists.\n");
            return;
        }

        parent->left = createDirectory(childName);
    }
    else if (position == 'R' || position == 'r') {
        if (parent->right != NULL) {
            printf("\n  [ERROR] Right child already exists.\n");
            return;
        }

        parent->right = createDirectory(childName);
    }
    else {
        printf("\n  [ERROR] Invalid position. Enter L or R.\n");
        return;
    }

    printf("\n  [SUCCESS] Directory created successfully.\n");
}


void displayTree(struct Directory *root, int level) {
    if (root == NULL)
        return;

    if (level == 0)
        printf("  %s\n", root->name);
    else
        printf("%*s|-- %s\n", level * 4, "", root->name);

    displayTree(root->left, level + 1);
    displayTree(root->right, level + 1);
}


void preorder(struct Directory *root) {
    if (root == NULL)
        return;

    printf("%s ", root->name);
    preorder(root->left);
    preorder(root->right);
}


void inorder(struct Directory *root) {
    if (root == NULL)
        return;

    inorder(root->left);
    printf("%s ", root->name);
    inorder(root->right);
}


void postorder(struct Directory *root) {
    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);
    printf("%s ", root->name);
}


void freeTree(struct Directory *root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}


int main() {
    struct Directory *root = createDirectory("ROOT");
    int choice;
    char name[50];

    while (1) {
        printf("\n          FILE DIRECTORY SIMULATOR\n");
        printf("  ----------------------------------------\n\n");

        printf("  Directories: %02d\n\n", countNodes(root));

        printf("  1.  Create Directory\n");
        printf("  2.  Display Hierarchy\n");
        printf("  3.  Search Directory\n");
        printf("  4.  Tree Traversals\n");
        printf("  5.  Exit\n");

        printf("\n  ----------------------------------------\n");
        printf("\n  Select an option: ");

        if (scanf("%d", &choice) != 1) {
            printf("\n  Invalid input! Enter a number between 1 and 5.\n");

            clearInputBuffer();

            if (feof(stdin)) {
                freeTree(root);
                return 0;
            }

            continue;
        }

        clearInputBuffer();

        switch (choice) {

            case 1:
                addDirectory(root);
                break;

            case 2:
                printf("\n  DIRECTORY HIERARCHY\n\n");
                displayTree(root, 0);
                break;

            case 3:
                printf("\n  SEARCH DIRECTORY\n\n");
                printf("  Enter directory name: ");

                if (scanf("%49s", name) != 1)
                    break;

                clearInputBuffer();

                if (search(root, name) != NULL)
                    printf("\n  [FOUND] Directory exists.\n");
                else
                    printf("\n  [NOT FOUND] Directory does not exist.\n");

                break;

            case 4:
                printf("\n  TREE TRAVERSALS\n\n");

                printf("  Preorder  : ");
                preorder(root);

                printf("\n  Inorder   : ");
                inorder(root);

                printf("\n  Postorder : ");
                postorder(root);

                printf("\n");
                break;

            case 5:
                printf("\n  Exiting File Directory Simulator...\n");
                freeTree(root);
                return 0;

            default:
                printf("\n  Invalid choice! Select 1-5.\n");
        }
    }
}
