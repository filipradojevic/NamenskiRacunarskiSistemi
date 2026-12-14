# Vežbe 3 – Serijska komunikacija: UART, SPI i I2C

Prezentacija: [`prezentacija/NRS_Vezbe_03.pdf`](prezentacija/NRS_Vezbe_03.pdf)

## Teme

- UART: način povezivanja, okvir (start, podaci, parnost, stop), ASCII
- Brzina prenosa: generator, low-frequency i oversampling režim, rešeni primeri
- Terminali na računaru (HTerm, PuTTY) i pronalaženje COM porta
- Poliranje i prekidi, paketski prenos
- Multiprocesorska komunikacija (idle line, adresni bit) i greške u prenosu
- SPI i I2C moduli na MSP430

## Zadaci

| Zadatak | Opis | Parametri |
|---|---|---|
| [Zadatak 1 – UART echo](zadaci/Zadatak_01_UART_echo_poliranje) | Primljeni znak se vraća uvećan za 1; prijem i slanje poliranjem | 4800 bps, 8N1 |
| [Zadatak 2 – UART terminal](zadaci/Zadatak_02_UART_terminal_7seg) | Primljena cifra se prikazuje na 7seg displeju; SW1 šalje cifru nazad; prijem i taster u prekidu | 9600 bps, 8N1 |
| Zadatak 3 – za samostalni rad | Cifre i znakovi `a`/`b` za izbor aktivnog displeja (rešenje nije dato) | 9600 bps, 8N1 |
| [Zadatak 4 – UART paketi](zadaci/Zadatak_04_UART_paketi_prekid) | Svaka 4 primljena znaka vraćaju se obrnutim redom; prijem u prekidu, slanje u glavnom programu | 38400 bps, 8N1 |

## Povezivanje sa računarom

Na računaru se koristi terminal (HTerm ili PuTTY) sa istim parametrima kao u programu. Pločica se u *Device Manager*-u vidi kao **MSP Application UART1 (COMx)** – taj port se bira u terminalu. Tabela vrednosti za brzinu prenosa je u [`../Dokumentacija/UART_BaudRate_tabela.png`](../Dokumentacija/UART_BaudRate_tabela.png).
