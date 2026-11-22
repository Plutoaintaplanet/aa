/* Part A – Question 1 (a & b): Array Sum and Static Scheduling – subquestion (a); originally sum.c */
#include <stdio.h>
#include <omp.h>
 
int main(void) {
    int a[5] = {1, 2, 3, 4, 5};
    int sum = 0;
 
    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < 5; i++)
        sum += a[i];
 
    printf("Sum = %d\n", sum);
    return 0;
}

/* Part A – Question 1 (a & b): Array Sum and Static Scheduling – subquestion (b); originally schedule.c */
#include <stdio.h>
#include <omp.h>
 
int main(void) {
    int n;
    printf("Enter number of iterations: ");
    scanf("%d", &n);
 
    omp_set_num_threads(2);
 
    #pragma omp parallel for schedule(static, 2)
    for (int i = 0; i < n; i++)
        printf("Thread %d: Iteration %d\n",
               omp_get_thread_num(), i);
 
    return 0;
}
