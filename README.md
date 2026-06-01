# 🏠 Smart Home IoT — MQTT + ESP32 + React Native

> Projeto da Etec Bento Quirino | Prof. Rafael A. Cruz & Prof. Tiago J. Souza

---

## 📁 Estrutura do Repositório

```
MyIoTProject/
├── src/
│   ├── services/
│   │   └── mqttService.js       ← Lógica do protocolo MQTT
│   └── components/
│       ├── StatusModal.js       ← Feedback de erro de conexão
│       ├── LightControl.js      ← Interface da lâmpada/LED
│       └── Gauges.js            ← Medidores de temperatura e umidade
├── .env                         ← ⚠️ Suas credenciais reais (NÃO enviar ao GitHub)
├── .env.example                 ← Modelo de variáveis de ambiente
├── .gitignore
├── App.js                       ← Interface principal (Dark Mode)
├── app.json
├── babel.config.js
├── package.json
└── esp32_mqtt.ino               ← Código para gravar no ESP32
```

---

## ✅ Pré-requisitos

| Ferramenta | Download |
|---|---|
| Node.js (v18+) | https://nodejs.org |
| Expo CLI | instalado via npm abaixo |
| Arduino IDE | https://www.arduino.cc/en/software |
| MQTT.fx (simulador) | https://github.com/SeppPenner/mqttfx171-backup |
| Conta HiveMQ Cloud | https://hivemq.com/mqtt-cloud-broker/ |
| App Expo Go (celular) | Play Store / App Store |

---

## 🚀 PARTE 1 — Configurar o Broker HiveMQ Cloud

