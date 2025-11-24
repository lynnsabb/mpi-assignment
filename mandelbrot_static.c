// MPI Mandelbrot Set Computation - Static Scheduling
// Divides work evenly among processes upfront

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>

#define WIDTH 640
#define HEIGHT 480
#define MAX_ITER 255

struct complex {
    double real;
    double imag;
};

// Calculate Mandelbrot iteration count for a complex point
int cal_pixel(struct complex c) {
    double z_real = 0;
    double z_imag = 0;
    double z_real2, z_imag2, lengthsq;
    int iter = 0;
    
    do {
        z_real2 = z_real * z_real;
        z_imag2 = z_imag * z_imag;
        z_imag = 2 * z_real * z_imag + c.imag;
        z_real = z_real2 - z_imag2 + c.real;
        lengthsq = z_real2 + z_imag2;
        iter++;
    } while ((iter < MAX_ITER) && (lengthsq < 4.0));
    
    return iter;
}

void save_pgm(const char *filename, int image[HEIGHT][WIDTH]) {
    FILE* pgmimg;
    int temp;
    pgmimg = fopen(filename, "wb");
    fprintf(pgmimg, "P2\n");
    fprintf(pgmimg, "%d %d\n", WIDTH, HEIGHT);
    fprintf(pgmimg, "255\n");
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            temp = image[i][j];
            fprintf(pgmimg, "%d ", temp);
        }
        fprintf(pgmimg, "\n");
    }
    fclose(pgmimg);
}

int main(int argc, char *argv[]) {
    int rank, size;
    int image[HEIGHT][WIDTH];
    double start_time, end_time, total_time = 0;
    int N = 10; // number of trials
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    // Static scheduling: divide rows evenly among processes
    // Handle remainder rows by distributing them to first few processes
    int rows_per_process = HEIGHT / size;
    int remainder = HEIGHT % size;
    int start_row = rank * rows_per_process + (rank < remainder ? rank : remainder);
    int end_row = start_row + rows_per_process + (rank < remainder ? 1 : 0);
    int local_rows = end_row - start_row;
    
    // Allocate local buffer for this process's portion of the image
    int *local_image = (int *)malloc(local_rows * WIDTH * sizeof(int));
    
    if (rank == 0) {
        printf("=== Static Scheduling ===\n");
        printf("Total processes: %d\n", size);
        printf("Rows per process: ~%d\n", rows_per_process);
        printf("Running %d trials...\n\n", N);
    }
    
    // Run multiple trials
    for (int trial = 0; trial < N; trial++) {
        MPI_Barrier(MPI_COMM_WORLD);
        start_time = MPI_Wtime();
        
        struct complex c;
        // Each process computes its assigned block of rows
        for (int i = start_row; i < end_row; i++) {
            for (int j = 0; j < WIDTH; j++) {
                c.real = (j - WIDTH / 2.0) * 4.0 / WIDTH;
                c.imag = (i - HEIGHT / 2.0) * 4.0 / HEIGHT;
                local_image[(i - start_row) * WIDTH + j] = cal_pixel(c);
            }
        }
        
        MPI_Barrier(MPI_COMM_WORLD);
        end_time = MPI_Wtime();
        
        if (rank == 0) {
            double trial_time = end_time - start_time;
            total_time += trial_time;
            printf("Trial [%d]: %f seconds\n", trial + 1, trial_time);
        }
    }
    
    // Gather results from all processes using MPI_Gatherv
    // This handles variable-sized contributions from each process
    int *recvcounts = NULL;
    int *displs = NULL;
    
    if (rank == 0) {
        recvcounts = (int *)malloc(size * sizeof(int));
        displs = (int *)malloc(size * sizeof(int));
        
        // Calculate receive counts and displacements for each process
        for (int i = 0; i < size; i++) {
            int i_start = i * rows_per_process + (i < remainder ? i : remainder);
            int i_end = i_start + rows_per_process + (i < remainder ? 1 : 0);
            recvcounts[i] = (i_end - i_start) * WIDTH;
            displs[i] = (i == 0) ? 0 : displs[i-1] + recvcounts[i-1];
        }
    }
    
    // Gather all local results to rank 0
    MPI_Gatherv(local_image, local_rows * WIDTH, MPI_INT,
                image, recvcounts, displs, MPI_INT,
                0, MPI_COMM_WORLD);
    
    // Save image and print statistics
    if (rank == 0) {
        save_pgm("mandelbrot_static.pgm", image);
        printf("\nAverage execution time: %f ms\n", (total_time / N) * 1000);
        printf("Image saved as mandelbrot_static.pgm\n");
        
        free(recvcounts);
        free(displs);
    }
    
    free(local_image);
    MPI_Finalize();
    
    return 0;
}

