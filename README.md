1. OBJETIVO GENERAL

Fecha de revisión: 02/09/2025

Desarrollar un sistema de control de acceso con ESP32 y RFID usando MQTT.

2. OBJETIVOS ESPECÍFICOS

Configurar la conexión del ESP32 a la red Wi-Fi para habilitar la comunicación con el servidor MQTT.
Implementar la lectura de tarjetas RFID para identificar a cada integrante del sistema.
Programar la lógica de control que diferencie entre accesos válidos, errores y accesos no autorizados.
Generar mensajes en formato JSON que incluyan fecha y hora (vía NTP).
Publicar los eventos en un broker MQTT y mostrar retroalimentación visual con un LED RGB.

3. COMPETENCIAS

Conexión y gestión de redes Wi-Fi en microcontroladores.
Manejo de comunicación mediante protocolo MQTT.
Programación en C/C++ para sistemas embebidos (ESP32).
Integración de hardware: ESP32, lector RFID RC522 y LED RGB.
Serialización de datos en JSON para aplicaciones IoT.
Diseño de soluciones en entornos inteligentes (monitoreo y trazabilidad).

4. TABLA DE CONTENIDOS

OBJETIVO GENERAL
OBJETIVOS ESPECÍFICOS
COMPETENCIAS
TABLA DE CONTENIDOS
DESCRIPCIÓN
REQUISITOS
INSTALACIÓN Y CONFIGURACIÓN (PASO A PASO)
CONEXIONES DE HARDWARE
PARÁMETROS TÉCNICOS DEL MFRC522
USO Y EJEMPLOS DEL CÓDIGO
RESULTADOS DE PRUEBA
CONSIDERACIONES ÉTICAS Y DE SEGURIDAD
FORMATO DE SALIDAS (JSON)
SOLUCIÓN DE PROBLEMAS
CONTRIBUCIONES
REFERENCIAS

5. DESCRIPCIÓN

Este proyecto muestra cómo un ESP32 puede funcionar como núcleo de un sistema de control de acceso en entornos inteligentes.
Mediante un lector RFID se identifican usuarios con tarjetas autorizadas y se valida su entrada o salida.
Los eventos se envían a un broker MQTT en tiempo real, permitiendo centralizar registros y monitorear la actividad de forma remota.
Además, un LED RGB brinda retroalimentación visual inmediata del estado de cada evento.

6. REQUISITOS

Hardware necesario

ESP32
Lector RFID RC522
Tarjetas o llaveros RFID
LED RGB
Resistencias 330 ohms
Protoboard
Cables Dupont
Software y bibliotecas requeridas

Arduino IDE
MQTT Explorer
Bibliotecas:

WiFi.h
SPI.h
MFRC522.h
PubSubClient.h
ArduinoJson.h
Time.h
Conocimientos previos imprescindibles

Fundamentos de programación en C/C++ para ESP32.
Conexión y configuración de módulos electrónicos.
Conceptos básicos de redes y de MQTT.
Lectura de diagramas y asignación de pines en ESP32.

7. INSTALACIÓN Y CONFIGURACIÓN (PASO A PASO)

Clonar o crear el proyecto en Arduino IDE/PlatformIO.
Instalar bibliotecas (en Arduino IDE: Herramientas → Administrar bibliotecas):
MFRC522
PubSubClient
ArduinoJson
Conectar el hardware:
RC522:
SS (SDA) → GPIO 5
RST → GPIO 21
SCK/MOSI/MISO → pines SPI del ESP32
LED RGB:
R → GPIO 4
G → GPIO 17
B → GPIO 16 (con resistencias)
Configurar credenciales Wi-Fi y parámetros MQTT en el código.
Compilar y cargar el sketch al ESP32.
Abrir el Monitor Serie a 115200 baudios.
Verificar publicación de mensajes JSON en el broker MQTT.

8. CONEXIONES DE HARDWARE

