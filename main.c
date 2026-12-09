#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tomorit.h"
#define BUFFSIZE 16

int main(int argc,char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr,"Not enough arguments!\n");
        return 1;
    }
    else
    {
        FILE *fp = fopen(argv[1],"r");
        if (NULL == fp)
        {
            fprintf(stderr,"Can't open file\n");
            return 1;
        }
        else
        {
            int kapacitas = BUFFSIZE;
            int hossz = 0;
            char *foglal = malloc(kapacitas);
            if (NULL == foglal)
            {
                fprintf(stderr,"OOM\n");
                fclose(fp);
                return 1;
            }
            int c;
            while( EOF != (c=fgetc(fp)) )
            {
                if (hossz + 1 == kapacitas)
                {
                    kapacitas *= 2;
                    char *tmp = realloc(foglal,kapacitas);
                    if (NULL == tmp)
                    {
                        free(foglal);
                        fclose(fp);
                        return 1;
                    }
                    else
                    {
                        foglal = tmp;
                    }
                }
                foglal[hossz] = c;
                hossz++;
            }
            fclose(fp);

            if ( 0 == hossz)
            {
                fprintf(stderr,"Length is zero\n");
                free(foglal);
                return 1;
            }
            else
            {
                foglal[hossz] = '\0';
                char *tmp = realloc(foglal, hossz + 1);
                if (NULL != tmp)
                {
                    foglal = tmp;
                }
                TomoritettAdat* adat = tomorit(foglal);
                if (NULL == adat)
                {
                    free(foglal);
                    fprintf(stderr,"Couldn't compress file.\n");
                    return 1;
                }

                if (0 != mentes_archive(argv[1], adat))
                {
                    free(adat->blokkok);
                    free(adat);
                    free(foglal);
                    fprintf(stderr,"Couldn't save file.\n");
                    return 1;
                }

                char* arch_nev = malloc(strlen(argv[1]) + strlen(".archive") + 1);
                if (NULL == arch_nev)
                {
                    fprintf(stderr, "OOM\n");
                    free(adat->blokkok);
                    free(adat);
                    free(foglal);
                    return 1;
                }
                strcpy(arch_nev, argv[1]);
                strcat(arch_nev, ".archive");

                TomoritettAdat* betoltott = betolt_archive(arch_nev);

                if (NULL == betoltott)
                {
                    free(arch_nev);
                    free(adat->blokkok);
                    free(adat);
                    free(foglal);
                    return 1;
                }

                //printf("Sikeres betoltes! Blokkok: %d, Checksum: %u\n", betoltott->blokkok_szama, betoltott->checksum);

                char*kitomoritett = kitomorit(betoltott);
                if (NULL == kitomoritett)
                {
                    free(arch_nev);
                    free(betoltott->blokkok);
                    free(betoltott);
                    free(adat->blokkok);
                    free(adat);
                    free(foglal);
                    return 1;
                }
                //printf("%s\n",kitomoritett);

                if (0 == strcmp(foglal, kitomoritett))
                {
                    printf("Sikeres visszatömörítés!\n");
                    FILE *fp = fopen(arch_nev,"r");
                    if (NULL == fp)
                    {
                        free(arch_nev);
                        free(kitomoritett);
                        free(betoltott->blokkok);
                        free(betoltott);
                        free(adat->blokkok);
                        free(adat);
                        free(foglal);
                        fprintf(stderr,"Can't open file\n");
                        return 1;
                    }
                    else
                    {
                        fseek(fp,0,SEEK_END);
                        double tom_rata = (ftell(fp)/(double)hossz) * 100;
                        printf("Visszatömörítési ráta: %.2f%%\n",tom_rata);
                        fclose(fp);
                    }
                }
                else
                {
                    fprintf(stderr,"The 2 texts aren't matching.\n");
                }
                free(arch_nev);
                free(kitomoritett);
                free(betoltott->blokkok);
                free(betoltott);
                free(adat->blokkok);
                free(adat);
                free(foglal);
                return 0;
            }
        }
    }
}