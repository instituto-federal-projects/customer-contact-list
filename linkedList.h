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
typedef struct node Node;

LinkedList *loadPreexistingList(const char *filename);

void showOneCustomer(Customer customer);

Node *searchCustomerById(LinkedList *list);

void searchCustomersByName(LinkedList *list);

void editCustomer(LinkedList *list);

void insertOrdered(LinkedList *list, Customer customer);

void listAllCustomers(LinkedList *list);

void freeList(LinkedList *list);

void persistListToFile(LinkedList list, const char *filename);
bool validateCustomer(Customer *customer, const char *codeInput);

void deleteCustomer(LinkedList *list);