Señal del módulo	Pin de la placa	Función
SDA	GPIO 5	SS del MFRC522
RST	GPIO 21	Reset del módulo
MISO	GPIO 19	SPI MISO
MOSI	GPIO 23	SPI MOSI
SCK	GPIO 18	SPI Clock
3.3V	3.3V ESP32	Alimentación
GND	GND ESP32	Tierra
LED_R	GPIO 4	Rojo LED
LED_G	GPIO 17	Verde LED
LED_B	GPIO 16	Azul LED

9. PARÁMETROS TÉCNICOS DEL MFRC522

Parámetro	Valor típico	Unidad
Voltaje de operación	2.5 – 3.3	V
Corriente típica	13 – 26	mA
Frecuencia de operación	13.56	MHz
Interfaz	SPI, I2C, UART	-
Rango de lectura	Hasta 5	cm

10. USO Y EJEMPLOS DE CÓDIGO

El siguiente código implementa la lectura de tarjetas RFID, asigna colores en el LED RGB, y envía mensajes en formato JSON a través de MQTT:

include WiFi.h
include MFRC522.h
include SPI.h
include PubSubClient.h
include ArduinoJson.hpp
include ArduinoJson.h
include “Time.h”

// configuracion del la red
const char ssid = “Redmi Note 13 Pro 5G”;
const char password = “123456789”;

// configuracion del mqtt
const char mqtt_server = “test.mosquitto.org”;
const int mqtt_port = 1883;
const char topic = “SYAJIACVPE/topic”;

WiFiClient espClient;
String enviarJson;
PubSubClient client(espClient);

// ===== CONFIGURACIÓN NTP =====
const char* ntpServer = “pool.ntp.org”;
const long gmtOffset_sec = -21600; // UTC-6 para Colima
const int daylightOffset_sec = 0;

// … (CÓDIGO COMPLETO DEL USUARIO) …

11. RESULTADOS DE PRUEBA

En la consola serial se observan los UID leídos y los mensajes JSON generados.
En el broker MQTT (test.mosquitto.org) se reciben los eventos de entrada, salida, rechazo y errores.

12. CONSIDERACIONES ÉTICAS Y DE SEGURIDAD

Proteger la privacidad de los usuarios en el manejo de datos personales.
Evitar duplicación y clonación de tarjetas.
Asegurar la conexión MQTT mediante TLS en entornos reales.
Definir políticas claras de acceso y monitoreo.

13. FORMATO DE SALIDAS (JSON)

```json
{
“nombreEquipo”: “SYAJIACVPE”,
“Integrante”: “Nombre del usuario”,
“id”: “UID de la tarjeta”,
“evento”: [
{
“accion”: “entrada/salida/rechazada/error”,
“fecha”: “DD/MM/AAAA”,
“hora”: “HH:MM:SS”
}
]
}
```

14. SOLUCIÓN DE PROBLEMAS

No detecta tarjeta: Verificar conexiones SDA, RST, SPI y alimentación.
No conecta a WiFi: Revisar credenciales ssid y password.
No conecta a MQTT: Comprobar broker, puerto y disponibilidad de red.
JSON vacío: Revisar función de serialización y publicación.

15. CONTRIBUCIONES

Fork del repositorio.
Crear rama con nombre descriptivo.
Realizar cambios y pruebas.
Generar pull request con explicación clara.

16. REFERENCIAS

Finkenzeller, K. (2010). RFID Handbook. John Wiley & Sons.
Dobkin, D. M. (2012). The RF in RFID. Newnes.
NXP Semiconductors. (2016). MFRC522 Product data sheet.
Dorsey, D. (2012). Arduino RFID Projects. Packt Publishing.
Luis Llamas. (©️2025). ESP32 Pinout and Hardware Details.
Recuperado de https://www.luisllamas.es/en/esp32-hardware-details-pinout/
Naylamb Mechatronics. (©️2023). Tutorial módulo Lector RFID RC522.
Recuperado de https://naylampmechatronics.com/blog/22_tutorial-modulo-lector-rfid-rc522.html
