#include <stdio.h>
#include <omp.h>
 
int a[100], b[100], n;
 
void merge(int x[], int l, int m, int r) {
    int i = l, j = m + 1, k = l, t[100];
 
    while (i <= m && j <= r)
        t[k++] = (x[i] < x[j]) ? x[i++] : x[j++];
    while (i <= m) t[k++] = x[i++];
    while (j <= r) t[k++] = x[j++];
 
    for (i = l; i <= r; i++) x[i] = t[i];
}
 
void sort(int x[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        sort(x, l, m);
        sort(x, m + 1, r);
        merge(x, l, m, r);
    }
}
 
int main(void) {
    double start, end;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    if (n < 1 || n > 100) {
        printf("Enter n from 1 to 100.\n");
        return 1;
    }
 
    printf("Enter elements: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        b[i] = a[i];
    }
 
    start = omp_get_wtime();
    sort(a, 0, n - 1);
    end = omp_get_wtime();
    printf("Sequential time = %f seconds\n", end - start);
 
    int m = (n - 1) / 2;
    start = omp_get_wtime();
 
    #pragma omp parallel sections
    {
        #pragma omp section
        sort(b, 0, m);
 
        #pragma omp section
        sort(b, m + 1, n - 1);
    }
 
    merge(b, 0, m, n - 1);
    end = omp_get_wtime();
    printf("Parallel time = %f seconds\n", end - start);
 
    printf("Sorted array: ");
    for (int i = 0; i < n; i++) printf("%d ", b[i]);
    printf("\n");
    return 0;
}
