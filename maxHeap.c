#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

struct Heap {
    int* arr;
    int size;
    int capacity;
};

void maxHeapify(struct Heap* heap, int index);

struct Heap* createHeap(int capacity, int* nums) {
    struct Heap* heap = (struct Heap*)malloc(sizeof(struct Heap));
    if (heap == NULL) {
        printf("Memory error");
        return NULL;
    }
    heap->size = 0;
    heap->capacity = capacity;
    heap->arr = (int*)malloc(capacity * sizeof(int));
    if (heap->arr == NULL) {
        printf("Memory error");
        return NULL;
    }
    int i;
    for (i = 0; i < capacity; i++) {
        heap->arr[i] = nums[i];
    }
    heap->size = i;
    i = (heap->size - 2) / 2;
    while (i >= 0) {
        maxHeapify(heap, i);
        i--;
    }
    return heap;
}

int isFull(struct Heap* heap) {
    if (heap->size == heap->capacity) {
        return 1;
    }
    return 0;
}

int isEmpty(struct Heap* heap) {
    if (heap->size == 0) {
        return 1;
    }
    return 0;
}

void insertHelper(struct Heap* heap, int index) {
    int parent = (index - 1) / 2;
    if (heap->arr[parent] < heap->arr[index]) {
        int temp = heap->arr[parent];
        heap->arr[parent] = heap->arr[index];
        heap->arr[index] = temp;
        insertHelper(heap, parent);
    }
}

void maxHeapify(struct Heap* heap, int index) {
    int left = index * 2 + 1;
    int right = index * 2 + 2;
    int max = index;
    if (left >= heap->size || left < 0) {
        left = -1;
    }
    if (right >= heap->size || right < 0) {
        right = -1;
    }
    if (left != -1 && heap->arr[left] > heap->arr[max]) {
        max = left;
    }
    if (right != -1 && heap->arr[right] > heap->arr[max]) {
        max = right;
    }
    if (max != index) {
        int temp = heap->arr[max];
        heap->arr[max] = heap->arr[index];
        heap->arr[index] = temp;
        maxHeapify(heap, max);
    }
}

int extractMax(struct Heap* heap) {
    int deleteItem;
    if (isEmpty(heap)) {
        printf("Underflow\n");
        return INT_MIN;
    }
    deleteItem = heap->arr[0];
    heap->arr[0] = heap->arr[heap->size - 1];
    heap->size--;
    maxHeapify(heap, 0);
    return deleteItem;
}

void insert(struct Heap* heap, int data) {
    if (isFull(heap)) {
        printf("Overflow\n");
        return;
    }
    heap->arr[heap->size] = data;
    insertHelper(heap, heap->size);
    heap->size++;
    printf("%d inserted to heap\n", data);
}

void display(struct Heap* heap) {
    if (isEmpty(heap)) {
        printf("Heap is empty\n");
    } else {
        int i;
        for (i = 0; i < heap->size; i++) {
            printf("%d ", heap->arr[i]);
        }
        printf("\n");
    }
}

int main() {
    int arr[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    struct Heap* heap = createHeap(9, arr);
    
    printf("Initial heap:\n");
    display(heap);
    
    printf("%d extracted from heap\n", extractMax(heap));
    
    printf("Heap after extraction:\n");
    display(heap);
    
    insert(heap, 10);
    
    printf("Heap after insertion:\n");
    display(heap);
    
    return 0;
}