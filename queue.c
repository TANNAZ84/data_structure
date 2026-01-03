#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

struct Queue {
    int front;
    int rear;
    int size;
    int capacity;
    int* array;
};

struct Queue* createQueue(unsigned capacity) {
    struct Queue* queue = (struct Queue*)malloc(sizeof(struct Queue));
    queue->capacity = capacity;
    queue->front = 0;
    queue->size = 0;
    queue->rear = capacity - 1;
    queue->array = (int*)malloc(queue->capacity * sizeof(int));
    return queue;
}

int isFull(struct Queue* queue) {
    if (queue->size == queue->capacity) {
        return 1;
    }
    return 0;
}

int isEmpty(struct Queue* queue) {
    if (queue->size == 0) {
        return 1;
    }
    return 0;
}

void enqueue(struct Queue* queue, int item) {
    if (isFull(queue)) {
        printf("Overflow\n");
        return;
    }
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->array[queue->rear] = item;
    queue->size = queue->size + 1;
    printf("%d enqueued to queue\n", item);
}

int dequeue(struct Queue* queue) {
    if (isEmpty(queue)) {
        printf("Underflow\n");
        return INT_MIN;
    }
    int item = queue->array[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size = queue->size - 1;
    return item;
}

int getFront(struct Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return INT_MIN;
    }
    return queue->array[queue->front];
}

int getRear(struct Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return INT_MIN;
    }
    return queue->array[queue->rear];
}

void display(struct Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
    } else {
        int i;
        int index;
        for (i = 0; i < queue->size; i++) {
            index = (queue->front + i) % queue->capacity;
            printf("%d ", queue->array[index]);
        }
        printf("\n");
    }
}

int main() {
    struct Queue* queue = createQueue(100);
    
    enqueue(queue, 10);
    enqueue(queue, 20);
    enqueue(queue, 30);
    enqueue(queue, 40);
    
    printf("%d dequeued from queue\n", dequeue(queue));
    
    printf("Front item is %d\n", getFront(queue));
    printf("Rear item is %d\n", getRear(queue));
    
    printf("Queue elements: ");
    display(queue);
    
    return 0;
}