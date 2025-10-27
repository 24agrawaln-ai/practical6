#include <stdio.h>
#include <float.h>

#define MAX_KEYS 100

double calculateOptimalCost(int n, double p[], double q[]) {
    double e[MAX_KEYS + 2][MAX_KEYS + 1];
    double w[MAX_KEYS + 2][MAX_KEYS + 1];

    for (int i = 1; i <= n + 1; i++) {
        e[i][i - 1] = q[i - 1];
        w[i][i - 1] = q[i - 1];
    }

    for (int length = 1; length <= n; length++) {
        for (int i = 1; i <= n - length + 1; i++) {
            int j = i + length - 1;
            e[i][j] = DBL_MAX;
            w[i][j] = w[i][j - 1] + p[j] + q[j];

            for (int r = i; r <= j; r++) {
                double t = e[i][r - 1] + e[r + 1][j] + w[i][j];
                if (t < e[i][j]) {
                    e[i][j] = t;
                }
            }
        }
    }
    return e[1][n];
}

int main() {
    int n = 4;
    int keys[] = {0, 10, 20, 30, 40};
    double p[] = {0, 0.1, 0.2, 0.4, 0.3};
    double q[] = {0.05, 0.1, 0.05, 0.05, 0.1};

    double minCost = calculateOptimalCost(n, p, q);

    printf("%.4f\n", minCost);

    return 0;
}
