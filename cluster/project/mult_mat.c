#include <mpi.h>
#include <stdlib.h>
#include <stdio.h>

#define N 4


int main(int argc, char** argv) {
    MPI_Init(NULL, NULL);
    int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    int world_size;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    int A[N][N], B[N][N], C[N][N];
    

    MPI_Finalize();
    return 0;
}