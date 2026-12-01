#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "linkedList.h"
#include "myStringLib.h"


struct node {
    Customer data;
    struct node *next;
};

typedef struct node Node;

void persistListToFile(Node *list, const char *filename);
bool isDuplicateCode(Node *currentNode, int code);

/// @brief Loads a preexisting list of customers from a file
/// @param filename 
/// @return pointer to the loaded list or NULL if the file could not be opened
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

/// @brief searches for a customer by ID in the linked list and returns a pointer to the node if found
/// @param list 
/// @return pointer to the found node or NULL if not found
LinkedList *searchCustomerById(LinkedList *list){

    if(list == NULL){
        exit(EXIT_FAILURE);
    }

    int searchedId;
    printf("\n Please digit an id to search the user in our database:");
    scanf("%d", &searchedId);
    getchar();

    Node *no = *list;
    LinkedList *foundNode = NULL;

    while(no != NULL && no->data.code != searchedId ){
        no = no->next;
    }
    if(no == NULL){
        printf("\n Unfortunately we can't find the user with the code that you have just written. Please digit a different code\n\n");
        return NULL;
    }
    else{
        printf("\n user found");
        showOneCustomer(no->data);
        *foundNode = no;
        return foundNode;
    }


}

/// @brief searches for customers by name in the linked list and displays their details if found
/// @param list 
void searchCustomersByName(LinkedList *list){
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
    printf("\nWe didn't find any customer with this name :( \n\n");
    return;
   }
}

 /// @brief edits the information of an existing customer
 /// @param list 
 void editCustomer(LinkedList *list){

   LinkedList *userFound = searchCustomerById(list);

   if(userFound != NULL){
        // Igor please put the dialog that you are gonna create here :)
    printf("\n\nDo you have sure that you want to update this customer?");
    printf("please digit 0 for no and 1 for yes");
   };

 }

/// @brief shows the details of a single customer
/// @param customer 
void showOneCustomer(Customer customer){

    printf("\n\n--- details from the customer (%d)", customer.code);
    printf("\n customer's name: %s", customer.name);
    printf("\n customer's cellphone: %s", customer.cellphone);
    printf("\n customer's company: %s", customer.company);
    printf("\n customer's department: %s", customer.department);
    printf("\n customer's email: %s", customer.email);
    printf("\n customer's telephone: %s", customer.telephone);

}

/// @brief Inserts a new customer into the linked list in an ordered manner based on the customer code. If a customer with the same code already exists, it will not insert the new customer and will print a message indicating that the customer already exists. After insertion, it persists the updated list to a file named "contacts.dat".
/// @param list 
/// @param customer 
void insertOrdered(LinkedList *list, Customer customer) {

    if (list == NULL) {
        printf("Invalid list pointer.\n");
        return;
    }

    Node *current = *list;
    Node *previous = NULL;

    while (current != NULL && current->data.code < customer.code) {
        previous = current;
        current = current->next;
    }

    if (isDuplicateCode(current, customer.code)) {
        printf("Customer with code %d already exists.\n", customer.code);
        return;
    }

    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        printf("Failed to allocate memory.\n");
        return;
    }

    newNode->data = customer;
    newNode->next = current;

    if (previous == NULL) {
        *list = newNode;
    }

    else {
        previous->next = newNode;
    }

    persistListToFile(*list, "contacts.dat");

    printf("Customer successfully inserted!\n");
}

/// @brief lists all customers in the linked list
/// @param list 
void listAllCustomers(LinkedList *list) {
    if (list == NULL || *list == NULL) {
        printf("No customers found.\n");
        return;
    }

    Node *current = *list;

    while (current != NULL) {
        showOneCustomer(current->data);
        current = current->next;
    }
}

/// @brief frees the memory allocated for the linked list and sets the list pointer to NULL
/// @param list 
void freeList(LinkedList *list) {
    if (list == NULL && *list == NULL) {
        return;
    }

    Node *current = *list;
    Node *nextNode;

    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }

    *list = NULL;
}

/// @brief Persists the linked list to a file
/// @param list 
/// @param filename 
void persistListToFile(Node *list, const char *filename) {
    if (list == NULL) {
        return;
    }

    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Failed to open file %s for writing.\n", filename);
        exit(EXIT_FAILURE);
    }

    Node *current = list;
    while (current != NULL) {
        fwrite(&current->data, sizeof(Customer), 1, file);
        current = current->next;
    }

    fclose(file);
}

/// @brief Checks if a customer with the given code already exists in the list
/// @param currentNode 
/// @param code 
/// @return boolean indicating whether a duplicate code exists
bool isDuplicateCode(Node *currentNode, int code) {
    if (currentNode == NULL) {
        return false;
    }

    if (currentNode->data.code == code) {
        return true;
    }

    return false;
}