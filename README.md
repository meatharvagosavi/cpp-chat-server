# Multi-Client Chat Server (C++)

A simple TCP chat server written in C++ for Linux. Many clients can connect at once;
each message one client sends is broadcast to all the others.

- **Language:** C++17
- **Concepts:** TCP sockets, one thread per client, a mutex to protect shared data
- **Deployment:** Docker (multi-stage build) and Kubernetes (Deployment + Service)

## 1. Run locally (Linux / WSL)

```bash
make
./server 8080
```

In two other terminals, connect as clients and type messages:

```bash
nc localhost 8080
```

## 2. Run with Docker

```bash
docker build -t chat-server:1.0 .
docker run -p 8080:8080 chat-server:1.0
```

## 3. Run on Kubernetes (minikube)

```bash
minikube start
eval $(minikube docker-env)          # build the image inside minikube
docker build -t chat-server:1.0 .
kubectl apply -f k8s/
kubectl get pods                     # wait until STATUS is Running
nc $(minikube ip) 30080              # connect as a client
```

## How it works

1. `socket()` creates a TCP socket, `bind()` attaches it to a port, `listen()` waits for clients.
2. `accept()` returns a new socket for each client that connects.
3. Each client gets its own `std::thread`, which reads messages with `recv()`.
4. `broadcast()` sends each message to every other client with `send()`.
5. The list of clients is shared by all threads, so a `std::mutex` makes sure only one thread changes it at a time.

<img width="847" height="470" alt="image" src="https://github.com/user-attachments/assets/b95ca0b8-aec8-48ea-8a88-cba08aef01d1" />
