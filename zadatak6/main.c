#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "racuni.h"

int main(void) {
    Racun* head = NULL;

    head = ucitajSve(head, "racuni.txt");
    head = pokreniIzbornik(head);
    oslobodi(head);

    return 0;
}