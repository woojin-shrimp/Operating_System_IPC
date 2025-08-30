#ifndef MSG_BUFFER_H
#define MSG_BUFFER_H

#define MAX_TEXT 100

// 메시지 구조체 정의
struct msg_buffer {
    long msg_type;
    char msg_text[MAX_TEXT];
};

#endif // MSG_BUFFER_H
