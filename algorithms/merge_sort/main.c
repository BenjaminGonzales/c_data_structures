#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int comp_int(void *a, void *b)
{
    return *(int *) a - *(int *) b;
}



void merge(void *source_buffer, void *work_buffer, const int element_size,
    const int left_index, const int right_index, const int end_index,
    int (comp)(void *, void*))
{
    int i = left_index;
    int j = right_index;

    for (int k = left_index; k < end_index; k++)
    {
        void *runner = (uint8_t *) work_buffer + k * element_size;
        void *left_buffer = (uint8_t *) source_buffer + i * element_size;
        void *right_buffer = (uint8_t *) source_buffer + j * element_size;
        if (i < right_index && (j >= end_index || comp(left_buffer, right_buffer) < 0))
        {
            memcpy(runner, left_buffer, element_size);
            i++;
        }
        else
        {
            memcpy(runner, right_buffer, element_size);
            j++;
        }
    }
}

void mergesort (void *to_sort, int element_size, const int array_size,
    int (comp)(void *, void*))
{
    const int size_in_bytes = array_size * element_size;
    void *work_buffer = malloc(size_in_bytes);
    if (!work_buffer) return;

    for (int width = 1; width < array_size; width *= 2)
    {
        for (int i = 0; i < array_size; i += 2 * width)
        {
            int right_index = i + width;
            right_index = right_index > array_size ? array_size : right_index;
            int end_index = i + width * 2;
            end_index = end_index > array_size ? array_size : end_index;
            merge(to_sort, work_buffer, element_size,
                i, right_index, end_index, comp);
        }
        memcpy(to_sort, work_buffer, size_in_bytes);
    }
    free(work_buffer);
}

int reverse(int x) {
    uint32_t to_ret = 0;
    uint32_t upper_bound = (uint32_t) 1 << 31;

    const int negative = (x & 0x80000000) != 0;
    if (!negative)
        upper_bound -= 1;

    int base = negative ? -x : x;
//                             0x80000000
    uint32_t lower31 =  base & 0x7FFFFFFF;
    uint32_t val = 1000000000;
    uint32_t inv_val = 1;

    int building = 0;
    int potential_overflow = 0;

    for(int i = 0; i < 10; i++)
    {
        uint32_t a = lower31 / val;
        uint32_t to_add = a % 10;

        if (to_add != 0)
            building = 1;

        if (i == 0 && to_add != 0)
            potential_overflow = 1;

        if (i == 9 && to_add > 2 && potential_overflow)
            return 0;

        to_ret += to_add * inv_val;

        if (to_ret >= upper_bound)
            return 0;

        if (to_add != 0 || building)
            inv_val *= 10;
        val /= 10;
    }
    int ans = (int) to_ret;
    if (negative)
        ans = -ans;

    return ans;
}
//

int main(void)
{
    int test[10] = {52, 12, 532, 13, 7, 126, 25, 72, 14, 65};
    mergesort(test, sizeof(int), 10, comp_int);
    printf("sorted: [ ");
    for (int i = 0; i < 10; i++)
    {
        printf("%d, ", test[i]);
    }
    printf("]\n");

    int x = 123;
    printf("reverse: %d\n", reverse(x));
    return 0;
}