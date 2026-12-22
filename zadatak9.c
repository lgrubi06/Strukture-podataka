#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Cvor {
    int vrijednost;
    struct Cvor* lijevo;
    struct Cvor* desno;
} Cvor;

Cvor* noviCvor(int vrijednost) {
    Cvor* c = (Cvor*)malloc(sizeof(Cvor));
    if (!c) {
        printf("Greska pri alokaciji memorije za cvor!\n");
        exit(1);
    }
    c->vrijednost = vrijednost;
    c->lijevo = NULL;
    c->desno = NULL;
    return c;
}


Cvor* insert(Cvor* korijen, int vrijednost, const char* putanja) {
    if (putanja[0] == '\0') {
        return noviCvor(vrijednost);
    }
    if (korijen == NULL) {
        korijen = noviCvor(0);
    }
    if (putanja[0] == 'L' || putanja[0] == 'l') {
        korijen->lijevo = insert(korijen->lijevo, vrijednost, putanja + 1);
    }
    else if (putanja[0] == 'R' || putanja[0] == 'r') {
        korijen->desno = insert(korijen->desno, vrijednost, putanja + 1);
    }
    return korijen;
}

Cvor* umetniBST(Cvor* korijen, int vrijednost) {
    if (korijen == NULL) {
        return noviCvor(vrijednost);
    }
    if (vrijednost < korijen->vrijednost) {
        korijen->lijevo = umetniBST(korijen->lijevo, vrijednost);
    }
    else {
        korijen->desno = umetniBST(korijen->desno, vrijednost);
    }
    return korijen;
}


int replace(Cvor* korijen) {
    if (korijen == NULL) return 0;

    int sumaLijevo = replace(korijen->lijevo);
    int sumaDesno = replace(korijen->desno);

    int staraVrijednost = korijen->vrijednost;
    korijen->vrijednost = sumaLijevo + sumaDesno;

    return staraVrijednost + korijen->vrijednost;
}

void ispisInorderUDatoteku(Cvor* korijen, FILE* f) {
    if (korijen == NULL) return;
    ispisInorderUDatoteku(korijen->lijevo, f);
    fprintf(f, "%d ", korijen->vrijednost);
    ispisInorderUDatoteku(korijen->desno, f);
}

Cvor* oslobodiStablo(Cvor* korijen) {
    if (korijen == NULL) return NULL;
    korijen->lijevo = oslobodiStablo(korijen->lijevo);
    korijen->desno = oslobodiStablo(korijen->desno);
    free(korijen);
    return NULL;
}

int main(void) {
    srand((unsigned int)time(NULL));

    
    Cvor* korijen = NULL;
    korijen = insert(korijen, 2, "");
    korijen = insert(korijen, 5, "L");
    korijen = insert(korijen, 1, "R");
    korijen = insert(korijen, 7, "LL");
    korijen = insert(korijen, 4, "LR");
    korijen = insert(korijen, 8, "LLL");
    korijen = insert(korijen, 2, "LRR");
    korijen = insert(korijen, 11, "LLLL");
    korijen = insert(korijen, 7, "LLLR");
    korijen = insert(korijen, 3, "LRRR");

    FILE* datoteka = fopen("rezultat.txt", "w");
    if (!datoteka) {
        printf("Greska pri otvaranju datoteke!\n");
        korijen = oslobodiStablo(korijen);
        return 1;
    }

    fprintf(datoteka, "a) Inorder (zadano stablo): ");
    ispisInorderUDatoteku(korijen, datoteka);
    fprintf(datoteka, "\n");

    
    replace(korijen);

    fprintf(datoteka, "b) Inorder (nakon replace): ");
    ispisInorderUDatoteku(korijen, datoteka);
    fprintf(datoteka, "\n\n");

    korijen = oslobodiStablo(korijen);

    
    const int n = 10;
    Cvor* slucajnoStablo = NULL;
    for (int i = 0; i < n; i++) {
        int r = 10 + rand() % 81;
        slucajnoStablo = umetniBST(slucajnoStablo, r);
    }

    fprintf(datoteka, "c) Inorder (slucajni brojevi, nakon a): ");
    ispisInorderUDatoteku(slucajnoStablo, datoteka);
    fprintf(datoteka, "\n");

    replace(slucajnoStablo);

    fprintf(datoteka, "c) Inorder (slucajni brojevi, nakon b): ");
    ispisInorderUDatoteku(slucajnoStablo, datoteka);
    fprintf(datoteka, "\n");

    fclose(datoteka);
    slucajnoStablo = oslobodiStablo(slucajnoStablo);

    printf("Rwzultati su u rezultat.txt.\n");
    return 0;
}
