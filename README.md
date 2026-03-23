# Proyecto base: PlatformIO + Wokwi + Node-RED

Este proyecto ya incluye una configuracion para trabajar con:

- `PlatformIO`
- `Wokwi`
- `ESP32 Dev Module`
- Framework `Arduino`
- `MQTT` con broker publico (`broker.hivemq.com:1883`)
- base para `Node-RED`

## Archivos clave

- `platformio.ini`: configuracion del entorno de compilacion y librerias.
- `src/main.cpp`: firmware del brazo con WiFi, MQTT, servos y potenciometros.
- `wokwi.toml`: enlace entre Wokwi y el binario generado por PlatformIO.
- `diagram.json`: circuito de simulacion.
- `node-red/flows-gemelo-digital.json`: flujo importable de Node-RED.

## Como usarlo en VS Code

1. Abre esta carpeta en VS Code.
2. En PlatformIO, ejecuta `Build`.
3. Abre el proyecto con la extension de Wokwi y ejecuta la simulacion.
4. Verifica en el monitor serial que aparezcan `WiFi OK` y `Conectando MQTT... OK`.

## Node-RED

### Flujo incluido

El archivo `node-red/flows-gemelo-digital.json` ya trae:

- suscripcion a `gemelo/status`
- suscripcion a `gemelo/brazo/base`
- suscripcion a `gemelo/brazo/hombro`
- suscripcion a `gemelo/brazo/codo`
- controles por slider para publicar a:
  - `gemelo/control/base`
  - `gemelo/control/hombro`
  - `gemelo/control/codo`

### Pasos

1. Instala `Node-RED`.
2. Instala el paquete `node-red-dashboard`.
3. Inicia Node-RED.
4. Abre `http://localhost:1880`.
5. Importa `node-red/flows-gemelo-digital.json`.
6. Haz `Deploy`.
7. Abre `http://localhost:1880/ui`.

### Notas

- `node-red-dashboard` es suficiente para un prototipo local rapido.
- Si Wokwi te pide compilar antes de simular, usa primero `Build`.
- El firmware esperado por Wokwi se genera en `.pio/build/esp32dev/`.
- El proyecto usa el broker publico `broker.hivemq.com` en el puerto `1883`, sin TLS ni credenciales.
