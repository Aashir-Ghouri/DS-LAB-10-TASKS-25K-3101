#include <iostream> //25K-3101
#include <string>
using namespace std;

struct Node {
    int appNo;
    string name;
    Node* next;
};

Node* table[10];

Node* findRecord(int appNo) {
    Node* temp = table[appNo % 10];
    while (temp != NULL) {
        if (temp->appNo == appNo) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

void insertRecord(int appNo, string name) {
    if (findRecord(appNo) != NULL) {
        cout << "Application " << appNo << " already exists" << endl;
        return;
    }

    Node* newNode = new Node;
    newNode->appNo = appNo;
    newNode->name = name;
    newNode->next = NULL;

    int index = appNo % 10;

    if (table[index] == NULL) {
        table[index] = newNode;
    }
    else {
        Node* temp = table[index];
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void searchRecord(int appNo) {
    Node* result = findRecord(appNo);
    if (result != NULL) {
        cout << "Found: Application No: " << result->appNo << ", Name: " << result->name << endl;
    }
    else {
        cout << "Application " << appNo << " not found" << endl;
    }
}

void removeRecord(int appNo) {
    int index = appNo % 10;
    Node* temp = table[index];
    Node* prev = NULL;

    while (temp != NULL && temp->appNo != appNo) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Application " << appNo << " not found, cannot remove" << endl;
        return;
    }

    if (prev == NULL) {
        table[index] = temp->next;
    }
    else {
        prev->next = temp->next;
    }

    delete temp;
    cout << "Application " << appNo << " removed" << endl;
}

void displayTable() {
    for (int i = 0; i < 10; i++) {
        cout << "Index " << i << ": ";
        Node* temp = table[i];
        while (temp != NULL) {
            cout << "[" << temp->appNo << ", " << temp->name << "] -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
}

int main() {
    for (int i = 0; i < 10; i++) {
        table[i] = NULL;
    }

    insertRecord(27, "Ali");
    insertRecord(37, "Sara");
    insertRecord(17, "Ahmed");
    insertRecord(42, "Hina");
    insertRecord(52, "Zain");
    insertRecord(62, "Ayesha");
    insertRecord(34, "Usman");
    insertRecord(44, "Fatima");
    insertRecord(54, "Hamza");
    insertRecord(24, "Maryam");

    cout << "Searching records:" << endl;
    searchRecord(62);
    searchRecord(72);

    cout << endl << "Removing records:" << endl;
    removeRecord(27);
    removeRecord(54);

    cout << endl << "Adding new application:" << endl;
    insertRecord(47, "Daniyal");

    cout << endl << "Searching after changes:" << endl;
    searchRecord(37);
    searchRecord(54);
    searchRecord(47);

    cout << endl << "Hash Table:" << endl;
    displayTable();

    return 0;
}
