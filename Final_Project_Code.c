#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h> // sleep library
#define HASH_SIZE 10

//locks
pthread_mutex_t Customerlock;
pthread_mutex_t Employeelock;
pthread_mutex_t Paymentlock;
pthread_mutex_t Bookinglock;
pthread_mutex_t Resourcelock;

//Global Variables
int     SSN, phoneNumber, ID, customerID, resourceID, employeeID, capacity;
char    fName[30], lName[30], email[30], companyName[30], position[30];
float   salary, amount;
char    date[30], method[30], status[30];
int     startTime, endTime;
char    name[30], type[30], location[30];

int     newPhoneNumber, newStartTime, newEndTime, newCustomerID, newResourceID;
char    newFName[30], newLName[30], newEmail[30], newCompanyName[30], newStatus[30];
char    newName[30], newType[30], newLocation[30], newDate[30], newMethod[30], newPosition[30];
int     newCapacity, newEmployeeID;
float   newAmount, newSalary;

//Database Entities
struct Customer {
    int     SSN;
    char    fName[30];
    char    lName[30];
    char    email[30];
    int     phoneNumber;
    char    companyName[30];
};

struct Employee {
    int     ID;
    char    fName[30];
    char    lName[30];
    char    email[30];
    int     phoneNumber;
    float   salary;
    char    position[30];
};

struct Booking {
    int     ID;
    char    date[30];
    int     startTime;
    int     endTime;
    char    status[30]; //(confirmed, completed)
    int     customerID;
    int     resourceID;
};

struct Payment {
    int     ID;
    float   amount;
    char    date[30];
    char    method[30]; // (credit card, cash, bank transfer)
    char    status[30]; // (paid, pending, failed)
    int     customerID;
};

struct Resource {
    int     ID;
    char    name[30];
    char    type[30]; //Meeting Room, Conference Room, Private Office, Training Room, Event space
    int     capacity;
    char    location[30];
    int     employeeID;
};

struct Hash {
    int key; // primary key as SSN, ID
    int index; // index of array in the data records
    struct Hash* next; // to handle collisions
};

// Array index counters
int numberofCustomers;
int numberofEmployees;
int numberofPayments;
int numberofResources;
int numberofBookings;

// buffers
struct Customer *CustomerDB = NULL;
struct Employee *EmployeeDB = NULL;
struct Booking *BookingDB = NULL;
struct Payment *PaymentDB = NULL;
struct Resource *ResourceDB = NULL;

// hash tables for indexing
struct Hash* CustomerHashingTable[HASH_SIZE] = {NULL};
struct Hash* EmployeeHashingTable[HASH_SIZE] = {NULL};
struct Hash* BookingHashingTable[HASH_SIZE] = {NULL};
struct Hash* PaymentHashingTable[HASH_SIZE] = {NULL};
struct Hash* ResourceHashingTable[HASH_SIZE] = {NULL};

//hash function
int hashfunction (int key);

// search
struct Customer* searchCustomer (int CustomerID);
struct Employee* searchEmployee (int EmployeeID);
struct Booking* searchBooking (int BookingID);
struct Payment* searchPayment (int PaymentID);
struct Resource* searchResource (int ResourceID);

// insert
void insertCustomer (int SSN, char fName[], char lName[], char email[], int phoneNumber, char companyName[]);
void insertBooking (int ID, char date[], int startTime, int endTime, char status[], int customerID, int resourceID);
void insertResource (int ID, char name[], char type[], int capacity, char location[], int employeeID);
void insertEmployee (int ID, char fName[], char lName[], char email[], int phoneNumber, float salary, char position[]);
void insertPayment (int ID, float amount, char date[], char method[], char status[], int customerID);

// delete
void deleteCustomer (int SSN);
void deleteBooking (int ID);
void deleteResource (int ID);
void deleteEmployee (int ID);
void deletePayment (int ID);

// update
void updateCustomer (int SSN, char newFName[], char newLName[], char newEmail[], int newPhoneNumber, char newCompanyName[]);
void updateBooking (int ID, char newDate[], int newStartTime, int newEndTime, char newStatus[], int newCustomerID, int newResourceID);
void updateResource (int ID, char newName[], char newType[], int newCapacity, char newLocation[], int newEmployeeID);
void updateEmployee (int ID, char newFName[], char newLName[], char newEmail[], int newPhoneNumber, float newSalary, char newPosition[]);
void updatePayment (int ID, float newAmount, char newDate[], char newMethod[], char newStatus[], int newCustomerID);

// display
void displayCustomer ();
void displayBooking ();
void displayResource ();
void displayEmployee ();
void displayPayment ();

// load data from csv
void loadCustomerfromCSV(char* filename);
void loadBookingfromCSV(char* filename);
void loadResourcefromCSV(char* filename);
void loadEmployeefromCSV(char* filename);
void loadPaymentfromCSV(char* filename);

// save data to csv
void saveCustomertoCSV(char* filename);
void saveBookingtoCSV(char* filename);
void saveResourcetoCSV(char* filename);
void saveEmployeetoCSV(char* filename);
void savePaymenttoCSV(char* filename);

// print by ID
void printCustomerByID (int SSN);
void printBookingByID(int ID);
void printResourceByID (int ID);
void printEmployeeByID (int ID);
void printPaymentByID (int ID);

// main menu
void customerMainMenu(int choice);
void manageRecords(int choice);
void reports(int choice);

// other Functions
int hasBookings(int ID);
int hasPayments(int ID);
void setEmployeeNull(int ID);
void filterResourcesBasedOnType();
void filterResourcesBasedOnLocation();
void filterResourcesBasedOnCapacity();
void customerCount();
void bookingCount();
void resourceCount();
void employeeCount();
void paymentCount();
void revenue();
int checkResourceAvalability (int resourceID, char date[], int startTime, int endTime);
void mostBookedResources();
void mostFrequentCustomers();
void totalBookingPerResource();

//Testing
void unitTesting ();
void integrationTesting();

int hashfunction (int key) {
    int index;
    index = key % HASH_SIZE;
    return index;
}

struct Customer* searchCustomer(int CustomerID) {

    int index;
    index = hashfunction(CustomerID);
    struct Hash* search = CustomerHashingTable[index];
    while (search != NULL) {
        if (search->key == CustomerID) {
            return &CustomerDB[search->index];// works on returning the pointer of the record needed
        }
        search = search->next; // because it handles collisions using separate chaining it checks the chains in case of collisions so it sets the search to the nest node in the block
    }

    return NULL; // the record does not exist
}

struct Employee* searchEmployee(int EmployeeID) {

    int index;
    index = hashfunction(EmployeeID);
    struct Hash* search = EmployeeHashingTable[index];

    while (search != NULL) {
        if (search->key == EmployeeID) {
            return &EmployeeDB[search->index];
        }
        search = search->next;
    }
    return NULL;
}

struct Booking* searchBooking(int BookingID) {

    int index;
    index = hashfunction(BookingID);

    struct Hash* search = BookingHashingTable[index];

    while (search != NULL) {
        if (search->key == BookingID) {
            return &BookingDB[search->index];
        }
        search = search->next;
    }
    return NULL;
}

struct Payment* searchPayment(int PaymentID) {
    int index;
    index = hashfunction(PaymentID);

    struct Hash* search = PaymentHashingTable[index];

    while (search != NULL) {
        if (search->key == PaymentID) {
            return &PaymentDB[search->index];

        }
        search = search->next;
    }
    return NULL;
}

struct Resource* searchResource(int ResourceID) {

    int index;
    index = hashfunction(ResourceID);

    struct Hash* search = ResourceHashingTable[index];

    while (search != NULL) {
        if (search->key == ResourceID) {
            return &ResourceDB[search->index];
        }
        search = search->next;
    }
    return NULL;

}

