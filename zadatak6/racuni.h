#define MAXN 64
#define MAXLINE 256

typedef struct Artikl {
    char naziv[MAXN];
    double kolicina;
    double cijena;
    struct Artikl* next;
} Artikl;

typedef struct Racun {
    char datum[11];
    Artikl* artikli;
    struct Racun* next;
} Racun;

Artikl* dodajArtikl(Artikl* head, const char* naziv, double kol, double cij);
Racun* noviRacun(const char* datum);
Racun* dodajRacun(Racun* head, Racun* novi);
void oslobodi(Racun* head);

void ispisi(Racun* head);
void upit(Racun* head, const char* artikl, const char* od, const char* doo);
void ukupnoRazdoblje(Racun* head, const char* od, const char* doo);

void trim(char* s);
int ispravanDatum(const char* s);
Racun* ucitajSve(Racun* head, const char* popis);

Racun* pokreniIzbornik(Racun* head);