# Namenski računarski sistemi – vežbe

Materijali sa vežbi iz predmeta **Namenski računarski sistemi** (13E044NSS, ETF Beograd): prezentacije, primeri i zadaci za razvojni sistem sa mikrokontrolerom **MSP430F5529**.

## Sadržaj

| Vežbe | Tema |
|---|---|
| [Vežbe 1 – Uvod u MSP430](Vezbe_01_Uvod_u_MSP430) | Organizacija nastave, arhitektura MSP430, memorija, CPU, reset, prekidi, UCS, WDT |
| [Vežbe 2 – Digitalni portovi i sedmosegmentni displej](Vezbe_02_Digitalni_portovi_i_sedmosegmentni_displej) | Razvojno okruženje, prevođenje, GPIO ulazi i izlazi, poliranje, prekidi, multipleksiranje displeja |
| [Vežbe 3 – Serijska komunikacija: UART, SPI i I2C](Vezbe_03_Serijska_komunikacija_UART_SPI_I2C) | UART okvir i brzina prenosa, poliranje i prekidi, paketski prenos, multiprocesorski mod, SPI, I2C |
| [Dokumentacija](Dokumentacija) | Šema razvojnog sistema, datasheet, User's Guide, tabela brzina za UART |

Svaki folder sa vežbama ima:

- `prezentacija/` – slajdovi sa vežbi (PDF),
- `zadaci/` – rešenja zadataka kao Code Composer Studio projekti (Vežbe 2 i 3).

Zadaci označeni sa *domaći* rade se samostalno, a rešenja su data radi provere.

## Struktura repozitorijuma

```
NamenskiRacunarskiSistemi/
├── Dokumentacija/
│   ├── Sema_razvojnog_sistema_MSP430F5529.pdf
│   ├── MSP430F5529_Datasheet.pdf
│   ├── MSP430x5xx_Family_User_Guide.pdf
│   └── UART_BaudRate_tabela.png
├── Vezbe_01_Uvod_u_MSP430/
│   └── prezentacija/
├── Vezbe_02_Digitalni_portovi_i_sedmosegmentni_displej/
│   ├── prezentacija/
│   └── zadaci/
│       ├── Zadatak_01_Treptanje_LED/
│       ├── ...
│       └── Zadatak_10_Multipleksiranje_displeja/
└── Vezbe_03_Serijska_komunikacija_UART_SPI_I2C/
    ├── prezentacija/
    └── zadaci/
        ├── Zadatak_01_UART_echo_poliranje/
        ├── Zadatak_02_UART_terminal_7seg/
        └── Zadatak_04_UART_paketi_prekid/
```

## Kako se otvaraju zadaci

Zadaci su projekti za **Code Composer Studio** (CCS), koji se besplatno preuzima sa [ti.com/tool/CCSTUDIO](https://www.ti.com/tool/CCSTUDIO).

1. Klonirati repozitorijum (ili preuzeti ZIP) u folder **bez razmaka i slova č, ć, š, ž, đ** u putanji, npr. `C:\nrs\`. Kompajler za MSP430 ume da se sruši na takvim putanjama.
2. U CCS-u: *File → Import → Code Composer Studio → CCS Projects*.
3. Kao *search-directory* izabrati folder `zadaci/` željenih vežbi – CCS pronalazi sve projekte iz tog foldera.
4. Izabrati projekat, *Build*, pa *Debug* za upis na pločicu.

Folderi `Debug/` se ne čuvaju u repozitorijumu – nastaju pri prvom prevođenju.

## Hardver

Razvojni sistem je zasnovan na mikrokontroleru **MSP430F5529** i ima dve LED diode, dva tastera, dvocifreni sedmosegmentni displej i USB–UART konvertor. Šema je u [`Dokumentacija/Sema_razvojnog_sistema_MSP430F5529.pdf`](Dokumentacija/Sema_razvojnog_sistema_MSP430F5529.pdf).

## Greške i predlozi

Greške i predloge: otvorite [Issue](../../issues) ili pišite na filip.r@etf.rs.
