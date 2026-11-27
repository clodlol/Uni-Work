#include <iostream>
using namespace std;

enum SlotState
{
    EMPTY,
    OCCUPIED,
    DELETED
};

struct HashEntry
{
    int key;
    int value;
    SlotState state;

    HashEntry() : key(0), value(0), state(EMPTY) {}
};

class OpenAddressingMap
{
private:
    HashEntry *table;
    int capacity;
    int currentSize;
    bool useQuadratic;

    int probeIndex(int h, int i) const
    {
        if (!useQuadratic)
        {
            return (h + i) % capacity;
        }

        return (h + i * i) % capacity;
    }

    int hashFunction(int key) const
    {
        return ((key % capacity) + capacity) % capacity;
    }

public:
    OpenAddressingMap(int cap = 7, bool quadratic = false) : table(new HashEntry[cap]), capacity(cap), currentSize(0), useQuadratic(quadratic)
    {
    }
    ~OpenAddressingMap()
    {
        delete[] table;
    }

    bool search(int key, int &valueOut) const
    {
        int idx = hashFunction(key);

        for (int i = 0, probeIdx = idx; i < capacity; ++i, probeIdx = probeIndex(idx, i))
        {
            if (table[probeIdx].state == EMPTY)
                return false;

            if (table[probeIdx].state == OCCUPIED && table[probeIdx].key == key)
            {
                valueOut = table[probeIdx].value;
                return true;
            }
        }

        return false;
    }

    bool insert(int key, int value)
    {
        int idx = hashFunction(key);
        int firstValidSlot = -1;

        for (int i = 0, probeIdx = idx; i < capacity; i++, probeIdx = probeIndex(idx, i))
        {
            if (table[probeIdx].state == OCCUPIED && table[probeIdx].key == key)
            {
                table[probeIdx].value = value;

                return true;
            }

            if (table[probeIdx].state == DELETED)
            {
                if (firstValidSlot == -1)
                    firstValidSlot = probeIdx;
            }

            if (table[probeIdx].state == EMPTY)
            {
                if (firstValidSlot == -1)
                    firstValidSlot = probeIdx;
                break;
            }
        }

        if (firstValidSlot != -1)
        {
            table[firstValidSlot].key = key;
            table[firstValidSlot].value = value;
            table[firstValidSlot].state = OCCUPIED;

            currentSize++;

            return true;
        }

        return false;
    }

    bool remove(int key)
    {
        int idx = hashFunction(key);

        for (int i = 0, probeIdx = idx; i < capacity; ++i, probeIdx = probeIndex(idx, i))
        {
            if (table[probeIdx].state == EMPTY)
                return false;

            if (table[probeIdx].state == OCCUPIED && table[probeIdx].key == key)
            {
                table[probeIdx].state = DELETED;
                currentSize--;
                return true;
            }
        }

        return false;
    }

    void display() const
    {
        for (int i = 0; i < capacity; i++)
        {
            std::cout << "[" << i << "] ";

            switch (table[i].state)
            {
            case OCCUPIED:
                std::cout << table[i].key << " -> " << table[i].value;
                break;
            case DELETED:
                std::cout << "DELETED";
                break;
            case EMPTY:
                std::cout << "EMPTY";
                break;
            }

            std::cout << '\n';
        }
    }
};

int main()
{
    int keys[] = {10, 22, 31, 4, 15, 17};
    int n = 6;
    int val;

    // Quadratic mode (matches the lab's sample)
    OpenAddressingMap quad(7, true);

    for (int i = 0; i < n; i++)
        quad.insert(keys[i], keys[i] * 10);

    cout << "[Quadratic Probing Table]" << endl;
    quad.display();

    cout << "\nRemoving key 31 -> " << (quad.remove(31) ? "removed" : "not found") << endl;
    quad.display();

    cout << "\nSearching key 17 -> ";
    if (quad.search(17, val))
        cout << "Found (value = " << val << ")" << endl;
    else
        cout << "Not found" << endl;

    cout << "Searching key 31 -> ";
    if (quad.search(31, val))
        cout << "Found (value = " << val << ")" << endl;
    else
        cout << "Not found" << endl;

    // Tombstone reuse + duplicate check
    quad.insert(31, 999);
    quad.insert(31, 777); // should update, not duplicate
    cout << "\nAfter re-inserting 31 twice:" << endl;
    quad.display();

    // Linear mode for comparison
    OpenAddressingMap lin(7, false);

    for (int i = 0; i < n; i++)
        lin.insert(keys[i], keys[i] * 10);

    cout << "\n[Linear Probing Table]" << endl;
    lin.display();

    cout << "\nRemoving key 31 -> " << (lin.remove(31) ? "removed" : "not found") << endl;
    cout << "Searching key 17 -> ";
    if (lin.search(17, val))
        cout << "Found (value = " << val << ")" << endl;
    else
        cout << "Not found" << endl;

    // Negative key
    lin.insert(-5, 50);
    cout << "Searching key -5 -> ";
    if (lin.search(-5, val))
        cout << "Found (value = " << val << ")" << endl;
    else
        cout << "Not found" << endl;

    return 0;
}