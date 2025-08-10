#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    
    if (argc > 1 && strcmp(argv[1], "week2") == 0) {
        printf("Hey! It's week 2 already\n");
    } else {
        printf("Please pass 'week2' as an argument.\n");
    }
    
    return 0;
}