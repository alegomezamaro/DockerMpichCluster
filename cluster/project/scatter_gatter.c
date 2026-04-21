#include <mpi.h>
#include <stdlib.h>
#include <stdio.h>


int main(int argc, char** argv) {

    int *number;
    int *localNumber;

    MPI_Init(NULL, NULL);
    int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    int world_size;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);



    if(16 % world_size !=0 || world_size == 0 || world_size > 16) {
        printf("Indivisible\n");
        MPI_Finalize();
        return 0;
    }

    int count = 16/world_size;

    number = (int*)malloc(16 * sizeof(int));
    localNumber = (int*)malloc(count * sizeof(int));

    if(world_rank == 0) {
        for(int i = 0; i < 16; i++) {
            number[i] = i;
        }
    }

    MPI_Scatter(number, count, MPI_INT, localNumber, count, MPI_INT, 0, MPI_COMM_WORLD);
    if(world_rank == 1){
        printf("Soy el nodo 1 y he recibido %d, los numeros que recibi son: ", count);
    }
    for(int j = 0; j < count; j++) {

        if(world_rank == 1){
            printf("%d => ", localNumber[j]);
        }
        localNumber[j] = localNumber[j]*2;

        if(world_rank == 1) {
            if(j < (count-1)){
                printf("%d ", localNumber[j]);
            }
            else{
                printf("%d\n", localNumber[j]);
            }
        }
    }


    MPI_Gather(localNumber, count, MPI_INT, number, count, MPI_INT, 0, MPI_COMM_WORLD);

    if(world_rank == 0) {
        printf("Soy el nodo %d, los numeros que recibi son: ", world_rank);
        for(int k = 0; k < 16; k++) {
            if(k < (16-1)){
                printf("%d ", number[k]);
            }
            else{
                printf("%d\n", number[k]);
            }
        }
    }

    
    free(number);
    free(localNumber);
      

    MPI_Finalize();
    return 0;
}