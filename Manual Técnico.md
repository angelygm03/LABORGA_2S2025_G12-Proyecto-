# Casa Inteligente con Control de Ambientes
## Organización Computacional
### Segundo Semestre 2025

```js
Nombre: Angely Lucrecia García Martínez
Carne: 202210483
```
```js
Nombre: Michael Cristian Itzep Ixcayau
Carne: 201610975
```
```js
Nombre: Josue Daniel Herrera Cottom
Carne: 202300689
```
## Introducción
Proyecto de una maqueta de casa inteligente que integra control centralizado de iluminación por ambientes, ventilación y apertura de puerta mediante servomotor. Permite definir escenas (por ejemplo: FIESTA, RELAJADO, NOCHE) mediante archivos de configuración (.org) que se cargan por USB y se almacenan en EEPROM para persistencia. Las escenas se pueden activar de forma remota vía Bluetooth; el sistema gestiona efectos de LEDs, el estado del ventilador y el servomotor de la puerta. Incluye validación sintáctica del archivo .org y señalización de errores (LED rojo) para detectar configuraciones inválidas. El objetivo es demostrar la integración entre lógica de control, comunicación y actuadores para mejorar eficiencia y comodidad en un entorno residencial a escala.
## Descripción del Proyecto
En las viviendas convencionales, el control de la iluminación y los dispositivos eléctricos suele realizarse de forma manual e independiente, lo que limita la eficiencia energética, la comodidad y la personalización del ambiente. Este proyecto busca superar estas limitaciones mediante el diseño e implementación de una maqueta funcional de una casa inteligente, donde se integra el control centralizado de luces por ambientes, un sistema automatizado de ventilación y un mecanismo de apertura de puerta mediante 
servomotor, todo gestionado desde una interfaz remota. 

La maqueta representa una vivienda con cinco áreas: sala, comedor, cocina, baño y habitación, cada una equipada con LEDs que simulan sistemas de iluminación. En la habitación, se incluye un motor DC que simula un ventilador de techo, y en la entrada, un servomotor conectado a un Arduino que permite abrir y cerrar la puerta mediante un mismo botón. 

El sistema permite configurar escenas luminosas predefinidas (por ejemplo: “Noche”, “Fiesta”, “Despertar”) que se almacenan en memoria EEPROM del Arduino, garantizando persistencia tras cortes de energía. Las escenas pueden activarse remotamente vía Bluetooth, y las led’s operan según la secuencia temporal programada, mejorando la 
experiencia de usuario y demostrando la integración entre lógica digital y control físico. La incorporación del servomotor permite automatizar la apertura de la puerta, integrando seguridad y comodidad al control centralizado del hogar inteligente.

