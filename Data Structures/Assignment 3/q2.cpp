#include <iostream>
using namespace std;

struct Incident
{
    int incidentID;
    int severity;
    int arrivalTime;
    int dueTime;
    int travel;
    int escalations;
    int heapIndex;
    int shedIndex;

    Incident()
        : incidentID(-1), severity(-1), arrivalTime(-1), dueTime(-1),
          travel(-1), escalations(-1), heapIndex(-1), shedIndex(-1) {}
    Incident(int id, int sev, int arr, int due, int trv)
        : incidentID(id), severity(sev), arrivalTime(arr), dueTime(due),
          travel(trv), escalations(0), heapIndex(-1), shedIndex(-1) {}

    int effectiveSeverity() const
    {
        int s = severity + escalations;
        return s > 5 ? 5 : s;
    }

    bool operator>(const Incident &other) const
    {
        // Is *this more urgent than other?

        if (effectiveSeverity() > other.effectiveSeverity())
            return true;
        else if (effectiveSeverity() < other.effectiveSeverity())
            return false;

        if (dueTime < other.dueTime)
            return true;
        else if (dueTime > other.dueTime)
            return false;

        if (arrivalTime < other.arrivalTime)
            return true;
        else if (arrivalTime > other.arrivalTime)
            return false;

        return incidentID < other.incidentID;
    }

    bool operator<(const Incident &other) const
    {
        // Is *this less urgent than other?

        return other > *this;
    }

    bool operator==(const Incident &other) const
    {
        return effectiveSeverity() == other.effectiveSeverity() &&
               dueTime == other.dueTime &&
               arrivalTime == other.arrivalTime &&
               incidentID == other.incidentID;
    }

    bool operator!=(const Incident &other) const
    {
        return !(*this == other);
    }

    void print() const { cout << incidentID << "(S" << effectiveSeverity() << ")"; }
};

struct IncidentPtr
{
    Incident *p;

    IncidentPtr() : p(nullptr) {}
    IncidentPtr(Incident *ptr) : p(ptr) {}

    bool operator>(const IncidentPtr &o) const { return *p > *o.p; }
    bool operator<(const IncidentPtr &o) const { return *o.p > *p; }
    bool operator==(const IncidentPtr &o) const { return p == o.p; }
    bool operator!=(const IncidentPtr &o) const { return p != o.p; }
};

struct Unit
{
    int unitID;
    int freeAt;
    int heapIndex;

    Unit() : unitID(-1), freeAt(-1), heapIndex(-1) {}
    Unit(int id, int free)
        : unitID(id), freeAt(free), heapIndex(-1) {}

    bool operator>(const Unit &other) const
    {
        if (freeAt < other.freeAt)
            return true;
        else if (freeAt > other.freeAt)
            return false;

        return unitID < other.unitID;
    }

    bool operator<(const Unit &other) const
    {
        return other > *this;
    }

    bool operator==(const Unit &other) const
    {
        return freeAt == other.freeAt &&
               unitID == other.unitID;
    }

    bool operator!=(const Unit &other) const
    {
        return !(*this == other);
    }

    void print() const { cout << "Unit " << unitID << " (free at " << freeAt << ")"; }
};

template <typename T>
struct MaxHeap
{
    int capacity;
    int count;
    T *arr;

    MaxHeap(int cap) : capacity(cap), count(0), arr(new T[cap]) {}
    virtual ~MaxHeap() { delete[] arr; }
    MaxHeap(const MaxHeap &other) : capacity(other.capacity), count(other.count), arr(new T[other.capacity])
    {
        *this = other;
    }
    MaxHeap &operator=(const MaxHeap &other)
    {
        if (this == &other)
            return *this;

        delete[] arr;
        count = other.count;
        capacity = other.capacity;
        arr = new T[capacity];
        for (int i = 0; i < other.count; ++i)
            arr[i] = other.arr[i];

        return *this;
    }

    virtual void placed(int i) {} // Methods to update heap and shed indices in Incident and Unit classes
    virtual void removed(T &x) {}

