#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "racuni.h"

void trim(char *s) {
    int n = strlen(s);

    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r' || s[n - 1] == ' ')) {
        s[n - 1] = '\0';
        n--;
    }
}

int ispravanDatum(const char *s) {
    int g, m, d;
    int dani[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (strlen(s) != 10 || s[4] != '-' || s[7] != '-')
        return 0;

    g = (s[0] - '0') * 1000 + (s[1] - '0') * 100 + (s[2] - '0') * 10 + (s[3] - '0');
    m = (s[5] - '0') * 10 + (s[6] - '0');
    d = (s[8] - '0') * 10 + (s[9] - '0');

    if (m < 1 || m > 12 || d < 1)
        return 0;

   
    return d <= dani[m - 1];
}

Racun *ucitajRacun(Racun *head, const char *imeDat) {
    FILE *f;
    Racun *r;
    char red[MAXLINE], naziv[MAXN];
    double kol, cij;
    int brRed = 1;

    f = fopen(imeDat, "r");
    if (f == NULL) {
        printf("Upozorenje: ne mogu otvoriti '%s'.\n", imeDat);
        return head;
    }

    if (fgets(red, sizeof(red), f) == NULL) {
        fclose(f);
        return head;
    }
    trim(red);
    if (!ispravanDatum(red)) {
        printf("Upozorenje: los datum u '%s' (%s).\n", imeDat, red);
        fclose(f);
        return head;
    }

    r = noviRacun(red);
    if (r == NULL) {
        fclose(f);
        return head;
    }

    while (fgets(red, sizeof(red), f) != NULL) {
        brRed++;
        trim(red);
        if (red[0] == '\0')
            continue;

        if (sscanf(red, " %63[^,], %lf, %lf", naziv, &kol, &cij) != 3
            || kol <= 0 || cij < 0) {
            printf("Upozorenje: preskacem red %d u '%s'.\n", brRed, imeDat);
            continue;
        }
        r->artikli = dodajArtikl(r->artikli, naziv, kol, cij);
    }

    fclose(f);
    return dodajRacun(head, r);
}

Racun *ucitajSve(Racun *head, const char *popis) {
    FILE *f;
    char ime[MAXLINE];

    f = fopen(popis, "r");
    if (f == NULL) {
        printf("Ne mogu otvoriti '%s'.\n", popis);
        return head;
    }

    while (fgets(ime, sizeof(ime), f) != NULL) {
        trim(ime);
        if (ime[0] != '\0')
            head = ucitajRacun(head, ime);
    }

    fclose(f);
    return head;
}