#include <iostream>
using namespace std;

struct HashNode
{
    int key;
    int value;
    HashNode *next;

    HashNode(int k, int v) : key(k), value(v), next(NULL) {}
};

class ChainingHashMap
{
private:
    HashNode **table;
    int capacity;
    int currentSize;

    int hashFunction(int key) const
    {
        return ((key % capacity) + capacity) % capacity;
    }

    void deleteList(HashNode *head)
    {
        auto ptr = head;
        while (ptr)
        {
            auto temp = ptr;
            ptr = ptr->next;
            delete temp;
        }
    }

    void printList(HashNode *head) const
    {
        auto ptr = head;
        while (ptr)
        {
            if (ptr->next != NULL)
                cout << "[" << ptr->key << ": " << ptr->value << "] -> ";
            else
                cout << "[" << ptr->key << ": " << ptr->value << "]";

            ptr = ptr->next;
        }
    }

public:
    ChainingHashMap(int cap = 7) : table(new HashNode *[cap]), capacity(cap), currentSize(0)
    {
        for (int i = 0; i < capacity; ++i)
            table[i] = NULL;
    }
    ~ChainingHashMap()
    {
        for (int i = 0; i < capacity; ++i)
        {
            deleteList(table[i]);
        }

        delete[] table;
    }

    void insert(int key, int value)
    {
        int idx = hashFunction(key);

        if (table[idx] == NULL)
        {
            table[idx] = new HashNode(key, value);
            currentSize++;
            return;
        }

        auto ptr = table[idx];
        while (ptr)
        {
            if (ptr->key == key)
            {
                ptr->value = value;
                return;
            }

            ptr = ptr->next;
        }

        auto newNode = new HashNode(key, value);

        newNode->next = table[idx];
        table[idx] = newNode;
        currentSize++;
    }

    bool search(int key, int &valueOut) const
    {
        int idx = hashFunction(key);
        if (table[idx] == NULL)
            return false;

        auto ptr = table[idx];
        while (ptr)
        {
            if (ptr->key == key)
            {
                valueOut = ptr->value;
                return true;
            }
            ptr = ptr->next;
        }

        return false;
    }
    bool remove(int key)
    {
        int idx = hashFunction(key);
        if (table[idx] == NULL)
            return false;

        auto ptr = table[idx];
        HashNode *prev = NULL;
        while (ptr)
        {
            if (ptr->key == key)
            {
                if (prev)
                    prev->next = ptr->next;

                if (ptr == table[idx])
                    table[idx] = ptr->next;

                delete ptr;

                currentSize--;
                return true;
            }

            prev = ptr;
            ptr = ptr->next;
        }

        return false;
    }
    void display() const
    {
        for (int i = 0; i < capacity; ++i)
        {
            cout << "Bucket " << i << ": ";
            printList(table[i]);
            cout << "\n";
        }
    }
};

int main()
{
    ChainingHashMap map(7);

    map.insert(10, 100);
    map.insert(22, 220);
    map.insert(31, 310);
    map.insert(4, 40);
    map.insert(15, 150);
    map.insert(17, 170);

    map.display();

    int val;
    if (map.search(31, val))
        cout << "Search 31: Found (value = " << val << ")\n";
    else
        cout << "Search 31: Not found\n";

    map.remove(31);
    cout << "After removing 31:\n";
    map.display();

    return 0;
}