    void siftUp(int idx)
    {
        int child = idx;
        int parent = (child - 1) / 2;

        while (child > parent)
        {
            if (arr[child] > arr[parent])
            {
                swap(arr[child], arr[parent]);
                placed(child);
                placed(parent);
            }
            else
                break;

            child = parent;
            parent = (parent - 1) / 2;
        }
    }

    void siftDown(int idx)
    {
        int parent = idx;
        while (parent < count)
        {
            int leftChild = parent * 2 + 1;
            int rightChild = parent * 2 + 2;

            if (leftChild >= count)
                break;

            if (rightChild >= count)
            {
                if (arr[parent] < arr[leftChild])
                {
                    swap(arr[parent], arr[leftChild]);
                    placed(parent);
                    placed(leftChild);
                    parent = leftChild;
                    break;
                }
                else

                    break;
            }

            int maxChild = max(arr[leftChild], arr[rightChild]) == arr[leftChild] ? leftChild : rightChild;
            if (arr[parent] < arr[leftChild] || arr[parent] < arr[rightChild])
            {
                swap(arr[parent], arr[maxChild]);
                placed(parent);
                placed(maxChild);
            }
            else
                break;

            parent = maxChild;
        }
    }

    void insert(const T &d)
    {
        if (count + 1 > capacity)
            return;

        arr[count] = d;
        placed(count);
        count++;

        siftUp(count - 1);
    }

    void removeAt(int i)
    {
        if (i < 0 || i >= count)
            return;

        removed(arr[i]);
        count--;
        if (i == count)
            return;

        arr[i] = arr[count];
        placed(i);
        siftUp(i);
        siftDown(i);
    }

    void remove() { removeAt(0); }

    virtual bool exists(const T &obj) const
    {
        for (int i = 0; i < count; ++i)
            if (arr[i] == obj)
                return true;

        return false;
    }

    bool full() const { return count == capacity; }

    const T &top() const { return arr[0]; }

    bool empty() const { return count == 0; }
};

struct IncidentHeap : MaxHeap<IncidentPtr>
{
    int slot[1000];

    IncidentHeap(int cap) : MaxHeap<IncidentPtr>(cap)
    {
        for (int i = 0; i < 1000; ++i)
            slot[i] = -1;
    }
    void placed(int i) override
    {
        Incident &inc = *(arr[i].p);
        inc.heapIndex = i;
        slot[inc.incidentID] = inc.heapIndex;
    }
    void removed(IncidentPtr &x) override
    {
        Incident &inc = *(x.p);
        inc.heapIndex = -1;
        slot[inc.incidentID] = -1;
    }

    bool exists(const IncidentPtr &obj) const override
    {
        Incident &inc = *(obj.p);
        return slot[inc.incidentID] != -1;
    }

    void print() const
    {
        for (int i = 0; i < count; ++i)
        {
            cout << " ";
            arr[i].p->print();
        }
        cout << endl;
    }
};

struct UnitHeap : MaxHeap<Unit>
{
    UnitHeap(int cap) : MaxHeap<Unit>(cap) {}
    void placed(int i) override { arr[i].heapIndex = i; }
    void removed(Unit &x) override { x.heapIndex = -1; }

    bool exists(const Unit &obj) const override
    {
        for (int i = 0; i < count; ++i)
            if (arr[i].unitID == obj.unitID)
                return true;

        return false;
    }

    void print() const
    {
        for (int i = 0; i < count; ++i)
        {
            cout << " ";
            arr[i].print();
        }
        cout << endl;
    }
};

template <typename T>
struct MinHeap
{
    int capacity;
    int count;
    T *arr;

    MinHeap(int cap) : capacity(cap), count(0), arr(new T[cap]) {}
    virtual ~MinHeap() { delete[] arr; }
    MinHeap(const MinHeap &other) : capacity(other.capacity), count(other.count), arr(new T[other.capacity])
    {
        for (int i = 0; i < count; ++i)
            arr[i] = other.arr[i];
    }
    MinHeap &operator=(const MinHeap &other)
    {
        if (this == &other)
            return *this;

        delete[] arr;
        count = other.count;
        capacity = other.capacity;
        arr = new T[capacity];
        for (int i = 0; i < other.count; ++i)
            arr[i] = other.arr[i];

        return *this;
    }

