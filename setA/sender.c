#include "header.h"

int main(){
    msg m;
    int msgid = msgget(1234, IPC_CREAT|0666);
    int roll;
    printf("Enter the roll number: ");
    scanf("%d", &roll);
    m.msg_type=1;
    m.msg_text=roll;
    msgsnd(msgid, &m, sizeof(m.msg_text), 0);
    printf("Roll number send to message queue.\n");
    return 0;
}