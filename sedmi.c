#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct directory *dirPosition;
typedef struct directory {
    char *name;
    dirPosition next;
    dirPosition subdirPosition;
} directory;

typedef struct _stack *stackPos;
typedef struct _stack {
    dirPosition dirLevel;
    stackPos next;
} Stack;

int push(stackPos head, dirPosition dirLevel) {
    stackPos newNode = (stackPos)malloc(sizeof(Stack));
    if (newNode == NULL) {
        printf("Greska pri alokaciji memorije za stog.\n");
        return 1;
    }

    newNode->dirLevel = dirLevel;
    newNode->next = head->next;
    head->next = newNode;
    return 0;
}

dirPosition pop(stackPos head) {
    if (head->next == NULL) {
        return NULL;
    }

    stackPos temp = head->next;
    dirPosition poppedDir = temp->dirLevel;
    head->next = temp->next;
    free(temp);
    return poppedDir;
}

void freeStack(stackPos head) {
    while (head->next != NULL) {
        pop(head);
    }
    free(head);
}

// Alokacija novog direktorija 
dirPosition createDir(const char *name) {
    dirPosition newDir = (dirPosition)malloc(sizeof(directory));
    if (newDir == NULL) {
        printf("Greska pri alokaciji memorije za direktorij.\n");
        return NULL;
    }

    newDir->name = (char *)malloc(strlen(name) + 1);    //duljina stringa + 1 bajt za '\0'
    if (newDir->name == NULL) {
        printf("Greska pri alokaciji memorije za naziv direktorija.\n");
        free(newDir);
        return NULL;
    }

    strcpy(newDir->name, name);
    newDir->next = NULL;
    newDir->subdirPosition = NULL;
    return newDir;
}

// 1 - md: dodaje novi pod-direktorij u trenutni direktorij
int makeDir(dirPosition current, const char *name) {
    if (current == NULL || name[0] == '\0') {       //provjera ima li trenutnog dir ili je naziv prazan string
        return 1;
    }

    // Provjera postoji li vec pod-direktorij istog imena 
    dirPosition check = current->subdirPosition;
    while (check != NULL) {
        if (strcmp(check->name, name) == 0) {
            printf("Direktorij '%s' vec postoji.\n", name);
            return 1;
        }
        check = check->next;
    }

    dirPosition newDir = createDir(name);
    if (newDir == NULL) {
        return 1;
    }

    if (current->subdirPosition == NULL) {
        current->subdirPosition = newDir;
    } else {
        dirPosition temp = current->subdirPosition;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newDir;
    }

    return 0;
}

// 2 - cd dir: ulazi u pod-direktorij i sprema trenutni direktorij na stog
dirPosition changeDir(dirPosition current, stackPos stackHead, const char *name) {
    dirPosition sub = current->subdirPosition;
    while (sub != NULL) {
        if (strcmp(sub->name, name) == 0) {
            if (push(stackHead, current) != 0) {
                return current;
            }
            return sub;
        }
        sub = sub->next;
    }

    printf("Pod-direktorij '%s' nije pronaden.\n", name);
    return current;
}

// 3 - cd ..: vraca u prethodni direktorij skidanjem sa stoga
dirPosition goBack(dirPosition current, stackPos stackHead) {
    dirPosition prevDir = pop(stackHead);
    if (prevDir == NULL) {
        printf("Vec ste u root direktoriju.\n");
        return current;
    }
    return prevDir;
}

// 4 - dir: ispisuje hijerarhiju direktorija ispod trenutnog
void printDirHelper(dirPosition node, int depth) {
    while (node != NULL) {
        for (int i = 0; i < depth; i++) {
            printf("  ");
        }
        printf("|-- %s\n", node->name);

        if (node->subdirPosition != NULL) {
            printDirHelper(node->subdirPosition, depth + 1);
        }

        node = node->next;
    }
}

void printDir(dirPosition current) {
    printf("Sadrzaj direktorija '%s':\n", current->name);
    if (current->subdirPosition == NULL) {
        printf("  (prazno)\n");
        return;
    }
    printDirHelper(current->subdirPosition, 1);
}

// 5 - free: rekurzivno oslobada cijelo stablo direktorija
void freeTree(dirPosition node) {
    if (node == NULL) {
        return;
    }
    freeTree(node->subdirPosition);
    freeTree(node->next);
    free(node->name);
    free(node);
}

// Ciscenje ostatka linije sa stdin-a
void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int main(void) {
    dirPosition root = createDir("root");
    if (root == NULL) {
        return 1;
    }

    stackPos stackHead = (stackPos)malloc(sizeof(Stack));
    if (stackHead == NULL) {
        printf("Greska pri alokaciji memorije za glavu stoga.\n");
        freeTree(root);
        return 1;
    }
    stackHead->dirLevel = NULL;
    stackHead->next = NULL;

    dirPosition current = root;
    int choice = 0;
    char name[100];

    while (1) {
        printf("\nTrenutni direktorij: %s\n", current->name);
        printf("1 - md (stvori pod-direktorij)\n");
        printf("2 - cd dir (udi u pod-direktorij)\n");
        printf("3 - cd .. (vrati se u prethodni direktorij)\n");
        printf("4 - dir (ispisi sadrzaj)\n");
        printf("5 - izlaz\n");
        printf("Odabir: ");

        if (scanf("%d", &choice) != 1) {
            printf("Neispravan unos.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (choice == 1) {
            printf("Unesi naziv novog direktorija: ");
            if (fgets(name, sizeof(name), stdin) != NULL) {
                name[strcspn(name, "\r\n")] = '\0';
                makeDir(current, name);
            }
        } else if (choice == 2) {
            printf("Unesi naziv pod-direktorija: ");
            if (fgets(name, sizeof(name), stdin) != NULL) {
                name[strcspn(name, "\r\n")] = '\0';
                current = changeDir(current, stackHead, name);
            }
        } else if (choice == 3) {
            current = goBack(current, stackHead);
        } else if (choice == 4) {
            printDir(current);
        } else if (choice == 5) {
            printf("Izlaz i oslobadanje memorije...\n");
            break;
        } else {
            printf("Nepoznata opcija.\n");
        }
    }

    freeTree(root);
    freeStack(stackHead);
    return 0;
}