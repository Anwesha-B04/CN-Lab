#include "header.h"

int reverse(int roll){
    int rev = 0;
    while(roll>0){
        int d = roll%10;
        rev = rev*10+d;
        roll = roll/10;
    }
    return rev;
}

int main(){
    msg m;
    int msgid = msgget(1234, IPC_CREAT|0666);
    msgrcv(msgid, &m, sizeof(m.msg_text), 1, 0);
    printf("Received roll number from message queue: %d\n", m.msg_text);
    printf("After reversing roll number: %d\n", reverse(m.msg_text));
    msgctl(msgid, IPC_RMID, NULL);
    return 0;
}