#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define RED 0
#define BLACK 1
#define MAX_SIZE 100

struct Node {
    int data;
    int color;
    struct Node* left;
    struct Node* right;
    struct Node* parent;
};

struct RedBlackTree {
    struct Node* root;
    int size;
    int capacity;
};

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->color = RED;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->parent = NULL;
    return newNode;
}

struct RedBlackTree* createRedBlackTree(unsigned capacity) {
    struct RedBlackTree* tree = (struct RedBlackTree*)malloc(sizeof(struct RedBlackTree));
    tree->capacity = capacity;
    tree->size = 0;
    tree->root = NULL;
    return tree;
}

int isFull(struct RedBlackTree* tree) {
    if (tree->size == tree->capacity) {
        return 1;
    }
    return 0;
}

int isEmpty(struct RedBlackTree* tree) {
    if (tree->size == 0) {
        return 1;
    }
    return 0;
}

void rotateLeft(struct RedBlackTree* tree, struct Node* node) {
    struct Node* rightChild = node->right;
    node->right = rightChild->left;
    
    if (rightChild->left != NULL) {
        rightChild->left->parent = node;
    }
    
    rightChild->parent = node->parent;
    
    if (node->parent == NULL) {
        tree->root = rightChild;
    } else if (node == node->parent->left) {
        node->parent->left = rightChild;
    } else {
        node->parent->right = rightChild;
    }
    
    rightChild->left = node;
    node->parent = rightChild;
}

void rotateRight(struct RedBlackTree* tree, struct Node* node) {
    struct Node* leftChild = node->left;
    node->left = leftChild->right;
    
    if (leftChild->right != NULL) {
        leftChild->right->parent = node;
    }
    
    leftChild->parent = node->parent;
    
    if (node->parent == NULL) {
        tree->root = leftChild;
    } else if (node == node->parent->right) {
        node->parent->right = leftChild;
    } else {
        node->parent->left = leftChild;
    }
    
    leftChild->right = node;
    node->parent = leftChild;
}

void fixInsert(struct RedBlackTree* tree, struct Node* node) {
    struct Node* parent = NULL;
    struct Node* grandparent = NULL;
    
    while (node != tree->root && node->color == RED && node->parent->color == RED) {
        parent = node->parent;
        grandparent = parent->parent;
        
        if (parent == grandparent->left) {
            struct Node* uncle = grandparent->right;
            
            if (uncle != NULL && uncle->color == RED) {
                grandparent->color = RED;
                parent->color = BLACK;
                uncle->color = BLACK;
                node = grandparent;
            } else {
                if (node == parent->right) {
                    rotateLeft(tree, parent);
                    node = parent;
                    parent = node->parent;
                }
                
                rotateRight(tree, grandparent);
                int tempColor = parent->color;
                parent->color = grandparent->color;
                grandparent->color = tempColor;
                node = parent;
            }
        } else {
            struct Node* uncle = grandparent->left;
            
            if (uncle != NULL && uncle->color == RED) {
                grandparent->color = RED;
                parent->color = BLACK;
                uncle->color = BLACK;
                node = grandparent;
            } else {
                if (node == parent->left) {
                    rotateRight(tree, parent);
                    node = parent;
                    parent = node->parent;
                }
                
                rotateLeft(tree, grandparent);
                int tempColor = parent->color;
                parent->color = grandparent->color;
                grandparent->color = tempColor;
                node = parent;
            }
        }
    }
    
    tree->root->color = BLACK;
}

void insert(struct RedBlackTree* tree, int data) {
    if (isFull(tree)) {
        printf("Overflow\n");
        return;
    }
    
    struct Node* newNode = createNode(data);
    
    if (tree->root == NULL) {
        newNode->color = BLACK;
        tree->root = newNode;
        tree->size++;
        printf("%d inserted to red-black tree\n", data);
        return;
    }
    
    struct Node* current = tree->root;
    struct Node* parent = NULL;
    
    while (current != NULL) {
        parent = current;
        if (newNode->data < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    
    newNode->parent = parent;
    
    if (newNode->data < parent->data) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    
    fixInsert(tree, newNode);
    tree->size++;
    printf("%d inserted to red-black tree\n", data);
}

void inorderHelper(struct Node* node) {
    if (node == NULL) {
        return;
    }
    
    inorderHelper(node->left);
    printf("%d ", node->data);
    inorderHelper(node->right);
}

void inorder(struct RedBlackTree* tree) {
    if (isEmpty(tree)) {
        printf("Red-black tree is empty\n");
        return;
    }
    inorderHelper(tree->root);
    printf("\n");
}

void preorderHelper(struct Node* node) {
    if (node == NULL) {
        return;
    }
    
    printf("%d ", node->data);
    preorderHelper(node->left);
    preorderHelper(node->right);
}

void preorder(struct RedBlackTree* tree) {
    if (isEmpty(tree)) {
        printf("Red-black tree is empty\n");
        return;
    }
    preorderHelper(tree->root);
    printf("\n");
}

void displayHelper(struct Node* node, int space) {
    if (node == NULL) {
        return;
    }
    
    space = space + 5;
    
    displayHelper(node->right, space);
    
    printf("\n");
    int i;
    for (i = 5; i < space; i++) {
        printf(" ");
    }
    printf("%d(%s)\n", node->data, node->color == RED ? "R" : "B");
    
    displayHelper(node->left, space);
}

void display(struct RedBlackTree* tree) {
    if (isEmpty(tree)) {
        printf("Red-black tree is empty\n");
    } else {
        displayHelper(tree->root, 0);
    }
}

int main() {
    struct RedBlackTree* tree = createRedBlackTree(100);
    
    insert(tree, 10);
    insert(tree, 20);
    insert(tree, 30);
    insert(tree, 15);
    insert(tree, 25);
    insert(tree, 5);
    insert(tree, 1);
    
    printf("\nInorder traversal:\n");
    inorder(tree);
    
    printf("\nPreorder traversal:\n");
    preorder(tree);
    
    printf("\nTree structure:\n");
    display(tree);
    
    return 0;
}