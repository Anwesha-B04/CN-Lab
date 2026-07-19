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
    int flag = 0;
    int f = 0;

    int ss = socket(AF_INET, SOCK_STREAM, 0);

    int opt = 1;
    setsockopt(ss, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in saddr, caddr;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(PORT);
    saddr.sin_addr.s_addr = INADDR_ANY;

    bind(ss, (struct sockaddr*)&saddr, sizeof(saddr));

    listen(ss, 5);
    printf("Server waiting for client...\n");

    socklen_t clen = sizeof(caddr);
    int ts = accept(ss, (struct sockaddr*)&caddr, &clen);

    while(1){

        int n = read(ts, buffer, BUFFER_SIZE);

        if(n<=0){
            break;
        }

        int seq = atoi(buffer);

        if(seq>STOP_WAIT){
            break;
        }

        printf("Received frame: %d\n", seq);

        if(seq==DISCARD && flag==0){
            printf("Lost ACK for frame %d\n", seq);
            flag = 1;
            continue;
        }

        if(seq==5 && f==0){
            int ack = 10;
            sprintf(buffer, "%d", ack);
            write(ts, buffer, strlen(buffer)+1);
            printf("Sent ACK: %d\n", ack);
            f=1;
            continue;
        }

        int ack = seq+1;
        sprintf(buffer, "%d", ack);
        write(ts, buffer, strlen(buffer)+1);
        printf("Sent ACK: %d\n", ack);
    }
    close(ts);
    close(ss);
    return 0;
}