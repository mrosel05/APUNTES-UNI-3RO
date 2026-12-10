import socket
import random as rd

HOST = '0.0.0.0'   # Escucha en todas las interfaces
PORT = 25002
guessed = False
number = rd.randint(1, 100)

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server.bind((HOST, PORT))
server.listen(1)

print(f"Servidor TCP escuchando en {HOST}:{PORT}")

conn, addr = server.accept()
print(f"Conexión establecida desde {addr}")

conn.sendall('Adivina un número entre 1 y 100\nIntenta adivinar y te dire: menor, mayor o correcto'.encode('utf-8'))

while not guessed:
    data = conn.recv(1024)
    if not data: break
    guess = int(data.decode('utf-8'))

    text = "Menor"
    if guess < number: text = "Mayor"
    elif guess == number: 
        text = "Correcto"
        guessed = True
    conn.sendall(text.encode('utf-8'))

conn.close()
server.close()

