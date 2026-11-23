#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main(void) {
    // Deklarace proměnných pro vstupní čísla a výsledky operací
    int cislo1, cislo2, sum, rozdil, soucin, podil;
    float prumer;

    // Načtení dvou celých čísel ze standardního vstupu
    if (scanf("%d %d", &cislo1, &cislo2) == 2) {

        // Kontrola, zda obě čísla leží v povoleném intervalu
        if (cislo1 < -10000 || cislo2 > 10000 ||
            cislo2 < -10000 || cislo1 > 10000) {
            printf("Vstup je mimo interval!\n");
            return 0;
        }

        // Výpočet základních aritmetických operací
        sum = cislo1 + cislo2;
        rozdil = cislo1 - cislo2;
        soucin = cislo1 * cislo2;

        // Výpočet průměru pomocí desetinného dělení
        prumer = (cislo1 + cislo2) / 2.0;

        // Výpis čísel v desítkové a šestnáctkové soustavě
        printf("Desitkova soustava: %d %d\n", cislo1, cislo2);
        printf("Sestnactkova soustava: %x %x\n", cislo1, cislo2);

        // Výpis výsledků aritmetických operací
        printf("Soucet: %d + %d = %d\n", cislo1, cislo2, sum);
        printf("Rozdil: %d - %d = %d\n", cislo1, cislo2, rozdil);
        printf("Soucin: %d * %d = %d\n", cislo1, cislo2, soucin);

        // Ošetření dělení nulou a výpočet celočíselného podílu
        if (cislo2 == 0) {
            printf("Nedefinovany vysledek!\n");
        }
        else {
            podil = cislo1 / cislo2;
            printf("Podil: %d / %d = %d\n", cislo1, cislo2, podil);
        }

        // Výpis průměru s přesností na jedno desetinné místo
        printf("Prumer: %.1f\n", prumer);
    }

    // Ukončení programu s návratovou hodnotou 0
    return 0;
}
