#include <iostream>
using namespace std;

struct AdjNode
{
    int dest;
    AdjNode *next;

    AdjNode(int d) : dest(d), next(nullptr) {}
};

class IntQueue
{
private:
    int *arr;
    int capacity;
    int frontIdx;
    int rearIdx;
    int count;

public:
    IntQueue(int cap = 100) : arr(new int[cap]), capacity(cap), frontIdx(0), rearIdx(-1), count(0) {}
    ~IntQueue()
    {
        delete[] arr;
    }

    IntQueue(const IntQueue &other) = delete;
    IntQueue &operator=(const IntQueue &other) = delete;

    void enqueue(int val)
    {
        if (isFull())
            return;

        rearIdx = (rearIdx + 1) % capacity;
        arr[rearIdx] = val;
        count++;
    }
    int dequeue()
    {
        if (isEmpty())
            return -1;

        int val = arr[frontIdx];
        frontIdx = (frontIdx + 1) % capacity;
        count--;
        return val;
    }
    bool isEmpty() const
    {
        return count == 0;
    }
    bool isFull() const
    {
        return count == capacity;
    }
};

class Graph
{
private:
    int numVertices;
    bool isDirected;
    AdjNode **adjList;

public:
    Graph(int vertices, bool directed = false) : numVertices(vertices), isDirected(directed), adjList(new AdjNode *[numVertices])
    {
        for (int i = 0; i < numVertices; ++i)
            adjList[i] = nullptr;
    }
    ~Graph()
    {
        for (int i = 0; i < numVertices; ++i)
        {
            auto ptr = adjList[i];

            while (ptr)
            {
                auto temp = ptr;
                ptr = ptr->next;
                delete temp;
            }
        }

        delete[] adjList;
    }

    Graph(const Graph &other) = delete;
    Graph &operator=(const Graph &other) = delete;

    void addEdge(int u, int v)
    {
        if (u < 0 || v < 0 || u >= numVertices || v >= numVertices || hasEdge(u, v))
            return;

        auto newNode = new AdjNode(v);
        newNode->next = adjList[u];
        adjList[u] = newNode;

        if (!isDirected && u != v)
        {
            auto newNode = new AdjNode(u);
            newNode->next = adjList[v];
            adjList[v] = newNode;
        }
    }
    bool hasEdge(int u, int v) const
    {
        if (u < 0 || v < 0 || u >= numVertices || v >= numVertices)
            return false;

        auto ptr = adjList[u];
        while (ptr)
        {
            if (ptr->dest == v)
                return true;
            ptr = ptr->next;
        }

        return false;
    }
    int getDegree(int u) const
    {
        if (u < 0 || u >= numVertices)
            return -1;

        int deg = 0;

        auto ptr = adjList[u];
        while (ptr)
        {
            deg++;
            ptr = ptr->next;
        }

        return deg;
    }
    void printGraph() const
    {
        for (int i = 0; i < numVertices; i++)
        {
            cout << "Vertex " << i << ": ";

            auto ptr = adjList[i];
            while (ptr)
            {
                cout << ptr->dest << " -> ";
                ptr = ptr->next;
            }

            cout << "NULL" << endl;
        }
    }
    AdjNode *getNeighbors(int u) const
    {
        return adjList[u];
    }
    int getNumVertices() const
    {
        return numVertices;
    }
};

class BFSAnalyzer
{
public:
    // Prints BFS visit order starting from ’startVertex ’
    void printBFS(const Graph &g, int startVertex)
    {
        int n = g.getNumVertices();
        bool *visited = new bool[n];
        for (int i = 0; i < n; ++i)
            visited[i] = false;

        IntQueue q;
        q.enqueue(startVertex);
        visited[startVertex] = true;

        while (!q.isEmpty())
        {
            int val = q.dequeue();

            cout << val << " ";

            auto ptr = g.getNeighbors(val);

            while (ptr)
            {
                if (!visited[ptr->dest])
                {
                    q.enqueue(ptr->dest);
                    visited[ptr->dest] = true;
                }

                ptr = ptr->next;
            }
        }

        delete[] visited;
    }
    int shortestDistance(const Graph &g, int src, int dest)
    {

        int n = g.getNumVertices();
        if (src < 0 || src >= n || dest < 0 || dest >= n)
            return -1;

        bool *visited = new bool[n];
        for (int i = 0; i < n; ++i)
            visited[i] = false;

        IntQueue q;
        q.enqueue(src);
        q.enqueue(-1);
        visited[src] = true;

        int dist = 0;

        while (!q.isEmpty())
        {
            int val = q.dequeue();

            if (val == dest)
            {
                delete[] visited;
                return dist;
            }
            if (val == -1)
            {

                dist++;
                if (q.isEmpty())
                    break;

                q.enqueue(-1);
                continue;
            }

            auto ptr = g.getNeighbors(val);

            while (ptr)
            {
                if (!visited[ptr->dest])
                {
                    q.enqueue(ptr->dest);
                    visited[ptr->dest] = true;
                }

                ptr = ptr->next;
            }
        }

        delete[] visited;

        return -1;
    }

    int countComponents(const Graph &g)
    {
        int n = g.getNumVertices();
        bool *visited = new bool[n];
        for (int i = 0; i < n; ++i)
            visited[i] = false;

        int count = 0;
        for (int i = 0; i < n; ++i)
        {
            if (visited[i])
                continue;

            bfs(g, i, visited);
            count++;
        }

        delete[] visited;
        return count;
    }

    void bfs(const Graph &g, int src, bool *visited)
    {
        IntQueue q;
        visited[src] = true;
        q.enqueue(src);

        while (!q.isEmpty())
        {
            int val = q.dequeue();
            auto ptr = g.getNeighbors(val);
            while (ptr)
            {
                if (!visited[ptr->dest])
                {
                    visited[ptr->dest] = true;
                    q.enqueue(ptr->dest);
                }

                ptr = ptr->next;
            }
        }
    }
};