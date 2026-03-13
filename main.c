#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <ctype.h>
#include <string.h>

typedef struct Node {
    int value;
    struct Node *left;
    struct Node *right;
} Node;

Node *new_node(int value) {
    Node *node = (Node*)malloc(sizeof(Node));
    node->value = value;
    node->left  = NULL;
    node->right = NULL;
    return node;
}

Node *insert(Node *root, int value) {
    if (root == NULL) return new_node(value);
    if (value < root->value)
        root->left  = insert(root->left,  value);
    else
        root->right = insert(root->right, value);
    return root;
}

void free_tree(Node *root) {
    if (root == NULL) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

void format_string(char *input, char *output) {
    int write = 0;
    for (int read = 0; input[read] != '\0'; read++) {
        if (input[read] != ' ' && input[read] != '\n') {
            output[write] = tolower(input[read]);
            write++;
        }
    }
    output[write] = '\0';
}

void write_manual(int *result, int counter) {
    printf("\nEnter value %d: ", counter + 1);
    while (1) {
        scanf("%d", result);
        if (*result > 0) { break; }
        else { printf("\nEnter a valid value! "); continue; }
    }
}

void randomize_tree(int *result) {
    float t = (float)time(NULL);
    float mod = fmodf(t, 1.0f);
    *result = rand() % 100 + 1;
}

void sort(Node *root) {
    if (root == NULL) return;
    sort(root->left);
    printf("%d ", root->value);
    sort(root->right);
}

int main () {

    srand(time(NULL));

    printf("How long will the binary tree be? ");
    int *size_of_tree = (int*)malloc(1 * sizeof(int));
    while (1) {
        scanf("%d", size_of_tree);
        if (*size_of_tree > 0 && *size_of_tree <= 100) break;
        printf("\nEnter a valid input: ");
    }
    int size = *size_of_tree;
    int *array = (int*)calloc(size, sizeof(int));
    free(size_of_tree);

    printf("\n\n'Randomized' for randomized values | 'Manual' for manual inserted values.");
    printf("\nDo you want the values to be randomized or manually inserted? ");
    char input[32];
    char formatted[32];
    while (getchar() != '\n');  // flush leftover newline from scanf
    while (1) {
        fgets(input, sizeof(input), stdin);
        format_string(input, formatted);

        if (strcmp(formatted, "randomized") == 0) {        break; }
        else if (strcmp(formatted, "manual") == 0) {       break; }
        else { printf("\nEnter a valid option! ");         continue; }
    }

    int counter = 0;
    if (strcmp(formatted, "randomized") == 0) {
        while (counter < size) {
            randomize_tree(&array[counter]);
            counter++;
        }
    } else if (strcmp(formatted, "manual") == 0) {
        while (counter < size) {
            write_manual(&array[counter], counter);
            counter++;
        }
    }

    Node *root = NULL;
    for (int i = 0; i < size; i++) {
        root = insert(root, array[i]);
    }

    printf("\nBinary tree (in-order sorted): ");
    sort(root);
    printf("\n");

    free_tree(root);
    free(array);

    return 0;
}
