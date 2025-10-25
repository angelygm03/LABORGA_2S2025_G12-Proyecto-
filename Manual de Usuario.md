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

## Configuración Bluetooth
Para la conexión Bluetooth es necesario descargar la aplicación móvil Serial Bluetooth en la tienda de aplicaciones.

[![image.png](https://i.postimg.cc/zGD6Dbs9/image.png)](https://postimg.cc/9rSJJMFp)


Una vez instalada, se enciende el Bluetooth del móvil.

[![image.png](https://i.postimg.cc/cJ2bcDvJ/image.png)](https://postimg.cc/f37Czfj4)

Al abrir la aplicación, en el menú se selecciona la opción de `Devices` y se busca el módulo HC-06. 

[![image.png](https://i.postimg.cc/gjPtCnqm/image.png)](https://postimg.cc/Q90q5Nyy)

[![image.png](https://i.postimg.cc/QNpypJhc/image.png)](https://postimg.cc/gr2spRw0)

Regresando a la pantalla principal, el sistema está listo para recibir comandos.

## Envío de archivos USB Serial
Para cargar un archivo .org al sistema, se debe de ejecutar el archivo `analizador.py` de la carpeta del proyecto. Luego el programa pedirá ingresar el nombre del archivo. 

Para esto, el Arduino IDE debe estar cerrado ya que mostrará Error debido a que el puerto está siendo usado.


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
## Conclusiones
- Se implementó una maqueta funcional de casa inteligente con control de escenas (FIESTA, RELAJADO, NOCHE) mediante archivos .org, almacenamiento en EEPROM y activación por Bluetooth.
- El sistema integra gestión de 12 LEDs por ambientes, control de ventilador (motor DC) y apertura de puerta por servomotor, con retroalimentación en pantalla LCD.
- Se añadió validación sintáctica del archivo .org y señalización de errores mediante LED rojo, mejorando detección de configuraciones inválidas.
- La persistencia en EEPROM permite recuperar escenas tras cortes de energía, lo que demuestra funcionamiento estable en escenarios básicos.

## Recomendaciones
- Añadir mensajes de error más descriptivos por serial para facilitar depuración del .org.
- Añadir opción para deshabilitar físicamente el ventilador en ese modo (push button).
