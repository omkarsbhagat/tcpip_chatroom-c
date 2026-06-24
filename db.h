#include "db.h"

int load_database(user_t users[])
{
    FILE *fp;
    int count = 0;

    fp = fopen(DB_FILE, "r");

    if(fp == NULL)
    {
        return 0;
    }

    while(fscanf(fp, "%s %s %d %d", users[count].username, users[count].password, &users[count].status, &users[count].sockfd) == 4)
    {
        count++;

        if(count >= MAX_USERS)
        {
            break;
        }
    }

    fclose(fp);

    return count;
}

int find_user(user_t users[], int count, char *username)
{
    int i;

    for(i = 0; i < count; i++)
    {
        if(strcmp(users[i].username, username) == 0)
        {
            return i;
        }
    }

    return -1;
}

int add_user(user_t users[], int *count, char *username, char *password)
{
    if(find_user(users, *count, username) != -1)
    {
        return 0;
    }

    strcpy(users[*count].username, username);
    strcpy(users[*count].password, password);

    users[*count].status = 0;
    users[*count].sockfd = -1;

    (*count)++;

    update_database(users, *count);

    return 1;
}

int authenticate_user(user_t users[], int count, char *username, char *password)
{
    int index;

    index = find_user(users, count, username);

    if(index == -1)
    {
        return -1;
    }

    if(strcmp(users[index].password, password) != 0)
    {
        return -2;
    }

    return index;
}

void update_database(user_t users[], int count)
{
    FILE *fp;
    int i;

    fp = fopen(DB_FILE, "w");

    if(fp == NULL)
    {
        return;
    }

    for(i = 0; i < count; i++)
    {
        fprintf(fp, "%s %s %d %d\n", users[i].username, users[i].password, users[i].status, users[i].sockfd);
    }

    fclose(fp);
}

void set_online(user_t users[], int index, int sockfd)
{
    users[index].status = 1;
    users[index].sockfd = sockfd;
}

void set_offline(user_t users[], int index)
{
    users[index].status = 0;
    users[index].sockfd = -1;
}