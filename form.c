/* form.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "form.h"

/* Create a new Node with safe strncpy usage */
Node* createNode(const char *label){
    if(!label) return NULL;
    Node *newNode = (Node*)malloc(sizeof(Node));
    if(!newNode) return NULL;
    /* Ensure label is bounded */
    strncpy(newNode->label, label, sizeof(newNode->label) - 1);
    newNode->label[sizeof(newNode->label)-1] = '\0';
    newNode->firstChild = NULL;
    newNode->nextSibling = NULL;
    return newNode;
}

/* Append child to parent's children list */
int addChild(Node *parent, Node *child){
    if(!parent || !child) return 0;
    if(parent->firstChild == NULL){
        parent->firstChild = child;
    } else {
        Node *temp = parent->firstChild;
        while(temp->nextSibling) temp = temp->nextSibling;
        temp->nextSibling = child;
    }
    return 1;
}

/* Depth-first search */
Node* findNode(Node *root, const char *label){
    if(!root || !label) return NULL;
    if(strcmp(root->label, label) == 0) return root;
    Node *found = findNode(root->firstChild, label);
    if(found) return found;
    return findNode(root->nextSibling, label);
}

/* Print tree with indentation indicating depth */
void displayTree(Node *root, int depth){
    if(!root) return;
    int i;
    for(i = 0; i < depth; ++i) printf("   ");
    printf("|_ %s\n", root->label);
    displayTree(root->firstChild, depth + 1);
    displayTree(root->nextSibling, depth);
}

/* Recursively free tree nodes */
void freeTree(Node *root){
    if(!root) return;
    freeTree(root->firstChild);
    freeTree(root->nextSibling);
    free(root);
}

/* Build default form structure */
Node* buildForm(void){
    Node *form = createNode("Form");
    if(!form) return NULL;

    Node *personal = createNode("Personal");
    Node *education = createNode("Education");
    Node *address = createNode("Address");
    if(!personal || !education || !address){
        freeTree(form);
        return NULL;
    }

    addChild(form, personal);
    addChild(form, education);
    addChild(form, address);

    addChild(personal, createNode("Name"));
    addChild(personal, createNode("Mail"));
    addChild(personal, createNode("Age"));
    addChild(personal, createNode("Phone"));

    addChild(education, createNode("School"));
    addChild(education, createNode("Grade"));

    addChild(address, createNode("City"));
    addChild(address, createNode("Country"));
    addChild(address, createNode("Pincode"));

    return form;
}
