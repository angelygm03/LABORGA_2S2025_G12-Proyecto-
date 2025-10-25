// ---------------- INCLUDES Y DEFINICIONES ----------------
// Librerías
#include <Arduino.h>
#include <EEPROM.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// Pines para los LEDs de los ambientes
#define LED_SALA_1       22
#define LED_SALA_2       23
#define LED_SALA_3       24
#define LED_COMEDOR_1    25
#define LED_COMEDOR_2    26
#define LED_COCINA_1     27
#define LED_COCINA_2     28
#define LED_COCINA_3     29
#define LED_BANO_1       30
#define LED_BANO_2       31
#define LED_HABITACION_1 32
#define LED_HABITACION_2 33

// LEDs de estado
#define LED_AZUL         10
#define LED_VERDE        11
#define LED_ROJO         12

// Otros pines
#define MOTOR_PIN        9
#define SERVO_PIN        8
#define BOTON_PIN        7

//Inicialización de LCD y Servo
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo servoPuerta;

// Ángulos del servo
#define ANGULO_ABIERTO   90
#define ANGULO_CERRADO   0

// Direcciones en EEPROM para cada modo
#define EEPROM_MODO_FIESTA      0
#define EEPROM_MODO_RELAJADO    20
#define EEPROM_MODO_NOCHE       40
#define EEPROM_MODO_ENCENDER    60
#define EEPROM_MODO_APAGAR      80
#define EEPROM_VALIDACION       100
#define EEPROM_MAGIC_NUMBER     0xAB

// Tiempo de parpadeo para LEDs
#define TIEMPO_PARPADEO         300
const int ledsAmbientes[] = {22,23,24,25,26,27,28,29,30,31,32,33};
const int NUM_LEDS = sizeof(ledsAmbientes) / sizeof(ledsAmbientes[0]);

//Estruct para configuración de modos
struct ConfiguracionModo {
  bool ventilador;
  bool leds[12];
  char tipoLeds; // 'A'=alternar, 'F'=fijos, 'O'=apagados
};

// ---------------- VARIABLES GLOBALES ----------------
String modoActual = "INICIO"; 
bool puertaAbierta = false;
bool estadoBotonAnterior = LOW;
unsigned long tiempoAnteriorAlternancia = 0; 
bool estadoAlternancia = false;
const unsigned long INTERVALO_ALTERNANCIA = 500;

String bufferSerial = "";
bool cargandoArchivo = false;
bool errorArchivo = false;

// Variables para procesar el archivo .org
ConfiguracionModo configActual; 
ConfiguracionModo cfgTemp;
int modoSeleccionado = -1; // -1=ninguno, 0=fiesta, 20=relajado, 40=noche

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(9600);
  Serial1.begin(9600);

  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(ledsAmbientes[i], OUTPUT);
    digitalWrite(ledsAmbientes[i], LOW);
  }
  pinMode(LED_AZUL, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);
  pinMode(MOTOR_PIN, OUTPUT); 
  digitalWrite(MOTOR_PIN, LOW);
  pinMode(BOTON_PIN, INPUT_PULLUP);
  servoPuerta.attach(SERVO_PIN);
  puertaAbierta = true; 
  servoPuerta.write(ANGULO_CERRADO);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("CASA INTELIGENTE");
  lcd.setCursor(0,1);
  lcd.print("Iniciando...");
  delay(2000);

  // Cargar configuración desde EEPROM
  if (EEPROM.read(EEPROM_VALIDACION) == EEPROM_MAGIC_NUMBER) {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Cargando config");
    lcd.setCursor(0,1);
    lcd.print("desde EEPROM...");
    delay(1500);
  } else {
    guardarConfiguracionDefecto();
  }

  digitalWrite(LED_AZUL, HIGH);
  digitalWrite(LED_ROJO, LOW);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Sistema Listo");
  lcd.setCursor(0,1);
  lcd.print("Esperando...");
  Serial.println("Sistema inicializado.");
  Serial1.println("Sistema listo.");

  Serial.println("READY");
  Serial1.println("READY");
}

// ---------------- LOOP PRINCIPAL ----------------
// Procesa los comandos USB/Bluetooth, puerta y leds
void loop() {
  if (Serial.available() > 0) {
    procesarSerialUSB();
  }
  if (Serial1.available() > 0) {
    procesarSerialBluetooth();
  }
  manejarBotonPuerta();
  ejecutarEfectosLeds();
  delay(10);
}

