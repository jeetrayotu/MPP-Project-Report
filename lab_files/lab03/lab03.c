/* Timing Information (time ./lab03.out):
 * ./lab03.out  0.04s user 0.01s system 193% cpu 0.026 total
 */

#include <stdio.h>
#include <math.h>
#include <omp.h>

#define SIZE 10

typedef struct {
    double data[SIZE];
    int front, count, done;
} Queue;

int enqueue(Queue *q, double v) {
    if (q -> count == SIZE) return 0;
    q -> data[(q -> front + q -> count++) % SIZE] = v;
    return 1;
}

int dequeue(Queue *q, double *v) {
    if (q -> count == 0) return 0;
    *v = q -> data[q -> front];
    q -> front = (q -> front + 1) % SIZE;
    q -> count--;
    return 1;
}

void convert(double v, char pos, char neg) {
    long s = lround(fabs(v) * 3600);
    printf("%.4f° converted to %ld° %ld′ %ld″ %c\n", v, s / 3600, s % 3600 / 60, s % 60, v < 0 ? neg : pos);
}

int main() {
    Queue lat = {0}, lon = {0};

    #pragma omp parallel sections num_threads(4)
    {
        #pragma omp section
        {
            FILE *f = fopen("latitude.csv", "r");
            double v;
            int added;
            while (fscanf(f, "%lf", &v) == 1) {
                do {
                    #pragma omp critical(latitude)
                    added = enqueue(&lat, v);
                } while (!added);
            }
            fclose(f);
            #pragma omp critical(latitude)
            lat.done = 1;
        }

        #pragma omp section
        {
            FILE *f = fopen("longitude.csv", "r");
            double v;
            int added;
            while (fscanf(f, "%lf", &v) == 1) {
                do {
                    #pragma omp critical(longitude)
                    added = enqueue(&lon, v);
                } while (!added);
            }
            fclose(f);
            #pragma omp critical(longitude)
            lon.done = 1;
        }

        #pragma omp section
        {
            double v;
            int removed, done = 0;
            while (!done) {
                #pragma omp critical(latitude)
                {
                    removed = dequeue(&lat, &v);
                    done = !removed && lat.done;
                }
                if (removed) convert(v, 'N', 'S');
            }
        }

        #pragma omp section
        {
            double v;
            int removed, done = 0;
            while (!done) {
                #pragma omp critical(longitude)
                {
                    removed = dequeue(&lon, &v);
                    done = !removed && lon.done;
                }
                if (removed) convert(v, 'E', 'W');
            }
        }
    }

    return 0;
}
