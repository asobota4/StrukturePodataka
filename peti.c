#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct Stack* Position;

typedef struct Stack{
    int broj;
    Position next;
} stack;

int insertAfter(Position p, Position newEl){
    newEl->next = p->next;
    p->next = newEl;
    return 0;
}

int Push(Position p, int num){
    stack* newEl;
    newEl = (stack*)malloc(sizeof(stack));
    if(newEl == NULL){
        printf("Pogreska pri dinamickoj alokaciji!\n");
        return 1;
    }

    newEl->broj = num;
    insertAfter(p, newEl);


    return 0;
}

int Pop(Position p){

    if(p->next == NULL){
        printf("stog je prazan!\n");
        return 0;
    }

    Position q = p->next;

    int broj = q->broj;
    p->next = q->next;
    free(q);


    return broj;
}

int readFromFile(Position p, char* buffer){
    FILE* file;
    file = fopen("postfiks.txt", "r");
    if (file == NULL){
        printf("Greska pri otvaranju datoteke!\n");
        return 0;
    }

    if (fgets(buffer, 100, file) == NULL) { 
        printf("Greska pri citanju datoteke!\n");
        fclose(file);
        return 1;
    } 
    fclose(file);

    int i = 0;
    while(buffer[i] != '\0'){

        if(buffer[i] != ' '){

            if(buffer[i] >= '0' && buffer[i] <= '9'){
                int broj = buffer[i] - '0';
                Push(p, broj);
            }

            else{
                int a = Pop(p);
                int b = Pop(p);
                int rezultat;
            
                if(buffer[i] == '+'){
                   rezultat = a+b;
                }

                else if(buffer[i] == '-'){
                    rezultat = b-a;
                }

                else if(buffer[i] == '*'){
                    rezultat = a*b;
                }

                else if(buffer[i] == '/'){
                    rezultat = b/a;
                }

                Push(p, rezultat);
            }

        }

        i++;
    }

    if (p->next == NULL){
        printf("Greska u izrazu\n");
        return 1;
    }

    int rezultat = Pop(p);
    printf("Rezultat je: %d\n", rezultat);

    return 0;
}

int freeStack(Position p)
{
    Position q;

    while (p->next != NULL) {
        q = p->next;
        p->next = q->next;
        free(q);
    }

    return 0;
}


int main() {
    stack head = {.broj = 0, .next = NULL};

    Position p = &head;


    char buffer[100];
    readFromFile(p, buffer);

    freeStack(p);

    return 0;
}