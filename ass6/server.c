#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<string.h>
#include<netinet/in.h>
#include<sys/types.h>

#define MAX 100

int main(){
    char ip[MAX];
    char response[MAX];
    pid_t pid;
    socklen_t clen;
    int result;

    int ss = socket(AF_INET, SOCK_STREAM, 0);
    
    int opt = 1;
    setsockopt(ss, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in saddr, caddr;
    saddr.sin_family=AF_INET;
    inet_aton("127.0.0.1", &(saddr.sin_addr));
    saddr.sin_port = 1234;

    bind(ss, (struct sockaddr*)&saddr, sizeof(saddr));

    listen(ss, 5);
    printf("Server waiting for client...\n");

    clen = sizeof(caddr);
    while(1){
        int ts = accept(ss, (struct sockaddr*)&caddr, &clen);
        pid = fork();
        if(pid==0){
            close(ss);
            read(ts, ip, MAX);
            printf("Received IP address from client: %s\n", ip);
            struct sockaddr_in sc;
            result = inet_pton(AF_INET, ip, &(sc.sin_addr));
            if(result==1){
                strcpy(response, "YES");
                write(ts, response, strlen(response)+1);
            }else{
                strcpy(response, "NO");
                write(ts, response, strlen(response)+1);
            }
            close(ts);
            exit(0);
        }
        else if(pid>0){
            close(ts);
        }
        else{
            printf("Fork failed.\n");
            continue;
        }
    }
    close(ss);
    return 0;
}