import React, { useState, useEffect } from 'react';
import { StyleSheet, View, Text, SafeAreaView } from 'react-native';
import { StatusBar } from 'expo-status-bar';

import MQTTService from './src/services/mqttService';
import StatusModal from './src/components/StatusModal';
import LightControl from './src/components/LightControl';
import Gauges from './src/components/Gauges';

// ============================================================
// COLOQUE SUAS CREDENCIAIS DO HIVEMQ AQUI
// (ou use o arquivo .env com react-native-dotenv)
// ============================================================
const MQTT_CONFIG = {
  host: 'SEU_CLUSTER.s1.eu.hivemq.cloud', // <- substitua
  port: 8884,
  path: '/mqtt',
  user: 'seu_usuario',                    // <- substitua
  pass: 'sua_senha',                      // <- substitua
};
// ============================================================

const mqtt = new MQTTService();

export default function App() {
  const [isConnected, setIsConnected] = useState(false);
  const [showError, setShowError] = useState(false);
  const [isLightOn, setIsLightOn] = useState(false);
  const [temp, setTemp] = useState(0);
  const [hum, setHum] = useState(0);

  useEffect(() => {
    startConnection();
    return () => mqtt.disconnect();
  }, []);

  const startConnection = () => {
    setShowError(false);

    const config = {
      ...MQTT_CONFIG,
      clientId: 'RN_App_' + Math.random().toString(16).substr(2, 8),
    };

    mqtt.connect(
      config,
      // onMessage
      (topic, message) => {
        if (topic === 'casa/temp') setTemp(parseFloat(message));
        if (topic === 'casa/umid') setHum(parseFloat(message));
        if (topic === 'casa/luz') setIsLightOn(message === '1');
      },
      // onConnect
      () => {
        setIsConnected(true);
        mqtt.subscribe('casa/temp');
        mqtt.subscribe('casa/umid');
        mqtt.subscribe('casa/luz');
      },
      // onFailure
      (err) => {
        console.log('Falha MQTT:', err);
        setIsConnected(false);
        setShowError(true);
      }
    );
  };

  const toggleLight = () => {
    const newState = isLightOn ? '0' : '1';
    mqtt.publish('casa/luz', newState);
  };

  return (
    <SafeAreaView style={styles.container}>
      <StatusBar style="light" />

      <Text style={styles.header}>Smart Home IoT</Text>

      <Text style={styles.status}>
        {isConnected ? '🟢 Conectado' : '🔴 Desconectado'}
      </Text>

      <LightControl isLightOn={isLightOn} onToggle={toggleLight} />

      <Gauges temp={temp} hum={hum} />

      <StatusModal
        visible={showError}
        onRetry={startConnection}
        onLater={() => setShowError(false)}
      />
    </SafeAreaView>
  );
}

const styles = StyleSheet.create({
  container: {
    flex: 1,
    backgroundColor: '#121212',
    padding: 20,
    alignItems: 'center',
  },
  header: {
    color: '#FFF',
    fontSize: 24,
    fontWeight: 'bold',
    marginTop: 40,
    marginBottom: 10,
  },
  status: {
    color: '#AAA',
    fontSize: 13,
    marginBottom: 20,
  },
});
