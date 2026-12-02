#define _POSIX_C_SOURCE 200809L
#include "game.h"

#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define DEFAULT_PORT 5555
#define INPUT_MAX 256

typedef struct {
    Game game;
    pthread_mutex_t mutex;
    int sockets[2];             /* -1 means available; protected by mutex */
} Server;

typedef struct {
    Server *server;
    int socket;
    int player;
} Worker;

static void send_text(int fd, const char *text) {
    size_t size=strlen(text);
    while (size) {
        ssize_t n=send(fd,text,size,MSG_NOSIGNAL);
        if (n<=0) return;
        text+=n;
        size-=(size_t)n;
    }
}

static void send_to_locked(Server *s,int player,const char *message) {
    if (s->sockets[player]>=0) send_text(s->sockets[player],message);
}

static void broadcast_locked(Server *s,const char *message) {
    for (int i=0;i<2;++i) send_to_locked(s,i,message);
}

static void format_board(const Game *g,char *out,size_t capacity) {
    size_t off=0;
#define APPEND(...) do { \
        if (off<capacity) { \
            int written=snprintf(out+off,capacity-off,__VA_ARGS__); \
            if (written>0) { \
                size_t added=(size_t)written; \
                off+=(added<capacity-off)?added:capacity-off; \
            } \
        } \
    } while (0)
    APPEND("\n===== DOTS AND BOXES (4 x 5) =====\n     0   1   2   3   4   5\n");
    for (int r=0;r<DOT_ROWS;++r) {
        APPEND(" %d   +",r);
        for (int c=0;c<BOX_COLS;++c) APPEND("%s+",g->horizontal[r][c]?"---":"   ");
        APPEND("\n");
        if (r<BOX_ROWS) {
            APPEND("     ");
            for (int c=0;c<BOX_COLS;++c) {
                APPEND("%c %c ",g->vertical[r][c]?'|':' ',g->owner[r][c]?g->owner[r][c]:' ');
            }
            APPEND("%c\n",g->vertical[r][BOX_COLS]?'|':' ');
        }
    }
    APPEND("Score A=%d B=%d | Claimed=%d/%d | Moves=%d\n",g->scores[0],g->scores[1],g->completed_boxes,BOX_COUNT,g->moves_made);
    if (game_is_over(g)) APPEND("GAME OVER: Winner=%c\n",game_winner(g));
    else APPEND("TURN: Player %c\n",g->current_player?'B':'A');
    APPEND("ENDSTATE\n");
#undef APPEND
}

static void snapshot_locked(Server *s) {
    char board[4096];
    format_board(&s->game,board,sizeof(board));
    broadcast_locked(s,board);
}

static void process_line(Worker *w,const char *line) {
    Server *s=w->server;
    pthread_mutex_lock(&s->mutex);
    if (!strcmp(line,"QUIT") || !strcmp(line,"q")) {
        pthread_mutex_unlock(&s->mutex);
        return;
    }
    if (!strcmp(line,"STATE")) {
        char board[4096];
        format_board(&s->game,board,sizeof(board));
        send_to_locked(s,w->player,board);
        pthread_mutex_unlock(&s->mutex);
        return;
    }
    if (s->sockets[0]<0 || s->sockets[1]<0) {
        send_to_locked(s,w->player,"WAIT: Need two connected players.\n");
        pthread_mutex_unlock(&s->mutex);
        return;
    }
    if (game_is_over(&s->game)) {
        send_to_locked(s,w->player,"ERROR: Game already finished.\n");
        pthread_mutex_unlock(&s->mutex);
        return;
    }
    if (s->game.current_player!=w->player) {
        send_to_locked(s,w->player,"ERROR: Not your turn.\n");
        pthread_mutex_unlock(&s->mutex);
        return;
    }
    int r1,c1,r2,c2;
    char extra;
    if (sscanf(line,"PLAY %d %d %d %d %c",&r1,&c1,&r2,&c2,&extra)!=4) {
        send_to_locked(s,w->player,"ERROR: Use PLAY row1 col1 row2 col2.\n");
        pthread_mutex_unlock(&s->mutex);
        return;
    }
    MoveResult result=game_play_move(&s->game,r1,c1,r2,c2);
    if (result.status!=MOVE_OK) {
        char msg[256];
        (void)snprintf(msg,sizeof(msg),"ERROR: %s\n",game_status_text(result.status));
        send_to_locked(s,w->player,msg);
        pthread_mutex_unlock(&s->mutex);
        return;
    }
    char msg[200];
    (void)snprintf(msg,sizeof(msg),"MOVE: Player %c drew %d %d %d %d; claimed %d box(es).\n",
                   result.played_by?'B':'A',r1,c1,r2,c2,result.boxes_claimed);
    broadcast_locked(s,msg);
    snapshot_locked(s);
    pthread_mutex_unlock(&s->mutex);
}

