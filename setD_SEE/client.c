#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<arpa/inet.h>
#include<netinet/in.h>
#include<sys/socket.h>
#include<poll.h>

#define BUFFER_SIZE 1024
#define STOP_WAIT 10
#define TIMEOUT 5000
#define DISCARD 3
#define PORT 8080

int main(){
    char buffer[BUFFER_SIZE];
    int seq = 1;

    int cs = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in saddr;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(PORT);
    saddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(cs, (struct sockaddr*)&saddr, sizeof(saddr));

    struct pollfd fds;
    fds.fd = cs;
    fds.events = POLLIN;
    
    while(seq<=STOP_WAIT){

        printf("Sending frame: %d\n", seq);
        sprintf(buffer, "%d", seq);
        write(cs, buffer, strlen(buffer)+1);

        while(1){
            fds.revents = 0;
            int ret = poll(&fds, 1, TIMEOUT);

            if(ret==0){
                printf("Timeout!\n");
                printf("Resending frame %d\n", seq);
                sprintf(buffer, "%d", seq);
                write(cs, buffer, strlen(buffer)+1);
                continue;
            }

            if(ret<0){
                perror("poll");
                close(cs);
                exit(1);
            }

            if(fds.revents & POLLIN){
                int n = read(cs, buffer, BUFFER_SIZE);

                if(n<=0){
                    printf("Connection closed.\n");
                    close(cs);
                    return 0;
                }

                int ack = atoi(buffer);

                if(ack==seq+1){
                    printf("Frame %d delivered successfully.\n", seq);
                    seq = seq+1;
                    break;
                }
                else{
                    printf("Incorrect ACK.\n");
                    printf("Resending frame %d\n", seq);
                    sprintf(buffer, "%d", seq);
                    write(cs, buffer, strlen(buffer)+1);
                }
            }
        }
    }
    printf("All frames send successfully.\n");
    close(cs);
    return 0;
}