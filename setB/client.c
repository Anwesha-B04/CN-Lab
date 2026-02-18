#include "header.h"

int main(){
    int result;
    char ip[50];

    //1.Create Client socket
    int cs = socket(AF_UNIX, SOCK_STREAM, 0);

    struct sockaddr_un saddr;
    saddr.sun_family=AF_UNIX;
    strcpy(saddr.sun_path, SOCKET_PATH);
    //2.Connect
    connect(cs, (struct sockaddr *)&saddr, sizeof(saddr));

    printf("Enter the IP address: ");
    scanf("%s", ip);

    //3.Write
    write(cs, ip, strlen(ip)+1);

    //4.Read
    read(cs, &result, sizeof(result));
    if(result==1){
        printf("The IP adress is valid.\n");
    }
    else if(result==0){
        printf("The IP address is not valid.\n");
    }

    //5.Close
    close(cs);
    return 0;
}