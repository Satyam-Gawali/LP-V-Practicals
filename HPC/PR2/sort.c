// Practical 2
// Parallel Bubble Sort and Merge Sort using OpenMP
// Compile: gcc sort.c -fopenmp -o run
// Run: ./run

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define MAX 100

// ---------- Bubble Sort ----------
void bubbleSort(int arr[], int n)
{
    int i, j, temp;

    for(i = 0; i < n - 1; i++)
    {
        #pragma omp parallel for private(j,temp)
        for(j = 0; j < n - i - 1; j++)
        {
            if(arr[j] > arr[j + 1])
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// ---------- Merge Functions ----------
void merge(int arr[], int l, int m, int r)
{
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    int L[100], R[100];

    for(i = 0; i < n1; i++)
        L[i] = arr[l + i];

    for(j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    i = 0;
    j = 0;
    k = l;

    while(i < n1 && j < n2)
    {
        if(L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while(i < n1)
        arr[k++] = L[i++];

    while(j < n2)
        arr[k++] = R[j++];
}

// ---------- Merge Sort ----------
void mergeSort(int arr[], int l, int r)
{
    if(l < r)
    {
        int m = (l + r) / 2;

        #pragma omp parallel sections
        {
            #pragma omp section
            mergeSort(arr, l, m);

            #pragma omp section
            mergeSort(arr, m + 1, r);
        }

        merge(arr, l, m, r);
    }
}

// ---------- Print Array ----------
void printArray(int arr[], int n)
{
    int i;
    for(i = 0; i < n; i++)
        printf("%d ", arr[i]);
}

// ---------- Main ----------
int main()
{
    int arr1[MAX], arr2[MAX];
    int n, i;
    double start, end;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr1[i]);
        arr2[i] = arr1[i];
    }

    // Bubble Sort
    start = omp_get_wtime();
    bubbleSort(arr1, n);
    end = omp_get_wtime();

    printf("\nBubble Sorted Array:\n");
    printArray(arr1, n);
    printf("\nBubble Sort Time: %f sec\n", end - start);

    // Merge Sort
    start = omp_get_wtime();
    mergeSort(arr2, 0, n - 1);
    end = omp_get_wtime();

    printf("\nMerge Sorted Array:\n");
    printArray(arr2, n);
    printf("\nMerge Sort Time: %f sec\n", end - start);

    return 0;
}