#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "racuni.h"

Artikl *dodajArtikl(Artikl *head, const char *naziv, double kol, double cij) {
    Artikl *novi, *tren, *prethodni;


    tren = head;
    while (tren != NULL) {
        if (strcmp(tren->naziv, naziv) == 0) {
            tren->kolicina += kol;
            return head;
        }
        tren = tren->next;
    }

    novi = malloc(sizeof(Artikl));
    if (novi == NULL) {
        printf("Greska pri alokaciji memorije.\n");
        return head;
    }
    strncpy(novi->naziv, naziv, MAXN - 1);
    novi->naziv[MAXN - 1] = '\0';
    novi->kolicina = kol;
    novi->cijena = cij;
    novi->next = NULL;


    if (head == NULL || strcmp(naziv, head->naziv) < 0) {
        novi->next = head;
        return novi;
    }


    prethodni = head;
    while (prethodni->next != NULL && strcmp(prethodni->next->naziv, naziv) < 0)
        prethodni = prethodni->next;

    novi->next = prethodni->next;
    prethodni->next = novi;
    return head;
}

Racun *noviRacun(const char *datum) {
    Racun *r = malloc(sizeof(Racun));
    if (r == NULL) {
        printf("Greska pri alokaciji memorije.\n");
        return NULL;
    }
    strcpy(r->datum, datum);
    r->artikli = NULL;
    r->next = NULL;
    return r;
}
Racun *dodajRacun(Racun *head, Racun *novi) {
    Racun *prethodni;

    novi->next = NULL;

    if (head == NULL || strcmp(novi->datum, head->datum) < 0) {
        novi->next = head;
        return novi;
    }

    prethodni = head;
    while (prethodni->next != NULL && strcmp(prethodni->next->datum, novi->datum) <= 0)
        prethodni = prethodni->next;

    novi->next = prethodni->next;
    prethodni->next = novi;
    return head;
}

void oslobodi(Racun *head) {
    Racun *r;
    Artikl *a, *t;

    while (head != NULL) {
        r = head;
        head = head->next;

        a = r->artikli;
        while (a != NULL) {
            t = a;
            a = a->next;
            free(t);
        }
        free(r);
    }
}