/* validate.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "validate.h"
#include "list.h"

/* Simple input function using int for size parameter (avoids size_t per request) */
static int safe_readline_buf(char *buf, int maxlen){
    if(!buf || maxlen <= 0) return 0;
    if(!fgets(buf, maxlen, stdin)) return 0;
    int l = (int)strlen(buf);
    if(l > 0 && buf[l-1] == '\n') buf[l-1] = '\0';
    return 1;
}

int validateFieldWithTries(TrieNode *nameTrie, TrieNode *phoneTrie, TrieNode *pincodeTrie, const char *label, const char *value){
    if(!label || !value) return 0;

    if(strcmp(label, "Name") == 0){
        if(!trie_all_chars_allowed(nameTrie, value)) return 0;
        if(strlen(value) >= 100) return 0;
        /* Names cannot be empty */
        if(strlen(value) == 0) return 0;
        return 1;
    }
    if(strcmp(label, "Mail") == 0){
        if(strchr(value, '@') == NULL) return 0;
        return 1;
    }
    if(strcmp(label, "Age") == 0){
        if(strlen(value) == 0) return 0;
        for(size_t i = 0; i < strlen(value); ++i){
            if(!isdigit((unsigned char)value[i])) return 0;
        }
        int a = atoi(value);
        return a > 18;
    }
    if(strcmp(label, "Phone") == 0){
        if(strlen(value) == 0) return 0;
        if(!trie_all_chars_allowed(phoneTrie, value)) return 0;
        /* Phone length check: 10 digits */
        if(strlen(value) != 10) return 0;
        return 1;
    }
    if(strcmp(label, "Grade") == 0){
        if(strlen(value) == 0) return 0;
        char *endptr;
        double g = strtod(value, &endptr);
        if(endptr == value) return 0;
        return g > 75.0;
    }
    if(strcmp(label, "Country") == 0){
        if(strlen(value) == 0) return 0;
        /* Exact match to "India" (case-sensitive requirement previously present) */
        return strcmp(value, "India") == 0;
    }
    if(strcmp(label, "Pincode") == 0){
        if(strlen(value) != 6) return 0;
        if(!trie_all_chars_allowed(pincodeTrie, value)) return 0;
        return 1;
    }
    /* Other fields are assumed valid by default */
    return 1;
}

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
){
    if(!nameHead || !mailHead || !ageHead || !phoneHead ||
       !schoolHead || !gradeHead || !cityHead || !countryHead || !pincodeHead) return 0;

    char name[100], mail[100], age[100], phone[100];
    char school[100], grade[100], city[100], country[100], pincode[100];

    /* Initialize buffers */
    name[0] = mail[0] = age[0] = phone[0] = '\0';
    school[0] = grade[0] = city[0] = country[0] = pincode[0] = '\0';

    printf("\n--- Fill the Form ---\n");
    printf("\n[Personal Section]\n");

    printf("Enter Name: ");
    if(!safe_readline_buf(name, (int)sizeof(name))) return 0;
    /* Validate immediately; stop on first invalid */
    if(!validateFieldWithTries(nameTrie, phoneTrie, pincodeTrie, "Name", name)) {
        printf(" Rejected: Invalid Name!\n");
        return 0;
    }

    printf("Enter Mail: ");
    if(!safe_readline_buf(mail, (int)sizeof(mail))) return 0;
    if(!validateFieldWithTries(nameTrie, phoneTrie, pincodeTrie, "Mail", mail)) {
        printf(" Rejected: Invalid Mail!\n");
        return 0;
    }

    printf("Enter Age: ");
    if(!safe_readline_buf(age, (int)sizeof(age))) return 0;
    if(!validateFieldWithTries(nameTrie, phoneTrie, pincodeTrie, "Age", age)) {
        printf(" Rejected: Age must be > 18!\n");
        return 0;
    }

    printf("Enter Phone: ");
    if(!safe_readline_buf(phone, (int)sizeof(phone))) return 0;
    if(!validateFieldWithTries(nameTrie, phoneTrie, pincodeTrie, "Phone", phone)) {
        printf(" Rejected: Invalid Phone!\n");
        return 0;
    }

    printf("\n[Education Section]\n");
    printf("Enter School: ");
    if(!safe_readline_buf(school, (int)sizeof(school))) return 0;
    /* We validate school field generically (no special trie) */
    if(!validateFieldWithTries(nameTrie, phoneTrie, pincodeTrie, "School", school)) {
        printf(" Rejected: Invalid School!\n");
        return 0;
    }

    printf("Enter Grade: ");
    if(!safe_readline_buf(grade, (int)sizeof(grade))) return 0;
    if(!validateFieldWithTries(nameTrie, phoneTrie, pincodeTrie, "Grade", grade)) {
        printf(" Rejected: Grade must be > 75!\n");
        return 0;
    }

    printf("\n[Address Section]\n");
    printf("Enter City: ");
    if(!safe_readline_buf(city, (int)sizeof(city))) return 0;
    if(!validateFieldWithTries(nameTrie, phoneTrie, pincodeTrie, "City", city)) {
        printf(" Rejected: Invalid City!\n");
        return 0;
    }

    printf("Enter Country: ");
    if(!safe_readline_buf(country, (int)sizeof(country))) return 0;
    if(!validateFieldWithTries(nameTrie, phoneTrie, pincodeTrie, "Country", country)) {
        printf(" Rejected: Country must be India!\n");
        return 0;
    }

    printf("Enter Pincode: ");
    if(!safe_readline_buf(pincode, (int)sizeof(pincode))) return 0;
    if(!validateFieldWithTries(nameTrie, phoneTrie, pincodeTrie, "Pincode", pincode)) {
        printf(" Rejected: Invalid Pincode!\n");
        return 0;
    }

    /* All fields valid — append them to lists. If any add fails, report failure */
    if(!addToList(nameHead, name)) return 0;
    if(!addToList(mailHead, mail)) return 0;
    if(!addToList(ageHead, age)) return 0;
    if(!addToList(phoneHead, phone)) return 0;
    if(!addToList(schoolHead, school)) return 0;
    if(!addToList(gradeHead, grade)) return 0;
    if(!addToList(cityHead, city)) return 0;
    if(!addToList(countryHead, country)) return 0;
    if(!addToList(pincodeHead, pincode)) return 0;

    printf("\n Form successfully validated and stored!\n");
    return 1;
}
