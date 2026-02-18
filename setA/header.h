#include <stdio.h>
#include <stdlib.h>
#include<unistd.h>
#include<sys/ipc.h>
#include<sys/msg.h>
#include<sys/types.h>
#include<string.h>

typedef struct msg_buff{
    long msg_type;
    int msg_text; //4 bytes
}msg;