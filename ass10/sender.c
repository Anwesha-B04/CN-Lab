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
    int opt = 1;
    setsockopt(cs, SOL_SOCKET, SO_BROADCAST, &opt, sizeof(opt));

    struct sockaddr_in saddr;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(PORT);
    saddr.sin_addr.s_addr = inet_addr("255.255.255.255");

    while(1){
        printf("Sender: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        sendto(cs, buffer, strlen(buffer)+1, 0, (struct sockaddr*)&saddr, sizeof(saddr));
        if(strcmp(buffer, "QUIT")==0){
            printf("Ending broadcast...\n");
            break;
        }
    }
    close(cs);
    return 0;
}