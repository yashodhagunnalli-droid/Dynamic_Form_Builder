/* trie.c */
#include <stdlib.h>
#include <string.h>
#include "trie.h"

TrieNode *trie_create_node(void){
    TrieNode *n = (TrieNode*)malloc(sizeof(TrieNode));
    if(!n) return NULL;
    int i;
    for(i = 0; i < 128; ++i) n->children[i] = NULL;
    n->isEnd = false;
    return n;
}

int trie_insert_string(TrieNode *root, const char *s){
    if(!root || !s) return 0;
    TrieNode *cur = root;
    for(const char *p = s; *p; ++p){
        unsigned char c = (unsigned char)*p;
        if(c >= 128) return 0;
        if(!cur->children[c]){
            cur->children[c] = trie_create_node();
            if(!cur->children[c]) return 0;
        }
        cur = cur->children[c];
    }
    cur->isEnd = true;
    return 1;
}

/* Build allowed-character tries for commonly validated fields.
   For Name: allow uppercase, lowercase and space
   For Phone/Pincode: digits 0-9
*/
TrieNode *trie_build_for_field(const char *field){
    if(!field) return NULL;
    TrieNode *root = trie_create_node();
    if(!root) return NULL;

    if(strcmp(field, "Name") == 0){
        for(char c = 'A'; c <= 'Z'; ++c){
            char s[2] = { c, 0 };
            if(!trie_insert_string(root, s)){ trie_free(root); return NULL; }
        }
        for(char c = 'a'; c <= 'z'; ++c){
            char s[2] = { c, 0 };
            if(!trie_insert_string(root, s)){ trie_free(root); return NULL; }
        }
        if(!trie_insert_string(root, " ")) { trie_free(root); return NULL; }
        return root;
    }
    if(strcmp(field, "Phone") == 0 || strcmp(field, "Pincode") == 0){
        for(char c = '0'; c <= '9'; ++c){
            char s[2] = { c, 0 };
            if(!trie_insert_string(root, s)){ trie_free(root); return NULL; }
        }
        return root;
    }

    return root;
}

/* Check every character in s is reachable from root (single-step trie test:
   here trie stores single-character allowed symbols as separate immediate children).
   Behavior: start at root for each character (trie was built by inserting single-character strings).
*/
int trie_all_chars_allowed(TrieNode *root, const char *s){
    if(!root || !s) return 0;
    for(const char *p = s; *p; ++p){
        unsigned char c = (unsigned char)*p;
        if(c >= 128) return 0;
        if(!root->children[c]) return 0;
    }
    return 1;
}

/* Recursively free trie nodes */
void trie_free(TrieNode *root){
    if(!root) return;
    int i;
    for(i = 0; i < 128; ++i){
        if(root->children[i]) trie_free(root->children[i]);
    }
    free(root);
}
