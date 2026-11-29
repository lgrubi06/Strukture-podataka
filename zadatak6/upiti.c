#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "racuni.h"

int istiNaziv(const char* a, const char* b) {
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower(a[i]) != tolower(b[i]))
            return 0;
        i++;
    }
    return a[i] == b[i];
}

void ispisi(Racun* head) {
    Racun* r;
    Artikl* a;
    double ukupnoRacun;

    if (head == NULL) {
        printf("Nema racuna.\n");
        return;
    }

    r = head;
    while (r != NULL) {
        printf("\nRacun: %s\n", r->datum);
        ukupnoRacun = 0;
        a = r->artikli;
        while (a != NULL) {
            printf("  %-20s %6.2f x %7.2f\n", a->naziv, a->kolicina, a->cijena);
            ukupnoRacun += a->kolicina * a->cijena;
            a = a->next;
        }
        printf("  UKUPNO: %.2f\n", ukupnoRacun);
        r = r->next;
    }
}

void upit(Racun* head, const char* artikl, const char* od, const char* doo) {
    Racun* r;
    Artikl* a;
    double ukupno = 0, kolicina = 0;
    int nadjen = 0;

    r = head;
    while (r != NULL) {
        if (strcmp(r->datum, od) >= 0 && strcmp(r->datum, doo) <= 0) {
            a = r->artikli;
            while (a != NULL) {
                if (istiNaziv(a->naziv, artikl)) {
                    ukupno += a->kolicina * a->cijena;
                    kolicina += a->kolicina;
                    nadjen = 1;
                }
                a = a->next;
            }
        }
        r = r->next;
    }

    if (nadjen == 0)
        printf("Artikl '%s' nije kupljen u tom razdoblju.\n", artikl);
    else
        printf("%s: potroseno %.2f, kupljeno %.2f (%s do %s)\n",
            artikl, ukupno, kolicina, od, doo);
}

void ukupnoRazdoblje(Racun* head, const char* od, const char* doo) {
    Racun* r;
    Artikl* a;
    double ukupno = 0;
    int brojRacuna = 0;

    r = head;
    while (r != NULL) {
        if (strcmp(r->datum, od) >= 0 && strcmp(r->datum, doo) <= 0) {
            brojRacuna++;
            a = r->artikli;
            while (a != NULL) {
                ukupno += a->kolicina * a->cijena;
                a = a->next;
            }
        }
        r = r->next;
    }

    if (brojRacuna == 0)
        printf("Nema racuna u tom razdoblju.\n");
    else
        printf("Razdoblje %s do %s: %d racuna, ukupno potroseno %.2f\n",
            od, doo, brojRacuna, ukupno);
}