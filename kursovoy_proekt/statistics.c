#include <stddef.h>
#include "statistics.h"

int find_min_index(const double q[], int n, int start, int end)
{
    if (q == NULL || n <= 0 || start < 0 || end < start || end >= n)
        return -1;

    int min_index = start;

    for (int i = start + 1; i <= end; i++)
    {
        if (q[i] < q[min_index])
            min_index = i;
    }

    return min_index;
}

int find_max_index(const double q[], int n, int start, int end)
{
    if (q == NULL || n <= 0 || start < 0 || end < start || end >= n)
        return -1;

    int max_index = start;

    for (int i = start + 1; i <= end; i++)
    {
        if (q[i] > q[max_index])
            max_index = i;
    }

    return max_index;
}

double find_min(const double q[], int n, int start, int end)
{
    int index = find_min_index(q, n, start, end);

    if (index == -1)
        return 0.0;

    return q[index];
}

double find_max(const double q[], int n, int start, int end)
{
    int index = find_max_index(q, n, start, end);

    if (index == -1)
        return 0.0;

    return q[index];
}
