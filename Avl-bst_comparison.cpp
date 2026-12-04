#include <iostream>
#include <cstring>
using namespace std;

class Field
{
public:
    int id;
    char name[40];

    Field()
    {
        id = 0;
        strcpy(name, "");
    }

    Field(int fieldId, const char fieldName[])
    {
        id = fieldId;
        strcpy(name, fieldName);
    }

    void display()
    {
        cout << "Field ID: " << id
            << " | Name: " << name << endl;
    }
};

class FieldBST
{
private:
    class Node
    {
    public:
        Field data;
        Node* left;
        Node* right;

        Node(Field f)
        {
            data = f;
            left = NULL;
            right = NULL;
        }
    };

    Node* root;

    Node* insertNode(Node* node, Field f)
    {
        if (node == NULL)
            return new Node(f);

        if (f.id < node->data.id)
            node->left = insertNode(node->left, f);
        else if (f.id > node->data.id)
            node->right = insertNode(node->right, f);

        return node;
    }

    int heightNode(Node* node)
    {
        if (node == NULL)
            return 0;

        int leftHeight = heightNode(node->left);
        int rightHeight = heightNode(node->right);

        if (leftHeight > rightHeight)
            return leftHeight + 1;

        return rightHeight + 1;
    }

public:
    FieldBST()
    {
        root = NULL;
    }

    void insert(Field f)
    {
        root = insertNode(root, f);
    }

    Field* search(int id, int& comparisons)
    {
        Node* current = root;
        comparisons = 0;

        cout << "BST Path: ";

        while (current != NULL)
        {
            comparisons++;
            cout << current->data.id;

            if (id == current->data.id)
            {
                cout << " -> FOUND\n";
                return &current->data;
            }

            if (id < current->data.id)
            {
                cout << " -> L -> ";
                current = current->left;
            }
            else
            {
                cout << " -> R -> ";
                current = current->right;
            }
        }

        cout << "NULL -> NOT FOUND\n";
        return NULL;
    }

    int height()
    {
        return heightNode(root);
    }
};

class FieldAVL
{
private:
    class Node
    {
    public:
        Field data;
        Node* left;
        Node* right;
        int height;

        Node(Field f)
        {
            data = f;
            left = NULL;
            right = NULL;
            height = 1;
        }
    };

    Node* root;

    int nodeHeight(Node* node)
    {
        if (node == NULL)
            return 0;

        return node->height;
    }

    int maxValue(int a, int b)
    {
        if (a > b)
            return a;

        return b;
    }

    int balanceFactor(Node* node)
    {
        if (node == NULL)
            return 0;

        return nodeHeight(node->left) - nodeHeight(node->right);
    }

    Node* rightRotate(Node* y)
    {
        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        y->height = 1 + maxValue(nodeHeight(y->left), nodeHeight(y->right));
        x->height = 1 + maxValue(nodeHeight(x->left), nodeHeight(x->right));

        return x;
    }

    Node* leftRotate(Node* x)
    {
        Node* y = x->right;
        Node* temp = y->left;

        y->left = x;
        x->right = temp;

        x->height = 1 + maxValue(nodeHeight(x->left), nodeHeight(x->right));
        y->height = 1 + maxValue(nodeHeight(y->left), nodeHeight(y->right));

        return y;
    }

    Node* insertNode(Node* node, Field f)
    {
        if (node == NULL)
            return new Node(f);

        if (f.id < node->data.id)
            node->left = insertNode(node->left, f);
        else if (f.id > node->data.id)
            node->right = insertNode(node->right, f);
        else
            return node;

        node->height = 1 + maxValue(nodeHeight(node->left), nodeHeight(node->right));
        int bf = balanceFactor(node);

        if (bf > 1 && f.id < node->left->data.id)
        {
            cout << "LL Rotation at " << node->data.id << endl;
            return rightRotate(node);
        }

        if (bf < -1 && f.id > node->right->data.id)
        {
            cout << "RR Rotation at " << node->data.id << endl;
            return leftRotate(node);
        }

        if (bf > 1 && f.id > node->left->data.id)
        {
            cout << "LR Rotation at " << node->data.id << endl;
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (bf < -1 && f.id < node->right->data.id)
        {
            cout << "RL Rotation at " << node->data.id << endl;
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void inorder(Node* node)
    {
        if (node == NULL)
            return;

        inorder(node->left);
        node->data.display();
        inorder(node->right);
    }

public:
    FieldAVL()
    {
        root = NULL;
    }

    void insert(Field f)
    {
        root = insertNode(root, f);
    }

    Field* search(int id, int& comparisons)
    {
        Node* current = root;
        comparisons = 0;

        cout << "AVL Path: ";

        while (current != NULL)
        {
            comparisons++;
            cout << current->data.id;

            if (id == current->data.id)
            {
                cout << " -> FOUND\n";
                return &current->data;
            }

            if (id < current->data.id)
            {
                cout << " -> L -> ";
                current = current->left;
            }
            else
            {
                cout << " -> R -> ";
                current = current->right;
            }
        }

        cout << "NULL -> NOT FOUND\n";
        return NULL;
    }

    void display()
    {
        cout << "\nAVL Inorder:\n";
        inorder(root);
    }

    int height()
    {
        return nodeHeight(root);
    }
};

int main()
{
    FieldBST bst;
    FieldAVL avl;

    int ids[] =
    {
        101, 102, 103, 104, 105,
        106, 107, 108, 109, 110,
        111, 112, 113, 114, 115
    };

    for (int i = 0; i < 15; i++)
    {
        Field f(ids[i], "Field");
        bst.insert(f);
        avl.insert(f);
    }

    cout << "\n=================================\n";
    cout << " MEMBER 1 - DAY 2\n";
    cout << " AVL + BST VS AVL COMPARISON\n";
    cout << "=================================\n";

    cout << "BST Height: " << bst.height() << endl;
    cout << "AVL Height: " << avl.height() << endl;

    int id;
    cout << "\nEnter Field ID to search: ";
    cin >> id;

    int bstComparisons = 0;
    int avlComparisons = 0;

    bst.search(id, bstComparisons);
    avl.search(id, avlComparisons);

    cout << "\nBST Comparisons: " << bstComparisons << endl;
    cout << "AVL Comparisons: " << avlComparisons << endl;

    avl.display();

    return 0;
}
