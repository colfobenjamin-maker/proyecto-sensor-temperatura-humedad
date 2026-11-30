# 🌡️ Proyecto Sensor de Temperatura, Humedad y Movimiento

## 🎯 Objetivo del proyecto
Sistema basado en ESP32 que monitorea la temperatura, humedad ambiental y detección de movimiento. Enciende un LED de forma automática según las lecturas de los sensores y envía todos los datos a la plataforma ThingSpeak para su visualización remota.

## 🛠️ Componentes utilizados
- ESP32 DevKit
- Sensor DHT22 (Temperatura y Humedad)
- Sensor PIR (Detección de movimiento)
- LED Rojo (Actuador)

## ⚙️ Conexiones
- DHT22 DATA → GPIO 4
- PIR OUT → GPIO 27
- LED → GPIO 2

## 🔄 Funcionamiento general
El programa usa la función millis() para leer los sensores en intervalos definidos sin usar la función delay(), evitando bloquear el microcontrolador. Se envían los datos hacia ThingSpeak cada 15 segundos.

## 📌 Condiciones de activación del actuador (LED)
El LED se enciende cuando la temperatura es mayor a 25 °C **O** cuando el sensor PIR detecta movimiento.

## 📊 Configuración de ThingSpeak
- Channel ID: 3597225
- Write API Key: X3ZMGY6S2WHMAFOY
- Campo 1: Temperatura
- Campo 2: Humedad
- Campo 3: Detección de movimiento
- Campo 4: Estado del LED

## 🚀 Instrucciones para ejecutar la simulación
1. Abrir Wokwi y crear un proyecto nuevo con ESP32
2. Copiar el contenido del archivo diagram.json del repositorio
3. Copiar el código fuente del archivo wokwi‑project.ino
4. Iniciar la simulación y revisar el monitor serie para ver los valores de los sensores
5. Ingresar al canal de ThingSpeak para visualizar los datos históricos
