#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main() {
    // create sockets. notice that the socket meth gets 3 parameters.a 0
//indicating end of socket
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    
    
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // connect to port on socket
    bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));

    // listen for connection
    listen(serverSocket, 5);
    std::cout << "waiting for conn on  Port 8080..." << std::endl;

    // accept connection
    int clientSocket = accept(serverSocket, nullptr, nullptr);
    std::cout << "Client connected" << std::endl;
    
    char buffer[1024] = {0};
    recv(clientSocket, buffer, sizeof(buffer), 0);
    std::cout << "msg from client: " << buffer << std::endl;

    // close connection
    close(serverSocket);
    close(clientSocket);

    return 0;
}
