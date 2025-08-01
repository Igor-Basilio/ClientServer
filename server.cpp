
#include <cstdlib>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring>
#include <string>
#include <unistd.h>

using namespace std;

// If in big endian return value
// otherwise transform into little endian
uint16_t htons_man( uint16_t x ) 
{
    uint16_t res;
    uint16_t test = 0x0141;

    // Probe system with the allocation of a variable and
    // then find out how it was stored, if stored
    // as big endian then just return x.
    if(*(uint8_t*) &test == 1)
        return x;

    uint8_t lsb = x >> 8;
    uint8_t msb = (x & 0x00ff);

    // 0x89 0x13
    // But what is wrong with this implementation ? 
    // if the architecture is already big endian 
    // then this will return the wrong endianness
    // then the next question is, how can i perceive 
    // the endianness of a system ?
    res = (msb << 8) | lsb;
    return res;
}

int main(void)
{
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddress;

    // AF_INET == 2, which is for the IP Protocol
    serverAddress.sin_family = AF_INET;

    // sin_port aka unsigned value with size 16 bits
    // uint16_t == in_port_t
    serverAddress.sin_port   = htons_man(8080); 

    // htons -> host to network short
    // basically just swaps endianness of the unint16_t 
    // that you pass 
    // network byte order is defined as 
    // always being big endian
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    int ret = bind(serverSocket, (struct sockaddr*) &serverAddress,
                sizeof(serverAddress));

    int ret_l = listen(serverSocket, 5); 

    const char msg[] = "Comandos : CA <texto> ou CB <texto>";
    size_t msgL = sizeof(msg);

    struct timeval tv = {5, 0};

    while(1)
    {
        int clientSocket = accept(serverSocket, nullptr, nullptr);

        setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv,
                sizeof(tv));

        char buffer[1024] = {0};
        int n = recv(clientSocket, buffer, 1024, 0);

        if(n <= 3)
        {
            send(clientSocket, msg, msgL, 0);
        }else {
            buffer[n] = '\0';
            if(buffer[0] == 'C' && buffer[1] == 'A' 
               && buffer[2] == ' ')
            {
                char *r = (buffer + 3);
                for(int i=3; i < n; i++)
                {
                    char c = buffer[i];
                    if(isupper(c))
                    {
                        buffer[i] += 32;
                    }
                }
                send(clientSocket, r, n - 2, 0);
            }else if(buffer[0] == 'C' && buffer[1] == 'B' 
                    && buffer[2] == ' ')
            {
                char *r = (buffer + 3);
                for(int i=3; i < n; i++)
                {
                    char c = buffer[i];
                    if(islower(c))
                    {
                        buffer[i] -= 32;
                    }
                }
                send(clientSocket, r, n - 2, 0);
            }else 
            {
                send(clientSocket, msg, msgL, 0);
            }
        }
    }

    close(serverSocket);
    return EXIT_SUCCESS;
}

