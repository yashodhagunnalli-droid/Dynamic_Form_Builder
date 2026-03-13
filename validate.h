/* validate.h */
#ifndef VALIDATE_H
#define VALIDATE_H

#include "types.h"
#include "trie.h"

/* Validate a single field value using provided tries where appropriate.
   Returns 1 if valid, 0 otherwise.
*/
int validateFieldWithTries(TrieNode *nameTrie, TrieNode *phoneTrie, TrieNode *pincodeTrie, const char *label, const char *value);

/* Read and validate fields, adding entries to provided lists.
   All list heads are passed by pointer-to-pointer so this function can append.
   On first invalid field, function prints rejection message and returns 0
   (and does NOT add any data for that invalid field nor reads subsequent fields).
   Returns 1 on success (all fields valid and appended), 0 on failure.
*/
int validate(
    ListNode **nameHead,
    ListNode **mailHead,
    ListNode **ageHead,
    ListNode **phoneHead,
    ListNode **schoolHead,
    ListNode **gradeHead,
    ListNode **cityHead,
    ListNode **countryHead,
    ListNode **pincodeHead,
    TrieNode *nameTrie,
    TrieNode *phoneTrie,
    TrieNode *pincodeTrie
);

#endif /* VALIDATE_H */
