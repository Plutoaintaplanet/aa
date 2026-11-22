/* Part A – Question 3 (a & b): Fibonacci Tasks and Maximum Element – subquestion (a); originally fib.c */
#include <stdio.h>
#include <omp.h>
 
int main(void) {
    int n;
    long long a[50];
    printf("Enter n (1 to 50): ");
    scanf("%d", &n);
    if (n < 1 || n > 50) return 1;
 
    #pragma omp parallel
    {
        #pragma omp single
        {
            for (int i = 0; i < n; i++) {
                #pragma omp task firstprivate(i) shared(a)
                {
                    long long x = 0, y = 1, z;
                    for (int j = 0; j < i; j++) {
                        z = x + y;
                        x = y;
                        y = z;
                    }
                    a[i] = x;
                }
            }
            #pragma omp taskwait
        }
    }
 
    printf("Fibonacci series: ");
    for (int i = 0; i < n; i++) printf("%lld ", a[i]);
    printf("\n");
    return 0;
}

/* Part A – Question 3 (a & b): Fibonacci Tasks and Maximum Element – subquestion (b); originally max.c */
#include <stdio.h>
#include <omp.h>
 
int main(void) {
    int a[5] = {10, 25, 5, 40, 15};
    int max = a[0];
 
    #pragma omp parallel for reduction(max:max)
    for (int i = 0; i < 5; i++)
        if (a[i] > max) max = a[i];
 
    printf("Maximum = %d\n", max);
    return 0;
}
