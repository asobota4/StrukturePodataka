#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Item* IPosition;

typedef struct Item{
    char name[50];
    int amount;
    double price;
    IPosition next;
} Item;

typedef struct Bill* BPosition;

typedef struct Bill{
    char date[11];      //10 za YYYY-MM-DD a 1 za '\0'
    BPosition next;
    IPosition itemHead;
} Bill;

int readBillsFromFile(BPosition billHead, char* filename);

int readSingleBill(BPosition billHead, char* billFileName);

int insertBillSorted(BPosition billHead, BPosition newBill);

int insertItemSorted(IPosition itemHead, IPosition newItem);

int searchFor(BPosition billHead);

void freeAll(BPosition billHead);

int insertBillSorted(BPosition billHead, BPosition newBill){

    BPosition prev = billHead;
    BPosition q = billHead->next;

    while (q != NULL && strcmp(q->date, newBill->date) < 0){
        prev = q;
        q = q->next;
    }
    prev->next = newBill;
    newBill->next = q;

    return 0;
}

int insertItemSorted(IPosition itemHead, IPosition newItem){

    IPosition prev = itemHead;
    IPosition q = itemHead->next;

    while(q != NULL && strcmp(q->name, newItem->name) < 0){
        prev = q;
        q = q->next;
    }
    prev->next = newItem;
    newItem->next = q;

    return 0;
}

int readBillsFromFile(BPosition billHead, char* filename){

    FILE* file;
    file = fopen(filename, "r");
    if (file == NULL){
        return 1;
    }

    char billFile[100];
    while (fgets(billFile, sizeof(billFile), file) != NULL){
        billFile[strcspn(billFile, "\n")] = '\0';
        /*fgets cesto ostavi '\n' na kraju, ako ga ne maknemo program pokusa otvoriti
        datoteku "racun1.txt\n" a to nemamo. Pa koristimo f-ju strcspn(billFile, "\n")
        koja prolazi kroz cili billFile od poc. do kraja i vraca indeks prvog znaka koji se
        pojavi u stringu "\n", pa stavljamo '\0' da odreze da dobijemo samo "racun1.txt"*/

        if(billFile[0] == '\0'){
            continue;
        }

        readSingleBill(billHead, billFile);
    }

    fclose(file);

    return 0;
}

int readSingleBill(BPosition billHead, char* billFileName){
    FILE* file;
    file = fopen(billFileName, "r");
    if (file == NULL){
        return 1;
    }

    BPosition newBill;
    newBill = (BPosition)malloc(sizeof(Bill));
    if(newBill == NULL){
        fclose(file);
        return 1;
    }
    newBill->next = NULL; 

    //alokacija njegovog dummy cvora za listu artikala
    newBill->itemHead = (IPosition)malloc(sizeof(Item));
    if(newBill->itemHead == NULL){
        free(newBill);
        fclose(file);
        return 1;
    }
    newBill->itemHead->next = NULL;

    //pokusava procitat prvi red, ako je datoteka racuna "billFileName" prazna ili nema datum
    if(fgets(newBill->date, sizeof(newBill->date), file) == NULL){
        free(newBill->itemHead);
        free(newBill);
        fclose(file);
        return 1;
    }
    newBill->date[strcspn(newBill->date, "\n")] = '\0';

    //kad znamo datum, ubacujemo newBill u glavnu listu racuna na njegovo sortirano misto
    insertBillSorted(billHead, newBill);

    char line[256];
    //vrti se dok god ima redaka za procitat
    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\n")] = '\0';     //skida \n s kraja tog reda

        // Preskoci prazne retke ako postoje
        if (line[0] == '\0') {
            continue;
        }

        //imamo cist redak u line i iz njega izvlacimo 3 odvojena podatka
        char name[50];
        int amount = 0;
        double price = 0.0;

        //sscanf radi isto sto i scanf samo sto cita iz stringa 'line' a ne s tipkovnice
        if (sscanf(line, " %49[^,], %d, %lf", name, &amount, &price) == 3) {
            //%49[^,], znaci ucitaj do 49 znakova u name dok ne naides na zarez, a zatim preskace zarez (i razmake)
            IPosition newItem = (IPosition)malloc(sizeof(Item));
            if (newItem == NULL) {
                printf("Greska pri alokaciji memorije za artikl.\n");
                fclose(file);
                return 1;
            }

            strcpy(newItem->name, name);
            newItem->amount = amount;
            newItem->price = price;
            newItem->next = NULL;

            insertItemSorted(newBill->itemHead, newItem);
        }
    }

    fclose(file);

    return 0;
}

int searchFor(BPosition billHead){

    char targetName[50];
    char dateFrom[11];
    char dateTo[11];

    printf("Unesi naziv artikla: ");
    if(scanf(" %49[^\n]", targetName) != 1){
        printf("Greska pri unosu naziva artikla.\n");
        return 1;
    }

    printf("Unesi pocetni datum (YYYY-MM-DD): ");
    if(scanf("%10s", dateFrom) != 1){
        printf("Greska pri unosu pocetnog datuma.\n");
        return 1;
    }

    printf("UNesi zavrsni datum (YYYY-MM-DD): ");
    if(scanf("%10s", dateTo) != 1){
        printf("Greska pri unosu zavrsnog datuma.\n");
        return 1;
    }

    int totalAmount = 0;        //kolko smo uk. komada trazenog artikla prodali/kupili
    double totalRevenue = 0.0;  //uk. vrijednost (kolicina * cijena)

    BPosition currentBill = billHead->next;
    while (currentBill != NULL) {
        if (strcmp(currentBill->date, dateFrom) >= 0 &&
            strcmp(currentBill->date, dateTo) <= 0) {

            if (currentBill->itemHead != NULL) {
                IPosition currentItem = currentBill->itemHead->next;
                while (currentItem != NULL) {
                    if (strcmp(currentItem->name, targetName) == 0) {
                        totalAmount += currentItem->amount;
                        totalRevenue += currentItem->amount * currentItem->price;
                    }
                    currentItem = currentItem->next;
                }
            }
        }
        currentBill = currentBill->next;
    }

    printf("\nRezultat za artikl \"%s\" u razdoblju od %s do %s:\n",
           targetName, dateFrom, dateTo);
    printf("Ukupna kolicina: %d\n", totalAmount);
    printf("Ukupan iznos: %.2f\n", totalRevenue);

    return 0;
}

void freeAll(BPosition billHead) {
    if (billHead == NULL) {
        return;
    }

    BPosition currentBill = billHead->next;
    while (currentBill != NULL) {
        BPosition nextBill = currentBill->next;

        if (currentBill->itemHead != NULL) {
            IPosition currentItem = currentBill->itemHead->next;
            while (currentItem != NULL) {
                IPosition nextItem = currentItem->next;
                free(currentItem);
                currentItem = nextItem;
            }
            free(currentBill->itemHead);
        }

        free(currentBill);
        currentBill = nextBill;
    }

    billHead->next = NULL;
}

int main(){

    Bill billHead = {.date = "", .next = NULL, .itemHead = NULL};

    if (readBillsFromFile(&billHead, "racuni.txt") != 0) {
        printf("Doslo je do greske pri ucitavanju racuna.\n");
        freeAll(&billHead);
        return 1;
    }

    if (searchFor(&billHead) != 0) {
        printf("Doslo je do greske pri pretrazivanju.\n");
        freeAll(&billHead);
        return 1;
    }

    freeAll(&billHead);

    return 0;
}