/* main.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "form.h"
#include "list.h"
#include "trie.h"
#include "validate.h"

/* A small helper to read a single-line menu input */
static int read_menu_input(char *buf, int maxlen){
    if(!buf || maxlen <= 0) return 0;
    if(!fgets(buf, maxlen, stdin)) return 0;
    int l = (int)strlen(buf);
    if(l > 0 && buf[l-1] == '\n') buf[l-1] = '\0';
    return 1;
}

int main(void){
    /* Explicit per-field lists (no AppState usage) */
    ListNode *nameHead = NULL;
    ListNode *mailHead = NULL;
    ListNode *ageHead = NULL;
    ListNode *phoneHead = NULL;
    ListNode *schoolHead = NULL;
    ListNode *gradeHead = NULL;
    ListNode *cityHead = NULL;
    ListNode *countryHead = NULL;
    ListNode *pincodeHead = NULL;

    Node *formRoot = buildForm();
    TrieNode *nameTrie = trie_build_for_field("Name");
    TrieNode *phoneTrie = trie_build_for_field("Phone");
    TrieNode *pincodeTrie = trie_build_for_field("Pincode");

    if(!formRoot || !nameTrie || !phoneTrie || !pincodeTrie){
        fprintf(stderr, "Initialization failed\n");
        trie_free(nameTrie);
        trie_free(phoneTrie);
        trie_free(pincodeTrie);
        /* free any allocated resources */
        freeLists(&nameHead, &mailHead, &ageHead, &phoneHead, &schoolHead, &gradeHead, &cityHead, &countryHead, &pincodeHead);
        freeTree(formRoot);
        return 1;
    }

    int choice = -1;
    char menuBuf[128];
    char section[50], field[50];

    printf(
    "\n================= VALIDATION RULES =================\n"
    "1) Name:\n"
    "   - Must contain only alphabets (A-Z, a-z) and spaces\n"
    "   - No digits or special characters allowed\n"
    "\n"
    "2) Phone Number:\n"
    "   - Must contain exactly 10 digits\n"
    "   - Only numeric digits allowed\n"
    "\n"
    "3) Pincode:\n"
    "   - Must contain exactly 6 digits\n"
    "   - Only numeric digits allowed\n"
    "\n"
    "4) Age:\n"
    "   - Must be an integer > 18\n"
    "\n"
    "5) Country:\n"
    "   - Must be exactly: India\n"
    "   - Case-sensitive check (as original behavior)\n"
    "\n"
    "6) Grade:\n"
    "   - Must be a number > 75\n"
    "\n"
    "=======================================================\n"
    );

    while(1){
        printf("\n\n--- Dynamic Form Builder Menu ---\n");
        printf("1. Add Component\n");
        printf("2. Nest Component\n");
        printf("3. Validate & Fill Form\n");
        printf("4. Serialize Form (JSON)\n");
        printf("5. Display Tree\n");
        printf("6. Display Linked Lists\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        if(!read_menu_input(menuBuf, sizeof(menuBuf))) break;
        choice = atoi(menuBuf);

        switch(choice){
            case 1:
                printf("Enter new section name: ");
                if(!read_menu_input(section, sizeof(section))) break;
                if(strlen(section) == 0) { printf("Invalid section name!\n"); break; }
                {
                    Node *n = createNode(section);
                    if(!n) { printf("Allocation failed\n"); break; }
                    if(!addChild(formRoot, n)){ freeTree(n); printf("Failed to add section\n"); break; }
                }
                printf("Section '%s' added under Form!\n", section);
                break;

            case 2:
                printf("Enter parent section name: ");
                if(!read_menu_input(section, sizeof(section))) break;
                printf("Enter field name to add: ");
                if(!read_menu_input(field, sizeof(field))) break;
                if(strlen(section) == 0 || strlen(field) == 0) { printf("Invalid names provided\n"); break; }
                {
                    Node *parent = findNode(formRoot, section);
                    if(parent){
                        Node *fnode = createNode(field);
                        if(!fnode) { printf("Allocation failed\n"); break; }
                        if(!addChild(parent, fnode)){ freeTree(fnode); printf("Failed to add field\n"); break; }
                        printf("Field '%s' added under section '%s'!\n", field, section);
                    } else printf("Parent section not found!\n");
                }
                break;

            case 3:
                validate(
                    &nameHead, &mailHead, &ageHead, &phoneHead,
                    &schoolHead, &gradeHead, &cityHead, &countryHead, &pincodeHead,
                    nameTrie, phoneTrie, pincodeTrie
                );
                break;

            case 4:
                serialize(nameHead, mailHead, ageHead, phoneHead, schoolHead, gradeHead, cityHead, countryHead, pincodeHead);
                break;

            case 5:
                printf("\n--- Form Tree Structure ---\n");
                displayTree(formRoot, 0);
                break;

            case 6:
                displayLinkedLists(nameHead, mailHead, ageHead, phoneHead, schoolHead, gradeHead, cityHead, countryHead, pincodeHead);
                break;

            case 0:
                printf("Exiting...\n");
                trie_free(nameTrie);
                trie_free(phoneTrie);
                trie_free(pincodeTrie);
                freeLists(&nameHead, &mailHead, &ageHead, &phoneHead, &schoolHead, &gradeHead, &cityHead, &countryHead, &pincodeHead);
                freeTree(formRoot);
                return 0;

            default:
                printf("Invalid choice!\n");
                break;
        }
    }

    /* Cleanup on unexpected loop exit */
    trie_free(nameTrie);
    trie_free(phoneTrie);
    trie_free(pincodeTrie);
    freeLists(&nameHead, &mailHead, &ageHead, &phoneHead, &schoolHead, &gradeHead, &cityHead, &countryHead, &pincodeHead);
    freeTree(formRoot);
    return 0;
}
