#include <iostream>
using namespace std;

struct HashNode
{
    int key;
    int value;
    HashNode *next;

    HashNode(int k, int v) : key(k), value(v), next(nullptr) {}
};

class DynamicHashMap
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

    void rehash()
    {
        HashNode **oldTable = table;
        int oldCapacity = capacity;

        capacity = oldCapacity * 2 + 1;
        table = new HashNode *[capacity];
        for (int i = 0; i < capacity; i++)
            table[i] = nullptr;

        for (int i = 0; i < oldCapacity; i++)
        {
            auto ptr = oldTable[i];

            while (ptr)
            {
                int idx = hashFunction(ptr->key);
                HashNode *node = new HashNode(ptr->key, ptr->value);
                node->next = table[idx];
                table[idx] = node;
                ptr = ptr->next;
            }

            deleteList(oldTable[i]);
        }

        delete[] oldTable;
    }

public:
    DynamicHashMap(int initialCap = 4) : capacity(initialCap), currentSize(0)
    {
        table = new HashNode *[capacity];
        for (int i = 0; i < capacity; i++)
            table[i] = nullptr;
    }

    ~DynamicHashMap()
    {
        for (int i = 0; i < capacity; i++)
            deleteList(table[i]);

        delete[] table;
    }

    void insert(int key, int value)
    {
        int idx = hashFunction(key);

        if (table[idx] == NULL)
        {
            table[idx] = new HashNode(key, value);
            currentSize++;

            if (loadFactor() > 0.7)
                rehash();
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

        if (loadFactor() > 0.7)
            rehash();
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

    double loadFactor() const
    {
        return (double)currentSize / capacity;
    }

    int getCapacity() const
    {
        return capacity;
    }
};

class TwoSumSolver
{
public:
    bool findTwoSum(const int *nums, int n, int target, int &idx1, int &idx2)
    {
        DynamicHashMap seenMap;

        for (int i = 0; i < n; i++)
        {
            int complement = target - nums[i];
            int prevIndex;

            if (seenMap.search(complement, prevIndex))
            {
                idx1 = prevIndex;
                idx2 = i;
                return true;
            }

            seenMap.insert(nums[i], i);
        }

        return false;
    }
};

int main()
{
    // Part A: rehash demo
    DynamicHashMap dm(4);
    int keys[] = {2, 11, 7};

    cout << "[Rehash Trace]" << endl;

    dm.insert(keys[0], 0);
    dm.insert(keys[1], 1);

    int oldCap = dm.getCapacity();
    dm.insert(keys[2], 2);
    int newCap = dm.getCapacity();

    cout << "Inserted 3 elements -> Load factor " << 3.0 / oldCap
         << " > 0.70 -> Rehashed capacity: " << oldCap << " -> " << newCap << endl;
    cout << endl;

    // Part B: two-sum
    int nums[] = {2, 11, 7, 15};
    int target = 9;
    int idx1, idx2;

    cout << "[Two-Sum Result]" << endl;

    TwoSumSolver solver;
    if (solver.findTwoSum(nums, 4, target, idx1, idx2))
    {
        cout << "Target: " << target << endl;
        cout << "Pair Found: nums[" << idx1 << "] + nums[" << idx2 << "] = "
             << nums[idx1] << " + " << nums[idx2] << " = " << target << endl;
    }
    else
    {
        cout << "No pair found" << endl;
    }

    cout << "End of Lab" << endl;
    return 0;
}