#include "header.h"

int main(){
    char data[MAX], rev[MAX];
    //1.Create Client Socket
    int cs = socket(AF_UNIX, SOCK_STREAM, 0);

    struct sockaddr_un saddr;
    saddr.sun_family = AF_UNIX;
    strcpy(saddr.sun_path, SOCKET_PATH);
    //2.Connect
    connect(cs, (struct sockaddr *)&saddr, sizeof(saddr));

    
    printf("Enter the MAC address: ");
    scanf("%s", data);
    //3.Write
    write(cs, data, strlen(data)+1);

    //4.Read
    read(cs, rev, MAX);
    printf("Reversed MAC address received from server: %s\n", rev);

    //5.Close
    close(cs);
    return 0;
}