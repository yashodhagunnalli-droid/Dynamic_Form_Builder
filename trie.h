/* trie.h */
#ifndef TRIE_H
#define TRIE_H

#include <stdbool.h>

typedef struct TrieNode {
    struct TrieNode *children[128];
    bool isEnd;
} TrieNode;

TrieNode *trie_create_node(void);
int trie_insert_string(TrieNode *root, const char *s);
TrieNode *trie_build_for_field(const char *field);
int trie_all_chars_allowed(TrieNode *root, const char *s);
void trie_free(TrieNode *root);

#endif /* TRIE_H */
