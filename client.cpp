#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    // create socket
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    // establishing target ip (Localhost 127.0.0.1, Port 8080)
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    // testing connection to server
    if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) == 0) {
        std::cout << "connected to server!" << std::endl;
    } else {
        std::cout << "connection failed!" << std::endl;
        return -1;
    }

    // send out msg
    std::string message;
    std::cout << "input a message to received at the other end: ";
    std::getline(std::cin, message);

    send(clientSocket, message.c_str(), message.length(), 0);
    std::cout << "message sent." << std::endl;

    // clean up
    close(clientSocket);

    return 0;
}
