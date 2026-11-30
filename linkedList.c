#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linkedList.h"
#include "myStringLib.h"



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


void searchUserById(LinkedList *list){

    if(list == NULL){
        exit(EXIT_FAILURE);
    }

    int searchedId;
    printf("\n Please digit a id to search an user in our database:");
    scanf("%d", &searchedId);
    getchar();

    Node *no = *list;

    while(no != NULL && no->data.code != searchedId ){
        no = no->next;
    }
    if(no == NULL){
        printf("\n Unfortunately we can't find the user with the code that you have just written. Please digit a different code\n\n");
        return;
    }
    else{
        printf("\n user found");
        showOneCustomer(no->data);
        return;
    }


}


void searchUsersByName(LinkedList *list){
   if(list == NULL){
        exit(EXIT_FAILURE);
    };

    int counter = 0;
    char searchedName[50];
    printf("\nPlease digit a name to search users in our database:");

    fgets(searchedName, sizeof(searchedName), stdin);
    searchedName[strcspn(searchedName, "\n")] = '\0';

    while(searchedName[0] == '\0'){
        printf("\nPlease digit a valid user name:");
        fgets(searchedName, sizeof(searchedName), stdin);
        searchedName[strcspn(searchedName, "\n")] = '\0';
    }

    Node *no = *list;

    toLowerCase(searchedName);

   while(no != NULL){

    char lowerCaseNameFromDatabase[50];

    strcpy(lowerCaseNameFromDatabase, no->data.name);
    toLowerCase(lowerCaseNameFromDatabase);

      if(strstr(lowerCaseNameFromDatabase, searchedName) != NULL){
           counter++;
           showOneCustomer(no->data);
      }

        no = no->next;

   }

   if(counter == 0){
    printf("\nWe didn't find any user with this name :( \n\n");
    return;
   }
}



void showOneCustomer(Customer customer){

    printf("\n\n--- details from the user (%d)", customer.code);
    printf("\n user's name: %s", customer.name);
    printf("\n user's cellphone: %s", customer.cellphone);
    printf("\n user's company: %s", customer.company);
    printf("\n user's department: %s", customer.department);
    printf("\n user's email: %s", customer.email);
    printf("\n user's telephone: %s", customer.telephone);

}
