// Project: Evaluate Performance Enhancement of Parallel Quicksort

import java.util.Random;
import java.util.Scanner;
import java.util.concurrent.ForkJoinPool;
import java.util.concurrent.RecursiveAction;

public class ParallelQuickSort {

    // Threshold determines when to switch from parallel to sequential
    // to avoid the overhead of creating too many small threads.
    private static final int THRESHOLD = 1000;

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        
        System.out.println("======================================================");
        System.out.println("   PARALLEL VS SEQUENTIAL QUICKSORT PERFORMANCE      ");
        System.out.println("======================================================");
        
        // 1. Show CPU Info
        int cores = Runtime.getRuntime().availableProcessors();
        System.out.println("Available CPU Cores: " + cores);

        // 2. Accept Array Size
        System.out.print("\nEnter array size (e.g., 1000000): ");
        int size;
        try {
            size = sc.nextInt();
            if (size <= 0) throw new Exception();
        } catch (Exception e) {
            System.out.println("Invalid input. Please enter a positive integer.");
            return;
        }

        // 3. Generate Random Data
        int[] originalArray = generateArray(size);
        int[] sequentialCopy = originalArray.clone();
        int[] parallelCopy = originalArray.clone();

        System.out.println("\nProcessing... please wait.");

        // 4. Sequential Execution
        long startTimeSeq = System.nanoTime();
        sequentialQuickSort(sequentialCopy, 0, sequentialCopy.length - 1);
        long endTimeSeq = System.nanoTime();
        double seqTimeSec = (endTimeSeq - startTimeSeq) / 1_000_000_000.0;

        // 5. Parallel Execution
        ForkJoinPool pool = new ForkJoinPool(cores);
        long startTimePar = System.nanoTime();
        pool.invoke(new QuicksortTask(parallelCopy, 0, parallelCopy.length - 1));
        long endTimePar = System.nanoTime();
        double parTimeSec = (endTimePar - startTimePar) / 1_000_000_000.0;

        // 6. Verification and Stats
        boolean isCorrect = isSorted(parallelCopy);
        printStats(seqTimeSec, parTimeSec, cores, isCorrect);
        
        sc.close();
    }

    // --- Core Logic Methods ---

    // Sequential QuickSort Implementation
    public static void sequentialQuickSort(int[] arr, int low, int high) {
        if (low < high) {
            int pivotIndex = partition(arr, low, high);
            sequentialQuickSort(arr, low, pivotIndex - 1);
            sequentialQuickSort(arr, pivotIndex + 1, high);
        }
    }

    // Task class for Parallelism
    static class QuicksortTask extends RecursiveAction {
        int[] arr;
        int low, high;

        QuicksortTask(int[] arr, int low, int high) {
            this.arr = arr;
            this.low = low;
            this.high = high;
        }

        @Override
        protected void compute() {
            if (low < high) {
                // Efficiency check: Use sequential for small sub-arrays
                if ((high - low) < THRESHOLD) {
                    sequentialQuickSort(arr, low, high);
                } else {
                    int pivotIndex = partition(arr, low, high);
                    
                    // Parallelize the two halves
                    QuicksortTask leftTask = new QuicksortTask(arr, low, pivotIndex - 1);
                    QuicksortTask rightTask = new QuicksortTask(arr, pivotIndex + 1, high);
                    
                    invokeAll(leftTask, rightTask);
                }
            }
        }
    }

    // Standard Partitioning Logic (Hoare or Lomuto - using Lomuto here for simplicity)
    private static int partition(int[] arr, int low, int high) {
        int pivot = arr[high];
        int i = (low - 1);
        for (int j = low; j < high; j++) {
            if (arr[j] <= pivot) {
                i++;
                swap(arr, i, j);
            }
        }
        swap(arr, i + 1, high);
        return i + 1;
    }

    private static void swap(int[] arr, int i, int j) {
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    // --- Helper Utilities ---

    private static int[] generateArray(int size) {
        Random rand = new Random();
        int[] arr = new int[size];
        for (int i = 0; i < size; i++) {
            arr[i] = rand.nextInt(100000) + 1; // Range 1 to 100,000
        }
        return arr;
    }

    private static boolean isSorted(int[] arr) {
        for (int i = 0; i < arr.length - 1; i++) {
            if (arr[i] > arr[i + 1]) return false;
        }
        return true;
    }

    private static void printStats(double seqTime, double parTime, int cores, boolean isCorrect) {
        double speedup = seqTime / parTime;
        double efficiency = (speedup / cores) * 100;

        System.out.println("\n---------------- RESULTS ----------------");
        System.out.printf("Sequential Time  : %.4f seconds\n", seqTime);
        System.out.printf("Parallel Time    : %.4f seconds\n", parTime);
        System.out.printf("Speedup Ratio    : %.2fx\n", speedup);
        System.out.printf("System Efficiency: %.2f%%\n", efficiency);
        System.out.println("Sorting Verified : " + (isCorrect ? "PASS" : "FAIL"));
        System.out.println("-----------------------------------------");
    }
}