#include <stdlib.h>
#include <stdio.h>

typedef struct Node {
    int value;
    struct Node *left;
    struct Node *right;
} Node;

Node *bst_create(int value);
void  bst_insert(Node *root, int value);
int   bst_contains(Node *root, int value);  // 1 = gefunden, 0 = nicht
void  bst_print_inorder(Node *root);        // sortiert ausgeben
void  bst_free(Node *root);

int main() {
    Node *root = bst_create(5);
    bst_insert(root, 3);
    bst_insert(root, 7);
    bst_insert(root, 1);
    bst_insert(root, 4);

    bst_print_inorder(root);  // 1 3 4 5 7

    printf("%d\n", bst_contains(root, 4));  // 1
    printf("%d\n", bst_contains(root, 9));  // 0

    bst_free(root);
}

Node* createNode(int value) // Hilfsfunktion zum Kreiren neuer Nodes
{
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

Node* bst_create(int value)
{
    return createNode(value);
}

void bst_insert(Node *root, int value)
{
    if(root == NULL) return;

    Node* lastNode = root;

    while (lastNode != NULL)
    {
        if(lastNode->value == value)
        {
            printf("Node mit gleichem Wert gefunden \n");
            return;
        }

        if(lastNode->value > value)
        {
            if(lastNode->left == NULL){lastNode->left = createNode(value);break;}
            lastNode = lastNode->left;
        }
        else
        {
            if(lastNode->right == NULL){lastNode->right = createNode(value);break;}
            lastNode = lastNode->right;
        }
    }
}

int bst_contains(Node* root, int value)
{
    Node* node = root;
    
    while(node != NULL)
    {
        if(node->value == value)
        {
            return 1;
        }
        else if(node->value < value)
        {
            node = node->right;
        }
        else if(node->value > value)
        {
            node = node->left;
        }
    }

    return 0;
}

void bst_print_inorder(Node* root) 
{
    if(root == NULL) return;        
    bst_print_inorder(root->left);  
    printf("%d ", root->value);     
    bst_print_inorder(root->right); 
}

void bst_free(Node* root)
{
    if(root == NULL) return;
    bst_free(root->left);
    bst_free(root->right);
    free(root);
    root = NULL;
}