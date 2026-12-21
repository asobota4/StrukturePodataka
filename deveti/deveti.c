#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct node* position;

typedef struct node {
    int value;
    position left;
    position right;
} node;

position createNode(int x){
    position newNode = (position) malloc (sizeof(node));
    if (newNode == NULL){
        printf("Dinamicka alokacija nije uspjela!");
        return NULL;
    }

    newNode->value = x;
    newNode->right = NULL;
    newNode->left = NULL;

    return newNode;
}

position insert(position root, int x){
    if(root == NULL){
        return createNode(x);
    }
        if (x >= root->value){
            root->left = insert(root->left, x);
        }
        else {
            root->right = insert(root->right, x);
        }

    return root;
}

int replace(position root){
    if (root == NULL){
        return 0;
    }
    int oldVal = root->value;
    root->value = replace(root->left) + replace(root->right);

    return oldVal + root->value;
}

void printInorder(position root) {
    if (root == NULL) {
        return;
    }

    printInorder(root->left);
    printf("%d ", root->value);
    printInorder(root->right);  //manji elementi
}

void printInorderToFile(position root, FILE* fp) {
    if (root == NULL) {
        return;
    }

    printInorderToFile(root->left, fp);
    fprintf(fp, "%d ", root->value);
    printInorderToFile(root->right, fp);
}

void freeTree(position root) {
    if (root == NULL) {
        return;
    }

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(void) {
    int values[] = { 2, 5, 7, 8, 11, 1, 4, 2, 3, 7 };
    int n = sizeof(values) / sizeof(values[0]);

    position root = NULL;
    for (int i = 0; i < n; i++) {
        root = insert(root, values[i]);
    }

    printf("Inorder nakon insert (zadani niz): ");
    printInorder(root);
    printf("\n");

    replace(root);

    printf("Inorder nakon replace (zadani niz): ");
    printInorder(root);
    printf("\n\n");

    freeTree(root);
    root = NULL;

    //Slucajni brojevi u rasponu <10, 90> (tj. 11..89) i upis u datoteku
    srand((unsigned int)time(NULL));
    int randCount = 10;

    FILE* fp = fopen("rezultat.txt", "w");
    if (fp == NULL) {
        printf("Greska pri otvaranju datoteke.\n");
        return 1;
    }

    printf("Generirani slucajni brojevi: ");
    for (int i = 0; i < randCount; i++) {
        int r = 11 + rand() % 79;
        printf("%d ", r);
        root = insert(root, r);
    }
    printf("\n");

    fprintf(fp, "Inorder nakon insert: ");
    printInorderToFile(root, fp);
    fprintf(fp, "\n");

    replace(root);

    fprintf(fp, "Inorder nakon replace: ");
    printInorderToFile(root, fp);
    fprintf(fp, "\n");

    fclose(fp);
    freeTree(root);

    return 0;
}