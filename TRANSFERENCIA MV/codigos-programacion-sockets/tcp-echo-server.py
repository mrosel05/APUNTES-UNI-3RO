import socket

HOST = '0.0.0.0'   # Escucha en todas las interfaces
PORT = 25000

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server.bind((HOST, PORT))
server.listen(1)

print(f"Servidor TCP escuchando en {HOST}:{PORT}")

conn, addr = server.accept()
print(f"Conexión establecida desde {addr}")

while True:
    data = conn.recv(1024)
    if not data:
        break
    message = data.decode('utf-8')
    print(f"Cliente dice: {message}")
    conn.sendall(f"Eco: {message}".encode('utf-8'))

conn.close()
server.close()

