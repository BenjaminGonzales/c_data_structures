#include "b_linked_list.h"
#include <stdlib.h>

typedef struct b_linked_list_entry
{
    struct b_linked_list_entry *prev;
    void                       *curr;
    struct b_linked_list_entry *next;
} b_ll_entry;

typedef struct b_linked_list_handle
{
    b_ll_entry *head;
    b_ll_entry *tail;
    int size;
} b_ll_handle;

typedef struct b_linked_list_iterator
{
    b_ll_entry *runner;
    b_ll_handle *list;
} b_ll_iterator;

b_ll_handle *b_ll_init(void)
{
    b_ll_handle *handle = malloc(sizeof(b_ll_handle));
    if (handle == NULL) return NULL;

    handle->head = malloc(sizeof(b_ll_entry));
    if (handle->head == NULL)
    {
        free(handle);
        return NULL;
    }
    handle->tail = malloc(sizeof(b_ll_entry));
    if (handle->tail == NULL)
    {
        free(handle);
        return NULL;
    }

    handle->head->prev = NULL;
    handle->head->curr = NULL;
    handle->head->next = handle->tail;

    handle->tail->prev = handle->head;
    handle->tail->curr = NULL;
    handle->tail->next = NULL;

    return handle;
}

int b_ll_append(b_ll_handle *linked_list, void *item)
{
    b_ll_entry *temp = linked_list->tail->prev;

    b_ll_entry *to_add = malloc(sizeof(b_ll_entry));
    if (!to_add) return -1;
    to_add->prev = temp;
    to_add->curr = item;
    to_add->next = linked_list->tail;

    linked_list->tail->prev = to_add;
    temp->next = to_add;

    linked_list->size++;

    return 0;
}

int b_ll_prepend(b_ll_handle *linked_list, void *item)
{
    b_ll_entry *temp = linked_list->head->next;

    b_ll_entry *to_add = malloc(sizeof(b_ll_entry));
    if (!to_add) return -1;
    to_add->prev = linked_list->head;
    to_add->curr = item;
    to_add->next = temp;

    linked_list->head->next = to_add;
    temp->prev = to_add;

    linked_list->size++;

    return 0;
}

int b_ll_insert(b_ll_handle *linked_list, const int offset, void * const item)
{
    if (offset > linked_list->size) return -1;
    if (offset == 0)
        b_ll_prepend(linked_list, item);
    else if (offset == linked_list->size - 1)
        b_ll_append(linked_list, item);
    else
    {
        b_ll_entry *to_add = malloc(sizeof(b_ll_entry));
        if (!to_add) return -1;

        b_ll_entry *runner = linked_list->head;
        for (int i = 0; i <= offset; i++)
        {
            runner = runner->next;
        }
        runner->prev->next = to_add;
        to_add->prev = runner->prev;
        to_add->curr = item;
        to_add->next = runner;
        runner->prev = to_add;
    }
    return 0;
}

int b_ll_remove(const b_ll_handle *linked_list, const int offset)
{
    if (b_ll_exists(linked_list, offset))
    {
        b_ll_entry *runner = linked_list->head;
        for (int i = 0; i <= offset; i++)
        {
            runner = runner->next;
        }

        b_ll_entry *original_prev = runner->prev;
        b_ll_entry *original_next = runner->next;

        original_prev->next = original_next;
        original_next->prev = original_prev;

        free(runner);

        return 0;
    }
    else
        return -1;
}

int b_ll_exists(const b_ll_handle *linked_list, const int offset)
{
    return linked_list->size < offset;
}

void *b_ll_get(const b_ll_handle *linked_list, const int offset)
{
    if (b_ll_exists(linked_list, offset))
    {
        b_ll_entry *runner = linked_list->head->next;
        for (int i = 0; i < offset; i++)
        {
            runner = runner->next;
        }
        if (runner) return runner->curr; // should always exist, but being careful never hurt
    }
    // entry does not exist
    return NULL;
}

b_ll_iterator *b_ll_get_iterator(b_ll_handle *linked_list)
{
    b_ll_iterator *iterator = malloc(sizeof(b_ll_iterator));
    if (iterator == NULL) return NULL;

    iterator->runner = linked_list->head;
    iterator->list = linked_list;

    return iterator;
}

int has_next(const b_ll_iterator *iterator)
{
    return iterator->runner->next != iterator->list->tail;
}

void *get_next(b_ll_iterator *iterator)
{
    iterator->runner = iterator->runner->next;
    return iterator->runner->curr;
}
