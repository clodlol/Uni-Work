#include <iostream>
using namespace std;

class IntStack
{
private:
    int *arr;
    int capacity;
    int topIdx;

public:
    IntStack(int cap = 100) : arr(new int[cap]), capacity(cap), topIdx(-1) {}
    ~IntStack()
    {
        delete[] arr;
    }

    IntStack(const IntStack &other) = delete;
    IntStack &operator=(const IntStack &other) = delete;

    void push(int val)
    {
        if (isFull())
            return;

        arr[++topIdx] = val;
    }

    int pop()
    {
        if (isEmpty())
            throw -1;

        int val = arr[topIdx];
        topIdx--;
        return val;
    }

    int peek() const
    {
        if (isEmpty())
            throw -1;

        return arr[topIdx];
    }

    bool isEmpty() const
    {
        return topIdx == -1;
    }

    bool isFull() const
    {
        return (topIdx) == (capacity - 1);
    }
};

class MatrixGraph
{
private:
    int numVertices;
    bool isDirected;
    int **matrix;

public:
    MatrixGraph(int vertices, bool directed = false) : numVertices(vertices), isDirected(directed), matrix(new int *[vertices])
    {
        for (int i = 0; i < numVertices; ++i)
        {
            matrix[i] = new int[numVertices];
            for (int j = 0; j < numVertices; ++j)
            {
                matrix[i][j] = 0;
            }
        }
    }
    ~MatrixGraph()
    {
        for (int i = 0; i < numVertices; ++i)
        {
            delete[] matrix[i];
        }
        delete[] matrix;
    }

    MatrixGraph(const MatrixGraph &other) = delete;
    MatrixGraph &operator=(const MatrixGraph &other) = delete;

    void addEdge(int u, int v)
    {
        if (u < 0 || v < 0 || u >= numVertices || v >= numVertices || hasEdge(u, v))
            return;

        matrix[u][v] = 1;

        if (!isDirected && u != v)
        {
            matrix[v][u] = 1;
        }
    }

    void removeEdge(int u, int v)
    {
        if (u < 0 || v < 0 || u >= numVertices || v >= numVertices || !hasEdge(u, v))
            return;

        matrix[u][v] = 0;

        if (!isDirected && u != v)
        {
            matrix[v][u] = 0;
        }
    }

    bool hasEdge(int u, int v) const
    {
        if (u < 0 || v < 0 || u >= numVertices || v >= numVertices)
            return false;

        return matrix[u][v] == 1;
    }

    int getOutDegree(int u) const
    {
        if (u < 0 || u >= numVertices)
            return -1;

        int count = 0;
        for (int i = 0; i < numVertices; ++i)
        {
            if (matrix[u][i] == 1)
                count++;
        }

        return count;
    }

    void printMatrix() const
    {
        for (int i = 0; i < numVertices; ++i)
        {
            for (int j = 0; j < numVertices; ++j)
            {
                cout << matrix[i][j] << " ";
            }
            cout << "\n";
        }
    }

    int getNumVertices() const
    {
        return numVertices;
    }
};

enum NodeColor
{
    WHITE = 0,
    GRAY = 1,
    BLACK = 2
};

class DependencyScheduler
{
private:
    bool dfsCycleAndTopo(const MatrixGraph &g, int u,
                         int *color, IntStack &topoStack)
    {
        if (color[u] == BLACK)
            return false;

        int n = g.getNumVertices();
        color[u] = GRAY;
        for (int i = 0; i < n; ++i)
        {
            if (g.hasEdge(u, i))
            {
                if (color[i] == GRAY)
                    return true;
                if (dfsCycleAndTopo(g, i, color, topoStack))
                    return true;
            }
        }

        color[u] = BLACK;
        topoStack.push(u);
        return false;
    }

public:
    void scheduleTasks(const MatrixGraph &g)
    {
        int n = g.getNumVertices();

        int *color = new int[n];
        for (int i = 0; i < n; ++i)
            color[i] = WHITE;

        IntStack st(n);

        for (int i = 0; i < n; ++i)
        {
            if (dfsCycleAndTopo(g, i, color, st))
            {
                cout << "Cycle detected!\n";
                delete[] color;
                return;
            }
        }

        while (!st.isEmpty())
        {
            cout << st.pop() << " ";
        }
        cout << "\n";

        delete[] color;
    }
};

int main()
{
    DependencyScheduler scheduler;

    cout << "[Test Case 1: Course Prerequisites DAG]" << endl;
    MatrixGraph dag(6, true);
    dag.addEdge(5, 2);
    dag.addEdge(5, 0);
    dag.addEdge(4, 0);
    dag.addEdge(4, 1);
    dag.addEdge(2, 3);
    dag.addEdge(3, 1);
    scheduler.scheduleTasks(dag);

    cout << endl;

    cout << "[Test Case 2: Circular Dependency]" << endl;
    MatrixGraph cyclic(3, true);
    cyclic.addEdge(0, 1);
    cyclic.addEdge(1, 2);
    cyclic.addEdge(2, 0);
    scheduler.scheduleTasks(cyclic);

    return 0;
}