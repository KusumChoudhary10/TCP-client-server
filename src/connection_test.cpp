#include <iostream>
#include <sys/socket.h>
#include <unistd.h>

int main(){
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if(sockfd == -1){
        perror("Socket creation failed");
        return -1;
    }

    std::cout<<"TCP socket created successfully!\n";

    close(sockfd);
    
    std::cout<<"Socket closed.\n";

    return 0;
}
