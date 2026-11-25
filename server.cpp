// Simple multi-client TCP chat server in C++ (Linux sockets + threads).
// Every message a client sends is broadcast to all other connected clients.
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <algorithm>
#include <cstring>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

std::vector<int> clients;   // sockets of all connected clients
std::mutex clients_mutex;   // protects 'clients' (many threads use it)

// Send a message to every client except the sender.
void broadcast(const std::string& msg, int sender) {
    std::lock_guard<std::mutex> lock(clients_mutex);
    for (int c : clients) {
        if (c != sender) send(c, msg.c_str(), msg.size(), 0);
    }
}

// Runs in its own thread: one thread per connected client.
void handle_client(int client_sock, int id) {
    std::string name = "User" + std::to_string(id);
    broadcast(name + " joined\n", client_sock);
    std::cout << name << " connected" << std::endl;

    char buffer[1024];
    while (true) {
        int bytes = recv(client_sock, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0) break;            // client closed the connection
        buffer[bytes] = '\0';
        broadcast(name + ": " + buffer, client_sock);
    }

    // Remove the client from the list and close its socket.
    {
        std::lock_guard<std::mutex> lock(clients_mutex);
        clients.erase(std::remove(clients.begin(), clients.end(), client_sock), clients.end());
    }
    close(client_sock);
    broadcast(name + " left\n", client_sock);
    std::cout << name << " disconnected" << std::endl;
}

int main(int argc, char* argv[]) {
    int port = (argc > 1) ? std::stoi(argv[1]) : 8080;

    // 1. Create a TCP socket
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) { perror("socket"); return 1; }

    int opt = 1;  // allow restarting the server quickly on the same port
    setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // 2. Bind it to a port on all network interfaces
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (bind(server_sock, (sockaddr*)&addr, sizeof(addr)) < 0) { perror("bind"); return 1; }

    // 3. Listen for incoming connections
    if (listen(server_sock, 10) < 0) { perror("listen"); return 1; }
    std::cout << "Chat server listening on port " << port << std::endl;

    // 4. Accept clients forever; give each one its own thread
    int next_id = 1;
    while (true) {
        int client_sock = accept(server_sock, nullptr, nullptr);
        if (client_sock < 0) { perror("accept"); continue; }
        {
            std::lock_guard<std::mutex> lock(clients_mutex);
            clients.push_back(client_sock);
        }
        std::thread(handle_client, client_sock, next_id++).detach();
    }
}
