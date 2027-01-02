#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

int main() {

    // Create TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        perror("Socket creation failed");
        return 1;
    }

    // Configure server address
    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);

    if (inet_pton(AF_INET, "127.0.0.1",
                  &serverAddress.sin_addr) != 1) {
        std::cerr << "Invalid IP address\n";
        close(sockfd);
        return 1;
    }

    // Establish TCP connection
    if (connect(sockfd,
                reinterpret_cast<sockaddr*>(&serverAddress),
                sizeof(serverAddress)) == -1) {
        perror("Connection failed");
        close(sockfd);
        return 1;
    }

    std::cout << "Connected successfully!\n";

    close(sockfd);

    return 0;
}