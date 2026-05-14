#ifndef DECODER_H
#define DECODER_H

typedef struct Node {
    char *token;
    struct Node *next;
} Node;

void decode_list(Node *head);

#endif 