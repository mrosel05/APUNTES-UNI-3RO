import socket

# Definimos la IP y el puerto de escucha del servidor
HOST = '0.0.0.0'
PORT = 25001

# Creamos socket del servidor (tipo SOCK_DRAM --> UDP)
server = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

# Asociamos IP y puerto al socket
server.bind((HOST, PORT))
print(f"Servidor UDP escuchando en {HOST}:{PORT}")

while True:
   data, adrr = server.recvfrom(1024)
   if not data:
      break
   message = data.decode('utf-8')
   if message.lower() == 'salir': 
      break
   
   
   server.sendto('Dame dos enteros separados por espacio: '.encode('utf-8'), adrr)

   data, _ = server.recvfrom(1024)
   if not data: 
      break
   numbers = data.decode('utf-8').split(" ")
   primero, segundo = int(numbers[0]), int(numbers[1])
   
   server.sendto(f"Tu resultado: {primero + segundo}".encode('utf-8'), adrr)

# Cerramos socket
server.close()

