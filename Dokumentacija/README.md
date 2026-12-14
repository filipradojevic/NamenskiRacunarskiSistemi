# Dokumentacija

| Fajl | Opis |
|---|---|
| [`Sema_razvojnog_sistema_MSP430F5529.pdf`](Sema_razvojnog_sistema_MSP430F5529.pdf) | Električna šema razvojnog sistema koji se koristi na vežbama |
| [`MSP430F5529_Datasheet.pdf`](MSP430F5529_Datasheet.pdf) | Datasheet čipa: pinovi i njihove funkcije, električne karakteristike, port mapping |
| [`MSP430x5xx_Family_User_Guide.pdf`](MSP430x5xx_Family_User_Guide.pdf) | Opis svih periferija i registara (GPIO, UCS, WDT, USCI – UART/SPI/I2C, tajmeri, ADC) |
| [`UART_BaudRate_tabela.png`](UART_BaudRate_tabela.png) | Vrednosti `UCBRx`, `UCBRSx`, `UCBRFx` za uobičajene brzine prenosa |

**Gde šta tražiti:**

- *Koji pin ima koju funkciju* (npr. da li je P4.4 UCA1TXD) – **Datasheet**, tabela *Terminal Functions* i tabela *Default Mapping* za port P4.
- *Šta radi neki bit u registru* – **User's Guide**, poglavlje te periferije, odeljak sa opisom registara.
- *Podešavanje brzine prenosa za UART* – **User's Guide**, poglavlje *USCI – UART Mode*, odeljak *Typical Baud Rates and Errors*.

Najnovije verzije TI dokumenata:
[MSP430F5529 datasheet (SLAS590)](https://www.ti.com/lit/ds/symlink/msp430f5529.pdf) ·
[MSP430x5xx/x6xx Family User's Guide (SLAU208)](https://www.ti.com/lit/ug/slau208q/slau208q.pdf)
