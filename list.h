/* list.h */
#ifndef LIST_H
#define LIST_H

#include "types.h"

/* Add a value at end of the list. Returns 1 on success, 0 on failure. */
int addToList(ListNode **head, const char *value);

/* Print lists in a simple arrow style */
void printListSimple(const char *label, ListNode *head);

/* Display all linked lists (explicit parameters instead of AppState) */
void displayLinkedLists(
    ListNode *nameHead,
    ListNode *mailHead,
    ListNode *ageHead,
    ListNode *phoneHead,
    ListNode *schoolHead,
    ListNode *gradeHead,
    ListNode *cityHead,
    ListNode *countryHead,
    ListNode *pincodeHead
);

/* Print a list as a JSON array */
void printListJSON(const char *label, ListNode *head);

/* Serialize all lists to JSON (explicit parameters) */
void serialize(
    ListNode *nameHead,
    ListNode *mailHead,
    ListNode *ageHead,
    ListNode *phoneHead,
    ListNode *schoolHead,
    ListNode *gradeHead,
    ListNode *cityHead,
    ListNode *countryHead,
    ListNode *pincodeHead
);

/* Free all given lists */
void freeLists(
    ListNode **nameHead,
    ListNode **mailHead,
    ListNode **ageHead,
    ListNode **phoneHead,
    ListNode **schoolHead,
    ListNode **gradeHead,
    ListNode **cityHead,
    ListNode **countryHead,
    ListNode **pincodeHead
);

#endif /* LIST_H */
