#ifndef B_BTREE_LIBRARY_H
#define B_BTREE_LIBRARY_H

#include <stdbool.h>

typedef struct b_btree_handle b_btree_handle_t;
typedef struct b_btree_iterator btree_iterator_t;

b_btree_handle_t *b_btree_init(int (*comp)(const void *a,const void *b));

bool b_btree_insert(b_btree_handle_t *btree, void *element);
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

#endif // B_BTREE_LIBRARY_H