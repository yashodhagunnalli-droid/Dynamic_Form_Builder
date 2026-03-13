/* types.h */
#ifndef TYPES_H
#define TYPES_H

/* Basic tree node type for form structure */
typedef struct Node {
    char label[50];
    struct Node *firstChild;
    struct Node *nextSibling;
} Node;

/* Simple singly-linked list node for storing field entries */
typedef struct ListNode {
    char data[100];
    struct ListNode *next;
} ListNode;

#endif /* TYPES_H */
