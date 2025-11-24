// MPI Mandelbrot Set Computation - Dynamic Scheduling
// Uses master-worker pattern to distribute work on-demand

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>

#define WIDTH 640
#define HEIGHT 480
#define MAX_ITER 255
#define WORK_TAG 1      // Tag for work assignment messages
#define TERMINATE_TAG 2 // Tag for termination messages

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
    int chunk_size = 10; // rows per work unit
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    if (rank == 0) {
        printf("=== Dynamic Scheduling ===\n");
        printf("Total processes: %d\n", size);
        printf("Chunk size: %d rows per work unit\n", chunk_size);
        printf("Running %d trials...\n\n", N);
    }
    
    // Run multiple trials
    for (int trial = 0; trial < N; trial++) {
        MPI_Barrier(MPI_COMM_WORLD);
        start_time = MPI_Wtime();
        
        if (rank == 0) {
            // Master process: implements dynamic work distribution
            int next_row = 0;
            int active_workers = size - 1;
            MPI_Status status;
            int row_data[2]; // [start_row, num_rows]
            
            // Send initial work chunks to all worker processes
            for (int worker = 1; worker < size; worker++) {
                if (next_row < HEIGHT) {
                    int rows_to_send = (next_row + chunk_size <= HEIGHT) ? chunk_size : HEIGHT - next_row;
                    row_data[0] = next_row;
                    row_data[1] = rows_to_send;
                    MPI_Send(row_data, 2, MPI_INT, worker, WORK_TAG, MPI_COMM_WORLD);
                    next_row += rows_to_send;
                } else {
                    MPI_Send(row_data, 0, MPI_INT, worker, TERMINATE_TAG, MPI_COMM_WORLD);
                    active_workers--;
                }
            }
            
            // Receive results and distribute more work (work-stealing pattern)
            while (active_workers > 0) {
                int row_buffer[chunk_size * WIDTH];
                int recv_data[2];
                
                // Receive completed work from any worker
                MPI_Recv(recv_data, 2, MPI_INT, MPI_ANY_SOURCE, MPI_ANY_TAG, MPI_COMM_WORLD, &status);
                MPI_Recv(row_buffer, recv_data[1] * WIDTH, MPI_INT, status.MPI_SOURCE, MPI_ANY_TAG, MPI_COMM_WORLD, &status);
                
                // Store received pixel data into the final image
                int start = recv_data[0];
                int num_rows = recv_data[1];
                for (int i = 0; i < num_rows; i++) {
                    for (int j = 0; j < WIDTH; j++) {
                        image[start + i][j] = row_buffer[i * WIDTH + j];
                    }
                }
                
                // Send next work chunk or terminate if no more work
                if (next_row < HEIGHT) {
                    int rows_to_send = (next_row + chunk_size <= HEIGHT) ? chunk_size : HEIGHT - next_row;
                    row_data[0] = next_row;
                    row_data[1] = rows_to_send;
                    MPI_Send(row_data, 2, MPI_INT, status.MPI_SOURCE, WORK_TAG, MPI_COMM_WORLD);
                    next_row += rows_to_send;
                } else {
                    MPI_Send(row_data, 0, MPI_INT, status.MPI_SOURCE, TERMINATE_TAG, MPI_COMM_WORLD);
                    active_workers--;
                }
            }
        } else {
            // Worker process: receives work chunks and processes them
            MPI_Status status;
            int row_data[2];
            
            while (1) {
                // Receive work assignment from master
                MPI_Recv(row_data, 2, MPI_INT, 0, MPI_ANY_TAG, MPI_COMM_WORLD, &status);
                
                // Check for termination signal
                if (status.MPI_TAG == TERMINATE_TAG) {
                    break;
                }
                
                // Process assigned work chunk
                int start_row = row_data[0];
                int num_rows = row_data[1];
                int *row_buffer = (int *)malloc(num_rows * WIDTH * sizeof(int));
                
                // Compute Mandelbrot set for assigned rows
                struct complex c;
                for (int i = 0; i < num_rows; i++) {
                    for (int j = 0; j < WIDTH; j++) {
                        c.real = (j - WIDTH / 2.0) * 4.0 / WIDTH;
                        c.imag = (start_row + i - HEIGHT / 2.0) * 4.0 / HEIGHT;
                        row_buffer[i * WIDTH + j] = cal_pixel(c);
                    }
                }
                
                // Send computed results back to master
                MPI_Send(row_data, 2, MPI_INT, 0, 0, MPI_COMM_WORLD);
                MPI_Send(row_buffer, num_rows * WIDTH, MPI_INT, 0, 0, MPI_COMM_WORLD);
                
                free(row_buffer);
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
    
    // Save image and print statistics
    if (rank == 0) {
        save_pgm("mandelbrot_dynamic.pgm", image);
        printf("\nAverage execution time: %f ms\n", (total_time / N) * 1000);
        printf("Image saved as mandelbrot_dynamic.pgm\n");
    }
    
    MPI_Finalize();
    
    return 0;
}

