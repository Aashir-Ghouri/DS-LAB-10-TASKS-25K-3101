#include <iostream> //25K-3101
using namespace std;

const int EMPTY = 0;
const int OCCUPIED = 1;
const int DELETED = 2;

int table[11];
int status[11];

int findCode(int code) {
    for (int i = 0; i < 11; i++) {
        int index = (code % 11 + i * i) % 11;
        if (status[index] == EMPTY) {
            return -1;
        }
        if (status[index] == OCCUPIED && table[index] == code) {
            return index;
        }
    }
    return -1;
}

void insertCode(int code) {
    if (findCode(code) != -1) {
        cout << "Code " << code << " already exists" << endl;
        return;
    }

    for (int i = 0; i < 11; i++) {
        int index = (code % 11 + i * i) % 11;
        if (status[index] != OCCUPIED) {
            table[index] = code;
            status[index] = OCCUPIED;
            cout << "Code " << code << " inserted at index " << index << endl;
            return;
        }
    }

    cout << "Code " << code << " could not be inserted" << endl;
}

void searchCode(int code) {
    int index = findCode(code);
    if (index != -1) {
        cout << "Code " << code << " found at index " << index << endl;
    }
    else {
        cout << "Code " << code << " not found" << endl;
    }
}

void removeCode(int code) {
    int index = findCode(code);
    if (index != -1) {
        status[index] = DELETED;
        cout << "Code " << code << " removed from index " << index << endl;
    }
    else {
        cout << "Code " << code << " not found, cannot remove" << endl;
    }
}

void displayTable() {
    for (int i = 0; i < 11; i++) {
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
    for (int i = 0; i < 11; i++) {
        status[i] = EMPTY;
    }

    insertCode(22);
    insertCode(33);
    insertCode(44);
    insertCode(55);
    insertCode(66);
    insertCode(77);

    searchCode(55);
    searchCode(77);

    removeCode(33);
    searchCode(66);

    insertCode(88);
    insertCode(55);

    removeCode(44);
    insertCode(99);

    cout << endl << "Final Hash Table:" << endl;
    displayTable();

    return 0;
}
