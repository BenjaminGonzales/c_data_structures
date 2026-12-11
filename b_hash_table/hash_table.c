#include "hash_table.h"
#include <math.h>
#include <stdio.h>

int hash_int(int k, size_t buffer_size)
{
    double hash = 0;
    double A = 0.754382;
    int m = buffer_size;

    hash = floor(m * (fmod(k * A, 1)));
        
    return hash;
}

int hash_str();

int main()
{
    size_t m = 64;
    for (int i = 0; i < 100; i++)
    {
        int hash_value = hash_int(i, m);
        printf("%d: %d\n", i, hash_value);
    }
    return 0;
}
