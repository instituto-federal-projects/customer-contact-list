#include <stdio.h>
#include <stdlib.h>
#include "linkedList.h"


int main() {
    LinkedList *list = NULL;
    list = loadPreexistingList("contacts.dat");

    printf(list == NULL ? "List is empty.\n" : "List loaded successfully.\n");
    return 0;
}