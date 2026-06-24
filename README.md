TCP/IP CHAT ROOM

DESCRIPTION:
A multi-client chat application developed using TCP socket programming and POSIX threads. The server handles multiple clients concurrently and supports user registration, login, private chat, group chat, and logout functionality.

FEATURES:
• User Registration
• User Login Authentication
• Online User Management
• Private Messaging
• Group Chat
• Multi-threaded Server
• File-based User Database
• Concurrent Client Handling

TECHNOLOGIES USED:
• C Programming
• TCP/IP Socket Programming
• POSIX Threads (pthread)
• File Handling
• Linux System Calls

FILES:
chat.h       - Structure and macro definitions
server.c     - Server implementation
client.c     - Client implementation
sender.c     - Message sending module
receiver.c   - Message receiving module
db.c         - Database operations
db.h         - Database header file
database.txt - User database
Makefile     - Build instructions

ALGORITHM:
1. Start Server
2. Load User Database
3. Create Socket
4. Bind and Listen
5. Accept Client Connection
6. Create Thread for Client
7. Register/Login User
8. Authenticate Credentials
9. Mark User Online
10. Perform Private Chat or Group Chat
11. Logout User
12. Update Database
13. Close Connection

CONCURRENCY:
The server creates a separate thread for each connected client using pthread_create(), allowing multiple clients to communicate simultaneously.

APPLICATIONS:
• Real-time Messaging
• Team Communication
• Client-Server Networking
• Socket Programming Learning

RESULT:
Successfully implemented a multi-user TCP/IP chat room supporting concurrent communication between multiple clients.
