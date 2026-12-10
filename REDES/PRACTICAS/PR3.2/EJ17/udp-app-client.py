import socket     

# Creamos socket del cliente (tipo SOCK_STREAM --> TCP)
client = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
initMessage = ("1. Fecha/hora del servidor\n"
    "2. Nombre de host (hostname) del servidor\n"
    "3. Sistema operativo instalado en el servidor\n"
    "4. Arquitectura del servidor\n")

HOST = input("HOST: ")
PORT = int(input("PORT: "))

opt = input(initMessage)

client.sendto(opt.encode('utf-8'), (HOST, PORT))

data, _ = client.recvfrom(1024)
print(data.decode('utf-8'))

# Cerramos socket
client.close()

