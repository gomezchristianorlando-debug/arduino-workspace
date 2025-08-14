// Programa para Arduino Uno: Sensor ultrasónico con alarma y control por botón

// Definición de pines
const int PinTrig = 2;      // Pin Trigger del sensor ultrasónico
const int PinEcho = 3;      // Pin Echo del sensor ultrasónico
const int buzzerPin = 8;    // Pin para el buzzer
const int relePin = 9;      // Pin para el relé
const int ledPin = 7;       // Pin para el LED indicador
const int botonPin = 6;     // Pin para el botón de activación

const float VelSon = 34000.0; // Velocidad del sonido en cm/s
float distancia;              // Variable para almacenar la distancia medida
int escala;                   // Variable para la escala calculada

// Variables para el botón con debounce
bool alarmaActiva = false;        // Estado de la alarma (activada/desactivada)
bool botonAnterior = LOW;         // Estado anterior del botón
unsigned long ultimaLectura = 0;  // Última lectura del botón
const int debounce = 50;          // Tiempo de debounce en ms

// Variables para la alarma intermitente
bool buzzerEncendido = false;             // Estado del buzzer
unsigned long ultimoCambioBuzzer = 0;     // Último cambio de estado del buzzer
const unsigned long intervaloBuzzer = 500;// Intervalo de parpadeo del buzzer en ms

void setup() {
  Serial.begin(9600);                // Inicializa la comunicación serie
  pinMode(PinTrig, OUTPUT);          // Configura el pin Trigger como salida
  pinMode(PinEcho, INPUT);           // Configura el pin Echo como entrada
  pinMode(buzzerPin, OUTPUT);        // Configura el pin del buzzer como salida
  pinMode(relePin, OUTPUT);          // Configura el pin del relé como salida
  pinMode(ledPin, OUTPUT);           // Configura el pin del LED como salida
  pinMode(botonPin, INPUT_PULLUP);   // Configura el pin del botón como entrada con pull-up
}

void loop() {
  // Lectura del botón con debounce para activar/desactivar la alarma
  if (millis() - ultimaLectura > debounce) {
    bool botonActual = !digitalRead(botonPin); // Lectura invertida por INPUT_PULLUP
    if (botonActual && !botonAnterior) {       // Detecta flanco de subida
      alarmaActiva = !alarmaActiva;            // Cambia el estado de la alarma
    }
    botonAnterior = botonActual;
    ultimaLectura = millis();
  }

  // LED indicador del estado de la alarma
  digitalWrite(ledPin, alarmaActiva ? HIGH : LOW);

  // Medición de distancia con el sensor ultrasónico
  iniciarTrigger();
  unsigned long tiempo = pulseIn(PinEcho, HIGH); // Tiempo que tarda el pulso en regresar
  distancia = tiempo * 0.000001 * VelSon / 2.0;  // Calcula la distancia en cm

  // Escala de distancia entre 1 y 20
  float distanciaParaEscala = distancia;
  if (distanciaParaEscala < 10) distanciaParaEscala = 10;
  if (distanciaParaEscala > 80) distanciaParaEscala = 80;
  escala = map(distanciaParaEscala, 80, 10, 1, 20);

  // Muestra la distancia y la escala por el monitor serie
  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.print(" cm | Escala: ");
  Serial.println(escala);

  // Control del buzzer y el relé según la distancia y el estado de la alarma
  if (alarmaActiva && distancia > 80) { // Si la alarma está activa y la distancia es mayor a 80 cm
    // Buzzer intermitente
    if (millis() - ultimoCambioBuzzer >= intervaloBuzzer) {
      buzzerEncendido = !buzzerEncendido;
      digitalWrite(buzzerPin, buzzerEncendido ? HIGH : LOW);
      ultimoCambioBuzzer = millis();
    }
    digitalWrite(relePin, HIGH); // Relé encendido continuo
  } else {
    digitalWrite(buzzerPin, LOW);    // Apaga el buzzer
    digitalWrite(relePin, LOW);      // Apaga el relé
    buzzerEncendido = false;
    ultimoCambioBuzzer = millis();
  }

  delay(50); // Pequeña pausa para estabilidad
}

// Función para iniciar el pulso Trigger del sensor ultrasónico
void iniciarTrigger() {
  digitalWrite(PinTrig, LOW);
  delayMicroseconds(2);
  digitalWrite(PinTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(PinTrig, LOW);
}