    virtual void placed(int i) {}
    virtual void removed(T &x) {}

    void siftUp(int idx)
    {
        int child = idx;
        int parent = (child - 1) / 2;

        while (child > parent)
        {
            if (arr[child] < arr[parent])
            {
                swap(arr[child], arr[parent]);
                placed(child);
                placed(parent);
            }
            else
                break;

            child = parent;
            parent = (parent - 1) / 2;
        }
    }

    void siftDown(int idx)
    {
        int parent = idx;
        while (parent < count)
        {
            int leftChild = parent * 2 + 1;
            int rightChild = parent * 2 + 2;

            if (leftChild >= count)
                break;

            if (rightChild >= count)
            {
                if (arr[leftChild] < arr[parent])
                {
                    swap(arr[parent], arr[leftChild]);
                    placed(parent);
                    placed(leftChild);
                    parent = leftChild;
                    break;
                }
                else
                    break;
            }

            int minChild = arr[rightChild] < arr[leftChild] ? rightChild : leftChild;
            if (arr[minChild] < arr[parent])
            {
                swap(arr[parent], arr[minChild]);
                placed(parent);
                placed(minChild);
            }
            else
                break;

            parent = minChild;
        }
    }

    void insert(const T &d)
    {
        if (count + 1 > capacity)
            return;

        arr[count] = d;
        placed(count);
        count++;

        siftUp(count - 1);
    }

    void removeAt(int i)
    {
        if (i < 0 || i >= count)
            return;

        removed(arr[i]);
        count--;
        if (i == count)
            return;

        arr[i] = arr[count];
        placed(i);
        siftUp(i);
        siftDown(i);
    }

    void remove() { removeAt(0); }

    virtual bool exists(const T &obj) const
    {
        for (int i = 0; i < count; ++i)
            if (arr[i] == obj)
                return true;

        return false;
    }

    bool full() const { return count == capacity; }

    const T &top() const { return arr[0]; }

    bool empty() const { return count == 0; }
};

struct ShedHeap : MinHeap<IncidentPtr>
{
    int slot[1000];

    ShedHeap(int cap) : MinHeap<IncidentPtr>(cap)
    {
        for (int i = 0; i < 1000; ++i)
            slot[i] = -1;
    }
    void placed(int i) override
    {
        (*arr[i].p).shedIndex = i;
        slot[(*arr[i].p).incidentID] = i;
    }
    void removed(IncidentPtr &x) override
    {
        (*x.p).shedIndex = -1;
        slot[(*x.p).incidentID] = -1;
    }

    bool exists(const IncidentPtr &obj) const override
    {
        return slot[(*obj.p).incidentID] != -1;
    }

    void print() const
    {
        for (int i = 0; i < count; ++i)
        {
            cout << " ";
            arr[i].p->print();
        }
        cout << endl;
    }
};

class ControlRoom
{
    IncidentHeap dispatchHeap;
    UnitHeap unitHeap;
    ShedHeap shedHeap;

    bool used[1000];
    int dispatchedCount = 0, missedCount = 0, shedCount = 0, cancelledCount = 0, rejectedCount = 0;

    void printHeapArray() const
    {
        cout << "Heap array: ";
        for (int i = 0; i < dispatchHeap.count; ++i)
            (*dispatchHeap.arr[i].p).print();
        cout << "\n";
    }

    void printHeapLevels() const
    {
        printHeapArray();
        int left = 0, level = 0;
        for (int size = 1; left < dispatchHeap.count; size *= 2)
        {
            cout << "Level " << level++ << ": ";
            int currentBound = min(left + size, dispatchHeap.count);
            while (left < currentBound)
            {
                (*dispatchHeap.arr[left].p).print();
                left++;
            }
            cout << "\n";
        }
    }