## Diagramas del circuito
[![image.png](https://i.postimg.cc/3RwM7J6J/image.png)](https://postimg.cc/sBbH4yst)

[![image.png](https://i.postimg.cc/8C19BzTx/image.png)](https://postimg.cc/NKzdQY9x)

[![image.png](https://i.postimg.cc/8kJprtKW/image.png)](https://postimg.cc/c6WypMN4)

[![image.png](https://i.postimg.cc/cJLZ1mtQ/image.png)](https://postimg.cc/Sn3HDcrs)

## Mapa EEPROM
| Modo         | Mapa       |
|--------------------|--------------|
| Fiesta                | 0         |
| Relajado                 | 20         |
| Noche                | 40         |
| Encender              | 60    |
|Apagar                 | 80    |
| Validacion            | 100 (número mágico) |

El número mágico es un valor fijo almacenado en memoria (aquí en EEPROM) que actúa como sello para indicar que los datos guardados son válidos y coherentes. Al iniciar el Arduino se lee ese byte; si coincide con 0xAB se asume que las configuraciones en EEPROM son válidas y se cargan; si no coincide, se escriben/usan valores por defecto.

## Configuración Bluetooth
- El sistema usa un módulo HC-06 para comunicación inalámbrica (Bluetooth serie) entre un dispositivo cliente (teléfono) y el Arduino.
- El canal serie del módulo se mapea a Serial1 en el sketch (Serial1.begin(9600)) y la comunicación con el PC por USB usa Serial.

Conexión hardware:
- VCC -> 5V, GND -> GND.
- TX del HC-06 -> RX del Arduino , RX del HC-06 -> TX del Arduino (cruzado).

Parámetros por defecto:
- Baud rate estándar: 9600 bps (coincide con Serial1.begin(9600) en el proyecto).
- PIN de emparejamiento típico: "1234".
- Nombre del dispositivo: configurable (p. ej. "HC-06").

## Ejemplos archivos .org

### Archivo completo
```
// Configuración de Casa Inteligente
conf_ini

// Modo FIESTA
modo_fiesta
Mensaje en LCD: "Modo: FIESTA"
Ventilador: ON
LED'S: Alternandose

// Modo RELAJADO
modo_relajado
Mensaje en LCD: "Modo: RELAJADO."
Ventilador: OFF
LED'S: OFF

// Modo NOCHE
modo_noche
Mensaje en LCD: "Modo: NOCHE."
Ventilador: OFF
LED'S: OFF

conf:fin

```

### Archivo con error
```
modo_fiesta
Ventilador: OFF
LED'S: OFF
modo_relajado
Ventilador: OFF
LED'S: ON
conf:fin

```

## Componentes Permitidos

| Componente         | Modelo       |
|--------------------|--------------|
| AND                | 7408         |
| OR                 | 7432         |
| NOT                | 7404         |
| XOR                | 7486         |
| Comparador         | 7485 / 74285 |
| Decoder            | 7447 / 7448  |
| Sumador            | 7483 / 74283 |
| Multiplexores      | 74157        |
| Demultiplexores    | 74138        |
| Bluetooth          | HC-06/05     |
| Transistores NPN   | 2N2222       |
| Arduino            | Cualquiera   |
| Motor DC           | N/a          |
| Push Button        | N/a          |
| Pantalla LCD       | I2C (16x2)   |

## Gastos realizados

| Concepto                       | Cantidad | Precio unitario (Q) | Subtotal (Q) |
|-------------------------------|----------|----------------------|--------------|
| Materiales maqueta            | 1        | 80.00                | 80.00       |
| Servomotor                    | 1        | 32.00                | 32.00       |
| Cable para protoboard         | 10       | 2.00                 | 20.00       |
| LEDs varios colores           | 15       | 1.00                 | 15.00       |
| Pantalla LCD                  | 1        | 80.00                | 80.00       |
| **Total**                     |          |                      | **227.00**  |

## Imágenes del montaje en físico

[![image.png](https://i.postimg.cc/tCx8mG3V/image.png)](https://postimg.cc/Mvzsv4rW)

[![image.png](https://i.postimg.cc/dDPNKD2J/image.png)](https://postimg.cc/q6wxsJDF)

[![image.png](https://i.postimg.cc/28nrLZX4/image.png)](https://postimg.cc/w7xSS7zv)

[![image.png](https://i.postimg.cc/6p0KYNKv/image.png)](https://postimg.cc/87jxz9jp)

[![image.png](https://i.postimg.cc/SK1hb7Jq/image.png)](https://postimg.cc/p9j7Djf1)

[![image.png](https://i.postimg.cc/yxc4RMnC/image.png)](https://postimg.cc/BPSV9wdm)

## Conclusiones
- Se implementó una maqueta funcional de casa inteligente con control de escenas (FIESTA, RELAJADO, NOCHE) mediante archivos .org, almacenamiento en EEPROM y activación por Bluetooth.
- El sistema integra gestión de 12 LEDs por ambientes, control de ventilador (motor DC) y apertura de puerta por servomotor, con retroalimentación en pantalla LCD.
- Se añadió validación sintáctica del archivo .org y señalización de errores mediante LED rojo, mejorando detección de configuraciones inválidas.
- La persistencia en EEPROM permite recuperar escenas tras cortes de energía, lo que demuestra funcionamiento estable en escenarios básicos.

## Recomendaciones
- Añadir mensajes de error más descriptivos por serial para facilitar depuración del .org.
- Añadir opción para deshabilitar físicamente el ventilador en ese modo (push button).
