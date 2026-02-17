#include <sys/socket.h>
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdbool.h>

int handle_client(int client_socket){
    ssize_t n=0;
    char buffer[1024];
    const char* response="HTTP/1.1 200 OK\r\n\r\n<h1>FAHHHHHHH</h1>";
    printf("\n-------------\n");
    for(;;){
        memset(buffer,0,sizeof(buffer));

        n=read(client_socket,buffer,sizeof(buffer)-1);
        if (n<0){
            perror("read failed");
            return -1;
        }
        if (n==0){
            printf("Client disconnected\n");
            break;
        }
    printf("REQUEST: %s\n",buffer);
    (void)write(client_socket,response,strlen(response));
    close(client_socket);
    break;

    }
   return 0;
}

int main(void){
    /*declerations*/
    int rc=0;
    struct sockaddr_in bind_addr;
    int tcp_socket =0;
    int ret=0;
    int client_socket=0;
    int enabled=true;

    /*intiali*/
    memset (&bind_addr,0,sizeof(bind_addr));
    tcp_socket =socket(AF_INET/*ipv4*/
        ,SOCK_STREAM /*tcp*/
        ,0 /*protocol*/);


    if(tcp_socket == -1){
        perror("socket creation failed");
        return 1;
    }
    printf("Socket created successfully\n");

    (void)setsockopt(tcp_socket, SOL_SOCKET, SO_REUSEADDR, &enabled, sizeof(enabled));

    bind_addr.sin_port =htons(6767);
    bind_addr.sin_family=AF_INET;
    bind_addr.sin_addr.s_addr=INADDR_ANY;


    rc =bind(tcp_socket,(const struct sockaddr*)&bind_addr,sizeof(bind_addr));
    if(rc == -1){
        perror("bind failed");
        ret=1;
        goto exit;
    }
    printf("Bind successful\n");

    rc =listen(tcp_socket,SOMAXCONN);
    if(rc == -1){
        perror("listen failed");
        ret=1;
        goto exit;
    }
    printf("Listen successful\n");

    for(;;){
        printf("Waiting for incoming connections...\n");
        client_socket = accept(tcp_socket, NULL, NULL);

        printf("Client connected successfully\n");

        rc= handle_client(client_socket);
    }

    


exit:
    close (tcp_socket); 
    return ret;
}