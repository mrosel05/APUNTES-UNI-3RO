import socket

# Indicamos la IP y el puerto del servidor al que queremos conectarnos
HOST = '127.0.0.1' # localhost (cliente/servidor en el mismo host)
PORT = 25001       

# Creamos socket del cliente (tipo SOCK_STREAM --> TCP)
client = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

while True:
    msg = input()
    client.sendto(msg.encode('utf-8'), (HOST, PORT))
    if msg.lower() == 'salir':
        break
    
    data, _ = client.recvfrom(1024)
    print(data.decode('utf-8'))
    
    numbers = input()
    client.sendto(numbers.encode('utf-8'), (HOST, PORT))
    
    data, _ = client.recvfrom(1024)
    print(data.decode('utf-8'))

# Cerramos socket
client.close()

