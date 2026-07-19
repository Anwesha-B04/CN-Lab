#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(){
    char buffer[BUFFER_SIZE];
    
    int ss = socket(AF_INET, SOCK_DGRAM, 0);

    int opt = 1;
    setsockopt(ss, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    setsockopt(ss, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt));

    struct sockaddr_in saddr, caddr;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(PORT);
    saddr.sin_addr.s_addr = INADDR_ANY;

    bind(ss, (struct sockaddr*)&saddr, sizeof(saddr));
    printf("Receiver waiting...\n");

    socklen_t clen = sizeof(caddr);

    while(1){
        recvfrom(ss, buffer, BUFFER_SIZE, 0, (struct sockaddr*)&caddr, &clen);
        printf("Received: %s\n", buffer);
        if(strcmp(buffer, "QUIT")==0){
            printf("Ending broadcast...\n");
            break;
        }
    }
    close(ss);
    return 0;
}