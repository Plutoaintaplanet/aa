#include <stdio.h>
#include <mpi.h>
 
int main(int argc, char *argv[]) {
    int rank, x = 100;
 
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
 
    if (rank == 1)
        MPI_Send(&x, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
 
    if (rank == 0) {
        MPI_Recv(&x, 1, MPI_INT, 1, 0, MPI_COMM_WORLD,
                 MPI_STATUS_IGNORE);
        printf("Root received: %d\n", x);
    }
 
    MPI_Bcast(&x, 1, MPI_INT, 0, MPI_COMM_WORLD);
    printf("Process %d received broadcast: %d\n", rank, x);
 
    MPI_Finalize();
    return 0;
}
