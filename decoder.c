#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "decoder.h"

static int parse_hex(const char *str, int len) {
    int val = 0;
    for (int i = 0; i < len; i++) {
        val *= 16;
        if (str[i] >= '0' && str[i] <= '9') val += str[i] - '0';
        else if (str[i] >= 'A' && str[i] <= 'F') val += str[i] - 'A' + 10;
        else if (str[i] >= 'a' && str[i] <= 'f') val += str[i] - 'a' + 10;
    }
    return val;
}

static void decode_string_in_place(char *str) {
    if (!str) return;
    
    int r = 0; // Ponteiro de leitura (read)
    int w = 0; // Ponteiro de escrita (write)
    
    while (str[r] != '\0') {
        // Padrão 1: %XX (URL Encoding)
        if (str[r] == '%' && isxdigit((unsigned char)str[r+1]) && isxdigit((unsigned char)str[r+2])) {
            int val = parse_hex(&str[r+1], 2);
            str[w++] = (char)val;
            r += 3;
        }
        else if (strncmp(&str[r], "&#x", 3) == 0) {
            int temp_r = r + 3;
            int valid = 0;
            while (isxdigit((unsigned char)str[temp_r])) {
                valid = 1;
                temp_r++;
            }
            if (valid && str[temp_r] == ';') {
                int val = parse_hex(&str[r+3], temp_r - (r + 3));
                str[w++] = (char)val;
                r = temp_r + 1; // Pula o ';'
            } else {
                str[w++] = str[r++];
            }
        }

        else if (strncmp(&str[r], "char(", 5) == 0) {
            int temp_r = r + 5;
            int val = 0;
            int valid = 0;
            while (isdigit((unsigned char)str[temp_r])) {
                val = val * 10 + (str[temp_r] - '0');
                valid = 1;
                temp_r++;
            }
            if (valid && str[temp_r] == ')') {
                str[w++] = (char)val;
                r = temp_r + 1; // Pula o ')'
            } else {
                str[w++] = str[r++]; // Falso positivo
            }
        }

        else {
            str[w++] = str[r++];
        }
    }
    str[w] = '\0'; // Finaliza a string modificada
}

void decode_list(Node *head) {
    Node *current = head;
    while (current != NULL) {
        decode_string_in_place(current->token);
        current = current->next;
    }
}