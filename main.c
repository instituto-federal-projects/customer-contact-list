#include <stdio.h>
#include <stdlib.h>
#include "linkedList.h"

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

    return selectOption();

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
     printf("\n option (1): insert customer's contact\n");
     break;
   case 2:
     printf("\n option (2): show all customers contacts\n");
     break;
   case 3:
     searchUserById(list);
     break;
   case 4:
     searchUsersByName(list);
     break;
   case 5:
      printf("\n option (5): edit customer\n");
      break;
   case 6:
     printf("\n option (6): remove customer\n");
     break;

    }

    system("pause");
    system("cls");
    option = showMenu();

    }




    return 0;
}
