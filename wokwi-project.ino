// =====================================================
//  PROYECTO: Sensor de Temperatura, Humedad y Movimiento
//  con envío de datos a ThingSpeak desde ESP32 (Wokwi)
// =====================================================

// ===== LIBRERÍAS =====
#include <WiFi.h>
#include <DHT.h>

// ===== CONFIGURACIÓN WIFI (para Wokwi no cambies esto) =====
const char* ssid     = "Wokwi-GUEST";
const char* password = "";

// ===== DATOS DE TU CANAL THINGSPEAK =====
const unsigned long CHANNEL_ID = 3597225;
const char* WRITE_API_KEY      = "X3ZMGY6S2WHMAFOY";

// ===== PINES =====
#define DHT_PIN  4
#define PIR_PIN  27
#define LED_PIN  2
#define DHT_TYPE DHT22

// ===== TIEMPOS =====
#define INTERVALO_DHT   2000   // Leer cada 2 segundos
#define INTERVALO_PIR   100    // Leer cada 0.1 segundos
#define INTERVALO_ENVIO 15000  // Enviar a ThingSpeak cada 15 segundos
#define UMBRAL_TEMP     25.0   // Encender LED si temp > 25°C

// ===== OBJETOS Y VARIABLES =====
DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient cliente;

unsigned long tiempoAnteriorDHT = 0;
unsigned long tiempoAnteriorPIR = 0;
unsigned long tiempoUltimoEnvio = 0;

float temperatura = 0.0;
float humedad     = 0.0;
bool  hayMovimiento = false;

// ===== FUNCIÓN: ENVIAR DATOS A THINGSPEAK =====
void enviarThingSpeak(float temp, float hum, int movimiento, int estadoLed) {
  if (WiFi.status() != WL_CONNECTED) return;

  if (cliente.connect("api.thingspeak.com", 80)) {
    String peticion = "/update?api_key=" + String(WRITE_API_KEY) +
                      "&field1=" + String(temp) +
                      "&field2=" + String(hum) +
                      "&field3=" + String(movimiento) +
                      "&field4=" + String(estadoLed);
    
    cliente.print(String("GET ") + peticion + " HTTP/1.1\r\n" +
                  "Host: api.thingspeak.com\r\n" +
                  "Connection: close\r\n\r\n");
    delay(500);
    Serial.println("✅ Datos enviados a ThingSpeak");
    cliente.stop();
  } else {
    Serial.println("❌ Error: no se pudo conectar a ThingSpeak");
  }
}

// ===== INICIO DEL PROGRAMA =====
void setup() {
  Serial.begin(115200);
  Serial.println("🔄 Iniciando sistema...");

  dht.begin();
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // Conectar WiFi
  Serial.print("🔌 Conectando a WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ WiFi conectado!");
  Serial.println("----------------------------------");
}

// ===== BUCLE PRINCIPAL =====
void loop() {

  // === LEER TEMPERATURA Y HUMEDAD ===
  if (millis() - tiempoAnteriorDHT >= INTERVALO_DHT) {
    tiempoAnteriorDHT = millis();
    temperatura = dht.readTemperature();
    humedad     = dht.readHumidity();
    
    if (!isnan(temperatura) && !isnan(humedad)) {
      Serial.print("🌡️ Temperatura: "); Serial.print(temperatura); Serial.print("°C  |  ");
      Serial.print("💧 Humedad: "); Serial.print(humedad); Serial.println("%");
    }
  }

  // === DETECTAR MOVIMIENTO ===
  if (millis() - tiempoAnteriorPIR >= INTERVALO_PIR) {
    tiempoAnteriorPIR = millis();
    hayMovimiento = digitalRead(PIR_PIN);
  }

  // === ENCENDER/APAGAR LED ===
  bool ledEncendido = (temperatura > UMBRAL_TEMP) || hayMovimiento;
  digitalWrite(LED_PIN, ledEncendido ? HIGH : LOW);

  // === ENVIAR DATOS A THINGSPEAK ===
  if (millis() - tiempoUltimoEnvio >= INTERVALO_ENVIO) {
    tiempoUltimoEnvio = millis();
    enviarThingSpeak(temperatura, humedad, hayMovimiento ? 1 : 0, ledEncendido ? 1 : 0);
    Serial.println("----------------------------------");
  }
}
