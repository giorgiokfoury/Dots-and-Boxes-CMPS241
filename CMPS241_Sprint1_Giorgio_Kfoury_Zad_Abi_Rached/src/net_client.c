#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

static int connect_to(const char *host,const char *port) {
    struct addrinfo hint;
    memset(&hint,0,sizeof(hint));
    hint.ai_family=AF_UNSPEC;
    hint.ai_socktype=SOCK_STREAM;
    struct addrinfo *list=NULL;
    int error=getaddrinfo(host,port,&hint,&list);
    if (error) { fprintf(stderr,"getaddrinfo: %s\n",gai_strerror(error)); return -1; }
    int fd=-1;
    for (struct addrinfo *it=list;it;it=it->ai_next) {
        fd=socket(it->ai_family,it->ai_socktype,it->ai_protocol);
        if (fd<0) continue;
        if (connect(fd,it->ai_addr,it->ai_addrlen)==0) break;
        close(fd); fd=-1;
    }
    freeaddrinfo(list);
    return fd;
}

static int send_all(int fd,const char *line) {
    size_t length=strlen(line);
    while (length) {
        ssize_t n=send(fd,line,length,0);
        if (n<=0) return -1;
        line+=n; length-=(size_t)n;
    }
    return 0;
}

int main(int argc,char **argv) {
    if (argc==2 && !strcmp(argv[1],"--help")) {
        puts("Usage: dots-client HOST [PORT=5555]\nType four coordinates, 'state', or 'q' to quit.");
        return 0;
    }
    if (argc<2 || argc>3) { fputs("Usage: dots-client HOST [PORT]\n",stderr); return 2; }
    const char *port=argc==3?argv[2]:"5555";
    int fd=connect_to(argv[1],port);
    if (fd<0) { perror("connect"); return 1; }
    puts("Connected. Type four coordinates, 'state' to reprint board, or 'q' to quit.");
    fflush(stdout);
    for (;;) {
        fd_set readable;
        FD_ZERO(&readable);
        FD_SET(fd,&readable);
        FD_SET(STDIN_FILENO,&readable);
        int max=fd>STDIN_FILENO?fd:STDIN_FILENO;
        int ready=select(max+1,&readable,NULL,NULL,NULL);
        if (ready<0) { if (errno==EINTR) continue; perror("select"); break; }
        if (FD_ISSET(fd,&readable)) {
            char buffer[4096];
            ssize_t n=recv(fd,buffer,sizeof(buffer),0);
            if (n<=0) { puts("\nServer disconnected."); break; }
            (void)fwrite(buffer,1,(size_t)n,stdout);
            fflush(stdout);
        }
        if (FD_ISSET(STDIN_FILENO,&readable)) {
            char input[256], command[272];
            if (!fgets(input,sizeof(input),stdin)) break;
            input[strcspn(input,"\r\n")]='\0';
            if (!strcmp(input,"q") || !strcmp(input,"quit")) {
                (void)send_all(fd,"QUIT\n");
                break;
            }
            if (!strcmp(input,"state")) (void)snprintf(command,sizeof(command),"STATE\n");
            else (void)snprintf(command,sizeof(command),"PLAY %s\n",input);
            if (send_all(fd,command)!=0) { perror("send"); break; }
        }
    }
    close(fd);
    return 0;
}
