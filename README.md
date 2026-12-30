# Matriz LED 8x8 con 74HC595 y Arduino: prueba de columnas y Plot() corregido

Sketch para Arduino Uno que ayuda a depurar una o varias matrices LED 8x8 manejadas con registros de desplazamiento 74HC595:

1. **Prueba de columnas:** enciende una columna a la vez y la imprime en el monitor serie (9600 baudios). Si una columna no enciende o se enciende otra, el fallo está en el cableado de ese 74HC595.
2. **Patrón de prueba multiplexado:** dibuja un marco y una diagonal con la función `Plot(col, row, isOn)` ya corregida.

![Conexión](conexion.svg)

## Materiales
- Arduino Uno
- 1 matriz LED 8x8 (o varias en cadena)
- 2 registros 74HC595 (uno de columnas por cada matriz + uno de filas)
- 8 resistencias de 220 Ω (una por columna)
- 8 transistores para las filas si la corriente lo requiere (por ejemplo BD139)
- Protoboard, cables y fuente de 5 V

## Conexión
| Señal | Pin Arduino | Pin 74HC595 |
|---|---|---|
| Reloj columnas | D2 | 11 (SH_CP) |
| Latch columnas | D3 | 12 (ST_CP) |
| Datos columnas | D4 | 14 (DS) |
| Reloj filas | D5 | 11 (SH_CP) |
| Latch filas | D6 | 12 (ST_CP) |
| Datos filas | D7 | 14 (DS) |

En cada 74HC595: pin 16 a 5 V, pin 8 a GND, pin 10 (MR) a 5 V y pin 13 (OE) a GND. Para encadenar matrices, el pin 9 (Q7') de un registro va al pin 14 del siguiente, compartiendo reloj y latch.

**GND común:** si la matriz tiene fuente propia, une su negativo con el GND del Arduino.

## Ajustes en el código
- `NUM_MATRICES`: cuántas matrices tienes en la cadena de columnas. El tamaño de `bitmap` se calcula solo a partir de este valor, así no puede quedar desalineado (por ejemplo `bitmap[8][7]` con 6 matrices).
- `COL_ACTIVA_ALTO` y `FILA_ACTIVA_ALTO`: cámbialos a `false` si tu matriz o tus transistores se activan con LOW. Revisa en la hoja de datos si las filas son ánodos o cátodos.

## Errores que corrige
- `Plot()` usaba variables globales `x` e `y` que valían siempre 0 en lugar de los parámetros `col` y `row`.
- El tamaño del `bitmap` no coincidía con el número de matrices.
- Al cambiar de fila se apagan todas antes de enviar las columnas nuevas, para evitar LED "fantasma".

## Tutorial completo
Explicación del circuito, del texto desplazable y de los errores típicos, en español:
https://miscosasdeelectronica.blogspot.com/2026/12/matriz-led-74hc595-arduino.html
