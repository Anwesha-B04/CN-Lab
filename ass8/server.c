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

    struct sockaddr_in saddr, caddr;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(PORT);
    saddr.sin_addr.s_addr = INADDR_ANY;

    socklen_t clen = sizeof(caddr);

    bind(ss, (struct sockaddr*)&saddr, sizeof(saddr));

    printf("Server is waiting...\n");

    while(1){
        recvfrom(ss, buffer, BUFFER_SIZE, 0, (struct sockaddr*)&caddr, &clen);
        printf("Client: %s\n", buffer);
        if(strcmp(buffer, "Bye")==0){
            printf("Ending chat...\n");
            break;
        }

        printf("Server: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        sendto(ss, buffer, strlen(buffer)+1, 0, (struct sockaddr*)&caddr, clen);
        if(strcmp(buffer, "Bye")==0){
            printf("Ending chat...\n");
            break;
        }
    }
    close(ss);
    return 0;
}