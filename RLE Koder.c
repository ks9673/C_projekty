#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main(void)
{
    // Právě načtený znak ze standardního vstupu.
    // Používáme int, protože getchar() může vrátit také EOF.
    int znak;

    // Písmeno aktuálně zpracovávané posloupnosti.
    char znak1 = 0;

    // Počet opakování písmene uloženého v znak1.
    int pocet = 0;

    // Celkový počet platných vstupních znaků.
    int vstupni_symboly = 0;

    // Počet znaků, které jsme vypsali v zakódované podobě.
    int pocet_zakodovanych = 0;

    // Poměr počtu zakódovaných a původních znaků.
    double kompresni_pomer;

    // Načítáme znaky jeden po druhém až do konce vstupu.
    while ((znak = getchar()) != EOF) {

        // Nový řádek označuje konec vstupního řetězce.
        if (znak == '\n') {
            break;
        }

        // Kontrolujeme, zda je znak velké písmeno A až Z.
        // Vykřičník obrací podmínku:
        // do této větve vstoupíme, pokud znak NENÍ platný.
        if (!(znak >= 'A' && znak <= 'Z')) {

            // Než skončíme s chybou, musíme vypsat
            // poslední dosud nedokončenou platnou posloupnost.

            // Při 3 až 255 opakováních vypíšeme písmeno a počet.
            // Například AAAA -> A4.
            if (pocet >= 3 && pocet <= 255) {
                pocet_zakodovanych += printf("%c%d", znak1, pocet);
            }

            // Jediné písmeno vypíšeme beze změny.
            if (pocet == 1) {
                pocet_zakodovanych += printf("%c", znak1);
            }
            // Dvě stejná písmena vypíšeme obě.
            else if (pocet == 2) {
                pocet_zakodovanych += printf("%c%c", znak1, znak1);
            }

            // Posloupnosti delší než 255 rozdělíme na části.
            while (pocet > 255) {

                // Odečteme jednu část o délce 255.
                pocet -= 255;

                // Vypíšeme zakódovanou část, například A255.
                pocet_zakodovanych += printf("%c255", znak1);

                // Vypíšeme také zbývající část posloupnosti.
                if (pocet == 1) {
                    pocet_zakodovanych += printf("%c", znak1);
                }
                else if (pocet == 2) {
                    pocet_zakodovanych += printf("%c%c", znak1, znak1);
                }
                else if (pocet >= 3 && pocet <= 255) {
                    pocet_zakodovanych += printf("%c%d", znak1, pocet);
                }
            }

            // Chybovou zprávu vypíšeme na stderr.
            fprintf(stderr, "Error: Neplatny symbol!\n");

            // Ukončíme program s návratovou hodnotou 100.
            return 100;
        }

        // Znak je platný, proto ho započítáme do vstupu.
        vstupni_symboly++;

        // Pokud ještě nemáme žádnou posloupnost,
        // uložíme první písmeno a nastavíme jeho počet na 1.
        if (znak1 == 0) {
            znak1 = znak;
            pocet = 1;
        }
        else {

            // Porovnáme nový znak s písmenem aktuální posloupnosti.
            if (znak1 == znak) {

                // Písmeno se opakuje, proto zvýšíme počítadlo.
                pocet++;
            }
            else {

                // Přišlo jiné písmeno.
                // Dosavadní posloupnost tím skončila
                // a musíme ji vypsat v zakódované podobě.

                // Tři až 255 opakování zakódujeme pomocí počtu.
                if (pocet >= 3 && pocet <= 255) {
                    pocet_zakodovanych += printf("%c%d", znak1, pocet);
                }
                // Jedno písmeno vypíšeme jednou.
                else if (pocet == 1) {
                    pocet_zakodovanych += printf("%c", znak1);
                }
                // Dvě písmena vypíšeme dvakrát.
                else if (pocet == 2) {
                    pocet_zakodovanych += printf("%c%c", znak1, znak1);
                }

                // Posloupnosti delší než 255 rozdělíme
                // na části dlouhé nejvýše 255 znaků.
                while (pocet > 255) {

                    pocet -= 255;

                    // Výpis části o délce 255.
                    pocet_zakodovanych += printf("%c255", znak1);

                    // Výpis zbývajících znaků.
                    if (pocet == 1) {
                        pocet_zakodovanych += printf("%c", znak1);
                    }
                    else if (pocet == 2) {
                        pocet_zakodovanych += printf("%c%c", znak1, znak1);
                    }
                    else if (pocet >= 3 && pocet <= 255) {
                        pocet_zakodovanych += printf("%c%d", znak1, pocet);
                    }
                }

                // Začínáme novou posloupnost.
                // Nový znak už máme načtený, takže počet je 1.
                pocet = 1;

                // Teprve teď nahradíme původní písmeno novým.
                znak1 = znak;
            }
        }
    }

    // Hlavní cyklus skončil.
    // Poslední posloupnost ještě nemusela být vypsána,
    // protože za ní už nepřišlo další odlišné písmeno.

    // Výpis poslední posloupnosti o délce 3 až 255.
    if (pocet >= 3 && pocet <= 255) {
        pocet_zakodovanych += printf("%c%d", znak1, pocet);
    }
    // Výpis jediného písmene.
    else if (pocet == 1) {
        pocet_zakodovanych += printf("%c", znak1);
    }
    // Výpis dvou stejných písmen.
    else if (pocet == 2) {
        pocet_zakodovanych += printf("%c%c", znak1, znak1);
    }

    // Pokud je poslední posloupnost delší než 255,
    // zpracujeme ji po částech.
    while (pocet > 255) {

        pocet -= 255;

        pocet_zakodovanych += printf("%c255", znak1);

        // Výpis zbývající části posloupnosti.
        if (pocet == 1) {
            pocet_zakodovanych += printf("%c", znak1);
        }
        else if (pocet == 2) {
            pocet_zakodovanych += printf("%c%c", znak1, znak1);
        }
        else if (pocet >= 3 && pocet <= 255) {
            pocet_zakodovanych += printf("%c%d", znak1, pocet);
        }
    }

    // Spočítáme kompresní poměr.
    // Přetypování na double zajistí desetinné dělení.
    if (vstupni_symboly != 0) {
        kompresni_pomer =
            (double)pocet_zakodovanych / vstupni_symboly;
    }
    else {
        // Při prázdném vstupu zabráníme dělení nulou.
        kompresni_pomer = 0.0;
    }

    // Statistiky vypisujeme na stderr, nikoli na stdout.
    // stdout obsahuje pouze zakódovaný řetězec.
    fprintf(stderr, "Pocet vstupnich symbolu: %d\n", vstupni_symboly);
    fprintf(stderr, "Pocet zakodovanych symbolu: %d\n", pocet_zakodovanych);
    fprintf(stderr, "Kompresni pomer: %.2f\n", kompresni_pomer);

    // Úspěšné ukončení programu.
    return 0;
}
