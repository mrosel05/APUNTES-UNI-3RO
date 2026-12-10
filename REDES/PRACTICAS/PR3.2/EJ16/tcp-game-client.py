import socket

HOST = '127.0.0.1' # Cliente y servidor se ejecutan en el mismo host 
PORT = 25002
guessed = False

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
client.connect((HOST, PORT))

data = client.recv(1024)
print(data.decode('utf-8'))

while not guessed:
    msg = input()
    client.sendall(msg.encode('utf-8'))
    
    data = client.recv(1024)
    sol = data.decode('utf-8')
    print(sol)
    if sol.lower() == "correcto":
        guessed = True

client.close()

