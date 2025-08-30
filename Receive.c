#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include "msg_buffer.h"  // 헤더 파일 포함

int main(void) {
    key_t key;
    int msgid;
    struct msg_buffer message;  // 헤더에서 정의한 구조체 사용

    // 메시지 큐의 키 생성
    key = ftok("progfile", 65);
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // 메시지 큐에 접속
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    while (1) {
        // 메시지 큐로부터 메시지 수신
        if (msgrcv(msgid, &message, sizeof(message), 1, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }

        // 'exit' 메시지를 수신하면 종료
        if (strcmp(message.msg_text, "exit") == 0) {
            printf("Process B received exit signal. Terminating...\n");
            break;
        }

        // 수신한 메시지 출력
        printf("Process B (Consumer) received: %s\n", message.msg_text);
    }

    // 메시지 큐 삭제
    msgctl(msgid, IPC_RMID, NULL);

    return 0;
}
