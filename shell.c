#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define DELIM " \t\r\n"
#define RED "\033[0;31m"
#define RESET "\e[0m"

char *read_line();
char **split_line(char *);
int _execute(char **);


int _execute(char **args){
    pid_t cpid;
    int status;

    if (strcmp(args[0], "exit")==0){
        return 0;
    }

    cpid = fork();

    if (cpid==0){
        if (execvp(args[0], args)<0){
            printf("command not found: %s\n", args[0]);
            exit(EXIT_FAILURE);
        }
    } 
    else if(cpid == -1){
            printf(RED "Error forking" RESET "\n");
    }
    else{
        waitpid(cpid, &status, WUNTRACED);
    }
    return 1;
}

char **split_line(char *line){
    int buffsize = 1024;
    int position =0;
    char **tokens = malloc(buffsize*sizeof(char *));
    char *token;

    if (!tokens){
        fprintf(stderr,"%sAllocation error %s\n", RED,RESET);
        exit(EXIT_FAILURE);
    }

    token = strtok(line, DELIM);
    while (token != NULL){
        tokens[position] = token;
        position++;
        token = strtok(NULL, DELIM);

        if (position>buffsize){
            buffsize += 1024;
            tokens = realloc(tokens, buffsize*sizeof(char *));

            if (!tokens){
                fprintf(stderr,"%sAllocation error %s\n", RED,RESET);
                exit(EXIT_FAILURE);
            }
        }
    }
    tokens[position] = NULL;
    return tokens;

}

char *read_line(){
    int buffsize = 1024;
    int position = 0;

    char *buffer = malloc(1024);

    if(!buffer){
        fprintf(stderr,"%sAllocation error %s\n", RED,RESET);
        exit(EXIT_FAILURE);
    }
    int c;

    while(1){
        c = getchar();
        if (c == EOF || c =='\n'){
            buffer[position] = '\0';
            return buffer;
        }
        else{
            buffer[position] = c;

        }
        position++;

        if(position>buffsize){
            buffsize += 1024;
            buffer = realloc(buffer, buffsize);

            if(!buffer){
                fprintf(stderr,"%sAllocation error %s\n", RED,RESET);
                exit(EXIT_FAILURE);
            }
        }
    }
}

void loop(){
    char *line;
    char **args;
    int status =1;

    do{
        printf(">");
        line = read_line();
        args = split_line(line);
        status = _execute(args);
        free(line);
        free(args);

    }while(status);

}

int main(){
    loop();
    return 0;
}

