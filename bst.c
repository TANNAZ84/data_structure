#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

struct ArrayTree {
    char** array;
    int size;
    int capacity;
};

struct ArrayTree* createArrayTree(unsigned capacity) {
    struct ArrayTree* tree = (struct ArrayTree*)malloc(sizeof(struct ArrayTree));
    tree->capacity = capacity;
    tree->size = 0;
    tree->array = (char**)malloc(tree->capacity * sizeof(char*));
    int i;
    for (i = 0; i < tree->capacity; i++) {
        tree->array[i] = NULL;
    }
    return tree;
}

int isFull(struct ArrayTree* tree) {
    if (tree->size == tree->capacity) {
        return 1;
    }
    return 0;
}

int isEmpty(struct ArrayTree* tree) {
    if (tree->size == 0) {
        return 1;
    }
    return 0;
}

void setRoot(struct ArrayTree* tree, char* key) {
    if (tree->array[0] != NULL) {
        printf("Tree already has root\n");
        return;
    }
    tree->array[0] = (char*)malloc(strlen(key) + 1);
    strcpy(tree->array[0], key);
    tree->size++;
    printf("%s set as root\n", key);
}

void setLeft(struct ArrayTree* tree, char* key, int parent) {
    int leftIndex = (parent * 2) + 1;
    
    if (parent >= tree->capacity || leftIndex >= tree->capacity) {
        printf("Overflow\n");
        return;
    }
    
    if (tree->array[parent] == NULL) {
        printf("Parent node at index %d not found\n", parent);
        return;
    }
    
    if (tree->array[leftIndex] != NULL) {
        printf("Left child already exists at index %d\n", leftIndex);
        return;
    }
    
    tree->array[leftIndex] = (char*)malloc(strlen(key) + 1);
    strcpy(tree->array[leftIndex], key);
    tree->size++;
    printf("%s inserted as left child of %s\n", key, tree->array[parent]);
}

void setRight(struct ArrayTree* tree, char* key, int parent) {
    int rightIndex = (parent * 2) + 2;
    
    if (parent >= tree->capacity || rightIndex >= tree->capacity) {
        printf("Overflow\n");
        return;
    }
    
    if (tree->array[parent] == NULL) {
        printf("Parent node at index %d not found\n", parent);
        return;
    }
    
    if (tree->array[rightIndex] != NULL) {
        printf("Right child already exists at index %d\n", rightIndex);
        return;
    }
    
    tree->array[rightIndex] = (char*)malloc(strlen(key) + 1);
    strcpy(tree->array[rightIndex], key);
    tree->size++;
    printf("%s inserted as right child of %s\n", key, tree->array[parent]);
}

char* getNode(struct ArrayTree* tree, int index) {
    if (isEmpty(tree)) {
        printf("Tree is empty\n");
        return NULL;
    }
    
    if (index >= tree->capacity || index < 0) {
        printf("Invalid index\n");
        return NULL;
    }
    
    if (tree->array[index] == NULL) {
        return NULL;
    }
    
    return tree->array[index];
}

void display(struct ArrayTree* tree) {
    if (isEmpty(tree)) {
        printf("Tree is empty\n");
    } else {
        int i;
        for (i = 0; i < tree->capacity; i++) {
            if (tree->array[i] != NULL) {
                printf("Index %d: %s\n", i, tree->array[i]);
            }
        }
    }
}

void displayStructure(struct ArrayTree* tree) {
    if (isEmpty(tree)) {
        printf("Tree is empty\n");
    } else {
        int i;
        for (i = 0; i < tree->capacity; i++) {
            if (tree->array[i] != NULL) {
                printf("%s ", tree->array[i]);
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    struct ArrayTree* tree = createArrayTree(10);
    
    setRoot(tree, "A");
    setLeft(tree, "B", 0);
    setRight(tree, "C", 0);
    setLeft(tree, "D", 1);
    setRight(tree, "E", 1);
    setRight(tree, "F", 2);
    
    printf("\nTree nodes:\n");
    display(tree);
    
    printf("\nTree structure:\n");
    displayStructure(tree);
    
    return 0;
}