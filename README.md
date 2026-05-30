# Smart Home IoT — ESP32 + MQTT + React Native

Projeto completo baseado no guia **Dominando IoT com MQTT, ESP32 e React Native**
(Etec Bento Quirino, Prof. Rafael A. Cruz & Prof. Tiago J. Souza, 2026).

---

## ESTRUTURA DO PROJETO

```
MyIoTProject/
├── src/
│   ├── services/
│   │   └── mqttService.js       ← Lógica MQTT
│   └── components/
│       ├── StatusModal.js       ← Modal de erro de conexão
│       ├── LightControl.js      ← Botão da lâmpada
│       └── Gauges.js            ← Medidores de temp/umidade
├── App.js                       ← Tela principal
├── esp32_firmware.ino           ← Código do ESP32 (Arduino IDE)
├── .env.example                 ← Modelo de variáveis de ambiente
├── .env                         ← Suas credenciais REAIS (não commitar!)
└── .gitignore
```

---

## PASSO 1 — HiveMQ Cloud (Broker)

1. Acesse https://hivemq.com/mqtt-cloud-broker/ e crie uma conta gratuita
2. Clique em **"Create New Cluster"** → escolha **Free Tier**
3. Aguarde ficar **Running**, anote a **URL** (ex: `xxxxxxxx.s1.eu.hivemq.cloud`)
4. Vá em **Access Management** → **Add Credentials**
   - Username: `aluno_etec` (ou qualquer nome)
   - Password: sua senha
   - Permission: **Publish and Subscribe**
5. Anote esses dados — você vai precisar deles no App e no ESP32

---

## PASSO 2 — ESP32 (Arduino IDE)

### Instalar suporte ao ESP32:
1. Arduino IDE → **Arquivo → Preferências**
2. Em "URLs Adicionais de Gerenciadores de Placas", cole:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. **Ferramentas → Gerenciador de Placas** → pesquise `esp32` → instalar

### Instalar bibliotecas (Ferramentas → Gerenciar Bibliotecas):
- `PubSubClient` (por Nick O'Leary)
- `DHT sensor library` (por Adafruit)
- `Adafruit Unified Sensor` (por Adafruit)

### Montar o circuito:
| Componente | Pino ESP32 |
|---|---|
| LED (anodo + resistor 220Ω) | GPIO 2 |
| LED (catodo) | GND |
| DHT11/22 (dados) | GPIO 4 |
| DHT11/22 (VCC) | 3.3V |
| DHT11/22 (GND) | GND |

### Configurar o código (`esp32_firmware.ino`):
Edite as linhas 14–18 com seus dados:
```cpp
const char* ssid        = "SEU_WIFI";
const char* password    = "SUA_SENHA_WIFI";
const char* mqtt_server = "xxxx.s1.eu.hivemq.cloud";
const char* mqtt_user   = "seu_usuario";
const char* mqtt_pass   = "sua_senha";
```

### Gravar:
- **Ferramentas → Placa → ESP32 Dev Module**
- Clique na seta (Upload)

---

## PASSO 3 — Aplicativo React Native (Expo)

### Criar e configurar o projeto:

```bash
# 1. Crie o projeto (se ainda não criou)
npx create-expo-app MyIoTProject --template blank
cd MyIoTProject

# 2. Copie todos os arquivos deste repositório para dentro da pasta

# 3. Instale as dependências
npx expo install react_native_mqtt @react-native-async-storage/async-storage
npx expo install react-native-vector-icons react-native-svg
npx expo install react-native-circular-progress-indicator
```

### Configurar suas credenciais no App.js:
Abra o `App.js` e edite o objeto `MQTT_CONFIG` (linhas 14–20):
```js
const MQTT_CONFIG = {
  host: 'SEU_CLUSTER.s1.eu.hivemq.cloud',  // URL do HiveMQ
  port: 8884,                               // porta WebSocket segura
  path: '/mqtt',
  user: 'seu_usuario',
  pass: 'sua_senha',
};
```

> ⚠️ **Atenção às portas:**
> - ESP32 usa porta **8883** (MQTT sobre TLS)
> - React Native usa porta **8884** (MQTT sobre WebSocket seguro)

### Rodar o app:
```bash
npx expo start
```
Escaneie o QR Code com o app **Expo Go** no celular.

---

## TÓPICOS MQTT USADOS

| Tópico | Direção | Conteúdo |
|---|---|---|
| `casa/luz` | App → ESP32 | `"1"` (liga) ou `"0"` (desliga) |
| `casa/temp` | ESP32 → App | temperatura em °C (ex: `"26.50"`) |
| `casa/umid` | ESP32 → App | umidade em % (ex: `"40.00"`) |

---

## DICA: Proteger credenciais com .env (opcional)

```bash
npx expo install react-native-dotenv
```

Crie o arquivo `.env` na raiz:
```
MQTT_HOST=xxxxxxxx.s1.eu.hivemq.cloud
MQTT_PORT=8884
MQTT_PATH=/mqtt
MQTT_USER=seu_usuario
MQTT_PASS=sua_senha
```

Adicione `.env` no `.gitignore` para não commitar suas senhas.

---

## PROBLEMAS COMUNS

| Problema | Solução |
|---|---|
| App não conecta | Verifique host, porta **8884** e credenciais |
| ESP32 não conecta | Verifique Wi-Fi, porta **8883** e SSL habilitado |
| Sensor DHT retorna NaN | Verifique ligação física e se DHTTYPE está correto (DHT11 ou DHT22) |
| Bolinha vermelha no MQTT.fx | Verifique se o usuário foi criado no **Access Management** (não é a senha do site!) |
