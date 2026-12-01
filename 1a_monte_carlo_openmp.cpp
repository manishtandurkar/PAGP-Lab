#include <iostream>
#include <cstdlib>
#include <omp.h>

#define SEED 3655942

using namespace std;

int main() {
	int n, num_threads;
	cout << "Enter number of trials: ";
	cin >> n;
	cout << "Enter number of threads: ";
	cin >> num_threads;
	int count = 0;
	double start = omp_get_wtime();
	#pragma omp parallel num_threads(num_threads)
	{
		int local_count = 0;
		unsigned int seed = SEED + omp_get_thread_num();
		#pragma omp for
		for (int i = 0; i < n; i++) {
			double x = (double)rand_r(&seed) / RAND_MAX;
			double y = (double)rand_r(&seed) / RAND_MAX;
			double z = x * x + y * y;
			if (z <= 1.0)
				local_count++;
		}
		#pragma omp atomic
		count += local_count;
	}
	double end = omp_get_wtime();
	double pi = (double)count / n * 4.0;
	cout << "\nTime: " << end - start << " seconds" << endl;
	cout << "Number of threads: " << num_threads << endl;
	cout << "Number of trials: " << n << endl;
	cout << "Estimated value of pi: " << pi << endl;
	return 0;
}
