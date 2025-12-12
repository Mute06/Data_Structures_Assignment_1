//
// 
//

#include "queue.h"

Queue CreateQueue()
{
    //To be completed
    Queue q = malloc(sizeof(struct QueueRecord));
    if (q == NULL) {
        printf("Queue creation failed\n");
        exit(EXIT_FAILURE);
    }

    MakeEmptyQueue(q);
    return q;
}

void MakeEmptyQueue(Queue q)
{
    //To be completed
    q->front = malloc(sizeof(struct QueueNode)); // Header node
    if (q->front == NULL) {
        perror("malloc");
        return;
    }
    q->front->next = NULL;
    q->rear = q->front;
    q->size = 0;
}

void Enqueue(Flight* newFlight, Queue q)
{
    struct QueueNode *newNode = malloc(sizeof(struct QueueNode));
    if (newNode == NULL) {
        perror("malloc");
        return;
    }
    int priority;
    switch (newFlight->flightType) {
        case 'E':
            priority = 3;
            break;

        case 'I':
            priority = 2;
            break;
        case 'D':
            priority = 1;
            break;
        default:
            priority = 1;
    }
    newNode->flightInfo = newFlight;
    newNode->priority = priority;

    struct QueueNode *curr = q->front;
    while (curr != NULL && curr->next != NULL && curr->next->priority >= priority) {
        curr = curr->next;
    }

    newNode->next = curr->next;
    curr->next = newNode;

    //if at the end
    if (newNode->next == NULL) {
        q->rear = newNode;
    }

    q->size++;

    //To be completed
}

Flight* Dequeue(Queue q)
{
    //To be completed
    if (IsEmptyQueue(q)) {
        printf("Queue is empty\n");
        return NULL;
    }

    //Since it is sorted already
    struct QueueNode *first = q->front->next;
    Flight *data = first->flightInfo;

    q->front->next = first->next;
    q->size--;
    free(first);
    return data;
}

int IsEmptyQueue(Queue q)
{
    //To be completed
    return q->size == 0;
}

int QueueSize(Queue q)
{
    //To be completed
    return q->size;
}

Flight* FrontOfQueue(Queue q)
{
    //To be completed
    if (IsEmptyQueue(q)) {
        printf("Queue is empty\n");
        return NULL;
    }

    return q->front->next->flightInfo;
}

Flight* RearOfQueue(Queue q)
{
    //To be completed
    if (IsEmptyQueue(q)) {
        printf("Queue is empty\n");
        return NULL;
    }

    return q->rear->flightInfo;

}

void DisplayQueue(Queue q)
{
    //To be completed
    for (struct QueueNode *tmp = q->front->next; tmp != NULL; tmp = tmp->next) {
        printFlightInformation(tmp->flightInfo);
    }

}

void deleteQueue(Queue toDeleteList)
{
    //To be completed
    struct QueueNode *curr = toDeleteList->front;
    while (curr != NULL) {
        struct QueueNode *next = curr->next;
        free(curr);
        curr = next;
    }
    free(toDeleteList);
}
