#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "decoder.h"


Node* add_node(Node *head, const char *token_str) {
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->token = strdup(token_str);
    new_node->next = NULL;

    if (head == NULL) {
        return new_node;
    }

    Node *current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
    return head;
}

// Imprime a lista
void print_list(Node *head) {
    Node *current = head;
    int index = 1;
    while (current != NULL) {
        printf("  [%d] \"%s\"\n", index++, current->token);
        current = current->next;
    }
}

// Libera a memória da lista
void free_list(Node *head) {
    Node *current = head;
    while (current != NULL) {
        Node *next = current->next;
        free(current->token);
        free(current);
        current = next;
    }
}

int main() {
    Node *lista = NULL;

    lista = add_node(lista, "String Normal");
    lista = add_node(lista, "%41");                     // URL encode ('A')
    lista = add_node(lista, "&#x42;");                  // HTML hex ('B')
    lista = add_node(lista, "char(67)");                // Script dec ('C')
    lista = add_node(lista, "Misturado: %41 &#x42; char(67)"); // A B C
    lista = add_node(lista, "Texto %20com%20espa%E7os");
    
    printf("Lista Original (Ofuscada):\n");
    print_list(lista);
    printf("\n");

    decode_list(lista);

    printf("Lista Apos Decodificacao (Desofuscada):\n");
    print_list(lista);
    printf("\n");

    // Limpeza de memória
    free_list(lista);

    return 0;
}