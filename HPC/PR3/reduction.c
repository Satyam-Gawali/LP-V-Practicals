// Practical 3
// Min, Max, Sum and Average using Parallel Reduction
// Compile: gcc reduction.c -fopenmp -o run
// Run: ./run

#include <stdio.h>
#include <omp.h>

#define MAX 100

int main()
{
    int arr[MAX];
    int n, i;
    int min, max, sum = 0;
    float avg;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");
    for(i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    min = arr[0];
    max = arr[0];

    // Parallel Reduction
    #pragma omp parallel for reduction(+:sum) reduction(min:min) reduction(max:max)
    for(i = 0; i < n; i++)
    {
        sum += arr[i];

        if(arr[i] < min)
            min = arr[i];

        if(arr[i] > max)
            max = arr[i];
    }

    avg = (float)sum / n;

    printf("\nMinimum = %d", min);
    printf("\nMaximum = %d", max);
    printf("\nSum     = %d", sum);
    printf("\nAverage = %.2f", avg);

    return 0;
}