#include <stdio.h>
#include <omp.h>
 
int main(void) {
    const int n = 1000000;
    double sum = 0.0, start, end;
 
    start = omp_get_wtime();
    for (int i = 0; i < n; i++)
        sum += (i % 2 ? -1.0 : 1.0) / (2 * i + 1);
    end = omp_get_wtime();
    printf("Serial PI = %.10f\n", 4 * sum);
    printf("Serial time = %f seconds\n", end - start);
 
    sum = 0.0;
    start = omp_get_wtime();
 
    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < n; i++)
        sum += (i % 2 ? -1.0 : 1.0) / (2 * i + 1);
 
    end = omp_get_wtime();
    printf("Parallel PI = %.10f\n", 4 * sum);
    printf("Parallel time = %f seconds\n", end - start);
    return 0;
}
