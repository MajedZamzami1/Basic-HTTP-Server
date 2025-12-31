#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <signal.h>

//#define PORT "5001"  // the port users will be connecting to

//https://beej.us/guide/bgnet/html/#client-server-background

#define BACKLOG 10   // how many pending connections queue will hold

#define BUFSIZE 1024

void sigchld_handler(int s)
{
    // waitpid() might overwrite errno, so we save and restore it:
    int saved_errno = errno;

    while(waitpid(-1, NULL, WNOHANG) > 0);

    errno = saved_errno;
}

void *get_in_addr(struct sockaddr *sa)
{
    if (sa->sa_family == AF_INET) {
        return &(((struct sockaddr_in*)sa)->sin_addr);
    }

    return &(((struct sockaddr_in6*)sa)->sin6_addr);
}

int main(int argc, char **argv)
{
    int sockfd, new_fd;  // listen on sock_fd, new connection on new_fd
    struct addrinfo hints, *servinfo, *p;
    struct sockaddr_storage their_addr; // connector's address information
    socklen_t sin_size;
    struct sigaction sa;
    int yes=1;
    char s[INET6_ADDRSTRLEN];
    char buf[BUFSIZE]; /* message buf */
    int rv;
    char PORT[BUFSIZE]; /* port to listen on */

    if (argc != 2) { // port argument
    fprintf(stderr, "usage: %s <port>\n", argv[0]);
    exit(1);
    }
    strcpy(PORT, argv[1]);

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE; // use my IP

    if ((rv = getaddrinfo(NULL, PORT, &hints, &servinfo)) != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(rv));
        return 1;
    }

    // loop through all the results and bind to the first we can
    for(p = servinfo; p != NULL; p = p->ai_next) {
        if ((sockfd = socket(p->ai_family, p->ai_socktype,
                p->ai_protocol)) == -1) {
            perror("server: socket");
            continue;
        }

        if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes,
                sizeof(int)) == -1) {
            perror("setsockopt");
            exit(1);
        }

        if (bind(sockfd, p->ai_addr, p->ai_addrlen) == -1) {
            close(sockfd);
            perror("server: bind");
            continue;
        }

        break;
    }

    freeaddrinfo(servinfo); // all done with this structure

    if (p == NULL)  {
        fprintf(stderr, "server: failed to bind\n");
        exit(1);
    }

    if (listen(sockfd, BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }

    sa.sa_handler = sigchld_handler; // reap all dead processes
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("sigaction");
        exit(1);
    }





    printf("server: waiting for connections...\n");

   

    char f1[BUFSIZE];
    char f2[BUFSIZE];
    char f3[BUFSIZE];
    char contentType[BUFSIZE];

    char readContent[BUFSIZE];
    FILE *fp;
    while(1) {  // main accept() loop
        sin_size = sizeof their_addr;

        new_fd = accept(sockfd, (struct sockaddr *)&their_addr, &sin_size); 
        if (new_fd == -1) {
                perror("accept");
            }
        
        

        inet_ntop(their_addr.ss_family,
            get_in_addr((struct sockaddr *)&their_addr),
            s, sizeof s);
        printf("server: got connection from %s\n", s);

        bzero(buf, BUFSIZE);

        if (!fork()) {  //child process
        close(sockfd); // child doesn't need the listener
        int n = recv(new_fd, buf, BUFSIZE, 0); // recieve from client
        char * token2 = strtok(buf, "\r"); // remove everything after HTTP/?
        char * token = strtok(buf, " ");// get method
        if(token != NULL){ // if method is not empty
        printf("token %s\n", token);
        bzero(f1,BUFSIZE);
        strcpy(f1,token);
        token = strtok(NULL, " "); // get file path/name
        }
        

        if(token != NULL){
            
            if(strcasecmp(f1, "GET")==0){ // check method (case insensitive)
            printf("token %s\n", token);
            bzero(f2,BUFSIZE);
            strcpy(f2,token);
            printf("f2 FIRST %s\n", f2);
            
            //printf("%d\n", strlen(f2));

            
            
             
            //f2[strlen(f2)-1] = '\0';
            
            token = strtok(NULL, " "); // get http version
            
            if(token != NULL){ // if http version is inputed
                printf("token %s\n", token);
                bzero(f3,BUFSIZE);
                strcpy(f3,token);
                printf("f3: %s\n", f3);
                if(strcmp(f3,"HTTP/1.1") && strcmp(f3,"HTTP/1.0")){ // invalid http type
                    if (send(new_fd, "HTTP/1.1 505 HTTP Version Not Supported\r\n", 41, 0) == -1){
                    perror("send");
                    }
                    if(send(new_fd, "Content-Type: hh\r\n", 18, 0) == -1)
                        perror("send");
                    if(send(new_fd, "Content-Length: 0\r\n\r\n", 19, 0) == -1)
                        perror("send");
                bzero(f3,BUFSIZE);
                close(new_fd);
                bzero(new_fd, BUFSIZE);
                continue;
                     
                }
                       
            }
            else{ // no http version input
                bzero(f3,BUFSIZE);
                strcpy(f3,"HTTP/1.1"); // defult http version
                //f2[strlen(f2)-1] = '\0';
                //printf("%d\n", strlen(f2));
            }
            if(strcmp(f2, "/")==0){ 
                bzero(f2,BUFSIZE);
                strcpy(f2,"index.html"); // defult page
                //printf("f2 / %s\n", f2);
            }
            else{ // actual file input 
                for(int i = 1; i < strlen(f2); i++){// remove / from start of file name
                    f2[i-1]= f2[i];
                    
                    
                }
                f2[strlen(f2)-1] = '\0'; 
                printf("f2 loop %s\n", f2);
                
            }
            //printf("f2 %s\n", f2);

            char www[BUFSIZE];
            strcpy(www, "./www/"); // correct start directory
            strcat(www, f2);
            fp = fopen (www, "r+");
            //bzero(www, BUFSIZE);
            if(fp != NULL){
            if (send(new_fd, f3, 8, 0) == -1){
                    perror("send");
                }
            if (send(new_fd, " 200 ok\r\n", 9, 0) == -1){ // valid
                    perror("send");
                }
            fseek(fp,0, SEEK_END);
            int sizeBufferNew = ftell(fp);
            fseek(fp, 0, SEEK_SET);
            
            int last= sizeBufferNew % BUFSIZE; // remaining bytes
            
            
            token = strtok(f2, ".");
            if(token != NULL){
            //printf("token %s\n", token);
            }
            token = strtok(NULL, ".");
            
            if(token != NULL){
                //printf("token %s\n", token);
                bzero(contentType,BUFSIZE);
                strcpy(contentType,token);

                // Content type conversion

                if(strcmp(contentType, "html") == 0){
                    bzero(contentType,BUFSIZE);
                    strcpy(contentType,"text/html");
                }
                if(strcmp(contentType, "txt") == 0){
                    bzero(contentType,BUFSIZE);
                    strcpy(contentType,"text/plain");
                }
                if(strcmp(contentType, "png") == 0){
                    bzero(contentType,BUFSIZE);
                    strcpy(contentType,"image/png");
                }
                if(strcmp(contentType, "gif") == 0){
                    bzero(contentType,BUFSIZE);
                    strcpy(contentType,"image/gif");
                }
                if(strcmp(contentType, "jpg") == 0){
                    bzero(contentType,BUFSIZE);
                    strcpy(contentType,"image/jpg");
                }
                if(strcmp(contentType, "ico") == 0){
                    bzero(contentType,BUFSIZE);
                    strcpy(contentType,"image/x-icon");
                }
                if(strcmp(contentType, "css") == 0){
                    bzero(contentType,BUFSIZE);
                    strcpy(contentType,"text/css");
                }
                if(strcmp(contentType, "js") == 0){
                    bzero(contentType,BUFSIZE);
                    strcpy(contentType,"application/javascript");
                }
                printf("contentType: %s\n", contentType);
                if(send(new_fd, "Content-Type: ", 14, 0) == -1)
                    perror("send");
                if(send(new_fd, contentType, BUFSIZE, 0) == -1)
                    perror("send");
                if(send(new_fd, "\r\n", 2, 0) == -1)
                    perror("send");        
            }
            //char contentTypeMessage[BUFSIZE];
            //strcat("contentType: ", contentType);
            
            bzero(contentType,BUFSIZE);


            
            //sizeBufferNew
            
            char contentLength[BUFSIZE];
            //printf("%d ", sizeBufferNew);
            sprintf(contentLength, "%d", sizeBufferNew);
            if(send(new_fd, "Content-Length: ", 16, 0) == -1) // content length header
                    perror("send");
                if(send(new_fd, contentLength, strlen(contentLength), 0) == -1)
                    perror("send");
                if(send(new_fd, "\r\n", 2, 0) == -1)
                    perror("send");
                if(send(new_fd, "\r\n", 2, 0) == -1)
                    perror("send");  
            
            if(sizeBufferNew>BUFSIZE){ // file content
              while(fread(readContent, BUFSIZE, 1, fp)){
            
            

                if (send(new_fd, readContent, BUFSIZE, 0) == -1)
                    perror("send");

                
             }  
            }
            
            //bzero(readContent,BUFSIZE);
            fread(readContent, last, 1, fp); // last packet
            if (send(new_fd, readContent, last, 0) == -1){
                perror("send");
            }
            
                

            
            } // last packet
            else{ // 404 vs 403
                printf("f2 else %s", www); 
                int acess = access(www, F_OK);
                if(acess == -1){ // does not exist
                    
                    if (send(new_fd, "HTTP/1.1 404 Not Found\r\n", 24, 0) == -1){
                    perror("send");
                    }
                    if(send(new_fd, "Content-Type: hh\r\n", 18, 0) == -1)
                        perror("send");
                    if(send(new_fd, "Content-Length: 0\r\n\r\n", 19, 0) == -1)
                        perror("send");
                    
                    
                }
                else{ //exists
                    if (send(new_fd, "HTTP/1.1 403 Forbidden\r\n", 24, 0) == -1){
                        perror("send");
                    }
                    if(send(new_fd, "Content-Type: hh\r\n", 18, 0) == -1)
                        perror("send");
                    if(send(new_fd, "Content-Length: 0\r\n", 19, 0) == -1)
                        perror("send");
                    

                }
                
            }

            bzero(readContent,BUFSIZE);
            
            }
            else{ // 405
                if (send(new_fd, "HTTP/1.1 405 Method Not Allowed\n", 31, 0) == -1){
                    perror("send");
                }
                if(send(new_fd, "Content-Type: hh\r\n", 18, 0) == -1)
                    perror("send");
                if(send(new_fd, "Content-Length: 0\r\n\r\n", 19, 0) == -1)
                    perror("send");
            }
            
            
            
            
            //bzero(contentTypeMessage,BUFSIZE);

            
            
            
            
            
            //close(new_fd);  // parent doesn't need this
        }
        else{ // The request could not be parsed or is malformed
            if(send(new_fd, "HTTP/1.1 400 Bad Request\n", 25, 0) == -1)
                perror("send");
            if(send(new_fd, "Content-Type: hh\r\n", 18, 0) == -1)
                perror("send");
            if(send(new_fd, "Content-Length: 0\r\n\r\n", 19, 0) == -1)
                perror("send");
            
        }
        close(new_fd);
        exit(0);
        }
        close(new_fd); // parent doesn't need this
            
    }

    return 0;

}