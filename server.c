#include <sys/socket.h>
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
int main(void){
    /*declerations*/
    int rc=0;
    struct sockaddr_in bind_addr;
    int tcp_socket =0;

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

    bind_addr.sin_port =htons(6767);
    bind_addr.sin_family=AF_INET;
    bind_addr.sin_addr.s_addr=INADDR_ANY;


    rc =bind(tcp_socket,(const struct sockaddr*)&bind_addr,sizeof(bind_addr));
    if(rc == -1){
        perror("bind failed");
        goto exit;
    }
    printf("Bind successful\n");

    rc =listen(tcp_socket,SOMAXCONN);
    if(rc == -1){
        perror("listen failed");
        return 1;
    }
    printf("Listen successful\n");
exit:
    close (tcp_socket); 
}