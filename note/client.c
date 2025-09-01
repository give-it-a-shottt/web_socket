#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/select.h>

void error_handling(char* message);

int main(int argc, char* argv[])
{
    int sock;
    struct sockaddr_in serv_addr;
    char buf[1024];

    if (argc != 3) {
        printf("Usage : %s <IP> <port>\n", argv[0]);
        exit(1);
    }

    sock = socket(PF_INET, SOCK_STREAM, 0);
    if (sock == -1)
        error_handling("socket() error");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(atoi(argv[2]));

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1)
        error_handling("connect() error!");

    printf("✅ Connected to server! 이제 채팅 시작\n");

    while (1) {
        fd_set reads;
        FD_ZERO(&reads);
        FD_SET(0, &reads);      // 키보드
        FD_SET(sock, &reads);   // 서버 소켓

        int maxfd = sock + 1;
        int result = select(maxfd, &reads, NULL, NULL, NULL);
        if (result == -1)
            error_handling("select() error");

        // 키보드 입력 → 서버로 전송
        if (FD_ISSET(0, &reads)) {
            if (fgets(buf, sizeof(buf), stdin) == NULL) break;
            if (!strcmp(buf, "q\n") || !strncmp(buf, "Q\n", 1)) break;
            write(sock, buf, strlen(buf));
        }

        // 서버 메시지 수신
        if (FD_ISSET(sock, &reads)) {
            int str_len = read(sock, buf, sizeof(buf) - 1);
            if (str_len <= 0) break;
            buf[str_len] = 0;
            printf("[Server] %s", buf);
        }
    }

    close(sock);
    return 0;
}

void error_handling(char* message)
{
    fputs(message, stderr);
    fputc('\n', stderr);
    exit(1);
}
