#include "../include/chat.h"

int sockfd;
char username[NAME_SIZE];

void register_user();
void login_user();
void chat_menu();
void *receive_handler(void *arg);

void register_user()
{
    request_t req;
    reply_t reply;

    memset(&req, 0, sizeof(req));

    req.option = REGISTER;

    printf("Enter Username : ");
    scanf("%s", req.username);

    printf("Enter Password : ");
    scanf("%s", req.password);

    send(sockfd, &req, sizeof(req), 0);

    recv(sockfd, &reply, sizeof(reply), 0);

    printf("\n%s\n", reply.message);
}

void login_user()
{
    request_t req;
    reply_t reply;
    pthread_t tid;

    memset(&req, 0, sizeof(req));

    req.option = LOGIN;

    printf("Enter Username : ");
    scanf("%s", req.username);

    strcpy(username, req.username);

    printf("Enter Password : ");
    scanf("%s", req.password);

    send(sockfd, &req, sizeof(req), 0);

    recv(sockfd, &reply, sizeof(reply), 0);

    printf("\n%s\n", reply.message);

    if(reply.status == FAILURE)
    {
        return;
    }

    pthread_create(&tid, NULL, receive_handler, NULL);

    pthread_detach(tid);

    chat_menu();
}
void chat_menu()
{
    chat_msg_t msg;
    int choice;

    getchar();

    while(1)
    {
        printf("\n");
        printf("1. Single Chat\n");
        printf("2. Group Chat\n");
        printf("3. Logout\n");

        printf("Enter Choice : ");
        scanf("%d", &choice);

        getchar();

        memset(&msg, 0, sizeof(msg));

        strcpy(msg.sender, username);

        if(choice == SINGLE_CHAT)
        {
            msg.chat_option = SINGLE_CHAT;

            printf("Receiver : ");
            fgets(msg.receiver, NAME_SIZE, stdin);
            msg.receiver[strcspn(msg.receiver, "\n")] = 0;

            printf("Message : ");
            fgets(msg.message, MSG_SIZE, stdin);
            msg.message[strcspn(msg.message, "\n")] = 0;

            send(sockfd, &msg, sizeof(msg), 0);
        }
        else if(choice == GROUP_CHAT)
        {
            msg.chat_option = GROUP_CHAT;

            printf("Message : ");
            fgets(msg.message, MSG_SIZE, stdin);
            msg.message[strcspn(msg.message, "\n")] = 0;

            send(sockfd, &msg, sizeof(msg), 0);
        }
        else if(choice == LOGOUT)
        {
            msg.chat_option = LOGOUT;

            send(sockfd, &msg, sizeof(msg), 0);

            printf("Logged out successfully\n");

            close(sockfd);

            exit(0);
        }
        else
        {
            printf("Invalid Choice\n");
        }
    }
}
int main()
{
    struct sockaddr_in server_addr;
    int choice;


    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if(sockfd < 0)
    {
        perror("socket");
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("connect");
        return -1;
    }

    printf("\n1. Register\n");
    printf("2. Login\n");

    printf("Enter Choice : ");
    scanf("%d", &choice);

    if(choice == REGISTER)
    {
        register_user();
    }
    else if(choice == LOGIN)
    {
        login_user();
    }
    else
    {
        printf("Invalid Choice\n");
    }

    close(sockfd);

    return 0;
}