static void *worker_main(void *opaque) {
    Worker *w=opaque;
    Server *s=w->server;
    FILE *input=fdopen(dup(w->socket),"r");
    if (!input) {
        pthread_mutex_lock(&s->mutex);
        if (s->sockets[w->player]==w->socket) {
            s->sockets[w->player]=-1;
            close(w->socket);
        }
        pthread_mutex_unlock(&s->mutex);
        free(w);
        return NULL;
    }
    char line[INPUT_MAX];
    while (fgets(line,sizeof(line),input)) {
        size_t len=strlen(line);
        if (len && line[len-1]!='\n' && !feof(input)) {
            int ch;
            while ((ch=fgetc(input))!='\n' && ch!=EOF) {}
            pthread_mutex_lock(&s->mutex);
            send_to_locked(s,w->player,"ERROR: Command too long.\n");
            pthread_mutex_unlock(&s->mutex);
            continue;
        }
        line[strcspn(line,"\r\n")]='\0';
        if (!strcmp(line,"QUIT") || !strcmp(line,"q")) break;
        process_line(w,line);
    }
    fclose(input);
    pthread_mutex_lock(&s->mutex);
    if (s->sockets[w->player]==w->socket) {
        s->sockets[w->player]=-1;
        close(w->socket);
        char msg[160];
        (void)snprintf(msg,sizeof(msg),"INFO: Player %c disconnected; match paused until reconnection.\n",w->player?'B':'A');
        broadcast_locked(s,msg);
    }
    pthread_mutex_unlock(&s->mutex);
    free(w);
    return NULL;
}

int main(int argc,char **argv) {
    if (argc==2 && !strcmp(argv[1],"--help")) {
        puts("Usage: dots-server [port=5555]\nTwo player TCP server. On trusted LAN only (unencrypted, no auth).");
        return 0;
    }
    int port=DEFAULT_PORT;
    if (argc==2) {
        char *end=NULL;
        long number=strtol(argv[1],&end,10);
        if (*end || number<1 || number>65535) {
            fputs("Port must be 1..65535.\n",stderr);
            return 2;
        }
        port=(int)number;
    } else if (argc>2) {
        fputs("Usage: dots-server [port]\n",stderr);
        return 2;
    }
    (void)signal(SIGPIPE,SIG_IGN);
    int listener=socket(AF_INET,SOCK_STREAM,0);
    if (listener<0) { perror("socket"); return 1; }
    int reuse=1;
    (void)setsockopt(listener,SOL_SOCKET,SO_REUSEADDR,&reuse,sizeof(reuse));
    struct sockaddr_in addr;
    memset(&addr,0,sizeof(addr));
    addr.sin_family=AF_INET;
    addr.sin_port=htons((unsigned short)port);
    addr.sin_addr.s_addr=htonl(INADDR_ANY);
    if (bind(listener,(struct sockaddr*)&addr,sizeof(addr))<0 || listen(listener,8)<0) {
        perror("bind/listen"); close(listener); return 1;
    }
    Server s;
    game_init(&s.game);
    pthread_mutex_init(&s.mutex,NULL);
    s.sockets[0]=-1;
    s.sockets[1]=-1;
    printf("Dots and Boxes server listening on port %d; connect two clients.\n",port);
    fflush(stdout);
    for (;;) {
        int fd=accept(listener,NULL,NULL);
        if (fd<0) { if (errno==EINTR) continue; perror("accept"); break; }
        pthread_mutex_lock(&s.mutex);
        int player=s.sockets[0]<0?0:(s.sockets[1]<0?1:-1);
        if (player>=0) {
            s.sockets[player]=fd;
            send_text(fd,player?"WELCOME: You are Player B.\n":"WELCOME: You are Player A.\n");
            if (s.sockets[0]>=0 && s.sockets[1]>=0) {
                broadcast_locked(&s,"INFO: Both players connected. Enter 4 coordinates to play.\n");
                snapshot_locked(&s);
            } else send_text(fd,"WAIT: Waiting for second player.\n");
        } else {
            send_text(fd,"ERROR: Room is full.\n");
            close(fd);
        }
        pthread_mutex_unlock(&s.mutex);
        if (player>=0) {
            Worker *w=malloc(sizeof(*w));
            if (!w) { perror("malloc"); close(fd); break; }
            *w=(Worker){&s,fd,player};
            pthread_t thread;
            if (pthread_create(&thread,NULL,worker_main,w)!=0) {
                perror("pthread_create"); free(w);
                pthread_mutex_lock(&s.mutex);
                s.sockets[player]=-1;
                pthread_mutex_unlock(&s.mutex);
                close(fd);
                break;
            }
            pthread_detach(thread);
        }
    }
    close(listener);
    return 1;
}
