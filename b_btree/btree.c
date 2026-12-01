#include "btree.h"
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>
#include <stddef.h>

/*
 *  RB tree conditions
 *  ------------------
 *  1. every node is red or black
 *  2. null nodes are considered black
 *  3. a red node's child is not itself red
 *  4. every node has same black depth
 *  5. (conclusion) if a node N has exactly one child, it must be red. If black its leaves would
 *     be at a different black depth than N's null node (rule 2), violating rule 4.
 */

typedef struct b_btree_node
{
    struct b_btree_node *parent;
    const void *element;
    union
    {
        struct
        {
            struct b_btree_node *left;
            struct b_btree_node *right;
        };
        struct b_btree_node *children[2];
    };
    bool black;
} node_t;

typedef struct b_btree_handle
{
    node_t *root;
    int (*comp)(const void *a, const void *b);
    int size;
} handle_t;

typedef struct b_btree_iterator
{
    node_t *curr;
} iter_t;

typedef enum DIRECTION
{
    LEFT = 0,
    RIGHT = 1
} direction_t;

node_t *new_node(const void *element, node_t *parent)
{
    node_t *node = malloc(sizeof(node_t));
    if (!node) return NULL;
    node->parent = parent;
    node->left = NULL;
    node->element = element;
    node->right = NULL;
    node->black = false;
    return node;
}

b_btree_handle_t *b_btree_init(int (*comp)(const void *a,const void *b))
{
    handle_t *handle = malloc(sizeof(handle_t));
    if (!handle) return NULL;
    handle->root = NULL;
    handle->comp = comp;
    handle->size = 0;

    return handle;
}

node_t *rotate_tree(handle_t *handle, node_t *node, enum DIRECTION direction)
{
    // node should represent the parent of the inserted node, the direction being the direction
    // the new node is in relative to node.
    // direction is the direction from B (
    if (node == NULL || !node->parent) return NULL;
    node_t *C = node->children[direction];
    node_t *B = node;
    node_t *A = B->parent;

    node_t *temp = B->children[1 - direction]; // opposite direction from insertion.
    B->children[1 - direction] = A;
    B->parent = A ? A->parent : NULL;
    if (A)
    {
        A->children[direction] = temp;
        A->parent = B;
    }
    return B;
}

void rebalance_subtree(node_t *node, enum DIRECTION direction)
{
    node_t *parent = node->parent;
    node_t *grandparent = node->parent->parent;
}

bool insert_first(handle_t *handle, void *element)
{
    handle->root = new_node(element, NULL);
    const bool success = handle->root != NULL;
    if (success)
        handle->root->black = true;
    return success;
}

bool insert(node_t **root, int(comp)(const void *, const void*), const void *element)
{
    node_t *runner = *root;
    node_t *lagger = NULL;
    // find proper place
    enum DIRECTION direction = LEFT;
    while (runner)
    {
        lagger = runner;
        const int comparison = comp(element, runner->element);
        if (comparison == 0) return false;
        if (comparison < 0)
        {
            runner = runner->left;
            direction = LEFT;
        }
        if (comparison > 0)
        {
            runner = runner->right;
            direction = RIGHT;
        }
    }
    // rebalance
    if (!lagger)
    {
        fprintf(stderr, "root was null on non-initial insert\n");
        return false;
    }
    node_t *to_add = new_node(element, lagger);
    if (to_add == NULL) return false;
    lagger->children[direction] = to_add;
    rebalance_subtree(to_add, direction);
    return true;
}

bool b_btree_insert(handle_t *handle, void *element)
{
    if (!handle || !element) return false;
    bool insert_success = false;
    if (handle->size == 0)
        insert_success = insert_first(handle, element);
    else
        insert_success = insert(&handle->root, handle->comp, element);
    if (insert_success) handle->size++;
    return insert_success;
}

void *b_btree_remove(b_btree_handle_t *btree, void *element);
void *b_btree_copy(b_btree_handle_t *btree, void *element);
int b_btree_contains(b_btree_handle_t *btree, void* element);
int b_btree_get_size(b_btree_handle_t *btree);
int b_btree_get_depth(b_btree_handle_t *btree);
void *b_btree_get_max(b_btree_handle_t *btree);
void *b_btree_get_min(b_btree_handle_t *btree);

btree_iterator_t *b_btree_get_iterator(b_btree_handle_t *btree);
void *b_btree_iter_has_next(btree_iterator_t *iter);
void *b_btree_iter_get_next(btree_iterator_t *iter);
void *b_btree_iter_has_prev(btree_iterator_t *iter);
void *b_btree_iter_get_prev(btree_iterator_t *iter);

void b_btree_free(b_btree_handle_t *btree);
void b_btree_iter_free(btree_iterator_t *iter);
