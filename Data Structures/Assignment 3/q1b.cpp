#include <iostream>
#include <queue>
using namespace std;

struct TreeNode
{
    int data;
    int height;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int p_data) : data(p_data), height(1), left(NULL), right(NULL) {}
};

class AVLTree
{
    TreeNode *root;

    void clear(TreeNode *node)
    {
        if (!node)
            return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

    TreeNode *LL(TreeNode *p)
    {
        auto A = p;
        auto B = p->left;
        cout << "Rotation LL at " << A->data << ": right-rotate(" << A->data << ")\n";
        A->left = B->right;
        B->right = A;
        A->height = getH(A);
        B->height = getH(B);
        return B;
    }

    TreeNode *RR(TreeNode *p)
    {
        auto A = p;
        auto B = p->right;
        cout << "Rotation RR at " << A->data << ": left-rotate(" << A->data << ")\n";
        A->right = B->left;
        B->left = A;
        A->height = getH(A);
        B->height = getH(B);
        return B;
    }

    TreeNode *LR(TreeNode *p)
    {
        auto A = p;
        auto B = p->left;
        auto C = B->right;
        cout << "Rotation LR at " << A->data << ": left-rotate(" << B->data
             << "), right-rotate(" << A->data << ")\n";
        B->right = C->left;
        A->left = C->right;
        C->left = B;
        C->right = A;
        B->height = getH(B);
        A->height = getH(A);
        C->height = getH(C);
        return C;
    }

    TreeNode *RL(TreeNode *p)
    {
        auto A = p;
        auto B = p->right;
        auto C = B->left;
        cout << "Rotation RL at " << A->data << ": right-rotate(" << B->data
             << "), left-rotate(" << A->data << ")\n";
        A->right = C->left;
        B->left = C->right;
        C->left = A;
        C->right = B;
        A->height = getH(A);
        B->height = getH(B);
        C->height = getH(C);
        return C;
    }

    int getBF(TreeNode *p)
    {
        int l = p->left ? p->left->height : 0;
        int r = p->right ? p->right->height : 0;
        return l - r;
    }

    int getH(TreeNode *p)
    {
        if (!p)
            return 0;
        return 1 + max((p->left ? p->left->height : 0), (p->right ? p->right->height : 0));
    }

    TreeNode *insertHelper(TreeNode *root, int d)
    {

        if (!root)
            return new TreeNode(d);
        if (d < root->data)
        {
            root->left = insertHelper(root->left, d);
        }
        else if (d > root->data)
        {
            root->right = insertHelper(root->right, d);
        }
        // Equal cases don't happen

        root->height = getH(root);

        int bf = getBF(root);
        if (bf > 1) // Node is left heavy, fixed by either LL or LR
        {
            if (getBF(root->left) > 0) // Node fixed by LL
                return LL(root);
            else
                return LR(root);
        }
        else if (bf < -1) // Node is right heavy, fixed by either RR or RL
        {
            if (getBF(root->right) > 0) // Node fixed by RL
                return RL(root);
            else
                return RR(root);
        }

        return root;
    }

    TreeNode *findMin(TreeNode *root)
    {
        if (!root)
            return NULL;
        if (!root->left)
            return root;
        return findMin(root->left);
    }

    TreeNode *deleteHelper(TreeNode *root, int d)
    {
        if (!root)
            return NULL;
        if (root->data == d)
        {
            if (!root->left && !root->right)
            {
                delete root;
                return NULL;
            }

            if (!root->left)
            {
                auto temp = root->right;
                delete root;
                return temp;
            }

            if (!root->right)
            {
                auto temp = root->left;
                delete root;
                return temp;
            }

            auto temp = findMin(root->right);
            root->data = temp->data;
            root->right = deleteHelper(root->right, temp->data);
        }

        if (d < root->data)
            root->left = deleteHelper(root->left, d);
        else if (d > root->data)
            root->right = deleteHelper(root->right, d);

        root->height = getH(root);

        int bf = getBF(root);
        if (bf > 1) // Node is left heavy, fixed by either LL or LR
        {
            if (getBF(root->left) >= 0) // Node fixed by LL
                return LL(root);
            else
                return LR(root);
        }
        else if (bf < -1) // Node is right heavy, fixed by either RR or RL
        {
            if (getBF(root->right) > 0) // Node fixed by RL
                return RL(root);
            else
                return RR(root);
        }

        return root;
    }

public:
    AVLTree() : root(NULL) {}
    ~AVLTree()
    {
        clear(root);
        root = NULL;
    }
    AVLTree(const AVLTree &other) = delete;
    AVLTree &operator=(const AVLTree &other) = delete;

    void build(int d) { root = insertHelper(root, d); }

    void insert(int d)
    {
        cout << "Insert " << d << "\n";
        root = insertHelper(root, d);
        printLevels();
    }

    void remove(int d)
    {
        cout << "Delete " << d << "\n";
        root = deleteHelper(root, d);
        printLevels();
    }

    void printLevels()
    {
        if (!root)
        {
            cout << "(empty)\n";
            return;
        }
        queue<TreeNode *> q;
        q.push(root);
        int level = 0;
        while (!q.empty())
        {
            int sz = q.size();
            cout << "Level " << level++ << ":";
            for (int i = 0; i < sz; ++i)
            {
                TreeNode *n = q.front();
                q.pop();
                cout << " " << n->data << "(" << getBF(n) << ")";
                if (n->left)
                    q.push(n->left);
                if (n->right)
                    q.push(n->right);
            }
            cout << "\n";
        }
    }

    void printSummary()
    {
        cout << "Level-order traversal:";
        if (root)
        {
            queue<TreeNode *> q;
            q.push(root);
            while (!q.empty())
            {
                TreeNode *n = q.front();
                q.pop();
                cout << " " << n->data;
                if (n->left)
                    q.push(n->left);
                if (n->right)
                    q.push(n->right);
            }
        }
        cout << "\nHeight of tree: " << (root ? root->height : 0) << "\n";
    }
};

int main()
{
    AVLTree t;
    int init[] = {55, 36, 74, 32, 45, 61, 90, 5, 37, 46, 66};
    for (int k : init)
        t.build(k);

    cout << "Initial tree\n";
    // t.printLevels();

    t.insert(25);
    t.insert(43);
    t.remove(90);
    t.insert(39);
    t.insert(35);
    t.remove(45);
    t.remove(74);

    // t.printLevels();
    t.printSummary();
    return 0;
}