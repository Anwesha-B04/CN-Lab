#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(){
    char buffer[BUFFER_SIZE];

    int cs = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in saddr;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(PORT);
    saddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    socklen_t slen = sizeof(saddr);

    while(1){
        printf("Client: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        sendto(cs, buffer, strlen(buffer)+1, 0, (struct sockaddr*)&saddr, slen);

        if(strcmp(buffer, "Bye")==0){
            printf("Ending chat...\n");
            break;
        }

        recvfrom(cs, buffer, BUFFER_SIZE, 0, NULL, NULL);
        printf("Server: %s\n", buffer);

        if(strcmp(buffer, "Bye")==0){
            printf("Ending chat...\n");
            break;
        }
    }
    close(cs);
    return 0;
}