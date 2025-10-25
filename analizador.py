import re
import serial
import time

PUERTO = "COM4" 
BAUDRATE = 9600

# Función para leer el archivo .org
def leer_archivo(ruta):
    try:
        with open(ruta, 'r') as archivo:
            return archivo.readlines()
    except FileNotFoundError:
        print("El archivo no se encuentra.")
        return None

# Función para validar los comandos
def validar_comando(linea):
    linea = linea.strip()

    if linea.startswith("//") or not linea:
        return True

    if linea in ["conf_ini", "conf:fin"]:
        return True

    if linea in ["modo_fiesta", "modo_relajado", "modo_noche", "encender_todo", "apagar_todo"]:
        return True

    if re.match(r"Mensaje en LCD: \".+\"", linea):
        return True
    if linea.startswith("Ventilador:") and linea.split(":")[1].strip() in ["ON", "OFF"]:
        return True
    if linea.startswith("LED'S:") and linea.split(":")[1].strip() in ["Alternandose", "ON", "OFF", "Encendidos", "Apagados"]:
        return True

    return False

# Procesar el archivo y validar
def procesar_archivo(ruta):
    lineas = leer_archivo(ruta)
    if lineas is None:
        return

    errores = []
    configuracion_inicial = False
    configuracion_final = False

    for i, linea in enumerate(lineas):
        if not validar_comando(linea):
            errores.append(f"Error de sintaxis en línea {i+1}: {linea.strip()}")
        else:
            if linea.strip() == "conf_ini":
                configuracion_inicial = True
            elif linea.strip() == "conf:fin":
                configuracion_final = True

    if not configuracion_inicial:
        errores.append("Falta la configuración inicial 'conf_ini'.")
    if not configuracion_final:
        errores.append("Falta la configuración final 'conf:fin'.")

    if errores:
        print("Errores encontrados:")
        for error in errores:
            print(error)
        enviar_error_a_arduino()  
        return None
    else:
        print("Archivo validado correctamente.")
        return lineas

# Enviar datos al Arduino
def enviar_a_arduino(lineas):
    try:
        with serial.Serial(PUERTO, BAUDRATE, timeout=5) as arduino:
            print("Esperando a que Arduino esté listo...")
            while True:
                linea = arduino.readline().decode(errors="ignore").strip()
                if "READY" in linea:
                    print("Arduino listo, enviando comandos...")
                    break

            # Se envían las líneas al Arduino
            for linea in lineas:
                linea = linea.strip()
                if linea and not linea.startswith("//"):
                    arduino.write((linea + "\n").encode())
                    print(f"Enviado: {linea}")

                    if linea == "conf_ini":
                        time.sleep(1.0)
                    time.sleep(0.2)

                    # Leer la respuesta del Arduino
                    while arduino.in_waiting:
                        respuesta = arduino.readline().decode(errors="ignore").strip()
                        if respuesta:
                            print(f"Arduino: {respuesta}")
            print("Archivo enviado correctamente al Arduino.")
    except serial.SerialException as e:
        print(f"Error al conectar con el Arduino: {e}")

def enviar_error_a_arduino():
    try:
        with serial.Serial(PUERTO, BAUDRATE, timeout=5) as arduino:
            print("Esperando a que Arduino esté listo...")
            while True:
                linea = arduino.readline().decode(errors="ignore").strip()
                if "READY" in linea:
                    print("Arduino listo, enviando error de sintaxis...")
                    break
            arduino.write(("ERROR_SINTAXIS\n").encode())
            print("Comando de error enviado al Arduino.")
    except serial.SerialException as e:
        print(f"Error al conectar con el Arduino: {e}")

# Programa principal
if __name__ == "__main__":
    archivo = input("Introduce el nombre del archivo .org: ")
    lineas = procesar_archivo(archivo)
    if lineas:
        enviar_a_arduino(lineas)
 