// ---------------- PROCESAMIENTO USB ----------------
// Procesa línea por línea los comandos recibidos por USB
void procesarSerialUSB() {
  char c = Serial.read();
  if (c == '\n' || c == '\r') {
    if (bufferSerial.length() > 0) {
      procesarLineaArchivoOrg(bufferSerial);
      bufferSerial = "";
    }
  } else {
    bufferSerial += c;
  }
}

// ---------------- PROCESAMIENTO BLUETOOTH ----------------
// Procesa comandos recibidos por Bluetooth
void procesarSerialBluetooth() {
  String comando = Serial1.readStringUntil('\n');
  comando.trim();
  if (comando.length() > 0) {
    Serial.println("Comando Bluetooth: " + comando);
    ejecutarComando(comando);
  }
}

// ---------------- PROCESAR ARCHIVO ORG ----------------
// Procesa línea por línea los comandos del archivo .org
void procesarLineaArchivoOrg(String linea) {
  linea.trim();
  if (linea.length() == 0 || linea.startsWith("//")) return;

  // Detectar comando de error de sintaxis enviado por el analizador
  if (linea.equalsIgnoreCase("ERROR_SINTAXIS")) {
    digitalWrite(LED_ROJO, HIGH);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("ERROR SINTAXIS");
    lcd.setCursor(0,1);
    lcd.print("Ver archivo .org");
    // El LED rojo queda encendido hasta nuevo comando válido
    return;
  }

  // Detectar inicio de configuración
  if (linea.equalsIgnoreCase("conf_ini")) {
    cargandoArchivo = true;
    errorArchivo = false;
    digitalWrite(LED_ROJO, LOW); // Apaga el LED rojo si todo está bien
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Cargando .org");
    Serial.println("Iniciando carga");
    return;
  }

  // Detectar fin de configuración
  if (linea.equalsIgnoreCase("conf:fin")) {
    if (cargandoArchivo && !errorArchivo) {
      // guardar último modo pendiente
      if (modoSeleccionado != -1) {
        guardarConfiguracion(modoSeleccionado, cfgTemp);
        Serial.print("Modo guardado en EEPROM dir: ");
        Serial.println(modoSeleccionado);
        modoSeleccionado = -1;
      }

      EEPROM.write(EEPROM_VALIDACION, EEPROM_MAGIC_NUMBER);

      // indicar éxito con LED verde
      for (int i=0; i<3; i++) {
        digitalWrite(LED_VERDE, HIGH);
        delay(TIEMPO_PARPADEO);
        digitalWrite(LED_VERDE, LOW);
        delay(TIEMPO_PARPADEO);
      }

      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Config guardada");
      delay(2000);
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Sistema Listo");
    }
    cargandoArchivo = false;
    return;
  }

  //Procesa comandos dentro de la configuración
  if (cargandoArchivo) {
    procesarComandoOrg(linea);
  }
}

//Procesa comandos específicos del archivo .org
void procesarComandoOrg(String linea) {
  linea.trim();

  // Detectar inicio de un nuevo modo
  if (linea.equalsIgnoreCase("modo_fiesta") ||
      linea.equalsIgnoreCase("modo_relajado") ||
      linea.equalsIgnoreCase("modo_noche")) {

    // Si había uno pendiente, guardarlo antes de iniciar otro
    if (modoSeleccionado != -1) {
      guardarConfiguracion(modoSeleccionado, cfgTemp);
      Serial.print("Modo guardado en EEPROM dir: ");
      Serial.println(modoSeleccionado);
    }

    cfgTemp = {}; // limpiar temporal

    if (linea.equalsIgnoreCase("modo_fiesta")) {
      modoSeleccionado = EEPROM_MODO_FIESTA;
      Serial.println("Configurando MODO FIESTA");
    }
    else if (linea.equalsIgnoreCase("modo_relajado")) {
      modoSeleccionado = EEPROM_MODO_RELAJADO;
      Serial.println("Configurando MODO RELAJADO");
    }
    else if (linea.equalsIgnoreCase("modo_noche")) {
      modoSeleccionado = EEPROM_MODO_NOCHE;
      Serial.println("Configurando MODO NOCHE");
    }
    return;
  }

  // Configuración dentro de un modo
  if (modoSeleccionado != -1) {
    if (linea.startsWith("Ventilador:")) {
      String valor = linea.substring(linea.indexOf(":")+1);
      valor.trim();
      cfgTemp.ventilador = (valor.equalsIgnoreCase("ON"));
      Serial.println("  Ventilador -> " + valor);
    }
    else if (linea.startsWith("LED'S:") || linea.startsWith("LEDS:")) {
      String valor = linea.substring(linea.indexOf(":")+1);
      valor.trim();
      if (valor.equalsIgnoreCase("Alternandose")) {
        cfgTemp.tipoLeds = 'A';
      } else if (valor.equalsIgnoreCase("ON") || valor.equalsIgnoreCase("Encendidos")) {
        cfgTemp.tipoLeds = 'F';
      } else {
        cfgTemp.tipoLeds = 'O'; // apagados
      }
      Serial.println("  Leds -> " + valor);
    }
  }
}

