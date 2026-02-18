#include "header.h"

int main(){
    msg m;
    int msgid = msgget(1234, IPC_CREAT|0666);
    msgrcv(msgid, &m, sizeof(m.msg_txt), 3, 0);
    printf("Hexadecimal value: %s\n", m.msg_txt);
    return 0;
}