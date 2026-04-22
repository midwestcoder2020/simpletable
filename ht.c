#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TABLE_SIZE 100000

//sructs
unsigned int get_hash(char *s){
    unsigned long int len = strlen(s);
    unsigned int hash=0;
    int c;

    for(int x = 0;x<len;x++){
        int c = s[x];
        hash+=c;
    }
    hash*=42;
    return hash;
}  

typedef struct{
    char *url;
    char *hash_url;
    struct hash_entry *next;
} hash_entry_url;


typedef struct{
    char *key;
    char *value;
    struct hash_entry *next;
} hash_entry;

typedef struct{
    hash_entry **entries;
} hash_table;

//methods
hash_table *ht_create(void){

    hash_table *ht = malloc(sizeof(hash_table)*1);

    ht->entries = malloc(sizeof(hash_entry)*TABLE_SIZE);

    for(int i=0;i<TABLE_SIZE;i++){
        ht->entries[i]=NULL;
    }

    return ht;
}

hash_entry *pair(const char *key, const char *value){

    hash_entry *entry = malloc(sizeof(hash_entry)*1);

    entry->key=malloc(strlen(key)+1);
    entry->value=malloc(strlen(value)+1);

    strcpy(entry->key,key);
    strcpy(entry->value,value);

    return entry;
 
}

void ht_set(hash_table *ht, const char *key, const char *value){
    unsigned int slot = get_hash(key);
    hash_entry *entry = ht->entries[slot];

    if(entry == NULL){
        ht->entries[slot] = pair(key,value);
        return;
    }

    hash_entry *prev;

    while(entry!=NULL){

        if(strcmp(entry->key,key)==0){
            free(entry->value);
            entry->value=malloc(strlen(value)+1);
            strcpy(entry->value,value);
            return;
        }

        //next entry
        prev = entry;
        entry=prev->next;
    }

    //end of chain add new one
    prev->next= pair(key,value);    
}

char *get_val(hash_table *ht, const char *key){

    unsigned int slot = get_hash(key);

    hash_entry *entry = ht->entries[slot];

    if(entry==NULL){
        return NULL;
    }

    while(entry!=NULL){
        if(strcmp(entry->key,key)==0){
            return entry->value;
        }
        else{
            entry=entry->next;
        }
    }

    return NULL;
}

void ht_dump(hash_table *ht){
    for(int i=0;i<TABLE_SIZE;++i){
        hash_entry *entry = ht->entries[i];
        
        if(entry == NULL){
            continue;
        }

        printf("slot [%4d]: ",i);

        for(;;){
            printf("%s=%s",entry->key,entry->value);

            if(entry->next==NULL){
                break;
            }

            entry=entry->next;
        }

        printf("\n");
    }
}






