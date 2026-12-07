#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int fibSeq(int n) {
    if (n < 2) {
        return n;
    }

    int x, y;

    #pragma omp task shared(x)
    x = fibSeq(n - 1);

    #pragma omp task shared(y)
    y = fibSeq(n - 2);

    #pragma omp taskwait
    return x + y;
}

int main(int argc, char *argv[]) {
    int n;
    
    // Take argument for number of fibonacci numbers to output. Defaults to 10.
    // Example: ./lab04_2.out [n]
    if (argc > 1) {
        n = atoi(argv[1]);
    } else {
        n = 10;
    }

    #pragma omp parallel
    #pragma omp single
    {
        for (int i = 0; i < n; i++) {
            printf("%d ", fibSeq(i));
        }
        printf("\n");
    }

    return 0;
}
