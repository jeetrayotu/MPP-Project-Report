/*
 * Real time (seconds)
 * 1 thread:  0.0028
 * 2 threads: 0.0027
 * 4 threads: 0.0028
 * 8 threads: 0.0030
 */

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

typedef struct {
    char first[16];
    char last[16];
    double gpa;
} Student;

int compare(const void *a, const void *b) {
    double d = ((Student *)b)->gpa - ((Student *)a)->gpa;
    return (d > 0) - (d < 0);
}

int main() {
    Student top[8];
    #pragma omp parallel
    {
        #pragma omp for nowait
        for (int i = 0; i < 8; i++) {
            char path[16];
            Student s;
            sprintf(path, "data/%d.csv", i + 1);
            FILE *f = fopen(path, "r");
            top[i].gpa = -1;
            while (fscanf(f, "%[^,],%[^,],%lf\n", s.first, s.last, &s.gpa) == 3) {
                if (s.gpa > top[i].gpa) {
                    top[i] = s;
                }
            }
            fclose(f);
        }

        #pragma omp barrier

        #pragma omp single
        {
            qsort(top, 8, sizeof(Student), compare);
            for (int i = 0; i < 8; i++) {
                printf("%s %s %.2f\n", top[i].first, top[i].last, top[i].gpa);
            }
        }
    }
    return 0;
}
