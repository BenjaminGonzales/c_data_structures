#if !defined b_hash_table
#define ben_hash_table
#endif
#include <stdint.h>
#include <stdlib.h>

struct b_hash_element_int
{
    int key;
    void *value;
};

struct b_hash_element_str
{
    char *key;
    void *value;
};

struct b_hash_table
{
    size_t size;
    uint8_t data[];
};