// ---------------- EJECUTAR COMANDOS BLUETOOTH ----------------
void ejecutarComando(String comando) {
  comando.trim();
  comando.toLowerCase();

  if (comando == "modo_fiesta") {
    modoActual = "FIESTA";
    cargarConfiguracion(EEPROM_MODO_FIESTA);
    digitalWrite(MOTOR_PIN, configActual.ventilador ? HIGH : LOW);
    actualizarLCD();
    Serial1.println("Modo FIESTA");
  } else if (comando == "modo_relajado") {
    modoActual = "RELAJADO";
    cargarConfiguracion(EEPROM_MODO_RELAJADO);
    digitalWrite(MOTOR_PIN, configActual.ventilador ? HIGH : LOW);
    actualizarLCD();
    Serial1.println("Modo RELAJADO");
  } else if (comando == "modo_noche") {
    modoActual = "NOCHE";
    cargarConfiguracion(EEPROM_MODO_NOCHE);
    digitalWrite(MOTOR_PIN, configActual.ventilador ? HIGH : LOW);
    actualizarLCD();
    Serial1.println("Modo NOCHE");
  } else if (comando == "encender_todo") {
    modoActual = "ENCENDER_TODO";
    cargarConfiguracion(EEPROM_MODO_ENCENDER);
    digitalWrite(MOTOR_PIN, configActual.ventilador ? HIGH : LOW);
    actualizarLCD();
    Serial1.println("Encender todo");
  } else if (comando == "apagar_todo") {
    modoActual = "APAGAR_TODO";
    cargarConfiguracion(EEPROM_MODO_APAGAR);
    digitalWrite(MOTOR_PIN, configActual.ventilador ? HIGH : LOW);
    actualizarLCD();
    Serial1.println("Apagar todo");
  } else if (comando == "estado") {
    reportarEstado();
  } else {
    digitalWrite(LED_ROJO, HIGH);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("ERROR:");
    lcd.setCursor(0,1);
    lcd.print("Modo invalido");
    Serial1.println("Error");
    delay(2000);
    digitalWrite(LED_ROJO, LOW);
    actualizarLCD();
  }
}

// ---------------- FUNCIONES DE APOYO ----------------
// Reporta el estado actual por Serial y en LCD
void reportarEstado() {
  String estado = "Modo: " + modoActual + " Vent:" + (configActual.ventilador ? "ON" : "OFF");
  estado += " Puerta:" + String(puertaAbierta ? "ABR" : "CERR");
  Serial.println(estado);
  Serial1.println(estado);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Estado:");
  lcd.setCursor(0,1);
  lcd.print(modoActual);
  delay(2000);
  actualizarLCD();
}

//Enciende todos los LEDs 
void encenderTodosLosLeds() {
  for (int i=0; i<NUM_LEDS; i++) {
    digitalWrite(ledsAmbientes[i], HIGH);
    configActual.leds[i] = true;
  }
}

//Apaga todos los LEDs
void apagarTodosLosLeds() {
  for (int i=0; i<NUM_LEDS; i++) {
    digitalWrite(ledsAmbientes[i], LOW);
    configActual.leds[i] = false;
  }
}

//Efectos de leds según configuración
void ejecutarEfectosLeds() {
  if (configActual.tipoLeds == 'A') {
    unsigned long ahora = millis();
    if (ahora - tiempoAnteriorAlternancia >= INTERVALO_ALTERNANCIA) {
      tiempoAnteriorAlternancia = ahora;
      estadoAlternancia = !estadoAlternancia;
      for (int i=0; i<NUM_LEDS; i++) {
        if (i%2==0) digitalWrite(ledsAmbientes[i], estadoAlternancia ? HIGH : LOW);
        else digitalWrite(ledsAmbientes[i], estadoAlternancia ? LOW : HIGH);
      }
    }
  } else if (configActual.tipoLeds == 'F') {
    encenderTodosLosLeds();
  } else if (configActual.tipoLeds == 'O') {
    apagarTodosLosLeds();
  }
}

