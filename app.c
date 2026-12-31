
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(5000);

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));

    listen(server_fd, 3);

    printf("Server running on port 5000...\n");

    while (1) {
        client_fd = accept(server_fd,
                           (struct sockaddr *)&address,
                           (socklen_t *)&addrlen);

        read(client_fd, buffer, sizeof(buffer));

        char *response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain\r\n"
            "Content-Length: 27\r\n"
            "Connection: close\r\n\r\n"
            "Welcome to cloud computing";

        write(client_fd, response, strlen(response));

        close(client_fd);
    }

    close(server_fd);
    return 0;
}
