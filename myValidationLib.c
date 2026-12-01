#include "myValidationLib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>


bool isValidCode(int code) {
    return code > 0 && sizeof(code) == sizeof(int);
}

bool isValidName(const char *name) {
    if (name == NULL) return false;
    if (strlen(name) == 0) return false;
    return true;
}

bool isValidTelephone(const char *telephone) {
    if (telephone == NULL) return false;
    if (strlen(telephone) == 0) return false;
    for (int i = 0; telephone[i] != '\0'; i++) {
        if (!isdigit(telephone[i])) return false;
    }
    return true;
}

bool isValidCellphone(const char *cellphone) {
    if (cellphone == NULL) return false;
    if (strlen(cellphone) == 0) return false;
    if (strlen(cellphone) != 11) return false;
    for (int i = 0; cellphone[i] != '\0'; i++) {
        if (!isdigit(cellphone[i])) return false;
    }
    return true;
}

bool isValidEmail(const char *email) {
    if (email == NULL) return false;
    if (strlen(email) == 0) return false;
    // Simple email validation - check for @ and .
    bool hasAt = false;
    bool hasDot = false;
    for (int i = 0; email[i] != '\0'; i++) {
        if (email[i] == '@') hasAt = true;
        if (email[i] == '.') hasDot = true;
    }
    return hasAt && hasDot;
}