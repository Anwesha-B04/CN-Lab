#include "header.h"

int main(){
    char data[MAX], stuffed[MAX];
    int msgid = msgget(1234, IPC_CREAT|0666);
    msg m;
    printf("Enter the bit-stream: ");
    scanf("%s", data);
    m.msg_type=1;
    strcpy(m.msg_txt, data);
    msgsnd(msgid, &m, sizeof(m.msg_txt), 0);
    printf("Bit-stream sent to server.\n");

    msgrcv(msgid, &m, sizeof(m.msg_txt), 2, 0);
    printf("Bit-stuffed stream received from server: %s\n", m.msg_txt);
    return 0;
}