    void printDetail(const Incident &i) const
    {
        cout << i.incidentID << " (S" << i.effectiveSeverity() << ", due " << i.dueTime << ")";
    }

public:
    ControlRoom(int maxIncidents, int maxUnits) : dispatchHeap(maxIncidents), unitHeap(maxUnits), shedHeap(maxIncidents), used{false} {}
    ~ControlRoom()
    {
        for (int i = 0; i < dispatchHeap.count; ++i)
            delete dispatchHeap.arr[i].p;
    }

    void reportIncident(int incidentID, int severity, int arrivalTime, int dueTime, int travel)
    {
        if (incidentID < 1 || incidentID > 999)
        {
            cout << "ERROR [InvalidIncident]: ID " << incidentID
                 << " is out of range (must be 1 to 999)." << endl;
            return;
        }
        if (used[incidentID])
        {
            cout << "ERROR [InvalidIncident]: ID " << incidentID
                 << " is already used." << endl;
            return;
        }
        if (severity < 1 || severity > 5)
        {
            cout << "ERROR [InvalidIncident]: Incident " << incidentID
                 << " has severity " << severity << " (must be 1 to 5)." << endl;
            return;
        }
        if (arrivalTime < 0)
        {
            cout << "ERROR [InvalidIncident]: Incident " << incidentID
                 << " has negative arrival time " << arrivalTime << "." << endl;
            return;
        }
        if (dueTime <= arrivalTime)
        {
            cout << "ERROR [InvalidIncident]: Incident " << incidentID
                 << " has due time " << dueTime << ", which is not after arrival time "
                 << arrivalTime << "." << endl;
            return;
        }
        if (travel <= 0)
        {
            cout << "ERROR [InvalidIncident]: Incident " << incidentID
                 << " has travel time " << travel << " (must be greater than 0)." << endl;
            return;
        }

        Incident *n = new Incident(incidentID, severity, arrivalTime, dueTime, travel);

        if (dispatchHeap.full())
        {
            Incident *w = shedHeap.top().p;
            if (!(*n > *w))
            {
                cout << "ERROR [BoardFull]: Incident " << incidentID
                     << " (S" << n->effectiveSeverity() << ") is less urgent than the least urgent waiting incident "
                     << w->incidentID << " (S" << w->effectiveSeverity() << "); not accepted." << endl;
                rejectedCount++;
                delete n;
                return;
            }

            cout << "Board full: Incident " << w->incidentID
                 << " (S" << w->effectiveSeverity() << ") shed to make room. ";
            dispatchHeap.removeAt(w->heapIndex);
            shedHeap.removeAt(w->shedIndex);
            delete w;
            shedCount++;
        }

        used[incidentID] = true;
        dispatchHeap.insert(IncidentPtr(n));
        shedHeap.insert(IncidentPtr(n));
        cout << "Incident " << incidentID << " accepted." << endl;
    }

    void printHeap() const
    {
        printHeapArray();
        printHeapLevels();
    }

    void addUnit(int unitID, int freeAt)
    {
        if (unitID <= 0)
        {
            cout << "ERROR [InvalidUnit]: Unit ID must be positive." << endl;
            return;
        }

        Unit unit(unitID, freeAt);

        if (unitHeap.exists(unit))
        {
            cout << "ERROR [InvalidUnit]: Unit " << unitID << " already exists." << endl;
            return;
        }
        if (freeAt < 0)
        {
            cout << "ERROR [InvalidUnit]: Unit " << unitID
                 << " has free-at time " << freeAt << " (must be 0 or more)." << endl;
            return;
        }
        if (unitHeap.full())
        {
            cout << "ERROR [PoolFull]: Cannot add unit " << unitID
                 << ", the unit pool is full." << endl;
            return;
        }

        unitHeap.insert(unit);
        cout << "Unit " << unitID << " added (free at " << freeAt << ")." << endl;
    }

