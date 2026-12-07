#include <stdio.h>
#include <omp.h>

// Name: Zachary Tennant
// ID: 100781368
// Date: 23/09/2026

// Time Command Outputs
// ---- time ./pi_parallel.out ----
// pi = 3.141593
// ./pi_parallel.out  0.01s user 0.00s system 90% cpu 0.012 total
// ---- time ./pi_serial.out ----
// pi = 3.141593
// ./pi_serial.out  0.01s user 0.00s system 49% cpu 0.018 total

static long num_steps = 1000000;
double step;

int main () {
    double pi;
    double sum = 0.0;

    step = 1.0/(double)num_steps;

    omp_set_num_threads(2);
    #pragma omp parallel for reduction(+:sum) // use reduction directive to synchronize sum variable across threads
    {
        for (int i=0; i < num_steps; i++) {
            double x = (i + 0.5) * step;
            sum = sum + 4/(1.0+x*x);
        }
    }
    pi = step * sum;
    printf("pi = %f\n", pi);
}