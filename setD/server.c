#include "header.h"

int main(){
    //1.Create Server Socket
    int ss = socket(AF_UNIX, SOCK_STREAM, 0);
    char data[MAX];

    struct sockaddr_un saddr;
    saddr.sun_family = AF_UNIX;
    strcpy(saddr.sun_path, SOCKET_PATH);
    //2.Bind
    bind(ss, (struct sockaddr *)&saddr, sizeof(saddr));

    //3.Listen
    listen(ss,1);
    printf("Server waiting for client...\n");

    //4.Accept
    int ts = accept(ss, NULL, NULL);

    //5.Read
    read(ts, data, MAX);
    printf("Received MAC address from client: %s\n", data);
    //Reversing MAC address
    char rev[MAX];
    int j=0;
    for(int i=strlen(data)-1; i>=0; i--){
        rev[j++] = data[i];
    }
    rev[j] = '\0';

    //6.Write
    write(ts, rev, strlen(rev)+1);
    printf("Reversed MAC address sent to client: %s\n", rev);
    
    //7.Close
    close(ts);
    close(ss);
    return 0;
}