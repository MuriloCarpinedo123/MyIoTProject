// ============================================================
// PROJETO: Smart Home IoT - ESP32 + MQTT + DHT
// GUIA: Dominando IoT com MQTT, ESP32 e React Native
// ============================================================

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>

// --- Configurações de Rede e Broker ---
// SUBSTITUA COM SEUS DADOS:
const char* ssid        = "NOME_DO_SEU_WIFI";
const char* password    = "SENHA_DO_WIFI";
const char* mqtt_server = "SEU_CLUSTER_ID.s1.eu.hivemq.cloud";
const char* mqtt_user   = "seu_usuario";
const char* mqtt_pass   = "sua_senha";

// --- Definições de Hardware ---
#define LED_PIN  2
#define DHT_PIN  4
#define DHTTYPE  DHT11   // Troque para DHT22 se necessário

DHT dht(DHT_PIN, DHTTYPE);
WiFiClientSecure espClient;
PubSubClient client(espClient);

unsigned long lastMsg = 0;
char msg[50];

// --- Conexão Wi-Fi ---
void setup_wifi() {
  delay(10);
  Serial.println("\nConectando Wi-Fi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi Conectado! IP: ");
  Serial.println(WiFi.localIP());
}

// --- Callback: recebe comandos do App/Broker ---
void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Mensagem recebida [");
  Serial.print(topic);
  Serial.print("]: ");

  String message;
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.println(message);

  // Lógica para o LED
  if (String(topic) == "casa/luz") {
    if (message == "1") {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("LED Ligado");
    } else {
      digitalWrite(LED_PIN, LOW);
      Serial.println("LED Desligado");
    }
  }
}

// --- Reconexão automática ao Broker ---
void reconnect() {
  while (!client.connected()) {
    Serial.print("Tentando conexão MQTT...");
    String clientId = "ESP32Client-" + String(random(0xffff), HEX);

    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println("Conectado ao HiveMQ!");
      // Assina o tópico para receber comandos do App
      client.subscribe("casa/luz");
    } else {
      Serial.print("Falha, rc=");
      Serial.print(client.state());
      Serial.println(" Tentando novamente em 5s...");
      delay(5000);
    }
  }
}

// --- Setup ---
void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  dht.begin();

  setup_wifi();

  // Configuração de Segurança para HiveMQ Cloud
  // setInsecure() ignora a validação da cadeia de certificados,
  // mas mantém a criptografia (OK para fins didáticos)
  espClient.setInsecure();

  client.setServer(mqtt_server, 8883);
  client.setCallback(callback);
}

// --- Loop principal ---
void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  unsigned long now = millis();
  // Publica dados dos sensores a cada 5 segundos
  if (now - lastMsg > 5000) {
    lastMsg = now;

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (isnan(h) || isnan(t)) {
      Serial.println("Falha ao ler o sensor DHT!");
      return;
    }

    // Publicação de Temperatura
    snprintf(msg, 50, "%.2f", t);
    Serial.print("Pub Temp: ");
    Serial.println(msg);
    client.publish("casa/temp", msg);

    // Publicação de Umidade
    snprintf(msg, 50, "%.2f", h);
    Serial.print("Pub Umid: ");
    Serial.println(msg);
    client.publish("casa/umid", msg);
  }
}
