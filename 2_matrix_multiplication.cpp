#include <iostream>
#include <omp.h>

using namespace std;

bool same(int *X, int *Y, int n) {
    for (int i = 0; i < n * n; i++)
        if (X[i] != Y[i]) return false;
    return true;
}

void print(const char *name, int *M, int n) {
    cout << name << ":" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << M[n*i + j] << "\t";
        cout << endl;
    }
}

int main() {
    int n, threads;
    cout << "Enter number of threads: ";
    cin >> threads;
    cout << "Enter matrix size: ";
    cin >> n;
    omp_set_num_threads(threads);

    int *A = new int[n * n];
    int *B = new int[n * n];
    int *S = new int[n * n]();   // serial result
    int *C1 = new int[n * n]();  // parallel, no explicit scope
    int *C2 = new int[n * n]();  // parallel, private(j, k)
    int i, j, k;

    for (i = 0; i < n * n; i++) {
        A[i] = i % 10;
        B[i] = (i * 7) % 10;
    }

    // Serial reference
    double t = omp_get_wtime();
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            for (k = 0; k < n; k++)
                S[n*i + j] += A[n*i + k] * B[n*k + j];
    double ts = omp_get_wtime() - t;

    // Without explicit data scope: j and k are shared by all threads
    t = omp_get_wtime();
    #pragma omp parallel for
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            for (k = 0; k < n; k++)
                C1[n*i + j] += A[n*i + k] * B[n*k + j];
    double t1 = omp_get_wtime() - t;

    // With explicit data scope: each thread gets its own j and k
    t = omp_get_wtime();
    #pragma omp parallel for private(j, k) shared(A, B, C2)
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            for (k = 0; k < n; k++)
                C2[n*i + j] += A[n*i + k] * B[n*k + j];
    double t2 = omp_get_wtime() - t;

    // Print matrices only when they are small enough to read
    if (n <= 10) {
        print("Matrix A", A, n);
        print("Matrix B", B, n);
        print("Serial result", S, n);
        print("Parallel result without scope", C1, n);
        print("Parallel result with private(j, k)", C2, n);
    }

    cout << "Serial time: " << ts << endl;
    cout << "Without scope time: " << t1
         << "  Correct: " << (same(S, C1, n) ? "YES" : "NO") << endl;
    cout << "With scope time: " << t2
         << "  Correct: " << (same(S, C2, n) ? "YES" : "NO") << endl;

    delete[] A; delete[] B; delete[] S; delete[] C1; delete[] C2;
}
