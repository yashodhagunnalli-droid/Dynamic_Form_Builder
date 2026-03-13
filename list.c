/* list.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

/* Add a node to tail */
int addToList(ListNode **head, const char *value){
    if(!head || !value) return 0;
    ListNode *newNode = (ListNode*)malloc(sizeof(ListNode));
    if(!newNode) return 0;
    strncpy(newNode->data, value, sizeof(newNode->data) - 1);
    newNode->data[sizeof(newNode->data)-1] = '\0';
    newNode->next = NULL;

    if(!*head) {
        *head = newNode;
    } else {
        ListNode *t = *head;
        while(t->next) t = t->next;
        t->next = newNode;
    }
    return 1;
}

void printListSimple(const char *label, ListNode *head){
    if(!label) return;
    printf("%s -> ", label);
    ListNode *t = head;
    while(t){
        printf("%s", t->data);
        if(t->next) printf(" -> ");
        t = t->next;
    }
    printf(" -> NULL\n");
}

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
){
    printf("\n--- Stored Form Entries ---\n");
    printListSimple("Name", nameHead);
    printListSimple("Mail", mailHead);
    printListSimple("Age", ageHead);
    printListSimple("Phone", phoneHead);
    printListSimple("School", schoolHead);
    printListSimple("Grade", gradeHead);
    printListSimple("City", cityHead);
    printListSimple("Country", countryHead);
    printListSimple("Pincode", pincodeHead);
}

void printListJSON(const char *label, ListNode *head){
    if(!label) return;
    printf("  \"%s\": [", label);
    ListNode *t = head;
    int first = 1;
    while(t){
        if(!first) printf(", ");
        printf("\"%s\"", t->data);
        first = 0;
        t = t->next;
    }
    printf("]");
}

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
){
    printf("{\n");
    printf(" \"Personal\": {\n");
    printListJSON("Name", nameHead); printf(",\n");
    printListJSON("Mail", mailHead); printf(",\n");
    printListJSON("Age", ageHead); printf(",\n");
    printListJSON("Phone", phoneHead);
    printf("\n },\n");
    printf(" \"Education\": {\n");
    printListJSON("School", schoolHead); printf(",\n");
    printListJSON("Grade", gradeHead);
    printf("\n },\n");
    printf(" \"Address\": {\n");
    printListJSON("City", cityHead); printf(",\n");
    printListJSON("Country", countryHead); printf(",\n");
    printListJSON("Pincode", pincodeHead);
    printf("\n }\n}\n");
}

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
){
    ListNode *tmp;
    if(nameHead){
        while(*nameHead){ tmp = *nameHead; *nameHead = (*nameHead)->next; free(tmp); }
    }
    if(mailHead){
        while(*mailHead){ tmp = *mailHead; *mailHead = (*mailHead)->next; free(tmp); }
    }
    if(ageHead){
        while(*ageHead){ tmp = *ageHead; *ageHead = (*ageHead)->next; free(tmp); }
    }
    if(phoneHead){
        while(*phoneHead){ tmp = *phoneHead; *phoneHead = (*phoneHead)->next; free(tmp); }
    }
    if(schoolHead){
        while(*schoolHead){ tmp = *schoolHead; *schoolHead = (*schoolHead)->next; free(tmp); }
    }
    if(gradeHead){
        while(*gradeHead){ tmp = *gradeHead; *gradeHead = (*gradeHead)->next; free(tmp); }
    }
    if(cityHead){
        while(*cityHead){ tmp = *cityHead; *cityHead = (*cityHead)->next; free(tmp); }
    }
    if(countryHead){
        while(*countryHead){ tmp = *countryHead; *countryHead = (*countryHead)->next; free(tmp); }
    }
    if(pincodeHead){
        while(*pincodeHead){ tmp = *pincodeHead; *pincodeHead = (*pincodeHead)->next; free(tmp); }
    }
}
