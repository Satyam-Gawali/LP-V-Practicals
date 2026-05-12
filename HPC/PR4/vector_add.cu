// Practical 4
// CUDA Program: Addition of Two Large Vectors
// Compile: nvcc -allow-unsupported-compiler -Xcompiler "/D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH" vector_add.cu -o run
// Run: run

#include <stdio.h>
#include <cuda_runtime.h>

__global__ void vectorAdd(int *a, int *b, int *c, int n)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if(i < n)
        c[i] = a[i] + b[i];
}

int main()
{
    int n = 10;
    int size = n * sizeof(int);

    int h_a[10] = {1,2,3,4,5,6,7,8,9,10};
    int h_b[10] = {10,9,8,7,6,5,4,3,2,1};
    int h_c[10];

    int *d_a, *d_b, *d_c;

    cudaMalloc((void**)&d_a, size);
    cudaMalloc((void**)&d_b, size);
    cudaMalloc((void**)&d_c, size);

    cudaMemcpy(d_a, h_a, size, cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, h_b, size, cudaMemcpyHostToDevice);

    vectorAdd<<<1, n>>>(d_a, d_b, d_c, n);

    cudaMemcpy(h_c, d_c, size, cudaMemcpyDeviceToHost);

    printf("Vector Addition Result:\n");

    for(int i = 0; i < n; i++)
        printf("%d ", h_c[i]);

    cudaFree(d_a);
    cudaFree(d_b);
    cudaFree(d_c);

    return 0;
}