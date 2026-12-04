#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <windows.h>
#define RUNS        30      /* runs per kernel per vector size */
#define SHOW        10      /* elements of Z to display */
#ifndef MAX_EXP
#define MAX_EXP     28      /* largest size is 2^MAX_EXP */
#endif

/* c answer key */
void saxpy_c(long long n, float a, const float* x, const float* y, float* z)
{
    for (long long i = 0; i < n; i++)
        z[i] = a * x[i] + y[i];
}

/* assembly ver */
extern void saxpy_asm(long long n, float a, const float* x, const float* y, float* z);

/* stopwatch + other helpers */
static double now_ms(void)
{
    static LARGE_INTEGER freq = { 0 };
    LARGE_INTEGER t;
    if (freq.QuadPart == 0) QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&t);
    return (double)t.QuadPart * 1000.0 / (double)freq.QuadPart;
}
static float rand_float(float lo, float hi)
{
    return lo + (hi - lo) * ((float)rand() / (float)RAND_MAX);
}
static void print_first(const char* label, const float* z, long long n)
{
    long long k = n < SHOW ? n : SHOW;
    printf("  %-8s Z[0..%lld]:", label, k - 1);
    for (long long i = 0; i < k; i++)
        printf(" %.4f", z[i]);
    printf("\n");
}

/* compares assembly result with C result and returns mismatch count */
static long long check(const float* key, const float* test, long long n, float* max_diff)
{
    long long bad = 0;
    *max_diff = 0.0f;
    for (long long i = 0; i < n; i++) {
        float d = fabsf(key[i] - test[i]);
        float tol = 1e-6f * fmaxf(1.0f, fabsf(key[i]));
        if (d > *max_diff) *max_diff = d;
        if (d > tol) bad++;
    }
    return bad;
}

/* sample test */
static void example_check(void)
{
    float a = 2.0f;
    float x[3] = { 1.0f, 2.0f, 3.0f };
    float y[3] = { 11.0f, 12.0f, 13.0f };
    float zc[3], za[3];

    saxpy_c(3, a, x, y, zc);
    saxpy_asm(3, a, x, y, za);

    printf("Example (A = 2.0, X = 1, 2, 3, Y = 11, 12, 13):\n");
    printf("  C        Z = %.1f, %.1f, %.1f\n", zc[0], zc[1], zc[2]);
    printf("  x86-64   Z = %.1f, %.1f, %.1f\n", za[0], za[1], za[2]);
    printf("  Expected Z = 13.0, 16.0, 19.0\n\n");
}



int main(void)
{
    int exps[3] = { 20, 24, MAX_EXP };
    double avg_c[3] = { 0 }, avg_asm[3] = { 0 };
    int correct[3] = { 0 };
    int tested = 0;

    srand(2026);
    example_check();

    for (int s = 0; s < 3; s++) {
        int e = exps[s];
        long long n = 1LL << e;
        size_t bytes = (size_t)n * sizeof(float);

        /* allocate the four vectors; stop if there isn't enough memory */
        float* x = malloc(bytes);
        float* y = malloc(bytes);
        float* zc = malloc(bytes);
        float* za = malloc(bytes);
        if (!x || !y || !zc || !za) {
            printf("Not enough memory for n = 2^%d. Stopping.\n", e);
            free(x); free(y); free(zc); free(za);
            goto summary;
        }

        /* random data */
        float a = rand_float(1.0f, 5.0f);
        for (long long i = 0; i < n; i++) {
            x[i] = rand_float(-100.0f, 100.0f);
            y[i] = rand_float(-100.0f, 100.0f);
        }

        printf("==== n = 2^%d = %lld,  A = %.4f ====\n", e, n, a);

        /* C kernel: time RUNS runs */
        double total = 0.0;
        for (int r = 0; r < RUNS; r++) {
            double t0 = now_ms();
            saxpy_c(n, a, x, y, zc);
            total += now_ms() - t0;
        }
        avg_c[s] = total / RUNS;

        /* x86-64 kernel: time RUNS runs */
        total = 0.0;
        for (int r = 0; r < RUNS; r++) {
            double t0 = now_ms();
            saxpy_asm(n, a, x, y, za);
            total += now_ms() - t0;
        }
        avg_asm[s] = total / RUNS;

        print_first("C", zc, n);
        print_first("x86-64", za, n);

        float max_diff;
        long long bad = check(zc, za, n, &max_diff);
        correct[s] = (bad == 0);
        if (bad == 0)
            printf("  Correctness check: x86-64 kernel output is CORRECT (matches C for all %lld elements)\n", n);
        else
            printf("  Correctness check: x86-64 kernel output is INCORRECT (%lld of %lld elements differ, max diff %g)\n",
                   bad, n, max_diff);
        printf("  Average kernel time over %d runs:  C = %.4f ms   x86-64 = %.4f ms\n\n", RUNS, avg_c[s], avg_asm[s]);

        free(x); free(y); free(zc); free(za);
        tested++;
    }

summary:
    printf("==== Summary (average of %d runs, kernel only) ====\n", RUNS);
    printf("%-10s %14s %14s %10s  %s\n", "n", "C (ms)", "x86-64 (ms)", "C/asm", "Check");
    for (int s = 0; s < tested; s++)
        printf("2^%-8d %14.4f %14.4f %10.2f  %s\n", exps[s], avg_c[s], avg_asm[s],
               avg_c[s] / avg_asm[s], correct[s] ? "correct" : "INCORRECT");
    return 0;
}
