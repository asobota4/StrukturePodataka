#include <stdio.h>
#include <stdlib.h>

typedef struct _node* position;

typedef struct _node {
    int value;
    position left;
    position right;
} Node;

typedef struct QueueNode* queuePosition;

typedef struct QueueNode {
    position treeNode;
    queuePosition next;
} QueueNode;

typedef struct Queue {
    queuePosition front;
    queuePosition rear;
} Queue;

position createNode(int x){

    position newNode = (position) malloc (sizeof(Node));
    if(newNode == NULL){
        printf("Pogreska prilikom dinamicke alokacije!\n");
        return NULL;
    }

    newNode->value = x;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

position insertNode(position root, int x){
    if (root == NULL){
        return createNode(x);
    }

    if (x < root->value){
        root->left = insertNode(root->left, x);
    }
    else if (x > root->value){
        root->right = insertNode(root->right, x);
    }

    return root;

}

void printInorder(position root){
    if (root == NULL){
        return;
    }
    printInorder(root->left);
    printf("%d ", root->value);
    printInorder(root->right);
}

void printPreorder(position root){
    if (root == NULL){
        return;
    }
    printf("%d ", root->value);
    printPreorder(root->left);
    printPreorder(root->right);
}

void printPostorder(position root){
    if (root == NULL){
        return;
    }
    printPostorder(root->left);
    printPostorder(root->right);
    printf("%d ", root->value);
}

void addToQueue (Queue* q, position node){
    queuePosition newNode = malloc(sizeof(QueueNode));  //ne triba cast (queuePosition) malloc već vraća void* koji se automatski pretvara u bilo koji pokazivački tip
    if (newNode == NULL) {
        printf("Pogreska prilikom dinamicke alokacije!\n");
        return;
    }

    newNode->treeNode = node;
    newNode->next = NULL;

    if(q->rear == NULL){
        q->front = newNode;
        q->rear = newNode;
        return;
    }

    q->rear->next = newNode;
    q->rear = newNode;
}

position removeFromQueue(Queue* q){
    if (q->front == NULL){
        return NULL;
    }
    queuePosition temp = q->front;
    position node = temp->treeNode;

    q->front = q->front->next;
    if (q->front == NULL){
        q->rear = NULL;
    }

    free(temp);

    return node;
}

void printLevelOrder(position root){
    if (root == NULL){
        return;
    }

    Queue q = { NULL, NULL};

    addToQueue(&q, root);
    while (q.front != NULL){
        position curr = removeFromQueue(&q);
        printf("%d ", curr->value);

        if (curr->left != NULL){
            addToQueue (&q, curr->left);
        }

        if (curr->right != NULL){
            addToQueue(&q, curr->right);
        }
    }

}

position findNode(position root, int target){
    if (root == NULL){
        return NULL;
    }

    if (root->value == target){
        return root;
    }

    if(target < root->value){
        return findNode(root->left, target);
    }

    return findNode(root->right, target);
}

position findMin(position root) {
    if (root == NULL) {
        return NULL;
    }

    while (root->left != NULL) {
        root = root->left;
    }

    return root;
}

position deleteNode(position root, int target) {
    if (root == NULL) {
        return NULL;
    }

    if (target < root->value) {
        root->left = deleteNode(root->left, target);
    } else if (target > root->value) {
        root->right = deleteNode(root->right, target);
    } else {
        // Pronašli smo čvor koji treba obrisati (root->value == target)

        // Slučaj 1: čvor nema djece ili ima samo desno dijete
        if (root->left == NULL) {
            position temp = root->right;
            free(root);
            return temp;
        }

        // Slučaj 2: čvor ima samo lijevo dijete
        if (root->right == NULL) {
            position temp = root->left;
            free(root);
            return temp;
        }

        // Slučaj 3: čvor ima oba djeteta
        // Uzimamo najmanji čvor iz desnog podstabla
        position minRight = findMin(root->right);
        root->value = minRight->value;
        root->right = deleteNode(root->right, minRight->value);
    }

    return root;
}

position freeTree(position root) {
    if (root == NULL) {
        return NULL;
    }

    root->left = freeTree(root->left);
    root->right = freeTree(root->right);
    free(root);

    return NULL;
}

int main(void) {
    position root = NULL;

    int values[] = { 50, 30, 70, 20, 40, 60, 80 };
    int n = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < n; i++) {
        root = insertNode(root, values[i]);
    }

    printf("Inorder:    ");
    printInorder(root);
    printf("\n");

    printf("Preorder:   ");
    printPreorder(root);
    printf("\n");

    printf("Postorder:  ");
    printPostorder(root);
    printf("\n");

    printf("Levelorder: ");
    printLevelOrder(root);
    printf("\n\n");

    // 3. Pretraga elementa
    int searchVal = 40;
    position found = findNode(root, searchVal);
    if (found != NULL) {
        printf("Pronadjen cvor: %d\n", found->value);
    } else {
        printf("Cvor %d nije pronadjen.\n", searchVal);
    }

    // 4. Brisanje cvorova (list, jedno dijete, dva djeteta)
    root = deleteNode(root, 20); // list
    root = deleteNode(root, 30); // jedno dijete (40)
    root = deleteNode(root, 50); // korijen s dva djeteta

    printf("\nNakon brisanja (20, 30, 50):\n");
    printf("Inorder:    ");
    printInorder(root);
    printf("\n");

    printf("Levelorder: ");
    printLevelOrder(root);
    printf("\n");

    root = freeTree(root);

    return 0;
}