// Maneja la apertura/cierre de la puerta con el botón
void manejarBotonPuerta() {
  bool estadoBotonActual = digitalRead(BOTON_PIN);
  if (estadoBotonActual == HIGH && estadoBotonAnterior == LOW) {
    delay(50);
    if (digitalRead(BOTON_PIN) == HIGH) {
      puertaAbierta = !puertaAbierta;
      if (puertaAbierta) {
        servoPuerta.write(ANGULO_ABIERTO);
        lcd.clear(); lcd.setCursor(0,0); lcd.print("Puerta: ABRE");
      } else {
        servoPuerta.write(ANGULO_CERRADO);
        lcd.clear(); lcd.setCursor(0,0); lcd.print("Puerta: CERRADA");
      }
      delay(1000);
    }
  }
  estadoBotonAnterior = estadoBotonActual;
}

// Actualiza la pantalla LCD según el modo actual
void actualizarLCD() {
  lcd.clear();

  if (modoActual == "FIESTA") {
    lcd.setCursor(0, 0);
    lcd.print("Modo: FIESTA");
    lcd.setCursor(0, 1);
    lcd.print("Air: ON LED: Alt");
  } else if (modoActual == "RELAJADO") {
    lcd.setCursor(0, 0);
    lcd.print("Modo: RELAJADO");
    lcd.setCursor(0, 1);
    lcd.print("Air: OFF LED: OFF");
  } else if (modoActual == "NOCHE") {
    lcd.setCursor(0, 0);
    lcd.print("Modo: NOCHE");
    lcd.setCursor(0, 1);
    lcd.print("Air: OFF LED'S: OFF");
  } else if (modoActual == "ENCENDER_TODO") {
    lcd.setCursor(0, 0);
    lcd.print("LED'S: ON");
    lcd.setCursor(0, 1);
    lcd.print("Air: ON");
  } else if (modoActual == "APAGAR_TODO") {
    lcd.setCursor(0, 0);
    lcd.print("LED'S: OFF");
    lcd.setCursor(0, 1);
    lcd.print("Air: OFF");
  } else {
    lcd.setCursor(0, 0);
    lcd.print("ERROR:");
    lcd.setCursor(0, 1);
    lcd.print("Modo invalido");
  }
}

// ---------------- EEPROM ----------------
// Guarda configuración en EEPROM
void guardarConfiguracion(int dir, ConfiguracionModo cfg) {
  EEPROM.update(dir, cfg.ventilador ? 1 : 0);
  EEPROM.update(dir+1, cfg.tipoLeds);
  for (int i=0; i<12; i++) {
    EEPROM.update(dir+2+i, cfg.leds[i] ? 1 : 0);
  }
}

// Carga configuración desde EEPROM
void cargarConfiguracion(int dir) {
  configActual.ventilador = EEPROM.read(dir) == 1;
  configActual.tipoLeds = EEPROM.read(dir+1);
  for (int i=0; i<12; i++) {
    configActual.leds[i] = EEPROM.read(dir+2+i) == 1;
  }
}

// Guarda configuraciones por defecto en EEPROM
void guardarConfiguracionDefecto() {
  ConfiguracionModo fiesta, relajado, noche, encender, apagar;
  fiesta.ventilador = true; fiesta.tipoLeds='A'; for (int i=0; i<12; i++) fiesta.leds[i]=true;
  relajado.ventilador = false;relajado.tipoLeds='O'; for (int i=0; i<12; i++) relajado.leds[i]=false;
  noche.ventilador=false;noche.tipoLeds='O'; for (int i=0; i<12; i++) noche.leds[i]=false;
  encender.ventilador=true;encender.tipoLeds='F'; for (int i=0; i<12; i++) encender.leds[i]=true;
  apagar.ventilador=false;apagar.tipoLeds='O'; for (int i=0; i<12; i++) apagar.leds[i]=false;

  guardarConfiguracion(EEPROM_MODO_FIESTA, fiesta);
  guardarConfiguracion(EEPROM_MODO_RELAJADO, relajado);
  guardarConfiguracion(EEPROM_MODO_NOCHE, noche);
  guardarConfiguracion(EEPROM_MODO_ENCENDER, encender);
  guardarConfiguracion(EEPROM_MODO_APAGAR, apagar);

  EEPROM.write(EEPROM_VALIDACION, EEPROM_MAGIC_NUMBER);
  Serial.println("Configuraciones por defecto guardadas");
}
