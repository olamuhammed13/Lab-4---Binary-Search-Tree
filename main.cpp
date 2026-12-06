
//Lab 4 Tree
//1. Write a function that takes the root of a binary tree and returns its Maximum Depth / Height, measured by the number of nodes along the longest path.
//            1.a.  Approach 1 (Recursive - DFS): Using recursion to explore subtrees.
//            1.b. Approach 2 (Iterative - BFS): Using a Queue to traverse the tree level by level without recursion.

#include <iostream>
using namespace std;

//Node
struct Node
{
    int data;
    Node *left;
    Node *right;
    Node(int d) : data(d), left(NULL), right(NULL) {}
};

//Queue
class NodeQueue
{
public:
    Node *data;
    NodeQueue *next;

    NodeQueue(Node *data)
    {
        this->data = data;
        this->next = NULL;
    }
};

class Queue
{
    NodeQueue *Front;
    NodeQueue *Rear;

public:
    Queue()
    {
        Front = NULL;
        Rear = NULL;
    }

    ~Queue()
    {
        ClrQueue();
    }

    void Enqueue(Node *data)
    {
        NodeQueue *newNode = new NodeQueue(data);

        if (Rear == NULL)
            Front = Rear = newNode;
        else
        {
            Rear->next = newNode;
            Rear = newNode;
        }
    }

    int Dequeue(Node **data)
    {
        if (Front == NULL)
        {
            Rear = NULL;
            return 0;
        }

        NodeQueue *backup = Front;
        *data = Front->data;
        Front = Front->next;
        delete backup;
        return 1;
    }

    bool isEmpty()
    {
        return Front == NULL;
    }

    void ClrQueue()
    {
        while (Front != NULL)
        {
            NodeQueue *backup = Front;
            Front = Front->next;
            delete backup;
        }
        Rear = NULL;
    }
};


//   1.a.  Approach 1 (Recursive - DFS): Using recursion to explore subtrees.

int maxDepthDFS(Node *root)
{
    if (root == NULL)                       // empty tree
        return 0;

    int leftDepth  = maxDepthDFS(root->left);    // left side
    int rightDepth = maxDepthDFS(root->right);   // right side

    return 1 + (leftDepth > rightDepth ? leftDepth : rightDepth);
}

// 1.b. Approach 2 (Iterative - BFS): Using a Queue to traverse the tree level by level without recursion.
int maxDepthBFS(Node *root)
{
    if (root == NULL)
        return 0;

    Queue q;
    q.Enqueue(root);
    int depth = 0;

    while (!q.isEmpty())
    {
        Queue next;
        Node *n;

        while (q.Dequeue(&n))
        {
            if (n->left  != NULL) next.Enqueue(n->left);
            if (n->right != NULL) next.Enqueue(n->right);
        }

        depth++;

        while (next.Dequeue(&n))
            q.Enqueue(n);
    }
    return depth;
}


int main()
{

    Node *root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);

    cout << "DFS depth: " << maxDepthDFS(root) << endl;   // 3
    cout << "BFS depth: " << maxDepthBFS(root) << endl;   // 3
    return 0;
}