    void dispatch(int now)
    {
        if (dispatchHeap.empty())
        {
            cout << "ERROR [NoIncident]: The board is empty; nothing to dispatch." << endl;
            return;
        }
        if (unitHeap.empty())
        {
            cout << "ERROR [NoUnit]: No ambulance units available." << endl;
            return;
        }

        Incident *tp = dispatchHeap.top().p;
        Incident t = *tp;
        Unit u = unitHeap.top();
        int start = max(now, u.freeAt);
        int eta = start + t.travel;

        shedHeap.removeAt(tp->shedIndex);
        dispatchHeap.removeAt(0);
        delete tp;

        if (eta > t.dueTime)
        {
            missedCount++;
            cout << "ERROR [DeadlineMissed]: Incident " << t.incidentID
                 << " cannot be reached by due time " << t.dueTime
                 << " (best ETA " << eta << " by Unit " << u.unitID << ")." << endl;
            return;
        }

        unitHeap.remove();
        u.freeAt = start + 2 * t.travel;
        unitHeap.insert(u);
        dispatchedCount++;
        cout << "Dispatched: Unit " << u.unitID << " -> Incident " << t.incidentID
             << " (ETA " << eta << ", due " << t.dueTime << ")." << endl;
    }

    void escalate(int incidentId)
    {
        if (incidentId < 1 || incidentId > 999 || dispatchHeap.slot[incidentId] == -1)
        {
            cout << "ERROR [IncidentNotFound]: No incident with ID "
                 << incidentId << " on the board." << endl;
            return;
        }

        Incident &inc = *dispatchHeap.arr[dispatchHeap.slot[incidentId]].p;
        if (inc.effectiveSeverity() == 5)
        {
            cout << "ERROR [AlreadyCritical]: Incident " << incidentId
                 << " is already at severity 5." << endl;
            return;
        }

        inc.escalations++;
        int newSev = inc.effectiveSeverity();
        dispatchHeap.siftUp(inc.heapIndex);
        shedHeap.siftDown(inc.shedIndex);
        cout << "Incident " << incidentId << " escalated to severity " << newSev << "." << endl;
    }

    void cancel(int incidentId)
    {
        if (incidentId < 1 || incidentId > 999 || dispatchHeap.slot[incidentId] == -1)
        {
            cout << "ERROR [IncidentNotFound]: No incident with ID "
                 << incidentId << " on the board." << endl;
            return;
        }

        Incident *n = dispatchHeap.arr[dispatchHeap.slot[incidentId]].p;
        dispatchHeap.removeAt(n->heapIndex);
        shedHeap.removeAt(n->shedIndex);
        delete n;

        cancelledCount++;
        cout << "Incident " << incidentId << " cancelled." << endl;
    }

    void ageAll(int now)
    {
        int ids[1000];
        int sevs[1000];
        int escalated = 0;

        for (int i = 1; i < 1000; ++i)
        {
            if (dispatchHeap.slot[i] == -1)
                continue;

            Incident &inc = *dispatchHeap.arr[dispatchHeap.slot[i]].p;

            int target = min((now - inc.arrivalTime) / 30, 5 - inc.severity);
            if (target > inc.escalations)
            {
                inc.escalations = target;
                ids[escalated] = i;
                sevs[escalated] = inc.effectiveSeverity(); // save before the sift
                escalated++;
                shedHeap.siftDown(inc.shedIndex);
                dispatchHeap.siftUp(inc.heapIndex);
            }
        }

        cout << "Aged to time " << now << ": " << escalated << " incident(s) escalated";
        if (escalated > 0)
        {
            cout << " (";
            for (int k = 0; k < escalated; ++k)
            {
                if (k > 0)
                    cout << ", ";
                cout << ids[k] << " -> S" << sevs[k];
            }
            cout << ")";
        }
        cout << "." << endl;
    }

