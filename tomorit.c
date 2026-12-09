#include "tomorit.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

TomoritettAdat* tomorit(const char* nyers_szoveg)
{
    TomoritettAdat* tadat = malloc(sizeof(TomoritettAdat));
    if (NULL == tadat)
    {
        fprintf(stderr,"OOM\n");
        return NULL;
    }
    tadat->blokkok_szama = 0; 
    tadat->checksum = 0; 
    tadat->blokkok = NULL;

    int i = 0;
    while('\0' != nyers_szoveg[i])
    {
        int dbszam = 1;
        char karakter = nyers_szoveg[i];
        i++;
        while (karakter == nyers_szoveg[i])
        {
            dbszam++;
            i++;
        }

        RleBlokk*tmp = realloc( tadat->blokkok,(tadat->blokkok_szama + 1) * sizeof(RleBlokk) );
        if (NULL == tmp)
        {
            free(tadat->blokkok);
            free(tadat);
            return NULL;
        }
        else
        {
            tadat->blokkok = tmp;
            tadat->blokkok[tadat->blokkok_szama].karakter = karakter;
            tadat->blokkok[tadat->blokkok_szama].darabszam = dbszam;
            tadat->blokkok_szama++;
        }
    }
    tadat->checksum = checksum(tadat);
    return tadat;
}

unsigned int checksum(const TomoritettAdat * adat)
{
    unsigned long long cs = 0;
    const RleBlokk* p = adat->blokkok;
    for (int i = 0; i < adat->blokkok_szama; i++)
    {
        cs *= 31;
        cs += (unsigned int)(unsigned char)p->karakter + (unsigned int)p->darabszam;
        cs = cs % 1000000007;
        p++;
    }
    return (unsigned int)cs;
}

int mentes_archive(const char* fajlnev, const TomoritettAdat* adat)
{
    size_t nev = strlen(fajlnev) + strlen(".archive") + 1;
    char *foglal = malloc(nev);
    if (NULL == foglal)
    {
        return 1;
    }
    else
    {
        strcpy(foglal,fajlnev);
        strcat(foglal,".archive");
        FILE *fp = fopen(foglal,"w");
        if (NULL == fp)
        {
            fprintf(stderr,"Can't open file!\n");
            free(foglal);
            return 1;
        }
        else
        {
            fprintf(fp,"HEADER: %d;CS:%u\n",adat->blokkok_szama, adat->checksum);
            for (int i = 0; i < adat->blokkok_szama; i++)
            {
                fprintf(fp,"%d;%d\n",(int)(unsigned char)adat->blokkok[i].karakter,adat->blokkok[i].darabszam);
            }
            fclose(fp); 
            free(foglal);
            return 0;
        }
    }
}
TomoritettAdat* betolt_archive(const char* fajlnev)
{
    FILE * fp = fopen(fajlnev,"r");
    if (NULL == fp)
    {
        fprintf(stderr,"Can't open file\n");
        return NULL;
    }
    else
    {
        int fejlec_blokkok_szama = 0;
        unsigned int fejlec_checksum = 0;
        int a = fscanf(fp, "HEADER: %d;CS:%u", &fejlec_blokkok_szama, &fejlec_checksum);
        if (2 != a || fejlec_blokkok_szama <= 0)
        {
            fclose(fp);
            return NULL;
        }
        TomoritettAdat* adat = malloc(sizeof(TomoritettAdat));
        if (NULL == adat)
        {
            fclose(fp);
            return NULL;
        }
        adat->blokkok_szama = fejlec_blokkok_szama;
        adat->blokkok = malloc(fejlec_blokkok_szama * sizeof(RleBlokk));

        if (NULL == adat->blokkok)
        {
            free(adat);
            fclose(fp);
            return NULL;
        }
        for ( int i = 0; i < fejlec_blokkok_szama; i++)
        {
            int temp_darab = 0;
            int temp_blokkok = 0;
            int b = fscanf(fp," %d;%d", &temp_blokkok ,&temp_darab);
            if ( 2 != b)
            {
                free(adat->blokkok);
                free(adat);
                fclose(fp);
                return NULL;
            }
            adat->blokkok[i].karakter = (char)temp_blokkok;
            adat->blokkok[i].darabszam = temp_darab;

        }
        fclose(fp);
        unsigned int ujra_checksum = checksum(adat);
        if (ujra_checksum != fejlec_checksum)
        {
            fprintf(stderr,"Critical fault\n");
            free(adat->blokkok);
            free(adat);
            return NULL;
        }
        else
        {
            adat->checksum = fejlec_checksum;
            return adat;
        }
    }
}

char* kitomorit(const TomoritettAdat* adat)
{
    int teljes_hossz = 0;
    const RleBlokk* b = adat->blokkok;
    for (int i = 0; i < adat->blokkok_szama; i++)
    {
        teljes_hossz += b->darabszam;
        b++;
    }
    char* eredmeny = malloc(teljes_hossz + 1);
    if (NULL == eredmeny)
    {
        return NULL;
    }
    char* p = eredmeny;
    b = adat->blokkok;
    for(int i = 0; i < adat->blokkok_szama; i++)
    {
        for(int j = 0; j < b->darabszam; j++)
        {
            *p++ = b->karakter;
        }
        b++;
    }
    *p = '\0';
    return eredmeny;
}