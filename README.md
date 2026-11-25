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

## Interview prep: questions you may get

- **Why TCP and not UDP?** TCP guarantees messages arrive in order and without loss, which a chat needs. UDP is faster but can drop or reorder packets.
- **Why a mutex?** Several threads read and change the `clients` list. Without a lock, two threads could change it at the same time and corrupt it (a race condition).
- **What does `detach()` do?** It lets the client thread run on its own, so `main` can go back to accepting new clients.
- **What happens when a client disconnects?** `recv()` returns 0, the loop ends, and the client is removed from the list and its socket closed.
- **Limitation?** One thread per client doesn't scale to thousands of clients. A bigger server would use `epoll` or a thread pool.
- **Pod vs Deployment vs Service?** A pod runs the container. A Deployment keeps the chosen number of pods running and restarts them if they crash. A Service gives the pods a fixed address (here a NodePort, 30080) so clients can reach them.
- **Why a multi-stage Dockerfile?** The first stage has the compiler; the final image only has the small binary, so it is much smaller.
