#include "b_dynamic_array.h"
#include <stdlib.h>

struct b_dynamic_array {
    void *data;
    unsigned size;
    unsigned capacity;
    unsigned int element_size;
};

int reallocated_data(b_darr *darr)
{
    const unsigned int new_capacity = darr->capacity + ((darr->capacity * 3) >> 1);
    realloc(darr->data, darr->capacity + new_capacity);
    if (darr->data) darr->capacity = new_capacity;
    else return -1;
    return 0;
}

struct b_dynamic_array *b_darr_init(unsigned int element_size_in_bytes, unsigned int initial_capacity)
{
    if (initial_capacity == 0) initial_capacity = 64;
    b_darr *to_ret = malloc(sizeof(b_darr));
    if (!to_ret) return NULL;

    to_ret->data = calloc(initial_capacity, element_size_in_bytes);
    if (!to_ret->data)
    {
        free(to_ret);
        return NULL;
    }
    to_ret->size = 0;
    to_ret->capacity = initial_capacity;
    to_ret->element_size = element_size_in_bytes;

    return to_ret;
}

int b_darr_insert_back_many(struct b_dynamic_array *darr, void *elements, unsigned int num_elements);

int b_darr_insert_at(struct b_dynamic_array *darr, void *element, unsigned int index)
{
    if (!darr || !element) return -1;
    if (index > darr->capacity)
    {
        if (reallocated_data(darr)) return -1;
    }

    if (!darr->data) return -1;

    // TODO shift everything down if something is already at the index

    char *arr_data_ptr = (char *) darr->data + (index * darr->element_size);
    const char *to_add_ptr = (char*) element;
    for (int i = 0; i < darr->element_size; i++)
    {
        *arr_data_ptr = *to_add_ptr;
        to_add_ptr++;
    }

    darr->size++;
    return 0;
}

int b_darr_insert_back(struct b_dynamic_array *darr, void *element)
{
    return b_darr_insert_at(darr, element, darr->size);
}

void *b_darr_remove_at(struct b_dynamic_array *darr, void *element, unsigned int index);

void *b_darr_remove_back(struct b_dynamic_array *darr, void *element)
{
    return b_darr_remove_at(darr, element, darr->size);
}

void *b_darr_peek_at(struct b_dynamic_array *darr, unsigned int index);

void *b_darr_peek_back(struct b_dynamic_array *darr)
{
    return b_darr_peek_at(darr, darr->size);
}

void b_darr_free(struct b_dynamic_array *darr)
{
    free(darr->data);
    free(darr);
}
