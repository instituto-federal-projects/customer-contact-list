#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "linkedList.h"
#include "myValidationLib.h"

int showMenu();
int selectOption(void);
Customer createCustomer();
bool validateCustomer(Customer *customer, const char *codeInput);

 int showMenu(){

    printf("\n\n ----- Welcome to the list of contact customer from our company -------");
    printf("\n the following options are what you can do in this program. Please select an option, writing its respective number\n\n");
    printf("\n option (1): insert customer's contact");
    printf("\n option (2): show all customers contacts");
    printf("\n option (3): search by ID");
    printf("\n option (4): search by name");
    printf("\n option (5): edit customer");
    printf("\n option (6): remove customer");
    printf("\n option (7): save and exit");

    int option = selectOption();

    return option;
    }


int selectOption(void) {
    int selectedOptionNumber = 0;
    int inputStatus = 0;

    while (1) {
        printf("\n\nNumber of the option selected (1-7): ");

        inputStatus = scanf("%d", &selectedOptionNumber);

        // 1. Check whether the input is a valid integer
        if (inputStatus != 1) {
            printf("\n[ERROR] Numbers only! Please enter digits.\n");

            // Clear the input buffer
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        // 2. Clear the leftover characters from the input buffer
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        // 3. Validate the option range (1-7)
        if (selectedOptionNumber < 1 || selectedOptionNumber > 7) {
            printf("\n--- Please select an option that exists (1 to 7) ---\n");
            continue;
        }

        // 4. Valid input: exit the loop
        break;
    }


    return selectedOptionNumber;

}



int main() {

    LinkedList *list = NULL;
    list = loadPreexistingList("contacts.dat");

    printf(list == NULL ? "\nList is empty.\n" : "\nList loaded successfully.\n");


    int option = showMenu();

    while(option != 7){

    system("cls");
    switch(option){

   case 1:
     insertOrdered(list, createCustomer());
     break;
   case 2:
     listAllCustomers(list);
     break;
   case 3:
     searchCustomerById(list);
     break;
   case 4:
     searchCustomersByName(list);
     break;
   case 5:
      editCustomer(list);
      break;
   case 6:
     printf("\n option (6): remove customer\n");
     break;

    }

    system("pause");
    system("cls");
    option = showMenu();

    }

    persistListToFile(*list, "contacts.dat");
    freeList(list);
    return 0;
}

Customer createCustomer() {
    Customer newCustomer;
    char input[100];

    printf("\nEnter customer code: ");
    fgets(input, sizeof(input), stdin);

    printf("Enter customer name: ");
    fgets(newCustomer.name, sizeof(newCustomer.name), stdin);
    newCustomer.name[strcspn(newCustomer.name, "\n")] = '\0'; // Remove newline character

    printf("Enter customer company: ");
    fgets(newCustomer.company, sizeof(newCustomer.company), stdin);
    newCustomer.company[strcspn(newCustomer.company, "\n")] = '\0';

    printf("Enter customer department: ");
    fgets(newCustomer.department, sizeof(newCustomer.department), stdin);
    newCustomer.department[strcspn(newCustomer.department, "\n")] = '\0';

    printf("Enter customer telephone: ");
    fgets(newCustomer.telephone, sizeof(newCustomer.telephone), stdin);
    newCustomer.telephone[strcspn(newCustomer.telephone, "\n")] = '\0';

    printf("Enter customer cellphone: ");
    fgets(newCustomer.cellphone, sizeof(newCustomer.cellphone), stdin);
    newCustomer.cellphone[strcspn(newCustomer.cellphone, "\n")] = '\0';

    printf("Enter customer email: ");
    fgets(newCustomer.email, sizeof(newCustomer.email), stdin);
    newCustomer.email[strcspn(newCustomer.email, "\n")] = '\0';

    if (!validateCustomer(&newCustomer, input)) {
        printf("Invalid customer data. Please try again.\n");
        return createCustomer();
    }

    return newCustomer;
}

bool validateCustomer(Customer *customer, const char *codeInput) {
    bool isValid = true;

    if (!isValidCode(atoi(codeInput))) {
        printf("Invalid code. It must be a positive integer.\n");
        isValid = false;
    } else {
        customer->code = atoi(codeInput);
    }
    if (!isValidName(customer->name)) {
        printf("Invalid name. It cannot be empty.\n");
        isValid = false;
    }
    if (!isValidName(customer->company)) {
        printf("Invalid company name. It cannot be empty.\n");
        isValid = false;
    }
    if(!isValidName(customer->department)) {
        printf("Invalid department name. It cannot be empty.\n");
        isValid = false;
    }
    if (!isValidTelephone(customer->telephone)) {
        printf("Invalid telephone. It must contain only digits.\n");
        isValid = false;
    }
    if (!isValidCellphone(customer->cellphone)) {
        printf("Invalid cellphone. It must contain exactly 11 digits.\n");
        isValid = false;
    }
    if (!isValidEmail(customer->email)) {
        printf("Invalid email. It must contain '@' and '.'.\n");
        isValid = false;
    }
    return isValid;
}
