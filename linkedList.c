#include <stdio.h>
#include <stdlib.h>
#include "linkedList.h"

struct node {
    Customer data;
    struct node *next;
};

typedef struct node Node;


LinkedList *loadPreexistingList(const char *filename) {
    FILE *file = fopen(filename, "rb");

    LinkedList *list = malloc(sizeof(LinkedList));

    if (list == NULL) {
        if (file != NULL) fclose(file);
        exit(EXIT_FAILURE);
    }

    *list = NULL;

    if (file == NULL) {
        return list;
    }

    LinkedList tail = NULL;
    Customer customer;

    while (fread(&customer, sizeof(Customer), 1, file) == 1) {

        LinkedList newNode = malloc(sizeof(struct node));

        if (newNode == NULL) {
            fclose(file);
            exit(EXIT_FAILURE);
        }

        newNode->data = customer;
        newNode->next = NULL;

        if (*list == NULL) {
            *list = newNode;
        } else {
            tail->next = newNode;
        }

        tail = newNode;
    }

    fclose(file);

    return list;
}
