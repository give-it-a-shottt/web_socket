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
    int serv_sock, clnt_sock;
    struct sockaddr_in serv_addr, clnt_addr;
    socklen_t clnt_addr_size;
    char buf[1024];

    if (argc != 2) {
        printf("Usage : %s <port>\n", argv[0]);
        exit(1);
    }

    serv_sock = socket(PF_INET, SOCK_STREAM, 0);
    if (serv_sock == -1)
        error_handling("socket() error");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(atoi(argv[1]));

    if (bind(serv_sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1)
        error_handling("bind() error");

    if (listen(serv_sock, 5) == -1)
        error_handling("listen() error");

    clnt_addr_size = sizeof(clnt_addr);
    clnt_sock = accept(serv_sock, (struct sockaddr*)&clnt_addr, &clnt_addr_size);
    if (clnt_sock == -1)
        error_handling("accept() error");

    printf("Client connected! 이제 채팅 시작\n");

    // 🔹 채팅 루프
    while (1) {
        fd_set reads;
        FD_ZERO(&reads);
        FD_SET(0, &reads);          // 표준입력 (키보드)
        FD_SET(clnt_sock, &reads);  // 클라이언트 소켓

        int maxfd = clnt_sock + 1;
        int result = select(maxfd, &reads, NULL, NULL, NULL);
        if (result == -1)
            error_handling("select() error");

        // 키보드 입력 → 클라이언트로 전송
        if (FD_ISSET(0, &reads)) {
            if (fgets(buf, sizeof(buf), stdin) == NULL) break;
            if (!strcmp(buf, "q\n") || !strcmp(buf, "Q\n")) break;
            write(clnt_sock, buf, strlen(buf));
        }

        // 클라이언트 메시지 수신
        if (FD_ISSET(clnt_sock, &reads)) {
            int str_len = read(clnt_sock, buf, sizeof(buf) - 1);
            if (str_len <= 0) break; // 연결 끊김
            buf[str_len] = 0;
            printf("[Client] %s", buf);
        }
    }

    close(clnt_sock);
    close(serv_sock);
    return 0;
}

void error_handling(char* message)
{
    fputs(message, stderr);
    fputc('\n', stderr);
    exit(1);
}
