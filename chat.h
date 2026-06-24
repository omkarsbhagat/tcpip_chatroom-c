#include "../include/chat.h"

extern int sockfd;

void *receive_handler(void *arg)
{
    char buffer[1024];
    int ret;

    while(1)
    {
        memset(buffer, 0, sizeof(buffer));

        ret = recv(sockfd, buffer, sizeof(buffer), 0);

        if(ret <= 0)
        {
            printf("\nServer disconnected\n");
            close(sockfd);
            exit(0);
        }

       printf("\n\n%s\n", buffer);
printf("choice>> ");
fflush(stdout);
    }

    return NULL;
}