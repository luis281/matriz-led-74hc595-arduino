// Prueba de matriz LED 8x8 (una o varias en cadena) con 74HC595 y Arduino Uno
// Modo 1: enciende una columna a la vez (comprueba cableado de columnas).
// Modo 2: muestra un patrón de prueba multiplexando filas con la función Plot() corregida.
// Tutorial: https://miscosasdeelectronica.blogspot.com/2026/12/matriz-led-74hc595-arduino.html

const byte NUM_MATRICES = 1;          // número de matrices 8x8 encadenadas (columnas)
const byte NUM_COLS = NUM_MATRICES * 8;

// 74HC595 de columnas (el primero de la cadena)
const byte clockPin1 = 2;  // SH_CP (pin 11 del 74HC595)
const byte latchPin1 = 3;  // ST_CP (pin 12)
const byte dataPin1  = 4;  // DS    (pin 14)

// 74HC595 de filas
const byte clockPin2 = 5;
const byte latchPin2 = 6;
const byte dataPin2  = 7;

// Cambia a false si en tu matriz una columna se enciende con LOW (cátodo común en columnas)
const bool COL_ACTIVA_ALTO = true;
// Cambia a false si la fila se activa con LOW (p. ej. transistor PNP o fila por cátodo)
const bool FILA_ACTIVA_ALTO = true;

byte bitmap[8][NUM_MATRICES];         // 8 filas x 1 byte por matriz

void Plot(int col, int row, bool isOn) {
  if (col < 0 || col >= NUM_COLS || row < 0 || row > 7) return;
  int zone = col / 8;                 // en qué matriz está la columna
  byte colBit = 1 << (col % 8);       // usa el parámetro col, no una variable global
  if (isOn) bitmap[row][zone] |= colBit;
  else      bitmap[row][zone] &= ~colBit;   // y row en los dos lados
}

void enviarColumnas(const byte *bytes) {
  digitalWrite(latchPin1, LOW);
  // se envía primero el byte de la última matriz de la cadena
  for (int z = NUM_MATRICES - 1; z >= 0; z--) {
    byte b = COL_ACTIVA_ALTO ? bytes[z] : (byte)~bytes[z];
    shiftOut(dataPin1, clockPin1, MSBFIRST, b);
  }
  digitalWrite(latchPin1, HIGH);
}

void activarFila(int fila) {            // fila < 0 apaga todas
  byte b = (fila >= 0) ? (1 << fila) : 0;
  if (!FILA_ACTIVA_ALTO) b = ~b;
  digitalWrite(latchPin2, LOW);
  shiftOut(dataPin2, clockPin2, MSBFIRST, b);
  digitalWrite(latchPin2, HIGH);
}

void refrescar() {                      // un barrido completo de las 8 filas
  for (int f = 0; f < 8; f++) {
    activarFila(-1);                    // evita "fantasmas" al cambiar de fila
    enviarColumnas(bitmap[f]);
    activarFila(f);
    delayMicroseconds(1500);
  }
  activarFila(-1);
}

void pruebaColumnas() {
  byte cols[NUM_MATRICES];
  for (int c = 0; c < NUM_COLS; c++) {
    for (int z = 0; z < NUM_MATRICES; z++) cols[z] = 0;
    cols[c / 8] = 1 << (c % 8);
    enviarColumnas(cols);
    // todas las filas activas a la vez solo durante la prueba (poca corriente: 1 columna)
    digitalWrite(latchPin2, LOW);
    shiftOut(dataPin2, clockPin2, MSBFIRST, FILA_ACTIVA_ALTO ? 0xFF : 0x00);
    digitalWrite(latchPin2, HIGH);
    Serial.print("Columna ");
    Serial.println(c);
    delay(300);
  }
  activarFila(-1);
}

void setup() {
  Serial.begin(9600);
  pinMode(clockPin1, OUTPUT); pinMode(latchPin1, OUTPUT); pinMode(dataPin1, OUTPUT);
  pinMode(clockPin2, OUTPUT); pinMode(latchPin2, OUTPUT); pinMode(dataPin2, OUTPUT);
  activarFila(-1);

  pruebaColumnas();                     // modo 1

  // modo 2: marco y diagonal
  for (int c = 0; c < NUM_COLS; c++) { Plot(c, 0, true); Plot(c, 7, true); }
  for (int r = 0; r < 8; r++) { Plot(0, r, true); Plot(NUM_COLS - 1, r, true); Plot(r, r, true); }
}

void loop() {
  refrescar();
}
