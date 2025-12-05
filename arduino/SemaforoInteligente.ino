// --- PINES SEMÁFORO 1 (Principal - Prioridad Ambulancia) ---
const int S1_VERDE = 8;
const int S1_AMAR = 9;
const int S1_ROJO = 10;

// --- PINES SEMÁFORO 2 (Secundario) ---
const int S2_VERDE = 13;
const int S2_AMAR = 12;
const int S2_ROJO = 11;

// --- TIEMPOS (Milisegundos) ---
const unsigned long T_VERDE_SOLIDO = 10000; // 17 segundos fijo
const unsigned long T_PARPADEO = 3000;      // 3 segundos parpadeando
const unsigned long T_AMARILLO = 3000;      // 5 segundos amarillo
// Total Verde = 20s (17+3)

// --- ESTADOS DE LA MÁQUINA ---
// Usamos números para saber en qué parte del ciclo estamos
// 0: S1 Verde Fijo
// 1: S1 Verde Parpadeando
// 2: S1 Amarillo
// 3: S2 Verde Fijo
// 4: S2 Verde Parpadeando
// 5: S2 Amarillo
int estadoActual = 0; 

unsigned long tiempoInicioEstado = 0; // Para contar el tiempo
bool modoEmergencia = false;          // ¿Hay ambulancia?

void setup() {
  Serial.begin(9600);

  // Configurar pines
  pinMode(S1_VERDE, OUTPUT); pinMode(S1_AMAR, OUTPUT); pinMode(S1_ROJO, OUTPUT);
  pinMode(S2_VERDE, OUTPUT); pinMode(S2_AMAR, OUTPUT); pinMode(S2_ROJO, OUTPUT);

  // Iniciar en Estado 0 (S1 Verde, S2 Rojo)
  cambiarEstado(0);
}

void loop() {
  // 1. LEER SEÑAL DE PYTHON (IA)
  if (Serial.available() > 0) {
    char orden = Serial.read();
    if (orden == 'E') modoEmergencia = true;
    else if (orden == 'N') modoEmergencia = false;
  }

  // 2. LÓGICA DE EMERGENCIA
  if (modoEmergencia) {
    manejarEmergencia();
  } else {
    // 3. LÓGICA NORMAL (Ciclo infinito)
    manejarCicloNormal();
  }
}

// --- FUNCIÓN QUE CONTROLA EL TIEMPO NORMAL ---
void manejarCicloNormal() {
  unsigned long tiempoActual = millis();
  unsigned long tiempoTranscurrido = tiempoActual - tiempoInicioEstado;

  switch (estadoActual) {
    case 0: // S1 Verde Fijo
      if (tiempoTranscurrido >= T_VERDE_SOLIDO) cambiarEstado(1);
      break;
    case 1: // S1 Parpadeo
      parpadear(S1_VERDE);
      if (tiempoTranscurrido >= T_PARPADEO) cambiarEstado(2);
      break;
    case 2: // S1 Amarillo
      if (tiempoTranscurrido >= T_AMARILLO) cambiarEstado(3);
      break;
    case 3: // S2 Verde Fijo
      if (tiempoTranscurrido >= T_VERDE_SOLIDO) cambiarEstado(4);
      break;
    case 4: // S2 Parpadeo
      parpadear(S2_VERDE);
      if (tiempoTranscurrido >= T_PARPADEO) cambiarEstado(5);
      break;
    case 5: // S2 Amarillo
      if (tiempoTranscurrido >= T_AMARILLO) cambiarEstado(0); // Vuelta al inicio
      break;
  }
}

// --- FUNCIÓN DE EMERGENCIA INTELIGENTE ---
void manejarEmergencia() {
  unsigned long tiempoActual = millis();
  unsigned long tiempoTranscurrido = tiempoActual - tiempoInicioEstado;

  // Si el Semáforo 1 (Ambulancia) NO está en verde, hay que forzar el cambio
  if (estadoActual == 3) { 
    // Si S2 está en Verde Fijo -> Pasarlo YA a Parpadeo
    cambiarEstado(4); 
  }
  else if (estadoActual == 4) {
    // Si S2 está Parpadeando -> Dejar que termine de parpadear (seguridad)
    parpadear(S2_VERDE);
    if (tiempoTranscurrido >= T_PARPADEO) cambiarEstado(5);
  }
  else if (estadoActual == 5) {
    // Si S2 está en Amarillo -> Dejar que termine o acelerarlo un poco
    // Aquí lo dejamos normal por seguridad vial
    if (tiempoTranscurrido >= T_AMARILLO) cambiarEstado(0);
  }
  else if (estadoActual == 0 || estadoActual == 1) {
    // Si S1 YA está en Verde -> MANTENERLO AHÍ ETERNAMENTE
    // Reiniciamos el contador para que nunca se acabe su tiempo mientras siga la emergencia
    tiempoInicioEstado = millis(); 
    // Asegurar luz fija (si estaba parpadeando, que se quede fija)
    digitalWrite(S1_VERDE, HIGH); 
    estadoActual = 0; 
  }
  else if (estadoActual == 2) {
    // Si S1 estaba en Amarillo y llega otra ambulancia -> Volver a Verde
    cambiarEstado(0);
  }
}

// --- FUNCIÓN PARA CAMBIAR LUCES ---
void cambiarEstado(int nuevoEstado) {
  estadoActual = nuevoEstado;
  tiempoInicioEstado = millis(); // Resetear cronómetro

  // Apagar todo por seguridad antes de encender lo nuevo
  apagarTodo();

  switch (estadoActual) {
    case 0: // S1 Verde, S2 Rojo
      digitalWrite(S1_VERDE, HIGH); digitalWrite(S2_ROJO, HIGH);
      break;
    case 1: // S1 Parpadeo, S2 Rojo
      // El parpadeo se maneja en el loop
      digitalWrite(S2_ROJO, HIGH);
      break;
    case 2: // S1 Amarillo, S2 Rojo
      digitalWrite(S1_AMAR, HIGH); digitalWrite(S2_ROJO, HIGH);
      break;
    case 3: // S1 Rojo, S2 Verde
      digitalWrite(S1_ROJO, HIGH); digitalWrite(S2_VERDE, HIGH);
      break;
    case 4: // S1 Rojo, S2 Parpadeo
      digitalWrite(S1_ROJO, HIGH);
      break;
    case 5: // S1 Rojo, S2 Amarillo
      digitalWrite(S1_ROJO, HIGH); digitalWrite(S2_AMAR, HIGH);
      break;
  }
}

void apagarTodo() {
  digitalWrite(S1_VERDE, LOW); digitalWrite(S1_AMAR, LOW); digitalWrite(S1_ROJO, LOW);
  digitalWrite(S2_VERDE, LOW); digitalWrite(S2_AMAR, LOW); digitalWrite(S2_ROJO, LOW);
}

void parpadear(int pin) {
  // Parpadeo rápido matemático usando el residuo del tiempo (%)
  // 500ms encendido, 500ms apagado
  unsigned long t = millis();
  if ((t % 500) < 250) {
    digitalWrite(pin, HIGH);
  } else {
    digitalWrite(pin, LOW);
  }
}