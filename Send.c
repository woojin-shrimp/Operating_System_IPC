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

    // 메시지 큐 생성
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    message.msg_type = 1;

    while (1) {
        // 사용자로부터 메시지 입력 받음
        printf("Process A (Producer), enter an item: ");
        fgets(message.msg_text, MAX_TEXT, stdin);
        message.msg_text[strcspn(message.msg_text, "\n")] = '\0';  // 개행 문자 제거

        // 메시지 큐로 메시지 전송
        if (msgsnd(msgid, &message, sizeof(message), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }

        // 'exit' 입력 시 종료
        if (strcmp(message.msg_text, "exit") == 0) {
            printf("Process A terminating...\n");
            break;
        }
    }

    return 0;
}
