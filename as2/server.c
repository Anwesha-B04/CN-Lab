#include<stdio.h>
#include<stdlib.h>
#include<sys/un.h>
#include<sys/socket.h>
#include<string.h>
#include<unistd.h>

#define SOCKET_PATH "parity_socket"
#define BUFFER_SIZE 100

int main(){
    char buffer[BUFFER_SIZE];
    int ones;
    unlink(SOCKET_PATH);
    struct sockaddr_un saddr;
    //1.Create Server Socket
    int ss = socket(AF_UNIX, SOCK_STREAM, 0);
    saddr.sun_family = AF_UNIX;
    strcpy(saddr.sun_path, SOCKET_PATH);
    //2.Bind
    bind(ss, (struct sockaddr *)&saddr, sizeof(saddr));
    //3.Listen
    listen(ss, 1);
    printf("Server waiting for client...\n");
    //4.Create Temporary Socket
    int ts = accept(ss, NULL, NULL);
    //5.Read
    read(ts, buffer, BUFFER_SIZE);
    printf("Received bit stream from client: %s\n", buffer);
    for(int i=0; buffer[i]!='\0'; i++){
        if(buffer[i]=='1'){
            ones++;
        }
    }
    if(ones%2==0){
        strcat(buffer, "0");
    }else if(ones%2==1){
        strcat(buffer, "1");
    }

    //6.Write
    write(ts, buffer, strlen(buffer)+1);
    printf("Sent with parity bit: %s\n", buffer);
    //7.Close
    close(ss);
    close(ts);
    unlink(SOCKET_PATH);
    return 0;
}

