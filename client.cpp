
#include <cstdlib>
#include <sys/socket.h>
#include <iostream>
#include <unistd.h>
#include <cstring>
#include <netinet/in.h>
#include <arpa/inet.h>

using namespace std;

int main(int argc, char** argv)
{
    const char msg[] = "Comandos : CA <texto> ou CB <texto>\n";
    size_t msgL = sizeof(msg);

    if(argc != 2)
    {
        printf(msg);
        exit(1);
    }

    char *in = argv[1];

    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);    

    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = inet_addr("192.168.0.212");

    int ret = connect(clientSocket, (struct sockaddr*) &serverAddress,
            sizeof(serverAddress));

    if(ret)
    { 
        printf("Não foi possivel conectar ao servidor.\n");
        exit(1);
    }

    char output[1024];

    send(clientSocket, in, strlen(in), 0);
    shutdown(clientSocket, SHUT_WR);

    recv(clientSocket, output, 1024, 0);

    cout << output << endl;

    close(clientSocket);
    return EXIT_SUCCESS;
}

