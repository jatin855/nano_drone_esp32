import socket
soc = socket.socket()
soc.connect(("192.168.4.1",5000))
while True:
    data = soc.recv(1024)
    print(data.decode().strip())
