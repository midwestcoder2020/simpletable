#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ht.c"


char* hash_url(char* s);

int main(int argc, char **argv){

    hash_table *ht = ht_create();

    if(argc == 2){

        char *url = argv[1];

        char *hashed_url = hash_url(url);

        ht_set(ht,hashed_url,url);

        ht_dump(ht);

    }else{
        printf("No url provided!");
    }

    return 0;
}

char* hash_url(char *s){
    char* result;
    char buffer[20];

    int hash = get_hash(s);

    sprintf(buffer,"www.%d.com",hash);

    result = malloc(strlen(buffer)*sizeof(char));

    strcpy(result,buffer);

    return result;
}   
