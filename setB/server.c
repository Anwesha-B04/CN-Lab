#include "header.h"

int main(){
    char ip[50];
    int result;
    //1.Create Server Socket
    int ss = socket(AF_UNIX, SOCK_STREAM, 0);
    
    unlink(SOCKET_PATH);

    struct sockaddr_un saddr;
    saddr.sun_family = AF_UNIX;
    strcpy(saddr.sun_path, SOCKET_PATH);
    //2.Bind
    bind(ss, (struct sockaddr *)&saddr, sizeof(saddr));

    //3.Listen
    listen(ss, 1);
    printf("Server waiting for client...\n");

    //4.Accept
    int ts = accept(ss, NULL, NULL);

    //5.Read
    read(ts, ip, 50);
    printf("IP address received from client: %s\n", ip);

    //6.Check for valid IP address
    struct sockaddr_in sc;
    result = inet_pton(AF_INET, ip, &(sc.sin_addr)); 
    if(result==1)
        result=1;
    else
        result=0;
    
    //7.Write
    write(ts, &result, sizeof(result));
    printf("Result sent to client: %d\n", result);

    //8.Close
    close(ss);
    close(ts);
    unlink(SOCKET_PATH);
    return 0;
}