import socket

HOST = '0.0.0.0'   # Escucha en todas las interfaces
PORT = 25001

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server.bind((HOST, PORT))
server.listen(1)

print(f"Servidor TCP escuchando en {HOST}:{PORT}")

conn, addr = server.accept()
print(f"Conexión establecida desde {addr}")

while True:
    conn.sendall('Continuar o salir?: '.encode('utf-8'))

    data = conn.recv(1024)
    if not data: break
    message = data.decode('utf-8')
    if message.lower() == 'salir': break
    	
    conn.sendall('Dame dos enteros separados por espacio: '.encode('utf-8'))

    data = conn.recv(1024)
    if not data: break
    numbers = data.decode('utf-8').split(" ")
    primero, segundo = int(numbers[0]), int(numbers[1])
    
    conn.sendall(f"Tu resultado: {primero + segundo}".encode('utf-8'))

    #Coordinacion
    conn.recv(1)

conn.close()
server.close()

