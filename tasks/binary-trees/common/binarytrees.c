/* binary-trees: specification in joulemark/samples, tasks/binary-trees/README.md */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define MIN_DEPTH 4
/* Bounds the recursion and the memory use (2^28 nodes) and keeps all counts far below 2^64. */
#define MAX_ARGUMENT 26

typedef struct Node {
    struct Node *left, *right;
} Node;

static Node *build(int depth)
{
    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        fputs("out of memory\n", stderr);
        exit(1);
    }
    node->left = depth > 0 ? build(depth - 1) : NULL;
    node->right = depth > 0 ? build(depth - 1) : NULL;
    return node;
}

static uint64_t check(const Node *node)
{
    return node->left == NULL ? 1 : 1 + check(node->left) + check(node->right);
}

static void release(Node *node)
{
    if (node->left != NULL) {
        release(node->left);
        release(node->right);
    }
    free(node);
}

/* Return the value of a plain decimal number up to MAX_ARGUMENT, or -1. */
static int parse_depth(const char *text)
{
    int value = 0;
    if (*text == '\0')
        return -1;
    for (; *text != '\0'; text++) {
        if (*text < '0' || *text > '9')
            return -1;
        value = value * 10 + (*text - '0');
        if (value > MAX_ARGUMENT)
            return -1;
    }
    return value;
}

int main(int argc, char **argv)
{
    int n = argc == 2 ? parse_depth(argv[1]) : -1;
    if (n < 0) {
        fprintf(stderr, "usage: binary-trees <depth 0..%d>\n", MAX_ARGUMENT);
        return 2;
    }
    int max = n > MIN_DEPTH + 2 ? n : MIN_DEPTH + 2;

    Node *stretch = build(max + 1);
    printf("stretch tree of depth %d\t check: %llu\n", max + 1, (unsigned long long)check(stretch));
    release(stretch);

    Node *long_lived = build(max);

    for (int depth = MIN_DEPTH; depth <= max; depth += 2) {
        uint64_t trees = UINT64_C(1) << (max - depth + MIN_DEPTH);
        uint64_t sum = 0;
        for (uint64_t i = 0; i < trees; i++) {
            Node *tree = build(depth);
            sum += check(tree);
            release(tree);
        }
        printf("%llu\t trees of depth %d\t check: %llu\n", (unsigned long long)trees, depth,
               (unsigned long long)sum);
    }

    printf("long lived tree of depth %d\t check: %llu\n", max, (unsigned long long)check(long_lived));
    release(long_lived);

    return fflush(stdout) != 0 || ferror(stdout) ? 1 : 0;
}
