#ifndef B_DYN_ARRAY_LIBRARY_H
#define B_DYN_ARRAY_LIBRARY_H

struct b_dynamic_array;
typedef struct b_dynamic_array b_darr;

// initial_size default to 64 if <= 0
struct b_dynamic_array * b_darr_init(unsigned int element_size_in_bytes, unsigned int initial_capacity);

int b_darr_insert_at       (struct b_dynamic_array *darr, void *element, unsigned int index);
int b_darr_insert_back     (struct b_dynamic_array *darr, void *element);
int b_darr_insert_back_many(struct b_dynamic_array *darr, void *elements, unsigned int num_elements);
void *b_darr_remove_at     (struct b_dynamic_array *darr, void *element, unsigned int index);
void *b_darr_remove_back   (struct b_dynamic_array *darr, void *element);
void *b_darr_peek_at       (struct b_dynamic_array *darr, unsigned int index);
void *b_darr_peek_back     (struct b_dynamic_array *darr);

void b_darr_free(struct b_dynamic_array *darr);

#endif // B_DYN_ARRAY_LIBRARY_H