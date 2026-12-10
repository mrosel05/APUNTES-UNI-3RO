import socket

HOST = '127.0.0.1' # Cliente y servidor se ejecutan en el mismo host 
PORT = 25001

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
client.connect((HOST, PORT))

while True:
    data = client.recv(1024)
    print(data.decode('utf-8'))

    msg = input()
    client.sendall(msg.encode('utf-8'))
    if msg.lower() == 'salir': break
    
    data = client.recv(1024)
    print(data.decode('utf-8'))
    
    numbers = input()
    client.sendall(numbers.encode('utf-8'))
    
    data = client.recv(1024)
    print(data.decode('utf-8'))

    #Coordinacion
    client.sendall(" ".encode('utf-8'))

client.close()

