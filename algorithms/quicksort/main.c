#include <stdio.h>
#include <string.h>
#include <stdint.h>

int comp_int (void *first, void *second)
{
    const int *a = (int *) first;
    const int *b = (int *) second;
    return *a - *b;
}

void swap (int element_size, void *first, void *second)
{
    uint8_t temp[64];

    memcpy(temp, first, element_size);
    memcpy(first, second, element_size);
    memcpy(second, temp, element_size);
}

int partition(void *to_sort, int element_size, int low, int high, int (*comp)(void *, void*))
{
    void *pivot = (uint8_t*) to_sort + low * element_size;

    void *low_val, *high_val;
    int i = low - 1;
    int j = high + 1;

    while (1)
    {
        do
        {
            i++;
            low_val = (uint8_t*) to_sort + i * element_size;
        } while (comp(low_val, pivot) < 0);
        do
        {
            j--;
            high_val = (uint8_t*) to_sort + j * element_size;
        } while (comp(high_val, pivot) > 0);
        if (i >= j) return j;

        swap(element_size, low_val, high_val);
    }
}

void quicksort(void *to_sort, int element_size, const int low, const int high, int (*comp)(void *, void*))
{
    if (low >= 0 && high >= 0 && low < high)
    {
        const int p = partition(to_sort, element_size, low, high, comp);

        quicksort(to_sort, element_size, low, p, comp);
        quicksort(to_sort, element_size, p + 1, high, comp);
    }
}

int main()
{
    //                       i              j
    int test[8] = {5, 3, 19, 2, 34, 11, 2, 89};
    //             3, 2, 11, 2, 34, 5, 19,
    //                          p
    int test2[12] = {15, 192, 14, 90, 59, 938, 37, 3, 64, 85, 18, 176};
    quicksort(test2, sizeof(int), 0, 11, comp_int);
    printf("sorted array: [");
    for (int i = 0; i < 11; i++)
    {
        printf("%d, ", test2[i]);
    }
    printf("]\n");
    return 0;
}