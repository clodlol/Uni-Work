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

class DFSExplorer
{
private:
    void dfsRecursiveHelper(const MatrixGraph &g, int u, bool *visited)
    {
        if (visited[u])
            return;

        int n = g.getNumVertices();

        cout << u << " ";
        visited[u] = true;

        for (int i = 0; i < n; ++i)
        {
            if (g.hasEdge(u, i))
                dfsRecursiveHelper(g, i, visited);
        }
    }

    bool findPathHelper(const MatrixGraph &g, int curr, int dest,
                        bool *visited, int *path, int &pathLen)
    {
        if (visited[curr])
            return false;

        visited[curr] = true;
        path[pathLen++] = curr;

        if (curr == dest)
            return true;

        int n = g.getNumVertices();

        for (int i = 0; i < n; ++i)
        {
            if (g.hasEdge(curr, i))
            {
                if (findPathHelper(g, i, dest, visited, path, pathLen))
                    return true;
            }
        }

        pathLen--;
        return false;
    }

public:
    void printDFSRecursive(const MatrixGraph &g, int startVertex)
    {
        int n = g.getNumVertices();
        if (startVertex < 0 || startVertex >= n)
            return;

        bool *visited = new bool[n];
        for (int i = 0; i < n; ++i)
            visited[i] = false;

        dfsRecursiveHelper(g, startVertex, visited);

        delete[] visited;
    }

    void printDFSIterative(const MatrixGraph &g, int startVertex)
    {
        int n = g.getNumVertices();
        if (startVertex < 0 || startVertex >= n)
            return;

        bool *visited = new bool[n];
        for (int i = 0; i < n; ++i)
            visited[i] = false;

        IntStack st(n * n);

        st.push(startVertex);

        while (!st.isEmpty())
        {
            int val = st.pop();

            if (visited[val])
                continue;

            visited[val] = true;
            cout << val << " ";

            for (int i = n - 1; i >= 0; --i)
            {
                if (g.hasEdge(val, i))
                {
                    st.push(i);
                }
            }
        }

        delete[] visited;
    }

    bool printPath(const MatrixGraph &g, int src, int dest)
    {
        int n = g.getNumVertices();
        if (src < 0 || src >= n || dest < 0 || dest >= n)
            return false;

        int *path = new int[n];
        int pathLen = 0;

        bool *visited = new bool[n];
        for (int i = 0; i < n; ++i)
            visited[i] = false;

        if (!findPathHelper(g, src, dest, visited, path, pathLen))
        {
            delete[] path;
            delete[] visited;
            return false;
        }

        for (int i = 0; i < pathLen; ++i)
            cout << path[i] << " ";
        cout << "\n";

        delete[] path;
        delete[] visited;
        return true;
    }
};

int main()
{
    MatrixGraph g(6, false);

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 5);

    DFSExplorer explorer;

    cout << "Recursive DFS from 0: ";
    explorer.printDFSRecursive(g, 0);
    cout << endl;

    cout << "Iterative DFS from 0: ";
    explorer.printDFSIterative(g, 0);
    cout << endl;

    cout << "Path from 3 to 5: ";
    explorer.printPath(g, 3, 5);
    cout << endl;

    return 0;
}