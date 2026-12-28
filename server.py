import socket
import json

s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
s.bind(('192.168.100.100', 12345))
s.listen(5)

client_socket, address = s.accept()
with client_socket:
    while True:
     print(f"Connection from {address} has been established.")
     data = client_socket.recv(1024)
     if not data:
        break
     json_data = json.loads(data.decode('utf-8'))
     print("Received JSON data:", json_data)

