#include <iostream>
#include <vector>

using namespace std;

class HashTable {
private:
    enum SlotState { EMPTY, OCCUPIED, DELETED };

    struct Slot {
        int key;
        SlotState state;
        Slot() : key(0), state(EMPTY) {}
    };

    int size;
    vector<Slot> table;

    int hashFunction(int key) const {
        int h = key % size;
        return (h < 0) ? (h + size) : h; // safe for negative integers
    }

public:
    explicit HashTable(int tableSize = 10) : size(tableSize), table(tableSize) {}

    // Insert key using linear probing
    void insertKey(int key) {
        int baseHash = hashFunction(key);
        int firstDeletedIndex = -1;

        for (int i = 0; i < size; ++i) {
            int idx = (baseHash + i) % size;

            if (table[idx].state == OCCUPIED) {
                if (table[idx].key == key) {
                    cout << "Key " << key << " already exists at index " << idx << ".\n";
                    return;
                }
            } else if (table[idx].state == DELETED) {
                if (firstDeletedIndex == -1) {
                    firstDeletedIndex = idx;
                }
            } else { // EMPTY slot
                int targetIdx = (firstDeletedIndex != -1) ? firstDeletedIndex : idx;
                table[targetIdx].key = key;
                table[targetIdx].state = OCCUPIED;
                cout << "Inserted key " << key << " at index " << targetIdx << ".\n";
                return;
            }
        }

        if (firstDeletedIndex != -1) {
            table[firstDeletedIndex].key = key;
            table[firstDeletedIndex].state = OCCUPIED;
            cout << "Inserted key " << key << " at index " << firstDeletedIndex << ".\n";
        } else {
            cout << "Hash table is full! Cannot insert key " << key << ".\n";
        }
    }

    // Search key using linear probing
    int searchKey(int key) const {
        int baseHash = hashFunction(key);

        for (int i = 0; i < size; ++i) {
            int idx = (baseHash + i) % size;

            if (table[idx].state == EMPTY) {
                return -1; // stop probing at a never-used slot
            }
            if (table[idx].state == OCCUPIED && table[idx].key == key) {
                return idx;
            }
        }
        return -1;
    }

    // Delete key by marking slot as DELETED
    void deleteKey(int key) {
        int idx = searchKey(key);
        if (idx == -1) {
            cout << "Key " << key << " not found in the hash table.\n";
            return;
        }
        table[idx].state = DELETED;
        cout << "Key " << key << " deleted from index " << idx << ".\n";
    }

    // Display hash table contents
    void display() const {
        cout << "\n--- Hash Table (Size: " << size << ") ---\n";
        for (int i = 0; i < size; ++i) {
            cout << "Index " << i << " : ";
            if (table[i].state == OCCUPIED) {
                cout << table[i].key << "\n";
            } else if (table[i].state == DELETED) {
                cout << "[DELETED]\n";
            } else {
                cout << "[EMPTY]\n";
            }
        }
        cout << "--------------------------------\n";
    }
};

int main() {
    int tableSize, choice, key;
    cout << "Enter hash table size (e.g., 10): ";
    cin >> tableSize;

    HashTable ht(tableSize);

    do {
        cout << "\n1. Insert Key\n";
        cout << "2. Search Key\n";
        cout << "3. Delete Key\n";
        cout << "4. Display Hash Table\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter integer key to insert: ";
                cin >> key;
                ht.insertKey(key);
                break;
            case 2:
                cout << "Enter integer key to search: ";
                cin >> key;
                {
                    int idx = ht.searchKey(key);
                    if (idx != -1)
                        cout << "Key " << key << " found at index " << idx << ".\n";
                    else
                        cout << "Key " << key << " not found.\n";
                }
                break;
            case 3:
                cout << "Enter integer key to delete: ";
                cin >> key;
                ht.deleteKey(key);
                break;
            case 4:
                ht.display();
                break;
            case 5:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}
