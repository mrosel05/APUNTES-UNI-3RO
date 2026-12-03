import socket

# Indicamos la IP y el puerto del servidor al que queremos conectarnos
HOST = '127.0.0.1' # localhost (cliente/servidor en el mismo host)
PORT = 25001       

# Creamos socket del cliente (tipo SOCK_STREAM --> TCP)
client = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

while True:
    # Introducimos por teclado el mensaje a enviar
    msg = input("Mensaje: ")

    # Si el mensaje es “salir”, terminamos comunicación
    if msg.lower() == 'salir':
        break

    # Enviamos mensaje al servidor, codificado en formato byte
    client.sendto(msg.encode('utf-8'), (HOST, PORT))
    	
    # Recibimos mensaje de eco del servidor e imprimimos por pantalla
    data, _ = client.recvfrom(1024)
    print("Servidor:", data.decode('utf-8'))

# Cerramos socket
client.close()

