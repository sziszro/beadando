#ifndef TOMORIT_H
#define TOMORIT_H

typedef struct RleBlokk {
    char karakter; // Az ismétlődő karakter
    int darabszam; // Hányszor ismétlődik egymás után
} RleBlokk;

typedef struct TomoritettAdat {
    int blokkok_szama; // A dinamikus tömb aktuális mérete
    unsigned int checksum; // Az adatintegritást védő ellenőrző összeg
    RleBlokk* blokkok; // Dinamikusan foglalt tömb a blokkoknak
} TomoritettAdat;

TomoritettAdat* tomorit(const char* nyers_szoveg);

unsigned int checksum(const TomoritettAdat * adat);

int mentes_archive(const char* fajlnev, const TomoritettAdat* adat);

TomoritettAdat* betolt_archive(const char* fajlnev);

char* kitomorit(const TomoritettAdat* adat);

#endif