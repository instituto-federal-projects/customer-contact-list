typedef struct customer {
    int code;
    char name[50];
    char company[100];
    char department[50];
    char telephone[15];
    char cellphone[15];
    char email[100];
} Customer;

typedef struct node* LinkedList;

LinkedList *loadPreexistingList(const char *filename);

void showOneCustomer(Customer customer);

void searchUserById(LinkedList *list);

void searchUsersByName(LinkedList *list);
