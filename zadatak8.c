#include <stdio.h>
#include <stdlib.h>

typedef struct Cvor {
    int vrijednost;
    struct Cvor* lijevo;
    struct Cvor* desno;
} Cvor;

typedef struct RedCvor {
    Cvor* stabloCvor;
    struct RedCvor* sljedeci;
} RedCvor;

typedef struct {
    RedCvor* pocetak;
    RedCvor* kraj;
} Red;

Red* stvoriRed(void) {
    Red* r = (Red*)malloc(sizeof(Red));
    if (!r) {
        printf("Greska pri alokaciji memorije za red!\n");
        exit(1);
    }
    r->pocetak = NULL;
    r->kraj = NULL;
    return r;
}

int jeRedPrazan(Red* r) {
    return r->pocetak == NULL;
}

int ubaciURed(Red* r, Cvor* sc) {
    RedCvor* novi = (RedCvor*)malloc(sizeof(RedCvor));
    if (!novi) {
        printf("Greska pri alokaciji memorije za element reda!\n");
        return 0;
    }
    novi->stabloCvor = sc;
    novi->sljedeci = NULL;

    if (r->kraj == NULL) {
        r->pocetak = novi;
        r->kraj = novi;
    }
    else {
        r->kraj->sljedeci = novi;
        r->kraj = novi;
    }
    return 1;
}

Cvor* izvadiIzReda(Red* r) {
    if (jeRedPrazan(r)) return NULL;

    RedCvor* temp = r->pocetak;
    Cvor* sc = temp->stabloCvor;
    r->pocetak = r->pocetak->sljedeci;

    if (r->pocetak == NULL) {
        r->kraj = NULL;
    }

    free(temp);
    return sc;
}

Red* oslobodiRed(Red* r) {
    if (r == NULL) return NULL;
    while (!jeRedPrazan(r)) {
        izvadiIzReda(r);
    }
    free(r);
    return NULL;
}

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

Cvor* umetni(Cvor* korijen, int vrijednost) {
    if (korijen == NULL) {
        return noviCvor(vrijednost);
    }

    if (vrijednost < korijen->vrijednost) {
        korijen->lijevo = umetni(korijen->lijevo, vrijednost);
    }
    else if (vrijednost > korijen->vrijednost) {
        korijen->desno = umetni(korijen->desno, vrijednost);
    }
    else {
        printf("Element %d vec postoji u stablu (preskacem duplikat).\n", vrijednost);
    }

    return korijen;
}


int ispisInorder(Cvor* korijen) {
    if (korijen == NULL) return 0;
    int l = ispisInorder(korijen->lijevo);
    printf("%d ", korijen->vrijednost);
    int d = ispisInorder(korijen->desno);
    return l + d + 1;
}


int ispisPreorder(Cvor* korijen) {
    if (korijen == NULL) return 0;
    printf("%d ", korijen->vrijednost);
    int l = ispisPreorder(korijen->lijevo);
    int d = ispisPreorder(korijen->desno);
    return l + d + 1;
}


int ispisPostorder(Cvor* korijen) {
    if (korijen == NULL) return 0;
    int l = ispisPostorder(korijen->lijevo);
    int d = ispisPostorder(korijen->desno);
    printf("%d ", korijen->vrijednost);
    return l + d + 1;
}


int ispisLevelOrder(Cvor* korijen) {
    if (korijen == NULL) {
        printf("(prazno stablo)");
        return 0;
    }

    int brojac = 0;
    Red* r = stvoriRed();
    ubaciURed(r, korijen);

    while (!jeRedPrazan(r)) {
        Cvor* trenutni = izvadiIzReda(r);
        printf("%d ", trenutni->vrijednost);
        brojac++;

        if (trenutni->lijevo != NULL) {
            ubaciURed(r, trenutni->lijevo);
        }
        if (trenutni->desno != NULL) {
            ubaciURed(r, trenutni->desno);
        }
    }

    r = oslobodiRed(r);
    return brojac;
}

Cvor* pronadji(Cvor* korijen, int vrijednost) {
    if (korijen == NULL || korijen->vrijednost == vrijednost) {
        return korijen;
    }
    if (vrijednost < korijen->vrijednost) {
        return pronadji(korijen->lijevo, vrijednost);
    }
    return pronadji(korijen->desno, vrijednost);
}

