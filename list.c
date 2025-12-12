//
//
//

#include "list.h"

List CreateList()
{
    //To be completed
    List l = malloc(sizeof(struct ListRecord));
    MakeEmptyList(l);
    return l;
}

void MakeEmptyList(List l)
{
    //To be completed
    l->head = malloc(sizeof(struct ListNode));
    l->head->next = NULL;
    l->tail = l->head;
    l->length = 0;
}

void InsertList(List l, int pos, Flight* data)
{
    //To be completed
    //find node just before the pos
    int i = 0;
    struct ListNode *temp = l->head;
    while (i < pos - 1 && temp->next != NULL) {
        i++;
        temp = temp->next;
    }

    struct ListNode *newNode = malloc(sizeof(struct ListNode));
    if (newNode == NULL) {
        perror("malloc");
        return;
    }
    newNode->flightInformation = data;
    newNode->next = temp->next;
    if (temp->next == NULL) {
        l->tail = newNode;
    }
    temp->next = newNode;
    l->length++;

}

void InsertToListEnd(List l, Flight* flight){
    //To be completed
    struct ListNode *newNode = malloc(sizeof(struct ListNode));
    if (newNode == NULL) {
        perror("Memory allocation error\n");
        return;
    }
    newNode->flightInformation = flight;
    newNode->next = NULL;
    l->tail->next = newNode;
    l->tail = newNode;
    l->length++;
}

void InsertToListHead(List l, Flight* flight){
    //To be completed
    struct ListNode *newNode = malloc(sizeof(struct ListNode));
    if (newNode == NULL) {
        perror("Memory allocation error\n");
        return;
    }
    newNode->flightInformation = flight;
    newNode->next = l->head->next;
    l->head->next = newNode;
    l->length++;
}

void InsertListOrderedByReadyTime(List l, Flight* newFlight){
    //To be completed
    //Assume already sorted
    struct ListNode *newNode = malloc(sizeof(struct ListNode));
    if (newNode == NULL) {
        perror("Memory allocation error\n");
        return;
    }
    newNode->flightInformation = newFlight;

    struct ListNode *curr = l->head->next;
    struct ListNode *prev = l->head;
    while (curr != NULL && curr->flightInformation->readyTime <  newFlight->readyTime) {
        prev = curr;
        curr = curr->next;
    }

    newNode->next = curr;
    prev->next = newNode;
    if (curr == NULL) {
        l->tail = newNode;
    }

    l->length++;

}

Flight* DeleteFirstNode(List l){
    //To be completed
    struct ListNode *temp = l->head->next;
    l->head->next = temp->next;
    Flight* flight = temp->flightInformation;
    free(temp);
    l->length--;
    return flight;
}

void DeleteFromList(List l, Flight* v)
{
    //To be completed
    for (struct ListNode *temp = l->head->next; temp != NULL; temp = temp->next) {
        if (temp->next->flightInformation == v) {
            struct ListNode *toDelete = temp->next;
            temp->next = temp->next->next;
            free(toDelete);
            l->length--;
            return;
        }
    }
}

int IsEmptyList(List l)
{
    //To be completed
    return l->length == 0;
}

int ListSize(List l)
{
    //To be completed
    return l->length;
}

Flight* HeadOfList(List l)
{
    //To be completed
    if (!IsEmptyList(l)) {
        return l->head->next->flightInformation;
    }
    return NULL;
}

Flight* TailOfList(List l)
{
    //To be completed
    if (!IsEmptyList(l)) {
        return l->tail->flightInformation;
    }
    return NULL;
}

void DisplayList(List l)
{
    //To be completed
    for (struct ListNode *temp = l->head->next; temp != NULL; temp = temp->next) {
        printFlightInformation(temp->flightInformation);
    }
}

void deleteList(List toDeleteList)
{
    //To be completed
    struct ListNode *temp = toDeleteList->head;

    while (temp != NULL) {
        struct ListNode *toDelete = temp;
        temp = temp->next;
        free(toDelete);
    }
    free(toDeleteList);
}