    void showStatus() const
    {
        cout << "===== STATUS =====\n";

        cout << "Board (" << dispatchHeap.count << "/" << dispatchHeap.capacity << "):";
        if (dispatchHeap.empty())
            cout << " empty";
        else
            for (int i = 0; i < dispatchHeap.count; ++i)
            {
                cout << " ";
                dispatchHeap.arr[i].p->print();
            }
        cout << "\n";

        cout << "Most urgent: ";
        if (dispatchHeap.empty())
            cout << "none";
        else
            printDetail(*dispatchHeap.top().p);
        cout << " | Least urgent: ";
        if (shedHeap.empty())
            cout << "none";
        else
            printDetail(*shedHeap.top().p);
        cout << "\n";

        cout << "Units (earliest free first): ";
        if (unitHeap.empty())
            cout << "none";
        else
        {
            UnitHeap temp(unitHeap);
            bool first = true;
            while (!temp.empty())
            {
                if (!first)
                    cout << ", ";
                first = false;
                temp.top().print();
                temp.remove();
            }
        }
        cout << "\n";

        cout << "Dispatched: " << dispatchedCount << " | Missed: " << missedCount
             << " | Shed: " << shedCount << " | Cancelled: " << cancelledCount
             << " | Rejected: " << rejectedCount << endl;
    }
};

int main()
{
    ControlRoom room(5, 5);
    room.reportIncident(101, 3, 0, 40, 8);
    room.reportIncident(102, 5, 5, 25, 8);
    room.reportIncident(103, 3, 10, 30, 6);
    room.reportIncident(104, 3, 12, 30, 9);
    room.reportIncident(105, 1, 15, 90, 20);
    room.reportIncident(106, 7, 20, 50, 5);
    room.reportIncident(102, 2, 20, 50, 5);
    room.reportIncident(107, 2, 20, 20, 5);
    room.printHeap();

    room.addUnit(1, 0);
    room.addUnit(2, 18);
    room.addUnit(1, 5);
    room.addUnit(0, 5);
    room.addUnit(3, -4);
    room.dispatch(15);
    room.dispatch(20);
    room.dispatch(24);
    room.dispatch(24);
    room.showStatus();

    // Part C: escalate and aging
    ControlRoom r2(5, 5);
    r2.reportIncident(101, 3, 0, 40, 8);
    r2.reportIncident(102, 5, 5, 25, 8);
    r2.reportIncident(103, 3, 10, 30, 6);
    r2.reportIncident(104, 3, 12, 30, 9);
    r2.reportIncident(105, 1, 15, 90, 20);
    r2.escalate(101);
    r2.printHeap();
    r2.escalate(102);
    r2.escalate(999);

    ControlRoom r3(5, 5);
    r3.reportIncident(101, 3, 0, 40, 8);
    r3.reportIncident(102, 5, 5, 25, 8);
    r3.reportIncident(103, 3, 10, 30, 6);
    r3.reportIncident(104, 3, 12, 30, 9);
    r3.reportIncident(105, 1, 15, 90, 20);
    r3.ageAll(40);
    r3.printHeap();

    // Part C: cancel
    ControlRoom r4(10, 5);
    r4.reportIncident(201, 3, 0, 10, 5);
    r4.reportIncident(202, 3, 0, 30, 5);
    r4.reportIncident(203, 3, 0, 20, 5);
    r4.reportIncident(204, 3, 0, 40, 5);
    r4.reportIncident(205, 3, 0, 50, 5);
    r4.reportIncident(206, 3, 0, 25, 5);
    r4.reportIncident(207, 3, 0, 22, 5);
    r4.printHeap();
    r4.cancel(204);
    r4.printHeap();
    r4.cancel(201);
    r4.printHeap();
    r4.cancel(555);

    // Part D and E
    ControlRoom r5(3, 5);
    r5.reportIncident(301, 3, 0, 50, 5);
    r5.reportIncident(302, 2, 2, 60, 5);
    r5.reportIncident(303, 4, 4, 40, 5);
    r5.reportIncident(304, 5, 6, 30, 5);
    r5.reportIncident(305, 1, 8, 90, 5);
    r5.reportIncident(306, 3, 10, 45, 5);
    r5.printHeap();
    r5.showStatus();

    ControlRoom r6(5, 5);
    r6.dispatch(5);
    r6.reportIncident(401, 3, 0, 40, 5);
    r6.dispatch(5);

    return 0;
}