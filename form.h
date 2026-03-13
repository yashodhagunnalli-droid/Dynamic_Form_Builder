/* form.h */
#ifndef FORM_H
#define FORM_H

#include "types.h"

Node* createNode(const char *label);
int addChild(Node *parent, Node *child);
Node* findNode(Node *root, const char *label);
void displayTree(Node *root, int depth);
void freeTree(Node *root);
Node* buildForm(void);

#endif /* FORM_H */
