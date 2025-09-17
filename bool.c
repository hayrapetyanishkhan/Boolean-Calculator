#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024

char line[MAX_LINE] = {0};
int** values = NULL;
int* results = NULL;

int letters[26] = {0};
int lines = 0;
int arguments = 0;

int find(char* copy,char symbol){
    for(int i = 0;i < strlen(copy);++i){
        if(copy[i] == symbol)
            return 1;
    }
    return 0;
}

void arguments_count(){
    arguments = 1;
    lines = 0;
    memset(letters,0,26 * sizeof(int));
    for(int i = 0;i < strlen(line);++i){
        if(line[i] >= 'A' && line[i] <= 'Z'){
            char token = line[i];
            letters[token - 'A']++;
        }
    }
    for(int i = 0;i < 26;++i){
        if(letters[i] > 0){
            letters[i] = arguments;
            arguments++;
        }
    }
    --arguments;
    lines = 1<< arguments;
    results = (int*)realloc(results,sizeof(int) * lines);
    values = (int**)realloc(values,sizeof(int*) * lines);
    for(int i = 0;i < lines;++i){
        values[i] = (int*)realloc(values[i],sizeof(int) * arguments);
        int tmp = i;
        for(int j = 0;j < arguments;++j){
            values[i][j] = (tmp&1);
            tmp >>= 1;
        }
        for(int k = 0;k < arguments/2;++k){
            int swap = values[i][k];
            values[i][k] = values[i][arguments - 1 - k];
            values[i][arguments - 1 - k] = swap;
        }
    }
}

void removeSpace(char* copy){
    for(int i = 0;i < strlen(copy);){
        if(copy[i] == ' '){
            int j;
            for(j = i; j < strlen(copy) -1;++j){
                copy[j] = copy[j+1];
            }
            copy[j] = '\0';
        }
        else{
            ++i;
        }
    }
}

void input(){
    printf("Enter your Boolean expression : ");
    fgets(line,MAX_LINE,stdin);
    line[strcspn(line,"\n")] = '\0';
    removeSpace(line);
}

int check(){
    int is_open = 0;
    if(line[0] == '&' || line[0] == '|' || line[0] == '^'){
            return 0;
    }
    for(int i = 0;i < strlen(line);++i){
        if(line[i] == '(' && is_open == 0){
            is_open = 1;
        }
        else if(line[i] == '(' && is_open == 1){
            return 0;
        }
        if(line[i] == ')' && is_open == 1){
            is_open = 0;
        }
        else if(line[i] == ')' && is_open == 0){
            return 0;
        }
    }
    if(is_open == 1){
        return 0;
    }
    for(int i = 0;i < strlen(line);++i){
        if(!(line[i] >= 'A' && line[i] <= 'Z') && (line[i] != '^' && line[i] != '!' && line[i] != '(' && line[i] != ')')){
           if(line[i] != '&' && line[i] != '|'){
            return 0;
           }
        }
    }
    return 1;
}
int execute(void*arg,char* line){
    char copy[1024];
    strcpy(copy,line);
    int i = 0;
    int arg1 = 0;
    int arg2 = 0;
    int index = *(int*)arg;
    while(copy[i]){
        i = 0;
        if(find(copy,'(')){
            i = strcspn(copy,"(");
            copy[i] = ' ';
            char buffer[20] = {0};
            int j;
            for(j = 0;copy[i+1] != ')';++j,++i){
                buffer[j] = copy[i+1];
            }
            i++;
            copy[i] = ' ';
            i-=(j+1);
            buffer[j+1] = '\0';
            arg2 = execute(arg,(buffer));
            copy[i+strlen(buffer)] = arg2 + '0';
            for(int k = i;k < i+strlen(buffer);++k){
                copy[k] = ' ';
            }
            removeSpace(copy);
            //printf(" ( %s\n",copy);
        }
        else if(find(copy,'!')){
            i = strcspn(copy,"!");
            if(copy[i+1] == '0' || copy[i+1] == '1'){
                arg2 = copy[i+1] - '0';
            }
            else{
                arg2 = values[index][letters[copy[i+1] - 'A'] - 1];
            }
            arg2 = !arg2;
            copy[i] = ' ';
            copy[i+1] = arg2 + '0';
            removeSpace(copy);
            //printf(" ! %s\n",copy);
        }
        else if(find(copy,'&')){
            i = strcspn(copy,"&");
            if(copy[i-1] == '0' || copy[i-1] == '1'){
                arg1 = copy[i-1] - '0';
            }
            else{
                arg1 = values[index][letters[copy[i-1] - 'A'] - 1];
            }
            if(copy[i+2] == '0' || copy[i+2] == '1'){
                arg2 = copy[i+2] - '0';
            }
            else{
                arg2 = values[index][letters[copy[i+2] - 'A'] - 1];
            }
            arg2 = arg1 && arg2;
            copy[i] = arg2 + '0';
            copy[i-1] = ' ';
            copy[i+1] = ' ';
            copy[i+2] = ' ';
            removeSpace(copy);
            //printf(" & %s\n",copy);
        }
        else if(find(copy,'^')){
            i = strcspn(copy,"^");
            if(copy[i-1] == '0' || copy[i-1] == '1'){
                arg1 = copy[i-1] - '0';
            }
            else{
                arg1 = values[index][letters[copy[i-1] - 'A'] - 1];
            }
            if(copy[i+1] == '0' || copy[i+1] == '1'){
                arg2 = copy[i+1] - '0';
            }
            else{
                arg2 = values[index][letters[copy[i+1] - 'A'] - 1];
            }
            arg2 = arg1 ^ arg2;
            copy[i] = arg2 + '0';
            copy[i-1] = ' ';
            copy[i+1] = ' ';
            removeSpace(copy);
            //printf(" ^ %s\n",copy);
        }
        else if(find(copy,'|')){
            i = strcspn(copy,"|");
            if(copy[i-1] == '0' || copy[i-1] == '1'){
                arg1 = copy[i-1] - '0';
            }
            else{
                arg1 = values[index][letters[copy[i-1] - 'A'] - 1];
            }
            if(copy[i+2] == '0' || copy[i+2] == '1'){
                arg2 = copy[i+2] - '0';
            }
            else{
                arg2 = values[index][letters[copy[i+2] - 'A'] - 1];
            }
            arg2 = arg1 || arg2;
            copy[i] = arg2 + '0';
            copy[i-1] = ' ';
            copy[i+1] = ' ';
            copy[i+2] = ' ';
            removeSpace(copy);
            //printf(" | %s\n",copy);
        }
        else{
            ++i;
        }
        removeSpace(copy);
        if(strlen(copy) == 1){
            return arg2;
        }
    }
    return -1;
}

void init(){
    values = (int**)malloc(sizeof(int*));
    results = (int*)malloc(sizeof(int));
}

void freing(){
    free(results);
    for(int i = 0 ; i < lines ; ++i){
        free(values[i]);
    }
    free(values);
}

int main(){
    printf("Welcome to the Boolean calculator!\n");
    init();
    while(1){
        input();
        int checking = check();
        if(checking == 0){
            printf("Invalid expression...\n");
            continue;
        }
        arguments_count();
        for(int i = 0;i < lines;++i){
            results[i] = execute((void*)&i,line);
        }
        for(int i = 0;i < lines;++i){
            for(int j = 0;j < arguments;++j){
                printf("%d ",values[i][j]);
            }
            printf("%d\n",results[i]);
        }
    }
}