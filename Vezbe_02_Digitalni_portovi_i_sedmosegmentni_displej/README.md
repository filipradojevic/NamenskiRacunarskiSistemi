# Vežbe 2 – Digitalni portovi i sedmosegmentni displej

Prezentacija: [`prezentacija/NRS_Vezbe_02.pdf`](prezentacija/NRS_Vezbe_02.pdf)

## Teme

- Razvoj softvera za namenske sisteme: struktura programa, proces prevođenja, alati, asemblerski i C projekat
- Digitalni portovi: izlazi, ulazi, poliranje, prekidi
- Sedmosegmentni displej i multipleksiranje

## Zadaci

| Zadatak | Opis |
|---|---|
| [Zadatak 1 – Treptanje LED](zadaci/Zadatak_01_Treptanje_LED) | Treptanje diode LED1 sa periodom od ~200 ms |
| [Zadatak 2 – Treptanje dve LED (domaći)](zadaci/Zadatak_02_Treptanje_dve_LED_domaci) | LED1 sa periodom ~200 ms i LED2 sa periodom ~400 ms |
| [Zadatak 3 – Taster uključuje LED](zadaci/Zadatak_03_Taster_ukljucuje_LED) | Dok je pritisnut taster SW1, LED1 svetli |
| [Zadatak 4 – Taster menja LED (poliranje)](zadaci/Zadatak_04_Taster_menja_LED_poliranje) | Pritisak na SW1 menja stanje LED1; taster se proverava poliranjem |
| [Zadatak 5 – Taster menja LED (prekid)](zadaci/Zadatak_05_Taster_menja_LED_prekid) | Isto kao Zadatak 4, ali se pritisak detektuje u prekidnoj rutini porta |
| [Zadatak 6 – Dva tastera, dve LED (domaći)](zadaci/Zadatak_06_Dva_tastera_dve_LED_domaci) | SW1 menja LED1, SW2 menja LED2, preko prekida |
| [Zadatak 7 – Brojač na 7seg displeju](zadaci/Zadatak_07_Brojac_na_7seg_displeju) | Pritisak na SW1 povećava cifru 0–9 na displeju |
| [Zadatak 8 – Brojač sa treptanjem](zadaci/Zadatak_08_Brojac_7seg_treptanje) | Kao Zadatak 7, uz treptanje displeja sa periodom od 1 s |
| [Zadatak 9 – Izbor displeja](zadaci/Zadatak_09_Brojac_7seg_izbor_displeja) | SW1 povećava cifru, SW2 bira aktivni displej |
| [Zadatak 10 – Multipleksiranje displeja](zadaci/Zadatak_10_Multipleksiranje_displeja) | Istovremeni prikaz na oba displeja multipleksiranjem |

Zadaci 7–10 koriste biblioteku `ETF_5529_HAL` (`hal_7seg.c`, `hal_7seg.h`) za rad sa displejom.