1. Acesse [hivemq.com/mqtt-cloud-broker](https://hivemq.com/mqtt-cloud-broker/) e crie uma conta gratuita.
2. Clique em **"Create New Cluster"** → escolha o plano **Free**.
3. Aguarde o cluster ficar com status **Running**.
4. Anote o **Cluster URL** (ex: `c8f40378.s1.eu.hivemq.cloud`) e a **Porta 8883**.
5. Vá na aba **Access Management** → clique em **Add Credentials**:
   - Username: `aluno_etec` (ou o nome que quiser)
   - Password: `senha123` (ou uma senha sua)
   - Permission: **Publish and Subscribe**
6. Clique em **Save**.

> ⚠️ O usuário criado aqui **não é** o login do site. É o usuário do Broker MQTT.

---

## 🔌 PARTE 2 — Gravar o Código no ESP32

### Passo 1 — Configurar Arduino IDE

1. Abra a Arduino IDE.
2. Vá em **Arquivo → Preferências**.
3. No campo **"URLs Adicionais de Gerenciadores de Placas"**, cole:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Vá em **Ferramentas → Placa → Gerenciador de Placas**, pesquise `ESP32` e instale.

### Passo 2 — Instalar Bibliotecas

Vá em **Ferramentas → Gerenciar Bibliotecas** e instale:

- `PubSubClient` (por Nick O'Leary)
- `DHT sensor library` (por Adafruit)
- `Adafruit Unified Sensor` (por Adafruit)

### Passo 3 — Editar e Gravar o Sketch

1. Abra o arquivo `esp32_mqtt.ino` na Arduino IDE.
2. Localize a seção de configurações e substitua:

```cpp
const char* ssid        = "NOME_DO_SEU_WIFI";     // ← nome da sua rede Wi-Fi
const char* password    = "SENHA_DO_WIFI";         // ← senha do Wi-Fi
const char* mqtt_server = "SEU_CLUSTER_ID.s1.eu.hivemq.cloud"; // ← URL do HiveMQ
const char* mqtt_user   = "SEU_USUARIO";           // ← usuário criado no HiveMQ
const char* mqtt_pass   = "SUA_SENHA";             // ← senha do usuário do HiveMQ
```

3. Monte o circuito na protoboard:
   - **LED**: Anodo (perna longa) no **GPIO 2**, Catodo no **GND** com resistor de 220Ω
   - **DHT11/22**: Dados no **GPIO 4**, VCC no **3.3V**, GND no **GND**

4. Conecte o ESP32 via USB.
5. Selecione em **Ferramentas → Placa → ESP32 Dev Module**.
6. Selecione a porta correta em **Ferramentas → Porta**.
7. Clique em **Upload** (seta para a direita ▶).
8. Abra o **Monitor Serial** (115200 baud) e confirme que aparece `"Conectado ao HiveMQ!"`.

---

## 📱 PARTE 3 — Configurar e Rodar o Aplicativo React Native

### Passo 1 — Instalar dependências

No terminal, dentro da pasta do projeto:

```bash
npm install
```

Em seguida instale as bibliotecas Expo:

```bash
# MQTT e armazenamento
npx expo install react_native_mqtt @react-native-async-storage/async-storage

# Ícones e gráficos
npx expo install react-native-vector-icons react-native-svg

# Medidores circulares
npx expo install react-native-circular-progress-indicator

# Variáveis de ambiente
npx expo install react-native-dotenv
```

### Passo 2 — Criar o arquivo `.env`

Na raiz do projeto, crie o arquivo `.env` (sem extensão extra) com seus dados reais:

```env
MQTT_HOST=c8f40378.s1.eu.hivemq.cloud
MQTT_PORT=8884
MQTT_USER=aluno_etec
MQTT_PASS=senha123
```

> 🔒 Porta **8884** é a porta WebSocket segura (WSS) usada pelo React Native.
> O ESP32 usa a **8883** (MQTT sobre TLS direto).

### Passo 3 — Rodar o projeto

```bash
npx expo start
```

- Escaneie o QR Code com o aplicativo **Expo Go** no seu celular.
- Ou pressione `a` para abrir no emulador Android, `i` para iOS.

---

## 🧪 Como Testar Tudo Junto

### Teste 1 — Simulador MQTT.fx (sem ESP32)

Use o MQTT.fx para simular o ESP32 e testar o app:

1. Configure o MQTT.fx com a URL do seu cluster, porta **8883**, SSL/TLS ativado e suas credenciais.
2. Conecte (bolinha deve ficar **verde**).
3. Para testar a lâmpada:
   - **Subscribe** no tópico `casa/luz`
   - No app, toque na lâmpada — o MQTT.fx deve receber `1` ou `0`
4. Para testar os Gauges:
   - **Publish** no tópico `casa/temp` com valor `26.50`
   - **Publish** no tópico `casa/umid` com valor `60.00`
   - O app deve atualizar os medidores em tempo real

### Teste 2 — ESP32 Real

1. Grave o código no ESP32 conforme a Parte 2.
2. Abra o app no celular.
3. O app vai conectar ao HiveMQ e começar a receber temperatura e umidade a cada 5 segundos.
4. Toque na lâmpada no app → o LED físico no ESP32 deve ligar/desligar.

---

## ❗ Troubleshooting

| Problema | Solução |
|---|---|
| App não conecta (modal de erro aparece) | Verifique o `.env`: URL correta? Porta 8884? Usuário/senha certos? |
| ESP32 não conecta ao broker | Verifique se o usuário foi criado no **Access Management** (não é o login do site) |
| Módulo `react_native_mqtt` não encontrado | Rode `npm install` novamente |
| Monitor Serial mostra "Falha ao ler DHT" | Verifique a fiação do sensor e se o tipo é DHT11 ou DHT22 |
| Gauges não atualizam | Confirme que o ESP32 está publicando nos tópicos `casa/temp` e `casa/umid` |
| Bolinha do MQTT.fx fica vermelha | SSL/TLS deve estar habilitado (TLSv1.2 + CA signed) e porta deve ser 8883 |

---

## 🔐 Segurança

- O arquivo `.env` está no `.gitignore` — ele **nunca** vai para o GitHub.
- Em produção, substitua `espClient.setInsecure()` pelo certificado Root CA do HiveMQ para evitar ataques MITM.

---

## 📚 Referências

- [HiveMQ — MQTT Fundamentals](https://www.hivemq.com)
- [Documentação ESP32 Arduino](https://docs.espressif.com)
- [Expo Documentation](https://docs.expo.dev)
