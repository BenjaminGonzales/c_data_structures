#ifndef B_LINKED_LIST_LIBRARY_H
#define B_LINKED_LIST_LIBRARY_H

typedef struct b_linked_list_handle b_ll_handle;
typedef struct b_linked_list_iterator b_ll_iterator;

b_ll_handle *b_ll_init(void);
int b_ll_append(b_ll_handle *linked_list, void *item);
int b_ll_prepend(b_ll_handle *linked_list, void *item);
int b_ll_insert(b_ll_handle *linked_list, int offset, void *item);
int b_ll_remove(const b_ll_handle *linked_list, int offset);
int b_ll_exists(const b_ll_handle *linked_list, int offset);
void *b_ll_get(const b_ll_handle *linked_list, int offset);

b_ll_iterator *b_ll_get_iterator(b_ll_handle *linked_list);
int has_next(const b_ll_iterator *iterator);
void *get_next(b_ll_iterator *iterator);

#endif // B_LINKED_LIST_LIBRARY_H