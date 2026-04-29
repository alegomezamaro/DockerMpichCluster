#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void inicializar_matrices(int *A, int *B, int N) {
    for (int i = 0; i < N * N; i++) {
        A[i] = (rand() % 10) + 1;
        B[i] = (rand() % 10) + 1;
    }
}

void multiplicar_porcion(int *local_A, int *B, int *local_C, int filas_locales, int N) {
    for (int i = 0; i < filas_locales; i++) {
        for (int j = 0; j < N; j++) {
            local_C[i * N + j] = 0;
            for (int k = 0; k < N; k++) {
                local_C[i * N + j] += local_A[i * N + k] * B[k * N + j];
            }
        }
    }
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = 1024; 
    if (argc > 1) {
        N = atoi(argv[1]);
    }

    int filas_locales = N / size;

    int *A = NULL;
    int *B = (int*)malloc(N * N * sizeof(int));
    int *C = NULL;
    int *local_A = (int*)malloc(filas_locales * N * sizeof(int));
    int *local_C = (int*)malloc(filas_locales * N * sizeof(int));

    if (rank == 0) {
        A = (int*)malloc(N * N * sizeof(int));
        C = (int*)malloc(N * N * sizeof(int));
        srand(time(NULL));
        inicializar_matrices(A, B, N);
    }

    double start_time, end_time;
    
    MPI_Barrier(MPI_COMM_WORLD);
    if (rank == 0) {
        start_time = MPI_Wtime();
    }

    MPI_Bcast(B, N * N, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Scatter(A, filas_locales * N, MPI_INT, local_A, filas_locales * N, MPI_INT, 0, MPI_COMM_WORLD);

    multiplicar_porcion(local_A, B, local_C, filas_locales, N);

    MPI_Gather(local_C, filas_locales * N, MPI_INT, C, filas_locales * N, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        end_time = MPI_Wtime();
        printf("N: %d | Nodos/Procesos: %d | Tiempo: %f segundos\n", N, size, end_time - start_time);
        free(A);
        free(C);
    }

    free(B);
    free(local_A);
    free(local_C);

    MPI_Finalize();
    return 0;
}