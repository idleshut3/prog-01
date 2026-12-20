/*
* Implementation of a dynamic FIFO stack-style structure.
* The concept of a node holding a pointer to the next node is really interesting to me.
* The purpose of this exercise was to learn more about that concept and practice memory allocation.
*/

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <time.h>

const int MAX_NODES = 15;


typedef struct node {
    int value;
    struct node *next;
} node;


void push_node(int x, node **csp) {
    node *new_node = malloc(sizeof(node));
    assert(new_node != NULL);

    new_node->value = x;
    new_node->next = *csp;
    *csp = new_node;
}


void print_nodes(node *csp) {
    for (node *current_node = csp; current_node != NULL; current_node = current_node->next) {
        printf("%d -> ", current_node->value);
    }
    printf("NULL\n");
}


void pop_node(node **csp) {
    assert(*csp != NULL);
        node *old_top = *csp;
        *csp = old_top->next;
        free(old_top);
}


void pop_all(node **csp) {
    node *current_node = *csp;
    while (current_node != NULL) {
        node *next_node = current_node->next;
        free(current_node);
        current_node = next_node;
    }
    *csp = NULL;
}


int main(int argc, char *argv[]) {

    // pseudo-random number generator for the values stored in each node
    srand(time(NULL));

    // light input validation I guess
    if (argc != 2) {
        fprintf(stderr, "Invalid number of arguments: %d\nExpected one argument...\n", argc);
        return 1;
    }
    char *end;
    long count = strtol(argv[1], &end, 10);
    if (*end != '\0' || count <= 0 || count > MAX_NODES) {
        fprintf(stderr, "invalid count: %s\nExpected an integer between 1-15...\n", argv[1]);
        return 1;
    }


    // Initialize the current stack pointer
    node *csp = NULL;

    // Push nodes to the stack
    for (int i = 1; i <= count; ++i) {
        push_node(rand(), &csp);
    }
    printf("%d nodes pushed to the stack:\n", (int)count);
    print_nodes(csp);


    // pop one node off the stack
    printf("\nPopping one node off the stack:\n");
    pop_node(&csp);
    print_nodes(csp);


    // push a new one to replace it
    printf("\nPushing a new node to replace it:\n");
    push_node(rand(), &csp);
    print_nodes(csp);


    // Clean up - pop from newest to oldest
    pop_all(&csp);
    
    return 0;
}
