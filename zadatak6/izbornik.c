#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "racuni.h"

static void unesi(const char* poruka, char* tekst, int velicina) {
    printf("%s", poruka);
    if (fgets(tekst, velicina, stdin) == NULL)
        tekst[0] = '\0';
    trim(tekst);
}

void upitOdKorisnika(Racun* head) {
    char artikl[MAXN], od[16], doo[16];

    unesi("Naziv artikla: ", artikl, sizeof(artikl));
    unesi("Od datuma (YYYY-MM-DD): ", od, sizeof(od));
    unesi("Do datuma (YYYY-MM-DD): ", doo, sizeof(doo));

    if (!ispravanDatum(od) || !ispravanDatum(doo)) {
        printf("Neispravan datum.\n");
        return;
    }
    if (strcmp(od, doo) > 0) {
        printf("Pocetni datum je poslije zavrsnog.\n");
        return;
    }
    upit(head, artikl, od, doo);
}

void ukupnoOdKorisnika(Racun* head) {
    char od[16], doo[16];

    unesi("Od datuma (YYYY-MM-DD): ", od, sizeof(od));
    unesi("Do datuma (YYYY-MM-DD): ", doo, sizeof(doo));

    if (!ispravanDatum(od) || !ispravanDatum(doo)) {
        printf("Neispravan datum.\n");
        return;
    }
    if (strcmp(od, doo) > 0) {
        printf("Pocetni datum je poslije zavrsnog.\n");
        return;
    }
    ukupnoRazdoblje(head, od, doo);
}

Racun* dodajRacunOdKorisnika(Racun* head) {
    char datum[16], naziv[MAXN], unos[MAXLINE];
    double kol, cij;
    Racun* r;

    unesi("Datum racuna (YYYY-MM-DD): ", datum, sizeof(datum));
    if (!ispravanDatum(datum)) {
        printf("Neispravan datum.\n");
        return head;
    }

    r = noviRacun(datum);
    if (r == NULL)
        return head;

    printf("Upisuj artikle (prazan naziv za kraj).\n");
    while (1) {
        unesi("Naziv artikla: ", naziv, sizeof(naziv));
        if (naziv[0] == '\0')
            break;

        unesi("Kolicina: ", unos, sizeof(unos));
        if (sscanf(unos, "%lf", &kol) != 1 || kol <= 0) {
            printf("Neispravna kolicina, artikl preskocen.\n");
            continue;
        }

        unesi("Cijena: ", unos, sizeof(unos));
        if (sscanf(unos, "%lf", &cij) != 1 || cij < 0) {
            printf("Neispravna cijena, artikl preskocen.\n");
            continue;
        }

        r->artikli = dodajArtikl(r->artikli, naziv, kol, cij);
    }

    if (r->artikli == NULL) {
        printf("Racun nema artikala, nije dodan.\n");
        oslobodi(r);
        return head;
    }

    printf("Racun dodan.\n");
    return dodajRacun(head, r);
}

Racun* pokreniIzbornik(Racun* head) {
    char unos[16];

    do {
        printf("\n--- IZBORNIK ---\n");
        printf("1) Ispis svih racuna\n");
        printf("2) Upit o artiklu\n");
        printf("3) Ukupna potrosnja u razdoblju\n");
        printf("4) Dodaj novi racun\n");
        printf("0) Izlaz\n");
        unesi("Izbor: ", unos, sizeof(unos));

        if (unos[0] == '1')
            ispisi(head);
        else if (unos[0] == '2')
            upitOdKorisnika(head);
        else if (unos[0] == '3')
            ukupnoOdKorisnika(head);
        else if (unos[0] == '4')
            head = dodajRacunOdKorisnika(head);
        else if (unos[0] != '0')
            printf("Nepoznata opcija.\n");
    } while (unos[0] != '0');

    return head;
}