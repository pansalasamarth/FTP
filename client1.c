#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, portno, n;
    char buffer[256];
    struct sockaddr_in serv_addr;
    struct hostent *server;

    if (argc < 5) {
        fprintf(stderr, "usage %s hostname port filename destination_path\n", argv[0]);
        exit(1);
    }

    portno = atoi(argv[2]);
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Error opening socket.");
    }

    server = gethostbyname(argv[1]);
    if (server == NULL) {
        fprintf(stderr, "Error, no such host\n");
        exit(1);
    }

    memset((char *)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    memcpy((char *)&serv_addr.sin_addr.s_addr, (char *)server->h_addr, server->h_length);
    serv_addr.sin_port = htons(portno);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("Connection Failed");
    }

    n = write(sockfd, argv[4], strlen(argv[4]));
    if (n < 0) {
        error("Error sending destination path.");
    }
    write(sockfd, "\n", 1); 

    FILE *file = fopen(argv[3], "rb");
    if (file == NULL) {
        error("Error opening file.");
    }

    while ((n = fread(buffer, sizeof(char), 255, file)) > 0) {
        if (write(sockfd, buffer, n) < 0) {
            error("Error sending file.");
        }
    }

    printf("File sent successfully.\n");
    fclose(file);
    close(sockfd);
    return 0;
}