
#include <stdlib.h>
#include <limits.h>
#include "dynamic_array.h"

int add_element(double** array, int* size, int* capacity, double value)
{
    if (array == NULL || size == NULL || capacity == NULL)
        return 0;

    if (*array == NULL)
    {
        *capacity = 10;
        *array = (double*)malloc(*capacity * sizeof(double));

        if (*array == NULL)
        {
            *capacity = 0;
            return 0;
        }
    }

    if (*size >= *capacity)
    {
        if (*capacity > INT_MAX / 2)
            return 0;

        int new_capacity = *capacity * 2;

        double* temp = (double*)realloc(
            *array, new_capacity * sizeof(double));

        if (temp == NULL)
            return 0;

        *array = temp;
        *capacity = new_capacity;
    }

    (*array)[*size] = value;
    (*size)++;

    return 1;
}

void free_array(double** array)
{
    if (array != NULL && *array != NULL)
    {
        free(*array);
        *array = NULL;
    }
}
