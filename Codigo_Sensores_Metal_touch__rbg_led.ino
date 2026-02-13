// ---------------- LIBRERÍAS ----------------
// Permite comunicación I2C (usada por la pantalla OLED)
#include <Wire.h>

// Librería gráfica para dibujar texto y figuras
#include <Adafruit_GFX.h>

// Librería específica para pantalla OLED SSD1306
#include <Adafruit_SSD1306.h>



// ---------------- CONFIGURACIÓN OLED ----------------

// Dimensiones de la pantalla
#define ANCHO 128
#define ALTO 64

// No usamos pin físico de reset
#define OLED_RESET -1

// Creamos el objeto display para controlar la pantalla
Adafruit_SSD1306 display(ANCHO, ALTO, &Wire, OLED_RESET);



// ---------------- DEFINICIÓN DE PINES ----------------

// Sensor Metal Touch conectado al pin digital 2
#define METAL_TOUCH 2      

// Botones para seleccionar color
#define BTN_ROJO   4
#define BTN_VERDE  5
#define BTN_AZUL   6
#define BTN_OFF    7       // Botón para apagar el LED RGB

// LED que indica detección del sensor táctil
#define LED_INDICADOR 8    

// Pines PWM para el LED RGB
#define LED_R 9            
#define LED_G 10           
#define LED_B 11           

// Potenciómetro conectado al pin analógico A0
#define POT A0             



// ---------------- VARIABLES ----------------

// Guarda el color seleccionado actualmente
String colorActivo = "NINGUNO";

// Guarda el valor PWM de intensidad (0-255)
int intensidadPWM = 0;



// ---------------- FUNCIÓN SETUP ----------------
void setup() {

  // Configuramos el sensor como entrada
  pinMode(METAL_TOUCH, INPUT);

  // Botones como entrada con resistencia interna PULLUP
  // Esto hace que normalmente estén en HIGH y al presionar pasen a LOW
  pinMode(BTN_ROJO, INPUT_PULLUP);
  pinMode(BTN_VERDE, INPUT_PULLUP);
  pinMode(BTN_AZUL, INPUT_PULLUP);
  pinMode(BTN_OFF, INPUT_PULLUP);

  // Pines del LED RGB como salida
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);

  // LED indicador como salida
  pinMode(LED_INDICADOR, OUTPUT);

  // Inicializamos la pantalla OLED en dirección I2C 0x3C
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (1); // Si falla la pantalla, se queda detenido
  }

  // Limpiamos pantalla
  display.clearDisplay();

  // Definimos color del texto
  display.setTextColor(SSD1306_WHITE);
}



// ---------------- FUNCIÓN LOOP ----------------
void loop() {

  // ---------- POTENCIÓMETRO ----------
  
  // Leemos valor analógico (0-1023)
  int lecturaPot = analogRead(POT);

  // Convertimos ese valor a rango PWM (0-255)
  intensidadPWM = map(lecturaPot, 0, 1023, 0, 255);



  // ---------- BOTONES ----------
  
  // Si se presiona botón rojo
  if (digitalRead(BTN_ROJO) == LOW) {
    colorActivo = "ROJO";
  }

  // Si se presiona botón verde
  if (digitalRead(BTN_VERDE) == LOW) {
    colorActivo = "VERDE";
  }

  // Si se presiona botón azul
  if (digitalRead(BTN_AZUL) == LOW) {
    colorActivo = "AZUL";
  }

  // Si se presiona botón OFF
  if (digitalRead(BTN_OFF) == LOW) {
    colorActivo = "NINGUNO";
  }



  // ---------- CONTROL LED RGB ----------
  
  // Dependiendo del color seleccionado
  if (colorActivo == "ROJO") {

    // Activamos solo el canal rojo con la intensidad del potenciómetro
    analogWrite(LED_R, intensidadPWM);
    analogWrite(LED_G, 0);
    analogWrite(LED_B, 0);
  }

  else if (colorActivo == "VERDE") {

    analogWrite(LED_R, 0);
    analogWrite(LED_G, intensidadPWM);
    analogWrite(LED_B, 0);
  }

  else if (colorActivo == "AZUL") {

    analogWrite(LED_R, 0);
    analogWrite(LED_G, 0);
    analogWrite(LED_B, intensidadPWM);
  }

  else { // Si está en NINGUNO (apagado)

    analogWrite(LED_R, 0);
    analogWrite(LED_G, 0);
    analogWrite(LED_B, 0);
  }



  // ---------- SENSOR METAL TOUCH ----------
  
  // Leemos si está activado
  bool metal = digitalRead(METAL_TOUCH);

  // Si detecta contacto
  if (metal) {
    digitalWrite(LED_INDICADOR, HIGH);  // Enciende LED indicador
  } else {
    digitalWrite(LED_INDICADOR, LOW);   // Apaga LED indicador
  }



  // ---------- INTERFAZ OLED ----------
  
  display.clearDisplay();     // Limpia pantalla
  display.setTextSize(1);     // Tamaño de letra

  display.setCursor(15, 0);
  display.println("PANEL DE CONTROL");

  // Línea divisoria
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  // Estado del sensor
  display.setCursor(0, 14);
  display.print("TOUCH : ");
  display.println(metal ? "ON" : "OFF");

  // Color activo
  display.setCursor(0, 26);
  display.print("COLOR : ");
  display.println(colorActivo);

  // Texto brillo
  display.setCursor(0, 38);
  display.print("BRILLO:");

  // Convertimos intensidad a escala de 10 bloques
  int barra = map(intensidadPWM, 0, 255, 0, 10);

  // Dibujamos barra gráfica
  for (int i = 0; i < 10; i++) {

    // Si el bloque está dentro del nivel de brillo y no está apagado
    if (i < barra && colorActivo != "NINGUNO") {
      display.fillRect(50 + (i * 7), 38, 5, 8, SSD1306_WHITE);
    } 
    else {
      display.drawRect(50 + (i * 7), 38, 5, 8, SSD1306_WHITE);
    }
  }

  // Mostrar porcentaje
  display.setCursor(0, 52);
  display.print("INT: ");
  display.print(map(intensidadPWM, 0, 255, 0, 100));
  display.println("%");

  // Actualizamos pantalla
  display.display();

  delay(100);  // Pequeña pausa para estabilidad
}