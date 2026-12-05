
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Direktorij {
    char naziv[50];

    struct Direktorij* prvoDijete;
    struct Direktorij* sljedeciBrat;
    struct Direktorij* roditelj;
} Direktorij;



Direktorij* kreirajDirektorij(char naziv[]) {

    Direktorij* novi = (Direktorij*)malloc(sizeof(Direktorij));

    if (novi == NULL) {
        printf("Greska pri alokaciji!\n");
        return NULL;
    }

    strcpy(novi->naziv, naziv);

    novi->prvoDijete = NULL;
    novi->sljedeciBrat = NULL;
    novi->roditelj = NULL;

    return novi;
}



int md(Direktorij* trenutni, char naziv[]) {

    Direktorij* pomocni = trenutni->prvoDijete;

    while (pomocni != NULL) {

        if (strcmp(pomocni->naziv, naziv) == 0) {
            printf("Direktorij vec postoji!\n");
            return 0;
        }

        pomocni = pomocni->sljedeciBrat;
    }

    Direktorij* novi = kreirajDirektorij(naziv);

    if (novi == NULL) {
        return 0;
    }

    novi->roditelj = trenutni;

    if (trenutni->prvoDijete == NULL) {
        trenutni->prvoDijete = novi;
    }
    else {

        pomocni = trenutni->prvoDijete;

        while (pomocni->sljedeciBrat != NULL) {
            pomocni = pomocni->sljedeciBrat;
        }

        pomocni->sljedeciBrat = novi;
    }

    return 1;
}



Direktorij* cd(Direktorij* trenutni, char naziv[]) {

    Direktorij* pomocni = trenutni->prvoDijete;

    while (pomocni != NULL) {

        if (strcmp(pomocni->naziv, naziv) == 0) {
            return pomocni;
        }

        pomocni = pomocni->sljedeciBrat;
    }

    printf("Direktorij ne postoji!\n");

    return trenutni;
}


Direktorij* cdNazad(Direktorij* trenutni) {

    if (trenutni->roditelj != NULL) {
        return trenutni->roditelj;
    }

    printf("Vec ste u ROOT direktoriju!\n");

    return trenutni;
}



int dir(Direktorij* trenutni) {

    Direktorij* pomocni = trenutni->prvoDijete;

    if (pomocni == NULL) {
        printf("Direktorij je prazan.\n");
        return 1;
    }

    while (pomocni != NULL) {

        printf("%s\n", pomocni->naziv);

        pomocni = pomocni->sljedeciBrat;
    }

    return 1;
}



int oslobodiStablo(Direktorij* trenutni) {

    if (trenutni == NULL) {
        return 1;
    }

    oslobodiStablo(trenutni->prvoDijete);
    oslobodiStablo(trenutni->sljedeciBrat);

    free(trenutni);

    return 1;
}



int main() {

    int izbor;
    char naziv[50];

    Direktorij* root = kreirajDirektorij("ROOT");

    if (root == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return 1;
    }

    Direktorij* trenutni = root;

    do {

        printf("\n--- DOS DIREKTORIJ ---\n");
        printf("Trenutni direktorij: %s\n", trenutni->naziv);

        printf("1 - md\n");
        printf("2 - cd\n");
        printf("3 - cd..\n");
        printf("4 - dir\n");
        printf("5 - exit\n");

        printf("Odabir: ");
        scanf("%d", &izbor);

        switch (izbor) {

        case 1:
            printf("Naziv novog direktorija: ");
            scanf("%49s", naziv);

            if (md(trenutni, naziv) == 1) {
                printf("Direktorij je kreiran.\n");
            }

            break;

        case 2:
            printf("Naziv direktorija: ");
            scanf("%49s", naziv);

            trenutni = cd(trenutni, naziv);
            break;

        case 3:
            trenutni = cdNazad(trenutni);
            break;

        case 4:
            dir(trenutni);
            break;

        case 5:
            printf("Izlaz iz programa.\n");
            break;

        default:
            printf("Pogresan odabir!\n");
        }

    } while (izbor != 5);

    oslobodiStablo(root);

    return 0;
}
