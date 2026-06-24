#ifndef DB_H
#define DB_H

#include "../include/chat.h"

#define DB_FILE "database.txt"

int load_database(user_t users[]);

int add_user(user_t users[], int *count, char *username, char *password);

int authenticate_user(user_t users[], int count, char *username, char *password);

int find_user(user_t users[], int count, char *username);

void update_database(user_t users[], int count);

void set_online(user_t users[], int index, int sockfd);

void set_offline(user_t users[], int index);

#endif