#include <stdio.h>
#include <stdlib.h>

int fibSeq(int n) {
    if (n < 2) {
        return n;
    }

    int x = fibSeq(n - 1);
    int y = fibSeq(n - 2);

    return x + y;
}

int main(int argc, char *argv[]) {
    int n;

    // Take argument for number of fibonacci numbers to output. Defaults to 10.
    // Example: ./lab04_1.out [n]
    if (argc > 1) {
        n = atoi(argv[1]);
    } else {
        n = 10;
    }

    for (int i = 0; i < n; i++) {
        printf("%d ", fibSeq(i));
    }
    printf("\n");

    return 0;
}