void insertCustomer (int SSN, char fName[], char lName[], char email[], int phoneNumber, char companyName[]) {

    pthread_mutex_lock(&Customerlock);
    if (searchCustomer(SSN) != NULL) {
        printf("Customer record already exists!!\n");
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    numberofCustomers++;
    CustomerDB = realloc (CustomerDB, numberofCustomers * sizeof(struct Customer));

    CustomerDB[numberofCustomers - 1].SSN = SSN;
    strcpy(CustomerDB[numberofCustomers - 1].fName, fName);
    strcpy(CustomerDB[numberofCustomers - 1].lName, lName);
    strcpy(CustomerDB[numberofCustomers - 1].email, email);
    CustomerDB[numberofCustomers - 1].phoneNumber = phoneNumber;
    strcpy(CustomerDB[numberofCustomers - 1].companyName, companyName);

    // hashing and handling collisions
    int hashIndex = hashfunction(SSN);
    struct Hash* node = malloc(sizeof(struct Hash));
    node->key = SSN;
    node->index = numberofCustomers - 1; // last customer added
    node-> next = CustomerHashingTable[hashIndex]; // to the bucket chain
    CustomerHashingTable[hashIndex] = node;

    printf("A new customer record is added.\n");

    pthread_mutex_unlock(&Customerlock);

}

void insertBooking (int ID, char date[], int startTime, int endTime, char status[], int customerID, int resourceID) {

    pthread_mutex_lock(&Customerlock);
    pthread_mutex_lock(&Resourcelock);
    pthread_mutex_lock(&Bookinglock);

    if (searchBooking(ID) != NULL) {
        printf("Booking record already exists!!\n");
        pthread_mutex_unlock(&Bookinglock);
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    // check for customer ID that exists in the customer records
    if(searchCustomer(customerID) == NULL) {
        printf("Customer doesn't exists, booking record can't be created!!\n");
        pthread_mutex_unlock(&Bookinglock);
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    // check resource id that exists in the resource records
    if(searchResource(resourceID) == NULL) {
        printf("Resource doesn't exists, booking record can't be created!!\n");
        pthread_mutex_unlock(&Bookinglock);
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Customerlock);
        return;
    }


    if (checkResourceAvalability(resourceID, date, startTime, endTime) == 0) {
        printf("Resource already booked at this date and time!\n");
        pthread_mutex_unlock(&Bookinglock);
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    numberofBookings++;
    BookingDB = realloc (BookingDB, numberofBookings * sizeof(struct Booking));

    BookingDB[numberofBookings - 1].ID = ID;
    BookingDB[numberofBookings - 1].customerID = customerID;
    BookingDB[numberofBookings - 1].resourceID = resourceID;
    strcpy(BookingDB[numberofBookings - 1].date, date);
    BookingDB[numberofBookings - 1].startTime = startTime;
    BookingDB[numberofBookings - 1].endTime = endTime;
    strcpy(BookingDB[numberofBookings - 1].status, status);

    //hashing
    int hashIndex = hashfunction(ID);
    struct Hash* node = malloc(sizeof(struct Hash));
    node->key = ID;
    node->index = numberofBookings - 1;
    node->next = BookingHashingTable[hashIndex];
    BookingHashingTable[hashIndex] = node;

    printf("A new booking record is added.\n");

    pthread_mutex_unlock(&Bookinglock);
    pthread_mutex_unlock(&Resourcelock);
    pthread_mutex_unlock(&Customerlock);

}

void insertResource (int ID, char name[], char type[], int capacity, char location[], int employeeID) {

    pthread_mutex_lock(&Employeelock);
    pthread_mutex_lock(&Resourcelock);

    if (searchResource(ID) != NULL) {
        printf("Resource record already exists!!\n");
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Employeelock);
        return;
    }

    // check for Employee ID that exists in the employee records
    if(searchEmployee(employeeID) == NULL) {
        printf("Employee doesn't exists, resource record can't be created!!\n");
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Employeelock);
        return;
    }

    numberofResources++;
    ResourceDB = realloc (ResourceDB, numberofResources * sizeof(struct Resource));

    ResourceDB[numberofResources - 1].ID = ID;
    ResourceDB[numberofResources - 1].employeeID = employeeID;
    strcpy(ResourceDB[numberofResources- 1].name, name);
    strcpy(ResourceDB[numberofResources- 1].type, type);
    ResourceDB[numberofResources - 1].capacity = capacity;
    strcpy(ResourceDB[numberofResources- 1].location, location);

    //hashing
    int hashIndex = hashfunction(ID);
    struct Hash* node = malloc(sizeof(struct Hash));
    node->key = ID;
    node->index = numberofResources - 1;
    node->next = ResourceHashingTable[hashIndex];
    ResourceHashingTable[hashIndex] = node;

    printf("A new Resource record is added.\n");

    pthread_mutex_unlock(&Resourcelock);
    pthread_mutex_unlock(&Employeelock);
}

void insertEmployee (int ID, char fName[], char lName[], char email[], int phoneNumber, float salary, char position[]) {

    pthread_mutex_lock(&Employeelock);

    if (searchEmployee(ID) != NULL) {
        printf("Employee record already exists!!\n");
        pthread_mutex_unlock(&Employeelock);
        return;
    }

    numberofEmployees++;
    EmployeeDB = realloc (EmployeeDB, numberofEmployees * sizeof(struct Employee));

    EmployeeDB[numberofEmployees - 1].ID = ID;
    strcpy(EmployeeDB[numberofEmployees - 1].fName, fName);
    strcpy(EmployeeDB[numberofEmployees - 1].lName, lName);
    strcpy(EmployeeDB[numberofEmployees- 1].email, email);
    EmployeeDB[numberofEmployees - 1].phoneNumber = phoneNumber;
    EmployeeDB[numberofEmployees - 1].salary = salary;
    strcpy(EmployeeDB[numberofEmployees- 1].position, position);

    //hashing
    int hashIndex = hashfunction(ID);
    struct Hash* node = malloc(sizeof(struct Hash));
    node->key = ID;
    node->index = numberofEmployees - 1;
    node->next = EmployeeHashingTable[hashIndex];
    EmployeeHashingTable[hashIndex] = node;

    printf("A new employee record is added.\n");

    pthread_mutex_unlock(&Employeelock);

}

void insertPayment (int ID, float amount, char date[], char method[], char status[], int customerID) {

    pthread_mutex_lock(&Customerlock);
    pthread_mutex_lock(&Paymentlock);

    if (searchPayment(ID) != NULL) {
        printf("Payment record exists!!\n");
        pthread_mutex_unlock(&Paymentlock);
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    // check for customer ID that exists in the customer records
    if(searchCustomer(customerID) == NULL) {
        printf("Customer doesn't exists, payment can't be created!!\n");
        pthread_mutex_unlock(&Paymentlock);
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    numberofPayments++;
    PaymentDB = realloc (PaymentDB, numberofPayments * sizeof(struct Payment));

    PaymentDB[numberofPayments - 1].ID = ID;
    PaymentDB[numberofPayments - 1].customerID = customerID;
    PaymentDB[numberofPayments - 1].amount = amount;
    strcpy(PaymentDB[numberofPayments- 1].date, date);
    strcpy(PaymentDB[numberofPayments- 1].method, method);
    strcpy(PaymentDB[numberofPayments- 1].status, status);

    int hashIndex = hashfunction(ID);
    struct Hash* node = malloc(sizeof(struct Hash));
    node->key = ID;
    node->index = numberofPayments - 1;
    node->next =  PaymentHashingTable[hashIndex];
    PaymentHashingTable[hashIndex] = node;

    printf("A new payment record is added.\n");

    pthread_mutex_unlock(&Paymentlock);
    pthread_mutex_unlock(&Customerlock);
}

void displayCustomer () {

    pthread_mutex_lock(&Customerlock);

    if (numberofCustomers == 0) {
        printf("There are no customer records!!\n");
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    for (int i=0; i < numberofCustomers; i++) {
        printf("\nCustomer SSN: %d \n", CustomerDB[i].SSN);
        printf("Customer First Name: %s \n", CustomerDB[i].fName);
        printf("Customer Last Name: %s \n", CustomerDB[i].lName);
        printf("Customer Email: %s \n", CustomerDB[i].email);
        printf("Customer Phone Number: %d \n", CustomerDB[i].phoneNumber);
        printf("Customer Company Name: %s \n", CustomerDB[i].companyName);
    }

    pthread_mutex_unlock(&Customerlock);
}

void displayBooking () {

    pthread_mutex_lock(&Bookinglock);

    if (numberofBookings == 0) {
        printf("There are no booking records!!\n");
        pthread_mutex_unlock(&Bookinglock);
        return;
    }

    for (int i=0; i< numberofBookings; i++) {
        printf("\nBooking ID: %d \n", BookingDB[i].ID);
        printf("Booking Date: %s \n", BookingDB[i].date);
        printf("Booking Start Time: %d \n", BookingDB[i].startTime);
        printf("Booking End Time: %d \n", BookingDB[i].endTime);
        printf("Booking Status: %s \n", BookingDB[i].status);
        printf("Customer ID: %d \n", BookingDB[i].customerID);
        printf("Resource ID: %d \n", BookingDB[i].resourceID);

    }

    pthread_mutex_unlock(&Bookinglock);

}

void displayResource () {

    pthread_mutex_lock(&Resourcelock);

    if (numberofResources == 0) {
        printf("There are no resource records!!\n");
        pthread_mutex_unlock(&Resourcelock);
        return;
    }

    for (int i=0; i< numberofResources; i++) {

        printf("\nResource ID: %d \n", ResourceDB[i].ID);
        printf("Resource Name: %s \n", ResourceDB[i].name);
        printf("Resource Type: %s \n", ResourceDB[i].type);
        printf("Resource Capacity: %d \n", ResourceDB[i].capacity);
        printf("Resource Location: %s \n", ResourceDB[i].location);
        printf("Employee ID: %d \n", ResourceDB[i].employeeID);

    }

    pthread_mutex_unlock(&Resourcelock);

}

void displayEmployee () {

    pthread_mutex_lock(&Employeelock);

    if (numberofEmployees == 0) {
        printf("There are no employee records!!\n");
        pthread_mutex_unlock(&Employeelock);
        return;
    }

    for (int i=0; i< numberofEmployees; i++) {

        printf("\nEmployee ID: %d \n", EmployeeDB[i].ID);
        printf("Employee First Name: %s \n", EmployeeDB[i].fName);
        printf("Employee Last Name: %s \n", EmployeeDB[i].lName);
        printf("Employee Email: %s \n", EmployeeDB[i].email);
        printf("Employee Phone Number: %d \n", EmployeeDB[i].phoneNumber);
        printf("Employee Salary: %f \n", EmployeeDB[i].salary);
        printf("Employee Position: %s \n", EmployeeDB[i].position);

    }
    pthread_mutex_unlock(&Employeelock);
}

void displayPayment () {

    pthread_mutex_lock(&Paymentlock);

    if (numberofPayments == 0) {
        printf("There are no payment records!!\n");
        pthread_mutex_unlock(&Paymentlock);
        return;
    }

    for (int i=0; i< numberofPayments; i++) {

        printf("\nPayment ID: %d \n", PaymentDB[i].ID);
        printf("Payment Amount: %f \n", PaymentDB[i].amount);
        printf("Payment Date: %s \n", PaymentDB[i].date);
        printf("Payment Method: %s \n", PaymentDB[i].method);
        printf("Payment Status: %s \n", PaymentDB[i].status);
        printf("Customer ID: %d \n", PaymentDB[i].customerID);


    }
    pthread_mutex_unlock(&Paymentlock);
}

void deleteCustomer (int SSN) {

    pthread_mutex_lock(&Customerlock);
    pthread_mutex_lock(&Bookinglock);
    pthread_mutex_lock(&Paymentlock);

    //search before delete
    struct Customer* customer = searchCustomer(SSN);

    if (customer == NULL) {
        printf("Customer record not found.\n");
        pthread_mutex_unlock(&Paymentlock);
        pthread_mutex_unlock(&Bookinglock);
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    //refuse to delete a customer if it has a booking or a payment
    if (hasBookings(SSN) || hasPayments(SSN)) {
        printf("Cannot delete Customer: has bookings/payments.\n");
        pthread_mutex_unlock(&Paymentlock);
        pthread_mutex_unlock(&Bookinglock);
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    // locate the hash node
    int hashIndex = hashfunction(SSN);
    struct Hash* prev = NULL;
    struct Hash* node = CustomerHashingTable[hashIndex];

    while(node != NULL && node->key != SSN) {
        prev = node;
        node = node -> next;
    }


    int delIndex = node->index;   // position in CustomerDB
    // remove the hash node of the record to be deleted from the chain
    if(prev == NULL) { // the node is in the head of the chain
        CustomerHashingTable[hashIndex] = node->next;
    } else {
        prev->next = node->next;

    }
    free(node);

    // Shift array to delete/remove record // shift left
    for (int i = delIndex; i < numberofCustomers - 1; i++) {
        CustomerDB[i] = CustomerDB[i + 1];
    }
    numberofCustomers--;

    // Update hash table indices in all hashing chains
    for (int i = 0; i < HASH_SIZE; i++) {
        struct Hash* curr = CustomerHashingTable[i];
        while (curr != NULL) {
            if (curr->index > delIndex)
                curr->index--;
            curr = curr->next;
        }
    }

    // reallocate the array as there is a record deleted
    if (numberofCustomers > 0) {
        CustomerDB = realloc(CustomerDB, numberofCustomers * sizeof(struct Customer));
    } else {
        free(CustomerDB);
        CustomerDB = NULL;
    }

    printf("\nCustomer record deleted.\n");
    pthread_mutex_unlock(&Paymentlock);
    pthread_mutex_unlock(&Bookinglock);
    pthread_mutex_unlock(&Customerlock);

}

void deleteBooking (int ID) {

    pthread_mutex_lock(&Bookinglock);

    struct Booking* booking = searchBooking(ID);

    if (booking == NULL) {
        printf("Booking record not found.\n");
        pthread_mutex_unlock(&Bookinglock);
        return;
    }


    int hashIndex = hashfunction(ID);
    struct Hash* prev = NULL;
    struct Hash* node = BookingHashingTable[hashIndex];

    while(node != NULL && node->key != ID) {
        prev = node;
        node = node -> next;
    }

    int delIndex = node->index;

    if(prev == NULL) {
        BookingHashingTable[hashIndex] = node->next;
    } else {
        prev->next = node->next;

    }
    free(node);


    for (int i = delIndex; i < numberofBookings - 1; i++) {
        BookingDB[i] = BookingDB[i + 1];
    }
    numberofBookings--;

    for (int i = 0; i < HASH_SIZE; i++) {
        struct Hash* curr = BookingHashingTable[i];
        while (curr != NULL) {
            if (curr->index > delIndex)
                curr->index--;
            curr = curr->next;
        }
    }

    if (numberofBookings > 0) {
        BookingDB = realloc(BookingDB, numberofBookings * sizeof(struct Booking));
    } else {
        free(BookingDB);
        BookingDB = NULL;
    }

    printf("\nBooking record is deleted.\n");
    pthread_mutex_unlock(&Bookinglock);
}

void deleteResource (int ID) {

    pthread_mutex_lock(&Resourcelock);
    pthread_mutex_lock(&Bookinglock);

    struct Resource* resource = searchResource(ID);

    if (resource == NULL) {
        printf("Resource record not found.\n");
        pthread_mutex_unlock(&Bookinglock);
        pthread_mutex_unlock(&Resourcelock);
        return;
    }

    // refuse to delete a resource if it has booking
    if (hasBookings(ID)) {
        printf("Cannot delete resource: has bookings.\n");
        pthread_mutex_unlock(&Bookinglock);
        pthread_mutex_unlock(&Resourcelock);
        return;
    }

    int hashIndex = hashfunction(ID);
    struct Hash* prev = NULL;
    struct Hash* node = ResourceHashingTable[hashIndex];

    while(node != NULL && node->key != ID) {
        prev = node;
        node = node -> next;
    }

    int delIndex = node->index;

    if(prev == NULL) {
        ResourceHashingTable[hashIndex] = node->next;
    } else {
        prev->next = node->next;

    }
    free(node);

    for (int i = delIndex; i < numberofResources - 1; i++) {
        ResourceDB[i] = ResourceDB[i + 1];
    }
    numberofResources--;

    for (int i = 0; i < HASH_SIZE; i++) {
        struct Hash* curr = ResourceHashingTable[i];
        while (curr != NULL) {
            if (curr->index > delIndex)
                curr->index--;
            curr = curr->next;
        }
    }

    if (numberofResources > 0) {
        ResourceDB = realloc(ResourceDB, numberofResources * sizeof(struct Resource));
    } else {
        free(ResourceDB);
        ResourceDB = NULL;
    }

    printf("\nResource record deleted.\n");
    pthread_mutex_unlock(&Bookinglock);
    pthread_mutex_unlock(&Resourcelock);
}

void deleteEmployee (int ID) {

    pthread_mutex_lock(&Employeelock);
    pthread_mutex_lock(&Resourcelock);

    struct Employee* employee = searchEmployee(ID);

    if (employee == NULL) {
        printf("Employee record not found.\n");
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Employeelock);
        return;
    }

    //set resource child that has the employee who will be deleted (set NULL)
    setEmployeeNull(ID);

    int hashIndex = hashfunction(ID);
    struct Hash* prev = NULL;
    struct Hash* node = EmployeeHashingTable[hashIndex];

    while(node != NULL && node->key != ID) {
        prev = node;
        node = node -> next;
    }

    int delIndex = node->index;

    if(prev == NULL) {
        EmployeeHashingTable[hashIndex] = node->next;
    } else {
        prev->next = node->next;

    }
    free(node);

    for (int i = delIndex; i < numberofEmployees - 1; i++) {
        EmployeeDB[i] = EmployeeDB[i + 1];
    }
    numberofEmployees--;

    for (int i = 0; i < HASH_SIZE; i++) {
        struct Hash* curr = EmployeeHashingTable[i];
        while (curr != NULL) {
            if (curr->index > delIndex)
                curr->index--;
            curr = curr->next;
        }
    }

    if (numberofEmployees > 0) {
        EmployeeDB = realloc(EmployeeDB, numberofEmployees * sizeof(struct Employee));
    } else {
        free(EmployeeDB);
        EmployeeDB = NULL;
    }

    printf("\nEmployee record deleted.\n");
    pthread_mutex_unlock(&Resourcelock);
    pthread_mutex_unlock(&Employeelock);
}

void deletePayment (int ID) {

    pthread_mutex_lock(&Paymentlock);

    struct Payment* payment = searchPayment(ID);

    if (payment == NULL) {
        printf("Payment record not found.\n");
        pthread_mutex_unlock(&Paymentlock);
        return;
    }

    int hashIndex = hashfunction(ID);
    struct Hash* prev = NULL;
    struct Hash* node = PaymentHashingTable[hashIndex];

    while(node != NULL && node->key != ID) {
        prev = node;
        node = node -> next;
    }


    int delIndex = node->index;
    if(prev == NULL) {
        PaymentHashingTable[hashIndex] = node->next;
    } else {
        prev->next = node->next;

    }
    free(node);


    // Shift array
    for (int i = delIndex; i < numberofPayments - 1; i++) {
        PaymentDB[i] = PaymentDB[i + 1];
    }
    numberofPayments--;

    // Update hash table indices
    for (int i = 0; i < HASH_SIZE; i++) {
        struct Hash* curr = PaymentHashingTable[i];
        while (curr != NULL) {
            if (curr->index > delIndex)
                curr->index--;
            curr = curr->next;
        }
    }

    if (numberofPayments > 0) {
        PaymentDB = realloc(PaymentDB, numberofPayments * sizeof(struct Payment));
    } else {
        free(PaymentDB);
        PaymentDB = NULL;
    }

    printf("\nPayment record deleted.\n");
    pthread_mutex_unlock(&Paymentlock);
}

void updateCustomer (int SSN, char newFName[], char newLName[], char newEmail[], int newPhoneNumber, char newCompanyName[]) {

    pthread_mutex_lock(&Customerlock);
    struct Customer* customer = searchCustomer(SSN);
    if (customer == NULL) {
        printf("Customer record not found!!\n");
        pthread_mutex_unlock(&Customerlock);
        return;
    }


    strcpy(customer->fName, newFName);
    strcpy(customer->lName, newLName);
    sleep(5); // for the thread simulation
    strcpy(customer->email, newEmail);
    customer->phoneNumber = newPhoneNumber;
    strcpy(customer->companyName, newCompanyName);

    printf("The customer record was updated.\n");

    pthread_mutex_unlock(&Customerlock);

}

void updateBooking (int ID, char newDate[], int newStartTime, int newEndTime, char newStatus[], int newCustomerID, int newResourceID) {

    pthread_mutex_lock(&Customerlock);
    pthread_mutex_lock(&Resourcelock);
    pthread_mutex_lock(&Bookinglock);

    struct Booking* booking = searchBooking(ID);

    if (booking == NULL) {
        printf("Booking record doesn't exist!!\n");
        pthread_mutex_unlock(&Bookinglock);
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    if (searchCustomer(newCustomerID)==NULL) {
        printf("The Customer record doesn't exists, booking record update failed!!\n");
        pthread_mutex_unlock(&Bookinglock);
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    if (searchResource(newResourceID)==NULL) {
        printf("The Resource record doesn't exists, booking record update failed!!\n");
        pthread_mutex_unlock(&Bookinglock);
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    if (checkResourceAvalability(newResourceID, newDate, newStartTime, newEndTime) == 0) {
        printf("Resource already booked at this date and time!\n");
        pthread_mutex_unlock(&Bookinglock);
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    booking->customerID = newCustomerID;
    booking->resourceID = newResourceID;
    strcpy(booking->date, newDate);
    booking->startTime = newStartTime;
    booking->endTime = newEndTime;
    strcpy(booking->status, newStatus);

    printf("The Booking record was updated.\n");

    pthread_mutex_unlock(&Bookinglock);
    pthread_mutex_unlock(&Resourcelock);
    pthread_mutex_unlock(&Customerlock);
}

void updateResource (int ID, char newName[], char newType[], int newCapacity, char newLocation[], int newEmployeeID) {

    pthread_mutex_lock(&Employeelock);
    pthread_mutex_lock(&Resourcelock);

    struct Resource* resource = searchResource(ID);

    if (resource == NULL) {
        printf("Resource record doesn't exist!!\n");
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Employeelock);
        return;
    }

    if (searchEmployee(newEmployeeID)==NULL) {
        printf("The Employee record doesn't exists, resource record update failed!!\n");
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Employeelock);
        return;
    }

    resource->employeeID = newEmployeeID;
    strcpy(resource->name, newName);
    strcpy(resource->type, newType);
    resource->capacity = newCapacity;
    strcpy(resource->location, newLocation);

    printf("A Resource record was updated.\n");

    pthread_mutex_unlock(&Resourcelock);
    pthread_mutex_unlock(&Employeelock);
}

void updateEmployee (int ID, char newFName[], char newLName[], char newEmail[], int newPhoneNumber, float newSalary, char newPosition[]) {

    pthread_mutex_lock(&Employeelock);

    struct Employee* employee = searchEmployee(ID);

    if (employee == NULL) {
        printf("Employee record doesn't exist!!\n");
        pthread_mutex_unlock(&Employeelock);
        return;
    }

    strcpy(employee->fName, newFName);
    strcpy(employee->lName, newLName);
    strcpy(employee->email, newEmail);
    employee->phoneNumber = newPhoneNumber;
    employee->salary= newSalary;
    strcpy(employee->position, newPosition);

    printf("A Employee record was updated.\n");

    pthread_mutex_unlock(&Employeelock);
}

void updatePayment (int ID, float newAmount, char newDate[], char newMethod[], char newStatus[], int newCustomerID) {

    pthread_mutex_lock(&Customerlock);
    pthread_mutex_lock(&Paymentlock);

    struct Payment* payment = searchPayment(ID);

    if (payment == NULL) {
        printf("Payment Record doesn't exist!!\n");
        pthread_mutex_unlock(&Paymentlock);
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    if (searchCustomer(newCustomerID)==NULL) {
        printf("The new Customer SSN doesn't exists, updating record failed!!\n");
        pthread_mutex_unlock(&Paymentlock);
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    payment->customerID = newCustomerID;
    payment->amount = newAmount;
    strcpy(payment->date, newDate);
    strcpy(payment->method, newMethod);
    strcpy(payment->status, newStatus);

    printf("The Payment record was updated\n");

    pthread_mutex_unlock(&Paymentlock);
    pthread_mutex_unlock(&Customerlock);
}

void printCustomerByID (int SSN) {

    pthread_mutex_lock(&Customerlock);

    struct Customer* customer = searchCustomer(SSN);

    if (customer == NULL) {
        printf("Customer record not found\n");
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    printf("\nCustomer SSN: %d \n", customer->SSN);
    printf("Customer First Name: %s \n", customer->fName);
    printf("Customer Last Name: %s \n", customer->lName);
    printf("Customer Email: %s \n", customer->email);
    printf("Customer Phone Number: %d \n", customer->phoneNumber);
    printf("Customer Company Name: %s \n", customer->companyName);

    pthread_mutex_unlock(&Customerlock);

}

void printBookingByID(int ID) {

    pthread_mutex_lock(&Bookinglock);

    struct Booking* booking = searchBooking(ID);

    if (booking == NULL) {
        printf("Booking record not found\n");
        pthread_mutex_unlock(&Bookinglock);
        return;
    }

    printf("\nBooking ID: %d \n", booking->ID);
    printf("Booking Date: %s \n", booking->date);
    printf("Booking Start Time: %d \n", booking->startTime);
    printf("Booking End Time: %d \n", booking->endTime);
    printf("Booking Status: %s \n", booking->status);
    printf("Customer ID: %d \n", booking->customerID);
    printf("Resource ID: %d \n", booking->resourceID);

    pthread_mutex_unlock(&Bookinglock);

}

void printResourceByID (int ID) {

    pthread_mutex_lock(&Resourcelock);

    struct Resource* resource = searchResource(ID);

    if (resource == NULL) {
        printf("Resource record not found\n");
        pthread_mutex_unlock(&Resourcelock);
        return;
    }

    printf("\nResource ID: %d \n", resource->ID);
    printf("Resource Name: %s \n", resource->name);
    printf("Resource Type: %s \n", resource->type);
    printf("Resource Capacity: %d \n", resource->capacity);
    printf("Resource Location: %s \n", resource->location);
    printf("Employee ID: %d \n", resource->employeeID);

    pthread_mutex_unlock(&Resourcelock);
}

void printEmployeeByID (int ID) {

    pthread_mutex_lock(&Employeelock);

    struct Employee* employee = searchEmployee(ID);

    if (employee == NULL) {
        printf("Employee record not found\n");
        pthread_mutex_unlock(&Employeelock);
        return;
    }

    printf("\nEmployee ID: %d \n", employee->ID);
    printf("Employee First Name: %s \n", employee->fName);
    printf("Employee Last Name: %s \n", employee->lName);
    printf("Employee Email: %s \n", employee->email);
    printf("Employee Phone Number: %d \n", employee->phoneNumber);
    printf("Employee Salary: %f \n", employee->salary);
    printf("Employee Position: %s \n", employee->position);

    pthread_mutex_unlock(&Employeelock);
}

void printPaymentByID (int ID) {

    pthread_mutex_lock(&Paymentlock);

    struct Payment* payment = searchPayment(ID);

    if (payment == NULL) {
        printf("Payment record not found\n");
        pthread_mutex_unlock(&Paymentlock);
        return;
    }
    printf("\nPayment ID: %d \n", payment->ID);
    printf("Payment Amount: %f \n", payment->amount);
    printf("Payment Date: %s \n", payment->date);
    printf("Payment Method: %s \n", payment->method);
    printf("Payment Status: %s \n", payment->status);
    printf("Customer ID: %d \n", payment->customerID);

    pthread_mutex_unlock(&Paymentlock);
}

// helper functions
int checkResourceAvalability(int resourceID, char date[], int startTime, int endTime) {
    for (int i = 0; i < numberofBookings; i++) {
        if (BookingDB[i].resourceID == resourceID && strcmp(BookingDB[i].date, date) == 0) {
            if ((startTime < BookingDB[i].endTime) && (endTime > BookingDB[i].startTime)) {
                return 0;// not avalabile
            }
        }
    }
    return 1;// avalabile
}

void setEmployeeNull(int ID) {
    for (int i = 0; i < numberofResources; i++) {
        if (ResourceDB[i].employeeID == ID) {
            ResourceDB[i].employeeID = 0;
        }
    }
}

int hasBookings(int ID) {
    for (int i =0; i < numberofBookings; i++) {
        if (BookingDB[i].customerID == ID || BookingDB[i].resourceID == ID) {
            pthread_mutex_unlock(&Bookinglock);
            return 1;// has bookings
        }
    }
    return 0;// has no bookings
}

int hasPayments(int ID) {
    for (int i =0; i < numberofPayments; i++) {
        if (PaymentDB[i].customerID == ID) {
            pthread_mutex_unlock(&Paymentlock);
            return 1;
        }
    }
    return 0;
}

void filterResourcesBasedOnType() {

    pthread_mutex_lock(&Resourcelock);
    int count = 0;
    printf("Enter the resource type to filter: ");
    scanf("%s", type);

    if(numberofResources == 0) {
        printf("There are no resource records!!/n");
        pthread_mutex_unlock(&Resourcelock);
        return;
    }

    for (int i =0; i<numberofResources; i++) {

        if(strcmp(ResourceDB[i].type, type) == 0) { // the same
            printf("\nResource ID: %d \n", ResourceDB[i].ID);
            printf("Resource Name: %s \n", ResourceDB[i].name);
            printf("Resource Type: %s \n", ResourceDB[i].type);
            printf("Resource Capacity: %d \n", ResourceDB[i].capacity);
            printf("Resource Location: %s \n", ResourceDB[i].location);
            printf("Employee ID: %d \n", ResourceDB[i].employeeID);
            count ++;

        }
    }
    if(count == 0) {
        printf("There are no resources with %s type/n", type);
    }

    pthread_mutex_unlock(&Resourcelock);


}

void filterResourcesBasedOnLocation() {

    pthread_mutex_lock(&Resourcelock);
    int count = 0;
    printf("Enter the resource location to filter: ");
    scanf("%s", location);

    if(numberofResources == 0) {
        printf("There are no resource records!!\n");
        pthread_mutex_unlock(&Resourcelock);
        return;
    }

    for (int i =0; i<numberofResources; i++) {

        if(strcmp(ResourceDB[i].location, location) == 0) {
            printf("\nResource ID: %d \n", ResourceDB[i].ID);
            printf("Resource Name: %s \n", ResourceDB[i].name);
            printf("Resource Type: %s \n", ResourceDB[i].type);
            printf("Resource Capacity: %d \n", ResourceDB[i].capacity);
            printf("Resource Location: %s \n", ResourceDB[i].location);
            printf("Employee ID: %d \n", ResourceDB[i].employeeID);
            count ++;

        }
    }
    if(count == 0) {
        printf("There are no resources with %s location\n", location);
    }
    pthread_mutex_unlock(&Resourcelock);
}

void filterResourcesBasedOnCapacity() {

    pthread_mutex_lock(&Resourcelock);

    int count = 0;
    printf("Enter the resource capacity to filter: ");
    scanf("%d", &capacity);

    if(numberofResources == 0) {

        printf("There are no resource records!!\n");
        pthread_mutex_unlock(&Resourcelock);
        return;
    }

    for (int i =0; i<numberofResources; i++) {

        if(ResourceDB[i].capacity == capacity) {
            printf("\nResource ID: %d \n", ResourceDB[i].ID);
            printf("Resource Name: %s \n", ResourceDB[i].name);
            printf("Resource Type: %s \n", ResourceDB[i].type);
            printf("Resource Capacity: %d \n", ResourceDB[i].capacity);
            printf("Resource Location: %s \n", ResourceDB[i].location);
            printf("Employee ID: %d \n", ResourceDB[i].employeeID);
            count ++;

        }
    }
    if(count == 0) {
        printf("There are no resources with %d capacity\n", capacity);
    }

    pthread_mutex_unlock(&Resourcelock);

}

void customerCount() {
    pthread_mutex_lock(&Customerlock);
    printf("Customer count is : %d", numberofCustomers);
    pthread_mutex_unlock(&Customerlock);

}

void bookingCount() {
    pthread_mutex_lock(&Bookinglock);
    printf("Booking count is : %d", numberofBookings);
    pthread_mutex_unlock(&Bookinglock);
}

void resourceCount() {
    pthread_mutex_lock(&Resourcelock);
    printf("Resource count is : %d", numberofResources);
    pthread_mutex_unlock(&Resourcelock);
}

void employeeCount() {
    pthread_mutex_lock(&Employeelock);
    printf("Employee count is : %d", numberofEmployees);
    pthread_mutex_unlock(&Employeelock);
}

void paymentCount() {
    pthread_mutex_lock(&Paymentlock);
    printf("Payment count is : %d", numberofPayments);
    pthread_mutex_unlock(&Paymentlock);
}

void revenue() {

    pthread_mutex_lock(&Paymentlock);
    float sum;
    sum = 0.0;

    if (numberofPayments == 0) {
        printf("There are no payments, no revenue!!\n");
        pthread_mutex_unlock(&Paymentlock);
        return;
    }
    for (int i = 0; i<numberofPayments; i++) {
        sum = sum + PaymentDB[i].amount;
    }

    printf("Total Revenue: %f", sum);
    pthread_mutex_unlock(&Paymentlock);

}

void mostBookedResources() {

    pthread_mutex_lock(&Bookinglock);
    pthread_mutex_lock(&Resourcelock);

    if (numberofResources == 0 || numberofBookings == 0) {
        printf("There are no booking or no resource!!\n");
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Bookinglock);
        return;
    }

    int counts[numberofResources];

    for (int i = 0; i < numberofResources; i++) {
        counts[i] = 0;
    }

    for (int i = 0; i < numberofBookings; i++) {
        for (int j = 0; j < numberofResources; j++) {
            if (BookingDB[i].resourceID == ResourceDB[j].ID) {
                counts[j]++;
                break;
            }
        }
    }

    printf("Most booked resources\n");
    for (int i = 0; i < numberofResources; i++) {
        printf("Resource %d, named %s was booked %d times\n",
               ResourceDB[i].ID,
               ResourceDB[i].name,
               counts[i]);
    }
    pthread_mutex_unlock(&Resourcelock);
    pthread_mutex_unlock(&Bookinglock);



}

void mostFrequentCustomers() {

    pthread_mutex_lock(&Bookinglock);
    pthread_mutex_lock(&Customerlock);

    if (numberofCustomers == 0 || numberofBookings == 0) {
        printf("There are no booking or no customers!!\n");
        pthread_mutex_unlock(&Customerlock);
        pthread_mutex_unlock(&Bookinglock);
        return;
    }

    int counts[numberofCustomers];

    for (int i = 0; i < numberofCustomers; i++) {
        counts[i] = 0;
    }

    for (int i = 0; i < numberofBookings; i++) {
        for (int j = 0; j < numberofCustomers; j++) {
            if (BookingDB[i].customerID == CustomerDB[j].SSN) {
                counts[j]++;
                break;
            }
        }
    }


    printf("Most frequent customers :)\n");
    for (int i = 0; i < numberofCustomers; i++) {
        printf("Customer %d, %s made %d bookings\n",
               CustomerDB[i].SSN,
               CustomerDB[i].fName,
               counts[i]);
    }
    pthread_mutex_unlock(&Customerlock);
    pthread_mutex_unlock(&Bookinglock);


}

void totalBookingPerResource() {

    pthread_mutex_lock(&Bookinglock);
    pthread_mutex_lock(&Resourcelock);

    if (numberofResources == 0 || numberofBookings == 0) {
        printf("There are no booking or no resource \n");
        pthread_mutex_unlock(&Resourcelock);
        pthread_mutex_unlock(&Bookinglock);
        return;
    }

    int counts[numberofResources];

    for (int i = 0; i < numberofResources; i++) {
        counts[i] = 0;
    }

    for (int i = 0; i < numberofBookings; i++) {
        for (int j = 0; j < numberofResources; j++) {
            if (BookingDB[i].resourceID == ResourceDB[j].ID) {
                counts[j]++;
                break;
            }
        }
    }

    printf("Total bookings per resource\n");
    for (int i = 0; i < numberofResources; i++) {
        printf("Resource %d, named %s %d bookings\n",
               ResourceDB[i].ID,
               ResourceDB[i].name,
               counts[i]);
    }
    pthread_mutex_unlock(&Resourcelock);
    pthread_mutex_unlock(&Bookinglock);

}

void loadCustomerfromCSV(char* filename) {

    pthread_mutex_lock(&Customerlock);

    FILE* file = fopen (filename, "r");
    if (!file) {
        printf("Error opening file!!\n");
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    CustomerDB = malloc (sizeof(struct Customer));
    numberofCustomers = 0;

    // clearing the hash before loading to avoid duplicates
    for (int i = 0; i < HASH_SIZE; i++) {
        struct Hash* current = CustomerHashingTable[i];
        while (current != NULL) {
            struct Hash* temp = current;
            current = current->next;
            free(temp);
        }
        CustomerHashingTable[i] = NULL;
    }


    while (fscanf(file, "%d,%30[^,],%30[^,],%30[^,],%d,%30[^,\n]", &SSN, fName, lName, email, &phoneNumber, companyName) == 6) {
            CustomerDB[numberofCustomers].SSN = SSN;
            strcpy(CustomerDB[numberofCustomers].fName, fName);
            strcpy(CustomerDB[numberofCustomers].lName, lName);
            strcpy(CustomerDB[numberofCustomers].email, email);
            CustomerDB[numberofCustomers].phoneNumber = phoneNumber;
            strcpy(CustomerDB[numberofCustomers].companyName, companyName);


            //indexing here (hashing)
            int hashIndex = hashfunction(SSN);
            struct Hash* node = malloc(sizeof(struct Hash));
            node->key = SSN;
            node->index = numberofCustomers;
            node->next = CustomerHashingTable[hashIndex];
            CustomerHashingTable[hashIndex] = node;

            numberofCustomers++;
            CustomerDB = realloc(CustomerDB, (numberofCustomers + 1) * sizeof(struct Customer));



    }
    fclose(file);
    pthread_mutex_unlock(&Customerlock);

}

void loadBookingfromCSV(char* filename) {

    pthread_mutex_lock(&Bookinglock);

    FILE* file = fopen (filename, "r");
    if (!file) {
        printf("Error opening file!!\n");
        pthread_mutex_unlock(&Bookinglock);
        return;
    }

    BookingDB = malloc (sizeof(struct Booking));
    numberofBookings = 0;

    for (int i = 0; i < HASH_SIZE; i++) {
        struct Hash* current = BookingHashingTable[i];
        while (current != NULL) {
            struct Hash* temp = current;
            current = current->next;
            free(temp);
        }
        BookingHashingTable[i] = NULL;
    }

    while (fscanf(file, "%d,%30[^,],%d,%d,%30[^,],%d,%d\n", &ID, date, &startTime, &endTime, status, &customerID, &resourceID) == 7) {
            BookingDB[numberofBookings].ID = ID;
            strcpy(BookingDB[numberofBookings].date, date);
            BookingDB[numberofBookings].startTime = startTime;
            BookingDB[numberofBookings].endTime = endTime;
            strcpy(BookingDB[numberofBookings].status, status);
            BookingDB[numberofBookings].customerID = customerID;
            BookingDB[numberofBookings].resourceID = resourceID;


            int hashIndex = hashfunction(ID);
            struct Hash* node = malloc(sizeof(struct Hash));
            node->key = ID;
            node->index = numberofBookings;
            node->next = BookingHashingTable[hashIndex];
            BookingHashingTable[hashIndex] = node;

            numberofBookings++;
            BookingDB = realloc(BookingDB, (numberofBookings + 1) * sizeof(struct Booking));


    }
    fclose(file);
    pthread_mutex_unlock(&Bookinglock);


}

void loadResourcefromCSV(char* filename) {

    pthread_mutex_lock(&Resourcelock);

    FILE* file = fopen (filename, "r");
    if (!file) {
        printf("Error opening file!!\n");
        pthread_mutex_unlock(&Resourcelock);
        return;
    }

    ResourceDB = malloc (sizeof(struct Resource));
    numberofResources = 0;

    for (int i = 0; i < HASH_SIZE; i++) {
        struct Hash* current = ResourceHashingTable[i];
        while (current != NULL) {
            struct Hash* temp = current;
            current = current->next;
            free(temp);
        }
        ResourceHashingTable[i] = NULL;
    }

        while (fscanf(file, "%d,%30[^,],%30[^,],%d,%30[^,],%d\n", &ID, name, type, &capacity, location, &employeeID) == 6) {
            ResourceDB[numberofResources].ID = ID;
            strcpy(ResourceDB[numberofResources].name, name);
            strcpy(ResourceDB[numberofResources].type, type);
            ResourceDB[numberofResources].capacity = capacity;
            strcpy(ResourceDB[numberofResources].location, location);
            ResourceDB[numberofResources].employeeID = employeeID;

            int hashIndex = hashfunction(ID);
            struct Hash* node = malloc(sizeof(struct Hash));
            node->key = ID;
            node->index = numberofResources;
            node->next = ResourceHashingTable[hashIndex];
            ResourceHashingTable[hashIndex] = node;

            numberofResources++;
            ResourceDB = realloc(ResourceDB, (numberofResources + 1) * sizeof(struct Resource));

        }

    fclose(file);
    pthread_mutex_unlock(&Resourcelock);
}

void loadEmployeefromCSV(char* filename) {

    pthread_mutex_lock(&Employeelock);

    FILE* file = fopen (filename, "r");
    if (!file) {
        printf("Error opening file\n");
        pthread_mutex_unlock(&Employeelock);
        return;
    }

    EmployeeDB = malloc (sizeof(struct Employee));
    numberofEmployees = 0;

    for (int i = 0; i < HASH_SIZE; i++) {
        struct Hash* current = EmployeeHashingTable[i];
        while (current != NULL) {
            struct Hash* temp = current;
            current = current->next;
            free(temp);
        }
        EmployeeHashingTable[i] = NULL;
    }

        while(fscanf(file, "%d,%30[^,],%30[^,],%30[^,],%d,%f,%30[^,\n]", &ID, fName, lName, email, &phoneNumber, &salary, position) == 7) {
            EmployeeDB[numberofEmployees].ID = ID;
            strcpy(EmployeeDB[numberofEmployees].fName, fName);
            strcpy(EmployeeDB[numberofEmployees].lName, lName);
            strcpy(EmployeeDB[numberofEmployees].email, email);
            EmployeeDB[numberofEmployees].phoneNumber = phoneNumber;
            EmployeeDB[numberofEmployees].salary = salary;
            strcpy(EmployeeDB[numberofEmployees].position, position);

            int hashIndex = hashfunction(ID);
            struct Hash* node = malloc(sizeof(struct Hash));
            node->key = ID;
            node->index = numberofEmployees;
            node->next = EmployeeHashingTable[hashIndex];
            EmployeeHashingTable[hashIndex] = node;

            numberofEmployees++;
            EmployeeDB = realloc(EmployeeDB, (numberofEmployees + 1) * sizeof(struct Employee));


    }
    fclose(file);
    pthread_mutex_unlock(&Employeelock);
}

void loadPaymentfromCSV(char* filename) {

    pthread_mutex_lock(&Paymentlock);

    FILE* file = fopen (filename, "r");
    if (!file) {
        printf("Error opening file!!\n");
        pthread_mutex_unlock(&Paymentlock);
        return;
    }

    PaymentDB = malloc (sizeof(struct Payment));
    numberofPayments = 0;

    for (int i = 0; i < HASH_SIZE; i++) {
        struct Hash* current = PaymentHashingTable[i];
        while (current != NULL) {
            struct Hash* temp = current;
            current = current->next;
            free(temp);
        }
        PaymentHashingTable[i] = NULL;
    }

        while (fscanf(file, "%d,%f,%30[^,],%30[^,],%30[^,],%d\n", &ID, &amount, date, method, status, &customerID) == 6) {
            PaymentDB[numberofPayments].ID = ID;
            PaymentDB[numberofPayments].amount = amount;
            strcpy(PaymentDB[numberofPayments].date, date);
            strcpy(PaymentDB[numberofPayments].method, method);
            strcpy(PaymentDB[numberofPayments].status, status);
            PaymentDB[numberofPayments].customerID = customerID;

            int hashIndex = hashfunction(ID);
            struct Hash* node = malloc(sizeof(struct Hash));
            node->key = ID;
            node->index = numberofPayments;
            node->next = PaymentHashingTable[hashIndex];
            PaymentHashingTable[hashIndex] = node;

            numberofPayments++;
            PaymentDB = realloc(PaymentDB, (numberofPayments+ 1) * sizeof(struct Payment));

        }

    fclose(file);
    pthread_mutex_unlock(&Paymentlock);
}

void saveCustomertoCSV(char* filename) {

    pthread_mutex_lock(&Customerlock);

    FILE* file = fopen (filename, "w");
    if (!file) {
        printf("Error opening file\n");
        pthread_mutex_unlock(&Customerlock);
        return;
    }

    for (int i = 0; i < numberofCustomers; i++) {
        fprintf(file, "%d,%s,%s,%s,%d,%s\n", CustomerDB[i].SSN, CustomerDB[i].fName, CustomerDB[i].lName, CustomerDB[i].email, CustomerDB[i].phoneNumber, CustomerDB[i].companyName);
    }

    fclose(file);
    pthread_mutex_unlock(&Customerlock);

}

void saveBookingtoCSV(char* filename) {

    pthread_mutex_lock(&Bookinglock);

    FILE* file = fopen (filename, "w");
    if (!file) {
        printf("Error opening file!!\n");
        pthread_mutex_unlock(&Bookinglock);
        return;
    }

    for (int i = 0; i < numberofBookings; i++) {
        fprintf(file, "%d,%s,%d,%d,%s,%d,%d\n", BookingDB[i].ID, BookingDB[i].date, BookingDB[i].startTime, BookingDB[i].endTime, BookingDB[i].status, BookingDB[i].customerID, BookingDB[i].resourceID);
    }
    fclose(file);
    pthread_mutex_unlock(&Bookinglock);
}

void saveResourcetoCSV(char* filename) {

    pthread_mutex_lock(&Resourcelock);

    FILE* file = fopen (filename, "w");
    if (!file) {
        printf("Error opening file!!\n");
        pthread_mutex_unlock(&Resourcelock);
        return;
    }

    for (int i = 0; i < numberofResources; i++) {
        fprintf(file, "%d,%s,%s,%d,%s,%d\n", ResourceDB[i].ID, ResourceDB[i].name, ResourceDB[i].type, ResourceDB[i].capacity, ResourceDB[i].location, ResourceDB[i].employeeID);
    }
    fclose(file);
    pthread_mutex_unlock(&Resourcelock);
}

void saveEmployeetoCSV(char* filename) {

    pthread_mutex_lock(&Employeelock);

    FILE* file = fopen (filename, "w");
    if (!file) {
        printf("Error opening file\n");
        pthread_mutex_unlock(&Employeelock);
        return;
    }

    for (int i = 0; i < numberofEmployees; i++) {
        fprintf(file, "%d,%s,%s,%s,%d,%f,%s\n", EmployeeDB[i].ID, EmployeeDB[i].fName, EmployeeDB[i].lName, EmployeeDB[i].email, EmployeeDB[i].phoneNumber, EmployeeDB[i].salary, EmployeeDB[i].position);
    }

    fclose(file);
    pthread_mutex_unlock(&Employeelock);
}

void savePaymenttoCSV(char* filename) {

    pthread_mutex_lock(&Paymentlock);

    FILE* file = fopen (filename, "w");
    if (!file) {
        printf("Error opening file");
        pthread_mutex_unlock(&Paymentlock);
        return;
    }

    for (int i = 0; i < numberofPayments; i++) {
        fprintf(file, "%d,%f,%s,%s,%s,%d\n", PaymentDB[i].ID, PaymentDB[i].amount, PaymentDB[i].date, PaymentDB[i].method, PaymentDB[i].status, PaymentDB[i].customerID);
    }

    fclose(file);
    pthread_mutex_unlock(&Paymentlock);
}

void manageRecords(int choice) {
    int subMenuChoice;
    char answer;
    switch (choice) {
    case 1: {
        loadCustomerfromCSV("Customer.csv");
        do {
            printf("\n1. Insert Customer\n");
            printf("2. Display Customer\n");
            printf("3. Update Customer\n");
            printf("4. Delete Customer\n");
            printf("5. Search Customer\n");
            printf("6. Customer Count\n");
            printf("0. Exit\n");
            printf("Enter your choice: ");
            scanf("%d", &subMenuChoice);
            switch (subMenuChoice) {
            case 1:
                printf("Enter customer SSN: ");
                scanf("%d", &SSN);
                printf("Enter customer first name: ");
                scanf("%s", fName);
                printf("Enter customer last name: ");
                scanf("%s", lName);
                printf("Enter customer email: ");
                scanf("%s", email);
                printf("Enter customer phone number: ");
                scanf("%d", &phoneNumber);
                printf("Enter customer company name: ");
                scanf("%s", companyName);
                insertCustomer(SSN, fName, lName, email, phoneNumber, companyName);
                break;
            case 2:
                displayCustomer();
                break;
            case 3:
                printf("Enter Customer SSN: ");
                scanf("%d", &SSN);
                printf("Enter new customer first name: ");
                scanf("%s", newFName);
                printf("Enter new customer last name: ");
                scanf("%s", newLName);
                printf("Enter new customer email: ");
                scanf("%s", newEmail);
                printf("Enter new customer phone number: ");
                scanf("%d", &newPhoneNumber);
                printf("Enter new customer company name: ");
                scanf("%s", newCompanyName);
                updateCustomer(SSN, newFName, newLName, newEmail, newPhoneNumber, newCompanyName);
                break;
            case 4:
                loadBookingfromCSV("Booking.csv");
                loadPaymentfromCSV("Payment.csv");
                printf("Enter Customer SSN: ");
                scanf("%d", &SSN);
                deleteCustomer(SSN);
                free(BookingDB);
                free(PaymentDB);
                break;
            case 5:
                printf("Enter customer SSN: ");
                scanf("%d", &SSN);
                printCustomerByID(SSN);
                break;
            case 6:
                customerCount();
                break;
            default:
                if (subMenuChoice == 0) {
                    break;
                }
                printf("Invalid Choice\n");
                break;
            }

        } while (subMenuChoice != 0);
        saveCustomertoCSV("Customer.csv");
        free(CustomerDB);
        break;
    }
    case 2: {
        loadEmployeefromCSV("Employee.csv");
        do {
            printf("\n1. Insert Employee\n");
            printf("2. Display Employee\n");
            printf("3. Update Employee\n");
            printf("4. Delete Employee\n");
            printf("5. Search Employee\n");
            printf("6. Employee Count\n");
            printf("0. Exit\n");
            printf("Enter your choice: ");
            scanf("%d", &subMenuChoice);
            switch (subMenuChoice) {
            case 1:
                printf("Enter Employee ID: ");
                scanf("%d", &ID);
                printf("Enter employee first name: ");
                scanf("%s", fName);
                printf("Enter employee last name: ");
                scanf("%s", lName);
                printf("Enter Employee email: ");
                scanf("%s", email);
                printf("Enter employee phone number: ");
                scanf("%d", &phoneNumber);
                printf("Enter employee salary: ");
                scanf("%f", &salary);
                printf("Enter employee position: ");
                scanf("%s", position);
                insertEmployee(ID, fName, lName, email, phoneNumber, salary, position);
                break;
            case 2:
                displayEmployee();
                break;
            case 3:
                printf("Enter Employee ID: ");
                scanf("%d", &ID);
                printf("Enter new employee first name: ");
                scanf("%s", newFName);
                printf("Enter new employee last name: ");
                scanf("%s", newLName);
                printf("Enter new employee email: ");
                scanf("%s", newEmail);
                printf("Enter new employee phone number: ");
                scanf("%d", &newPhoneNumber);
                printf("Enter new employee salary: ");
                scanf("%f", &newSalary);
                printf("Enter new employee position: ");
                scanf("%s", newPosition);
                updateEmployee(ID, newFName, newLName, newEmail, newPhoneNumber, newSalary, newPosition);
                break;
            case 4:
                loadResourcefromCSV("Resource.csv");
                printf("Enter Employee ID: ");
                scanf("%d", &ID);
                deleteEmployee(ID);
                saveResourcetoCSV("Resource.csv");
                free(ResourceDB);
                break;
            case 5:
                printf("Enter Employee ID: ");
                scanf("%d", &ID);
                printEmployeeByID(ID);
                break;
            case 6:
                employeeCount();
                break;
            default:
                if (subMenuChoice == 0) {
                    break;
                }
                printf("Invalid Choice\n");
                break;
            }
        } while (subMenuChoice != 0);
        saveEmployeetoCSV("Employee.csv");
        free(EmployeeDB);
        break;
    }
    case 3: {
        loadResourcefromCSV("Resource.csv");
        do {
            printf("\n1. Insert Resource\n");
            printf("2. Display Resource\n");
            printf("3. Update Resource\n");
            printf("4. Delete Resource\n");
            printf("5. Search Resource\n");
            printf("6. Resource Count\n");
            printf("0. Exit\n");
            printf("Enter your choice: ");
            scanf("%d", &subMenuChoice);
            switch (subMenuChoice) {
            case 1:
                loadEmployeefromCSV("Employee.csv");
                printf("Enter Resource ID: ");
                scanf("%d", &ID);
                printf("Enter resource name: ");
                scanf("%s", name);
                printf("Enter resource type: ");
                scanf("%s", type);
                printf("Enter resource capacity: ");
                scanf("%d", &capacity);
                printf("Enter resource location: ");
                scanf("%s", location);
                printf("Enter Employee ID: ");
                scanf("%d", &employeeID);
                insertResource(ID, name, type, capacity, location, employeeID);
                free(EmployeeDB);
                break;
            case 2:
                displayResource();
                break;
            case 3:
                loadEmployeefromCSV("Employee.csv");
                printf("Enter Resource ID: ");
                scanf("%d", &ID);
                printf("Enter new resource name: ");
                scanf("%s", newName);
                printf("Enter new resource type: ");
                scanf("%s", newType);
                printf("Enter new resource capacity: ");
                scanf("%d", &newCapacity);
                printf("Enter new resource location: ");
                scanf("%s", newLocation);
                printf("Enter new Employee ID: ");
                scanf("%d", &newEmployeeID);
                updateResource(ID, newName, newType, newCapacity, newLocation, newEmployeeID);
                free(EmployeeDB);
                break;
            case 4:
                loadBookingfromCSV("Booking.csv");
                printf("Enter Resource ID: ");
                scanf("%d", &ID);
                deleteResource(ID);
                free(BookingDB);
                break;
            case 5:
                printf("Enter Resource ID: ");
                scanf("%d", &ID);
                printResourceByID(ID);
                break;
            case 6:
                resourceCount();
                break;
            default:
                if (subMenuChoice == 0) {
                    break;
                }
                printf("Invalid Choice\n");
                break;
            }

        } while (subMenuChoice != 0);
        saveResourcetoCSV("Resource.csv");
        free(ResourceDB);

        break;
    }
    case 4: {
        loadBookingfromCSV("Booking.csv");
        do {
            printf("\n1. Insert Booking\n");
            printf("2. Display Booking\n");
            printf("3. Update Booking\n");
            printf("4. Delete Booking\n");
            printf("5. Search Booking\n");
            printf("6. Booking Count\n");
            printf("0. Exit\n");
            printf("Enter your choice: ");
            scanf("%d", &subMenuChoice);
            switch (subMenuChoice) {
            case 1:
                loadCustomerfromCSV("Customer.csv");
                loadResourcefromCSV("Resource.csv");
                printf("Enter Booking ID: ");
                scanf("%d", &ID);
                printf("Enter booking date (YYYY-MM-DD): ");
                scanf("%s", date);
                printf("Enter booking start time (0-23): ");
                scanf("%d", &startTime);
                printf("Enter booking end time (0-23): ");
                scanf("%d", &endTime);
                printf("Enter booking status: ");
                scanf("%s", status);
                printf("Enter Customer SSN: ");
                scanf("%d", &customerID);
                printf("Enter Resource ID: ");
                scanf("%d", &resourceID);
                insertBooking(ID, date, startTime, endTime, status, customerID, resourceID);
                free(CustomerDB);
                free(ResourceDB);
                break;
            case 2:
                displayBooking();
                break;
            case 3:
                loadCustomerfromCSV("Customer.csv");
                loadResourcefromCSV("Resource.csv");
                printf("Enter Booking ID: ");
                scanf("%d", &ID);
                printf("Enter new booking date (YYYY-MM-DD): ");
                scanf("%s", newDate);
                printf("Enter new booking start time (0-23): ");
                scanf("%d", &newStartTime);
                printf("Enter new booking end time (0-23): ");
                scanf("%d", &newEndTime);
                printf("Enter new Booking status: ");
                scanf("%s", newStatus);
                printf("Enter new customer SSN: ");
                scanf("%d", &newCustomerID);
                printf("Enter new Resource ID: ");
                scanf("%d", &newResourceID);
                updateBooking(ID, newDate, newStartTime, newEndTime, newStatus, newCustomerID, newResourceID);
                free(CustomerDB);
                free(ResourceDB);
                break;
            case 4:
                printf("Enter Booking ID: ");
                scanf("%d", &ID);
                deleteBooking(ID);
                break;
            case 5:
                printf("Enter Booking ID: ");
                scanf("%d", &ID);
                printBookingByID(ID);
                break;
            case 6:
                bookingCount();
                break;
            default:
                if (subMenuChoice == 0) {
                    break;
                }
                printf("Invalid Choice\n");
                break;
            }
        } while(subMenuChoice != 0);
        saveBookingtoCSV("Booking.csv");
        free(BookingDB);

        break;
    }
    case 5: {
        loadPaymentfromCSV("Payment.csv");
        do {
            printf("\n1. Insert Payment\n");
            printf("2. Display Payment\n");
            printf("3. Update Payment\n");
            printf("4. Delete Payment\n");
            printf("5. Search Payment\n");
            printf("6. Payment Count\n");
            printf("0. Exit\n");
            printf("Enter your choice: ");
            scanf("%d", &subMenuChoice);
            switch (subMenuChoice) {
            case 1:
                loadCustomerfromCSV("Customer.csv");
                printf("Enter Payment ID: ");
                scanf("%d", &ID);
                printf("Enter payment amount: ");
                scanf("%f", &amount);
                printf("Enter payment date: ");
                scanf("%s", date);
                printf("Enter payment method: ");
                scanf("%s", method);
                printf("Enter payment status: ");
                scanf("%s", status);
                printf("Enter Customer SSN: ");
                scanf("%d", &customerID);
                insertPayment(ID, amount, date, method, status, customerID);
                free(CustomerDB);
                break;
            case 2:
                displayPayment();
                break;
            case 3:
                loadCustomerfromCSV("Customer.csv");
                printf("Enter Payment ID: ");
                scanf("%d", &ID);
                printf("Enter new payment amount: ");
                scanf("%f", &newAmount);
                printf("Enter new payment date: ");
                scanf("%s", newDate);
                printf("Enter new payment method: ");
                scanf("%s", newMethod);
                printf("Enter new payment status: ");
                scanf("%s", newStatus);
                printf("Enter new customer SSN: ");
                scanf("%d", &newCustomerID);
                updatePayment(ID, newAmount, newDate, newMethod, newStatus, newCustomerID);
                free(CustomerDB);
                break;
            case 4:
                printf("Enter Payment ID: ");
                scanf("%d", &ID);
                deletePayment(ID);
                break;
            case 5:
                printf("Enter Payment ID: ");
                scanf("%d", &ID);
                printPaymentByID(ID);
                break;
            case 6:
                paymentCount();
                break;
            default:
                if (subMenuChoice == 0) {
                    break;
                }
                printf("Invalid Choice\n");
                break;
            }

        } while (subMenuChoice != 0);
        savePaymenttoCSV("Payment.csv");
        free(PaymentDB);

        break;
    }
    default:
        if (choice == 0) {
            break;
        }
        printf("Invalid choice! Try again.\n");
        break;

    }

}

void reports (int choice) {
    int subMenuChoice;
    switch (choice) {
    case 1:
        loadPaymentfromCSV("Payment.csv");
        revenue();
        free(PaymentDB);
        break;
    case 2:
        loadCustomerfromCSV("Customer.csv");
        loadBookingfromCSV("Booking.csv");
        mostFrequentCustomers();
        free(CustomerDB);
        free(BookingDB);
        break;
    case 3:
        loadBookingfromCSV("Booking.csv");
        loadResourcefromCSV("Resource.csv");
        mostBookedResources();
        free(BookingDB);
        free(ResourceDB);
        break;
    case 4:
        loadBookingfromCSV("Booking.csv");
        loadResourcefromCSV("Resource.csv");
        totalBookingPerResource();
        free(BookingDB);
        free(ResourceDB);
        break;
    default:
        if (choice == 0) {
            break;
        }
        printf("Invalid choice! Try again.\n");
        break;

    }

}

void customerMainMenu (int choice) {
    int subMenuChoice;
    switch (choice) {
    case 1: {
        loadCustomerfromCSV("Customer.csv");
        do {
            printf("\n1. Create Profile\n");
            printf("2. View Profile\n");
            printf("3. Update Profile\n");
            printf("0. Exit\n");
            printf("Enter your choice: ");
            scanf("%d", &subMenuChoice);
            switch (subMenuChoice) {
            case 1:
                printf("Enter customer SSN: ");
                scanf("%d", &SSN);
                printf("Enter customer first name: ");
                scanf("%s", fName);
                printf("Enter customer last name: ");
                scanf("%s", lName);
                printf("Enter customer email: ");
                scanf("%s", email);
                printf("Enter customer phone number: ");
                scanf("%d", &phoneNumber);
                printf("Enter customer company name: ");
                scanf("%s", companyName);
                insertCustomer(SSN, fName, lName, email, phoneNumber, companyName);
                break;
            case 2:
                printf("Enter customer SSN: ");
                scanf("%d", &SSN);
                printCustomerByID(SSN);
                break;
            case 3:
                printf("Enter Customer SSN: ");
                scanf("%d", &SSN);
                printf("Enter new customer first name: ");
                scanf("%s", newFName);
                printf("Enter new customer last name: ");
                scanf("%s", newLName);
                printf("Enter new customer email: ");
                scanf("%s", newEmail);
                printf("Enter new customer phone number: ");
                scanf("%d", &newPhoneNumber);
                printf("Enter new customer company name: ");
                scanf("%s", newCompanyName);
                updateCustomer(SSN, newFName, newLName, newEmail, newPhoneNumber, newCompanyName);
                break;
            default:
                if (subMenuChoice == 0) {
                    break;
                }
                printf("Invalid Choice\n");
                break;
            }

        } while (subMenuChoice != 0);
        saveCustomertoCSV("Customer.csv");
        free(CustomerDB);
        break;
    }
    case 2: {
        loadBookingfromCSV("Booking.csv");
        do {
            printf("\n1. Create Booking\n");
            printf("2. View Booking\n");
            printf("3. Update Booking\n");
            printf("4. Delete Booking\n");
            printf("0. Exit\n");

            printf("Enter your choice: ");
            scanf("%d", &subMenuChoice);
            switch (subMenuChoice) {
            case 1:
                loadCustomerfromCSV("Customer.csv");
                loadResourcefromCSV("Resource.csv");
                printf("Enter Booking ID: ");
                scanf("%d", &ID);
                printf("Enter booking date (YYYY-MM-DD): ");
                scanf("%s", date);
                printf("Enter booking start time (0-23): ");
                scanf("%d", &startTime);
                printf("Enter booking end time (0-23): ");
                scanf("%d", &endTime);
                printf("Enter booking status: ");
                scanf("%s", status);
                printf("Enter Customer SSN: ");
                scanf("%d", &customerID);
                printf("Enter Resource ID: ");
                scanf("%d", &resourceID);
                insertBooking(ID, date, startTime, endTime, status, customerID, resourceID);
                free(CustomerDB);
                free(ResourceDB);
                break;
            case 2:
                printf("Enter Booking ID: ");
                scanf("%d", &ID);
                printBookingByID(ID);

                break;
            case 3:
                loadCustomerfromCSV("Customer.csv");
                loadResourcefromCSV("Resource.csv");
                printf("Enter Booking ID: ");
                scanf("%d", &ID);
                printf("Enter new booking date (YYYY-MM-DD): ");
                scanf("%s", newDate);
                printf("Enter new booking start time (0-23): ");
                scanf("%d", &newStartTime);
                printf("Enter new booking end time (0-23): ");
                scanf("%d", &newEndTime);
                printf("Enter new Booking status: ");
                scanf("%s", newStatus);
                printf("Enter new customer SSN: ");
                scanf("%d", &newCustomerID);
                printf("Enter new Resource ID: ");
                scanf("%d", &newResourceID);
                updateBooking(ID, newDate, newStartTime, newEndTime, newStatus, newCustomerID, newResourceID);
                free(CustomerDB);
                free(ResourceDB);
                break;
            case 4:
                printf("Enter Booking ID: ");
                scanf("%d", &ID);
                deleteBooking(ID);
                break;
            default:
                if (subMenuChoice == 0) {
                    break;
                }
                printf("Invalid Choice\n");
                break;
            }
        } while(subMenuChoice != 0);
        saveBookingtoCSV("Booking.csv");
        free(BookingDB);

        break;
    }
    case 3: {
        loadPaymentfromCSV("Payment.csv");
        do {
            printf("\n1. Create Payment\n");
            printf("2. View Payment\n");
            printf("3. Update Payment\n");
            printf("4. Delete Payment\n");
            printf("0. Exit\n");
            printf("Enter your choice: ");
            scanf("%d", &subMenuChoice);
            switch (subMenuChoice) {
            case 1:
                loadCustomerfromCSV("Customer.csv");
                printf("Enter Payment ID: ");
                scanf("%d", &ID);
                printf("Enter payment amount: ");
                scanf("%f", &amount);
                printf("Enter payment date: ");
                scanf("%s", date);
                printf("Enter payment method: ");
                scanf("%s", method);
                printf("Enter payment status: ");
                scanf("%s", status);
                printf("Enter Customer SSN: ");
                scanf("%d", &customerID);
                insertPayment(ID, amount, date, method, status, customerID);
                free(CustomerDB);
                break;
            case 2:
                printf("Enter Payment ID: ");
                scanf("%d", &ID);
                printPaymentByID(ID);
                break;
            case 3:
                loadCustomerfromCSV("Customer.csv");
                printf("Enter Payment ID: ");
                scanf("%d", &ID);
                printf("Enter new payment amount: ");
                scanf("%f", &newAmount);
                printf("Enter new payment date: ");
                scanf("%s", newDate);
                printf("Enter new payment method: ");
                scanf("%s", newMethod);
                printf("Enter new payment status: ");
                scanf("%s", newStatus);
                printf("Enter new customer SSN: ");
                scanf("%d", &newCustomerID);
                updatePayment(ID, newAmount, newDate, newMethod, newStatus, newCustomerID);
                free(CustomerDB);
                break;
            case 4:
                printf("Enter Payment ID: ");
                scanf("%d", &ID);
                deletePayment(ID);
                break;
            default:
                if (subMenuChoice == 0) {
                    break;
                }
                printf("Invalid Choice\n");
                break;
            }

        } while (subMenuChoice != 0);
        savePaymenttoCSV("Payment.csv");
        free(PaymentDB);

        break;
    }

    case 4: {
        loadResourcefromCSV("Resource.csv");
        do {
            printf("\n1. Display All Resources\n");
            printf("2. View Resource\n");
            printf("3. Filter based on Type\n");
            printf("4. Filter based on Location\n");
            printf("5. Filter based on Capacity\n");
            printf("0. Exit\n");
            printf("Enter your choice: ");
            scanf("%d", &subMenuChoice);
            switch (subMenuChoice) {
            case 1:
                displayResource();
                break;
            case 2:
                printf("Enter Resource ID: ");
                scanf("%d", &ID);
                printResourceByID(ID);
                break;
            case 3:
                filterResourcesBasedOnType();
                break;
            case 4:
                filterResourcesBasedOnLocation();
                break;
            case 5:
                filterResourcesBasedOnCapacity();
                break;
            default:
                if (subMenuChoice == 0) {
                    break;
                }
                printf("Invalid Choice\n");
                break;
            }

        } while (subMenuChoice != 0);
        saveResourcetoCSV("Resource.csv");
        free(ResourceDB);

        break;
    }
    default:
        if (choice == 0) {
            break;
        }
        printf("Invalid choice! Try again.\n");
        break;

    }


}

void* threadFunction(void* arg) {

    pthread_t thread_id = pthread_self();
    struct Customer* args = (struct Customer*)arg;
    printf("\n[Thread %lu] attempting to update customer SSN=%d\n", thread_id, args->SSN);
    updateCustomer(args->SSN, args->fName, args->lName, args->email, args->phoneNumber, args->companyName);
    printf("\n[Thread %lu] update record to: %d, %s, %s, %s, %d, %s\n", thread_id, args->SSN, args->fName, args->lName, args->email, args->phoneNumber, args->companyName);;
    printf("\n[Thread %lu] finished operations\n", thread_id);

}

void unitTesting (){

    /*loadCustomerfromCSV("Customer.csv");
    // T01
    insertCustomer(1006, "Hamza", "AbuTarboush", "hamza@gmail.com", 111111111, "HTU");
    // T02
    insertCustomer(1002, "Rawan", "Ahmad", "rawan@gmail.com", 454545454, "Petra");
    saveCustomertoCSV("Customer.csv");
    free(CustomerDB);*/

    /*loadEmployeefromCSV("Employee.csv");
    //T03
    updateEmployee(2002, "Amjad", "AbuMaria", "amjad@mail.com", 12121221, 1212.0, "Admin");
    //T04
    updateEmployee(2006, "Yazan", "AbuLaban", "yazan@mail.com", 121787871, 1457.0, "Assistant");
    saveEmployeetoCSV("Employee.csv");
    free(EmployeeDB);*/

    /*loadBookingfromCSV("Booking.csv");
    // T05
    deleteBooking(3001);
    //T06
    deleteBooking(3006);
    saveBookingtoCSV("Booking.csv");
    free(BookingDB);*/

    /*loadPaymentfromCSV("Payment.csv");
    //T07
    printPaymentByID(4001);
    //T08
    printPaymentByID(4000);
    savePaymenttoCSV("Payment.csv");
    free(PaymentDB);*/

    loadResourcefromCSV("Resource.csv");
    // T09 & T10
    displayResource();
    saveResourcetoCSV("Resource.csv");

}

void integrationTesting(){

    printf("Integration Testing\n");

    loadCustomerfromCSV("Customer.csv");

    insertCustomer(2001, "Manar", "Hermas", "hermas@gmail.com", 344444444, "Jordan Airlines");
    if (searchCustomer(2001) != NULL) {
        printf("Test Passed\n");
    } else {
        printf("Test Failed\n");
    }

    printCustomerByID(2001);


    updateCustomer(2001, "Ahmad", "Hermas", "hermas@gmail.com", 344444444, "Jordan Airlines");

    struct Customer* customer = searchCustomer(2001);

    if (customer && strcmp(customer->fName , "Ahmad") == 0) {
        printf("Test Passed\n");
    } else {
        printf("Test Failed\n");
    }

    printCustomerByID(2001);

    deleteCustomer(2001);

    if (searchCustomer(2001) == NULL) {
        printf("Test Passed\n");
    } else {
        printf("Test Failed\n");
    }

    saveCustomertoCSV("Customer.csv");
    free(CustomerDB);

    printf("Integration Testing Finished :)\n");



}

int main() {

    pthread_mutex_init(&Customerlock, NULL);
    pthread_mutex_init(&Employeelock, NULL);
    pthread_mutex_init(&Paymentlock, NULL);
    pthread_mutex_init(&Bookinglock, NULL);
    pthread_mutex_init(&Resourcelock, NULL);

    // Testing
    //unitTesting();
    //integrationTesting();

    //threading simulation
    /*loadCustomerfromCSV("Customer.csv");
    pthread_t thread1, thread2;

    insertCustomer(21, "Noor", "Amjad", "noor@gmail.com", 3333333333, "Mersal");

    printf("\n[Main Thread] Initial Data Record: \n");
    printCustomerByID(21);

    struct Customer customer1 = {21, "Farah", "Amjad", "farah@gmail.com", 3337777773, "HTU"};
    struct Customer customer2 = {21, "Lina", "Khaled", "lina@gmail.com", 222222222, "JU"};

    pthread_create(&thread1, NULL, threadFunction, &customer1);
    sleep(2);
    printf("\n[Main Thread] Data Record: \n");
    printCustomerByID(21);
    pthread_create(&thread2, NULL, threadFunction, &customer2);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    printf("\n[Main Thread] Final Data Record: \n");
    printCustomerByID(21);

    deleteCustomer(21);

    saveCustomertoCSV("Customer.csv");
    free(CustomerDB);*/


    // interface (main menu)
    int choice;
    int adminChoice, adminSubChoice;
    int customerChoice;

    do {
        printf("\n------------------------\n");
        printf("       Main Menu\n");
        printf("------------------------\n");
        printf("1. Admin\n");
        printf("2. Customer\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1: {
            do {
                printf("\n------------------------\n");
                printf("      Admin Main Menu\n");
                printf("------------------------\n");
                printf("1. Manage Records\n");
                printf("2. Reports\n");
                printf("0. Exit\n");
                printf("Enter your choice: ");
                scanf("%d", &adminChoice);
                if (adminChoice == 1) {
                    do {
                        printf("\n------------------------\n");
                        printf("       Manage Records\n");
                        printf("------------------------\n");
                        printf("1. Customer\n");
                        printf("2. Employee\n");
                        printf("3. Resource\n");
                        printf("4. Booking\n");
                        printf("5. Payment\n");
                        printf("0. Exit\n");
                        printf("Enter your choice: ");
                        scanf("%d", &adminSubChoice);
                        manageRecords(adminSubChoice);
                    } while (adminSubChoice != 0);
                } else if (adminChoice == 2) {
                    do {
                        printf("\n------------------------\n");
                        printf("       Reports\n");
                        printf("------------------------\n");
                        printf("1. Revenue\n");
                        printf("2. Most Frequent Customers\n");
                        printf("3. Most Booked Resources\n");
                        printf("4. Total Booking Per Resource\n");
                        printf("0. Exit\n");
                        printf("Enter your choice: ");
                        scanf("%d", &adminSubChoice);
                        reports(adminSubChoice);
                    } while (adminSubChoice != 0);

                } else {
                    if (adminChoice ==0){
                        break;
                    }

                    printf("Invalid Input, try again!!\n");
                }

            } while (adminChoice != 0);
            break;
        }
        case 2: {
            do {
                printf("\n------------------------\n");
                printf("      Customer Main Menu\n");
                printf("------------------------\n");
                printf("1. Profile\n");
                printf("2. Bookings\n");
                printf("3. Payments\n");
                printf("4. Resources\n");
                printf("0. Exit\n");
                printf("Enter your choice: ");
                scanf("%d", &customerChoice);
                customerMainMenu(customerChoice);
            } while (customerChoice != 0);
            break;
        }
        default:
            if (choice == 0 || adminChoice == 0 || customerChoice == 0 || adminSubChoice ==0) {
                break;
            }
            printf("Invalid choice! Try again.\n");
            break;
        }

    } while (choice != 0);



    printf("\nExiting program...\n");
    return 0;
}




