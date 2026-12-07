struct GridCell
{
    int row;
    int col;
    int minute;

    GridCell() : row(-1), col(-1), minute(-1) {}
    GridCell(int r, int c, int m) : row(r), col(c), minute(m) {}
};

class CellQueue
{
private:
    GridCell *arr;
    int capacity;
    int frontIdx;
    int rearIdx;
    int count;

public:
    CellQueue(int cap = 100) : arr(new GridCell[cap]), capacity(cap), frontIdx(0), rearIdx(-1), count(0) {}
    ~CellQueue()
    {
        delete[] arr;
    }

    CellQueue(const CellQueue &other) = delete;
    CellQueue &operator=(const CellQueue &other) = delete;

    void enqueue(GridCell cell)
    {
        if (isFull())
            return;

        rearIdx = (rearIdx + 1) % capacity;
        arr[rearIdx] = cell;
        count++;
    }
    GridCell dequeue()
    {
        if (isEmpty())
            return GridCell();

        GridCell val = arr[frontIdx];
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

class GridSpreadSolver
{
    void infect(int row, int col, int min, int **grid, int &freshCount, CellQueue &q)
    {
        grid[row][col] = 2;
        freshCount--;
        q.enqueue(GridCell(row, col, min));
    }

public:
    int minMinutesToSpread(int **grid, int rows, int cols)
    {
        if (grid == nullptr || rows <= 0 || cols <= 0)
            return 0;

        int freshCount = 0;
        CellQueue q(rows * cols);
        for (int i = 0; i < rows; ++i)
        {
            for (int j = 0; j < cols; ++j)
            {
                if (grid[i][j] == 1)
                    freshCount++;
                if (grid[i][j] == 2)
                    q.enqueue(GridCell(i, j, 0));
            }
        }

        int maxMin = 0;
        while (!q.isEmpty())
        {
            GridCell curr = q.dequeue();
            maxMin = curr.minute;
            if (curr.row - 1 >= 0 && grid[curr.row - 1][curr.col] == 1)
                infect(curr.row - 1, curr.col, curr.minute + 1, grid, freshCount, q);
            if (curr.row + 1 < rows && grid[curr.row + 1][curr.col] == 1)
                infect(curr.row + 1, curr.col, curr.minute + 1, grid, freshCount, q);
            if (curr.col - 1 >= 0 && grid[curr.row][curr.col - 1] == 1)
                infect(curr.row, curr.col - 1, curr.minute + 1, grid, freshCount, q);
            if (curr.col + 1 < cols && grid[curr.row][curr.col + 1] == 1)
                infect(curr.row, curr.col + 1, curr.minute + 1, grid, freshCount, q);
        }

        return freshCount == 0 ? maxMin : -1;
    }
};