Cvor* pronadjiMin(Cvor* korijen) {
    Cvor* trenutni = korijen;
    while (trenutni != NULL && trenutni->lijevo != NULL) {
        trenutni = trenutni->lijevo;
    }
    return trenutni;
}

Cvor* obrisi(Cvor* korijen, int vrijednost, int* obrisano) {
    if (korijen == NULL) {
        return NULL;
    }

    if (vrijednost < korijen->vrijednost) {
        korijen->lijevo = obrisi(korijen->lijevo, vrijednost, obrisano);
    }
    else if (vrijednost > korijen->vrijednost) {
        korijen->desno = obrisi(korijen->desno, vrijednost, obrisano);
    }
    else {
        *obrisano = 1;

        if (korijen->lijevo == NULL) {
            Cvor* temp = korijen->desno;
            free(korijen);
            return temp;
        }
        if (korijen->desno == NULL) {
            Cvor* temp = korijen->lijevo;
            free(korijen);
            return temp;
        }

        Cvor* nasljednik = pronadjiMin(korijen->desno);
        korijen->vrijednost = nasljednik->vrijednost;
        int dummy = 0;
        korijen->desno = obrisi(korijen->desno, nasljednik->vrijednost, &dummy);
    }

    return korijen;
}

Cvor* oslobodiStablo(Cvor* korijen) {
    if (korijen == NULL) return NULL;
    korijen->lijevo = oslobodiStablo(korijen->lijevo);
    korijen->desno = oslobodiStablo(korijen->desno);
    free(korijen);
    return NULL;
}

int ispisiMeni(void) {
    printf("\n--- BINARNO STABLO PRETRAZIVANJA (BST) ---\n");
    printf("1. Unesi novi element\n");
    printf("2. Ispisi stablo (inorder, preorder, postorder, level order)\n");
    printf("3. Pronadji element\n");
    printf("4. Obrisi element\n");
    printf("0. Oslobodi memoriju i izadji\n");
    printf("Odabir: ");
    return 1;
}

int main(void) {
    Cvor* korijen = NULL;
    int izbor, x;

    do {
        ispisiMeni();
        if (scanf("%d", &izbor) != 1) {
            printf("Neispravan unos!\n");
            break;
        }

        switch (izbor) {
        case 1:
            printf("Unesite broj za umetanje: ");
            if (scanf("%d", &x) == 1) {
                korijen = umetni(korijen, x);
                printf("Element %d obradjen.\n", x);
            }
            break;

        case 2:
            if (korijen == NULL) {
                printf("Stablo je prazno. Prvo unesi elemente (opcija 1).\n");
            }
            else {
                printf("Inorder:     ");
                ispisInorder(korijen);
                printf("\nPreorder:    ");
                ispisPreorder(korijen);
                printf("\nPostorder:   ");
                ispisPostorder(korijen);
                printf("\nLevel order: ");
                ispisLevelOrder(korijen);
                printf("\n");
            }
            break;

        case 3:
            printf("Unesite broj koji trazite: ");
            if (scanf("%d", &x) == 1) {
                if (pronadji(korijen, x) != NULL) {
                    printf("Element %d JE pronadjen u stablu.\n", x);
                }
                else {
                    printf("Element %d NIJE pronadjen u stablu.\n", x);
                }
            }
            break;

        case 4:
            printf("Unesite broj koji zelite obrisati: ");
            if (scanf("%d", &x) == 1) {
                int obrisano = 0;
                korijen = obrisi(korijen, x, &obrisano);
                if (obrisano) {
                    printf("Element %d je obrisan.\n", x);
                }
                else {
                    printf("Element %d nije pronadjen pa nije obrisan.\n", x);
                }
            }
            break;

        case 0:
            korijen = oslobodiStablo(korijen);
            printf("Memorija je oslobodjena. Dovidjenja!\n");
            break;

        default:
            printf("Nepostojeca opcija, pokusaj ponovno.\n");
        }
    } while (izbor != 0);

    return 0;
}