import socket

HOST = '127.0.0.1' # Cliente y servidor se ejecutan en el mismo host 
PORT = 25000

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
client.connect((HOST, PORT))

while True:
    msg = input("Mensaje: ")
    if msg.lower() == 'salir':
        break
    client.sendall(msg.encode('utf-8'))
    data = client.recv(1024)
    print("Servidor:", data.decode('utf-8'))

client.close()

