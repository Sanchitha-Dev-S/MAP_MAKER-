import socket
import json

s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
s.bind(('0.0.0.0', 5055))
s.listen(5)
print("welcome to the server")

while True:
 client_socket, address = s.accept()
 with client_socket:
    json_data = ""
    while True:
     print(f"Connection from {address} has been established.")
     data = client_socket.recv(1024)
     if not data:
        break
     json_data += data.decode('utf-8')
     while "\n" in json_data:
      line, json_data = json_data.split("\n", 1)
      line = line.strip() 
      if line:
       print("received :", line)

