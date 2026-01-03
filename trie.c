#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET_SIZE 26
#define MAX_SIZE 100

struct TrieNode {
    struct TrieNode* children[ALPHABET_SIZE];
    int isEndOfWord;
};

struct Trie {
    struct TrieNode* root;
    int size;
    int capacity;
};

struct TrieNode* createNode() {
    struct TrieNode* newNode = (struct TrieNode*)malloc(sizeof(struct TrieNode));
    newNode->isEndOfWord = 0;
    int i;
    for (i = 0; i < ALPHABET_SIZE; i++) {
        newNode->children[i] = NULL;
    }
    return newNode;
}

struct Trie* createTrie(unsigned capacity) {
    struct Trie* trie = (struct Trie*)malloc(sizeof(struct Trie));
    trie->capacity = capacity;
    trie->size = 0;
    trie->root = createNode();
    return trie;
}

int isFull(struct Trie* trie) {
    if (trie->size == trie->capacity) {
        return 1;
    }
    return 0;
}

int isEmpty(struct Trie* trie) {
    if (trie->size == 0) {
        return 1;
    }
    return 0;
}

int isNodeEmpty(struct TrieNode* node) {
    int i;
    for (i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            return 0;
        }
    }
    return 1;
}

void insert(struct Trie* trie, char* word) {
    if (isFull(trie)) {
        printf("Overflow\n");
        return;
    }
    struct TrieNode* current = trie->root;
    int length = strlen(word);
    int i;
    for (i = 0; i < length; i++) {
        int index = word[i] - 'a';
        if (current->children[index] == NULL) {
            current->children[index] = createNode();
        }
        current = current->children[index];
    }
    if (current->isEndOfWord == 0) {
        current->isEndOfWord = 1;
        trie->size++;
        printf("%s inserted to trie\n", word);
    }
}

int search(struct Trie* trie, char* word) {
    struct TrieNode* current = trie->root;
    int length = strlen(word);
    int i;
    for (i = 0; i < length; i++) {
        int index = word[i] - 'a';
        if (current->children[index] == NULL) {
            return 0;
        }
        current = current->children[index];
    }
    if (current != NULL && current->isEndOfWord == 1) {
        return 1;
    }
    return 0;
}

int startsWith(struct Trie* trie, char* prefix) {
    struct TrieNode* current = trie->root;
    int length = strlen(prefix);
    int i;
    for (i = 0; i < length; i++) {
        int index = prefix[i] - 'a';
        if (current->children[index] == NULL) {
            return 0;
        }
        current = current->children[index];
    }
    return 1;
}

struct TrieNode* deleteHelper(struct Trie* trie, struct TrieNode* current, char* word, int index) {
    if (current == NULL) {
        return NULL;
    }
    int length = strlen(word);
    if (index == length) {
        if (current->isEndOfWord == 1) {
            current->isEndOfWord = 0;
            trie->size--;
        }
        if (isNodeEmpty(current) == 1) {
            free(current);
            current = NULL;
        }
        return current;
    }
    int charIndex = word[index] - 'a';
    current->children[charIndex] = deleteHelper(trie, current->children[charIndex], word, index + 1);
    if (isNodeEmpty(current) == 1 && current->isEndOfWord == 0) {
        free(current);
        current = NULL;
    }
    return current;
}

void deleteWord(struct Trie* trie, char* word) {
    if (isEmpty(trie)) {
        printf("Underflow\n");
        return;
    }
    if (search(trie, word) == 1) {
        trie->root = deleteHelper(trie, trie->root, word, 0);
        printf("%s deleted from trie\n", word);
    } else {
        printf("%s not found in trie\n", word);
    }
}

void displayHelper(struct TrieNode* node, char* prefix, int length) {
    if (node->isEndOfWord == 1) {
        prefix[length] = '\0';
        printf("%s\n", prefix);
    }
    int i;
    for (i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            prefix[length] = i + 'a';
            displayHelper(node->children[i], prefix, length + 1);
        }
    }
}

void display(struct Trie* trie) {
    if (isEmpty(trie)) {
        printf("Trie is empty\n");
    } else {
        char prefix[MAX_SIZE];
        displayHelper(trie->root, prefix, 0);
    }
}

int countWordsHelper(struct TrieNode* node) {
    int count = 0;
    if (node == NULL) {
        return 0;
    }
    if (node->isEndOfWord == 1) {
        count = count + 1;
    }
    int i;
    for (i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            count = count + countWordsHelper(node->children[i]);
        }
    }
    return count;
}

int countWords(struct Trie* trie) {
    return countWordsHelper(trie->root);
}

void displayWordsWithPrefixHelper(struct TrieNode* node, char* prefix, int length) {
    if (node->isEndOfWord == 1) {
        prefix[length] = '\0';
        printf("%s\n", prefix);
    }
    int i;
    for (i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            prefix[length] = i + 'a';
            displayWordsWithPrefixHelper(node->children[i], prefix, length + 1);
        }
    }
}

void displayWordsWithPrefix(struct Trie* trie, char* prefix) {
    struct TrieNode* current = trie->root;
    int length = strlen(prefix);
    char word[MAX_SIZE];
    int i;
    for (i = 0; i < length; i++) {
        int index = prefix[i] - 'a';
        if (current->children[index] == NULL) {
            printf("No words with prefix '%s'\n", prefix);
            return;
        }
        current = current->children[index];
    }
    strcpy(word, prefix);
    printf("Words with prefix '%s':\n", prefix);
    displayWordsWithPrefixHelper(current, word, length);
}

int main() {
    struct Trie* trie = createTrie(100);
    
    insert(trie, "cat");
    insert(trie, "car");
    insert(trie, "card");
    insert(trie, "care");
    insert(trie, "dog");
    insert(trie, "dodge");
    insert(trie, "ball");
    insert(trie, "bat");
    insert(trie, "bath");
    
    printf("\nAll words in trie:\n");
    display(trie);
    
    printf("\nSearching for 'cat': ");
    if (search(trie, "cat") == 1) {
        printf("Found\n");
    } else {
        printf("Not Found\n");
    }
    
    printf("Searching for 'ca': ");
    if (search(trie, "ca") == 1) {
        printf("Found\n");
    } else {
        printf("Not Found\n");
    }
    
    printf("\nChecking prefix 'ca': ");
    if (startsWith(trie, "ca") == 1) {
        printf("Prefix exists\n");
    } else {
        printf("Prefix doesn't exist\n");
    }
    
    printf("\n");
    displayWordsWithPrefix(trie, "ca");
    
    printf("\n");
    displayWordsWithPrefix(trie, "do");
    
    printf("\nTotal words in trie: %d\n", countWords(trie));
    
    printf("\n");
    deleteWord(trie, "cat");
    
    printf("\nAfter deletion:\n");
    display(trie);
    
    printf("\nTotal words in trie: %d\n", countWords(trie));
    
    return 0;
}