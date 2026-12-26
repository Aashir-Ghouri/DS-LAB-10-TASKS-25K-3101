#include <iostream> //25K-3101
using namespace std;

const int EMPTY = 0;
const int OCCUPIED = 1;
const int DELETED = 2;

int table[13];
int status[13];
int collisions = 0;

int getIndex(int id, int i) {
    int h1 = id % 13;
    int h2 = 7 - (id % 7);
    return (h1 + i * h2) % 13;
}

int findPatient(int id) {
    for (int i = 0; i < 13; i++) {
        int index = getIndex(id, i);
        if (status[index] == EMPTY) {
            return -1;
        }
        if (status[index] == OCCUPIED && table[index] == id) {
            return index;
        }
    }
    return -1;
}

void insertPatient(int id) {
    if (findPatient(id) != -1) {
        cout << "Patient " << id << " already exists" << endl;
        return;
    }

    for (int i = 0; i < 13; i++) {
        int index = getIndex(id, i);
        if (status[index] != OCCUPIED) {
            table[index] = id;
            status[index] = OCCUPIED;
            cout << "Patient " << id << " inserted at index " << index << endl;
            return;
        }
        collisions++;
    }

    cout << "No position available for patient " << id << endl;
}

void searchPatient(int id) {
    int index = findPatient(id);
    if (index != -1) {
        cout << "Patient " << id << " found at index " << index << endl;
    }
    else {
        cout << "Patient " << id << " not found" << endl;
    }
}

void removePatient(int id) {
    int index = findPatient(id);
    if (index != -1) {
        status[index] = DELETED;
        cout << "Patient " << id << " removed from index " << index << endl;
    }
    else {
        cout << "Patient " << id << " not found, cannot remove" << endl;
    }
}

void displayTable() {
    for (int i = 0; i < 13; i++) {
        cout << "Index " << i << ": ";
        if (status[i] == OCCUPIED) {
            cout << "Occupied (" << table[i] << ")" << endl;
        }
        else if (status[i] == DELETED) {
            cout << "Deleted" << endl;
        }
        else {
            cout << "Never used" << endl;
        }
    }
}

int main() {
    for (int i = 0; i < 13; i++) {
        status[i] = EMPTY;
    }

    int ids[8] = {18, 31, 44, 57, 70, 83, 96, 109};
    for (int i = 0; i < 8; i++) {
        insertPatient(ids[i]);
    }

    searchPatient(83);
    searchPatient(120);

    removePatient(44);
    insertPatient(135);

    searchPatient(135);
    searchPatient(44);

    insertPatient(148);
    insertPatient(83);

    removePatient(57);

    cout << endl << "Final Hash Table:" << endl;
    displayTable();
    cout << "Total collisions: " << collisions << endl;

    return 0;
}
