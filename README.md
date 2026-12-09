RLE tömörítés
Elvárások

    Olvasható, átlátható forráskód!
    Kerüld a globális változók használatát!
    Több fájlba tagold a forrás kódodat!
    Figyelj a memóriaszivárgásra!
    Warning-ok nélkül leforduló forrás az alábbi kapcsolókkal: -W -Wall -Wextra -pedantic
    A program kommunikáljon a felhasználóval! Jelezze, ha rossz, vagy kevés bemenetet kapott!
    Zippelve tölstd fel a megoldásod!

A feladat célja
A feladat egy olyan parancssori C program elkészítése, amely képes tetszőleges hosszúságú szöveges fájlokat RLE (Run-Length Encoding) algoritmussal tömöríteni, az eredményt egy ellenőrző összeggel (checksum) védett szöveges archívumba menteni, onnan sértetlenül visszaolvasni, valamint statisztikát készíteni. A programnak fel kell ismernie, ha az archív fájlt kézzel módosították!
Kötelezően alkalmazandó adatszerkezetek
A programban az alábbi struktúrákat kell kötelezően használni. Fix méretű tömbök használata a teljes projektben tilos, minden adatbővítést dinamikusan kell kezelni!

typedef struct RleBlokk {
char karakter; // Az ismétlődő karakter
int darabszam; // Hányszor ismétlődik egymás után
} RleBlokk;
typedef struct TomoritettAdat {
int blokkok_szama; // A dinamikus tömb aktuális mérete
unsigned int checksum; // Az adatintegritást védő ellenőrző összeg
RleBlokk* blokkok; // Dinamikusan foglalt tömb a blokkoknak
} TomoritettAdat;

Részletes követelmények
1. részfeladat: Dinamikus fájlbeolvasás

    A program olvasson be egy szövegfájlt, melynek nevét parancssori argumentumként kapja.
    Mivel a fájl mérete előre nem ismert, a beolvasást egy dinamikusan növekvő pufferbe kell végezni. A kezdeti méret 16 bájt. Ha a puffer megtelik, a méretét meg kell duplázni.
    A beolvasás végén a memóriát pontosan akkora méretűre kell zsugorítani, amilyen hosszú a szöveg lett (a lezáró `\0`-t is beleértve).
    Hibatűrés: Ha a fájl nem létezik vagy üres, a program írjon ki hibaüzenetet, és memóriaszivárgás nélkül álljon le.

2. részfeladat: Tömörítés és dinamikus tömbkezelés

    Valósítsd meg a `TomoritettAdat* tomorit(const char* nyers_szoveg)` függvényt.
    A függvény hozza létre a `TomoritettAdat` struktúrát dinamikusan.
    A szöveg pásztázása közben a `blokkok` dinamikus tömböt elemenként (vagy blokkonként) kell bővíteni, ahogy új karaktercsoportot talál (pl. `AAAAABBB` esetén 2 blokk jön létre: `A:5` és `B:3`).
    Kezelni kell a speciális karaktereket is (pl. szóköz, sortörés `\n`) - a tömörítés veszteségmentes!

3. részfeladat: Adatintegritás (checksum) és fájlkezelés

    Checksum számítás: Készíts egy függvényt, amely végigmegy a `blokkok` tömbön szigorúan pointer-aritmetikával (indexelő `[]` zárójelek használata nélkül!). A függvény számoljon ki egy ellenőrző összeget a karakterek ASCII kódjából és darabszámaiból az alábbi matematikai algoritmus szerint:
        Az ellenőrző összeg kezdeti értéke fixen `0`.
        Minden egyes `RleBlokk` elem feldolgozásakor a következő műveletek futnak le a `cs` változón:
            `cs = cs * 31;` (a pozíciófüggőség biztosítására)
            `cs = cs + (unsigned int)p->karakter + (unsigned int)p->darabszam;`
            `cs = cs % 1000000007;` (a túlcsordulás ellen és a fix tartományért)
    Mentés (`<eredeti_fajlnev>.archive`): A fájl formátuma kötelezően szöveges legyen:
        Első sor (Fejléc): `HEADER: <blokkok_szama>;CS:<kiszámított_checksum>`
        További sorok: `<karakter_ascii_kodja>;<darabszam>` (A karaktereket ASCII kódként kell menteni, hogy a szóköz vagy sortörés ne rontsa el a szöveges fájl struktúráját).
    Betöltés és Validáció: Beolvasáskor a program számolja újra a checksumot a beolvasott blokkokból. Ha a kiszámított érték nem egyezik a fájl fejlécében lévővel, a program **jelezzen kritikus hibát (manuális módosítás észlelése), szabadítsa fel a memóriát és tagadja meg a kitömörítést!**


Checksum teszteléshez
Ha a bemeneti szöveg az `AAAAABBBCC` karakterlánc, a tömörítés után 3 blokk keletkezik (`A:5`, `B:3`, `C:2`).
A helyes matematikai algoritmus futása a következő részeredményeket adja:

    1. blokk ('A', 5): `cs = (0 * 31) + 65 + 5 = 70`; `70 % 1000000007 = 70`
    2. blokk ('B', 3): `cs = (70 * 31) + 66 + 3 = 2239`; `2239 % 1000000007 = 2239`
    3. blokk ('C', 2): `cs = (2239 * 31) + 67 + 2 = 69478`; `69478 % 1000000007 = 69478`

A helyesen generált `<eredeti_fajlnev>.archive` fájl első sorának pontosan így kell kinéznie: `HEADER: 3;CS:69478`
4. részfeladat: Kitömörítés pointer-aritmetikával

    Valósítsd meg a `char* kitomorit(const TomoritettAdat* adat)` függvényt.
    A függvény számolja ki a szükséges végleges string hosszát, foglalja le a memóriát.
    A karakterek kicsomagolásakor tilos az indexelés (`[]`) használata! A céltömböt szigorúan mutatók léptetésével (`*p++ = ...`) kell feltölteni.

5. részfeladat: Main és statisztika

    A program a parancssori argumentumként beolvasott fájlt
        olvassa be
        tömörítse
        írja ki fájlba
        olvassa vissza a tömörített állományt
        ellenőrizze az adatintegritást majd
        végezze el a kitömörítést
    Az így kitömörített tartalmat vesse össze a kiindulási állapottal - elvárás, hogy megegyezzenek!
    A program számítsa ki és írja ki a tömörítési rátát százalékban: `(Tömörített fájl mérete / Eredeti fájl mérete) * 100`.
    A program végén 0 bájt memóriaszivárgás maradhat. Minden lefoglalt struktúrát, belső tömböt és stringet fel kell szabadítani.
