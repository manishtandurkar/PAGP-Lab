#include <iostream>
#include <cmath>
#include <omp.h>

using namespace std;

int strike(bool comp[], int start, int step, int stop) {
	int i; // BEWARE: i should be declared outside loop!
	for(i = start; i <= stop; i += step)
		comp[i] = true;
	return i;
}

// Print the primes left unmarked, only when n is small enough to read
void printPrimes(bool comp[], int n) {
	if(n > 100) return;
	for(int i = 2; i <= n; i++)
		if(!comp[i]) cout << i << " ";
	cout << endl;
}

// Independent check: count primes by trial division
int trialCount(int n) {
	int count = 0;
	for(int i = 2; i <= n; i++) {
		bool prime = true;
		for(int d = 2; d * d <= i; d++)
			if(i % d == 0) { prime = false; break; }
		if(prime) count++;
	}
	return count;
}

int unfriendlySieve(int n) {
	int m = sqrt(n);
	bool* comp = new bool[n+1]();

	double t = omp_get_wtime();

	int count = 0;
	for(int i = 2; i <= m; i++) {
		if(!comp[i]) {
			count++;
			strike(comp, 2*i, i, n);
		}
	}
	for(int i = m+1; i <= n; i++) {
		if(!comp[i]) {
			count++;
		}
	}

	t = omp_get_wtime() - t;
	cout << "Time: " << t << endl;
	printPrimes(comp, n);

	delete[] comp;
	return count;
}

int friendlySieve(int n) {
	int m = sqrt(n);
	bool* comp = new bool[n+1]();

	int *striker = new int[m];
	int *factor = new int[m];
	int fac_cnt = 0;

	double t = omp_get_wtime();

	int count = 0;
	for(int i = 2; i <= m; i++) {
		if(!comp[i]) {
			count++;
			factor[fac_cnt] = i;
			striker[fac_cnt] = strike(comp, 2*i, i, m);
			fac_cnt++;
		}
	}
	for(int left = m+1; left <= n; left += m) {
		int right = min(left+m-1, n);
		for(int k = 0; k < fac_cnt; k++) {
			striker[k] = strike(comp, striker[k], factor[k], right);
		}
		for(int i = left; i <= right; i++) {
			if(!comp[i]) {
				count++;
			}
		}
	}

	t = omp_get_wtime() - t;
	cout << "Time: " << t << endl;
	printPrimes(comp, n);

	delete[] striker;
	delete[] factor;
	delete[] comp;
	return count;
}

int parallelySieve(int n) {
	int m = sqrt(n);
	bool* comp = new bool[n+1]();

	int *striker = new int[m];
	int *factor = new int[m];
	int fac_cnt = 0;

	double t = omp_get_wtime();

	int count = 0;
	for(int i = 2; i <= m; i++) {
		if(!comp[i]) {
			count++;
			factor[fac_cnt] = i;
			striker[fac_cnt] = strike(comp, 2*i, i, m);
			fac_cnt++;
		}
	}
	for(int left = m+1; left <= n; left += m) {
		int right = min(left+m-1, n);
		#pragma omp parallel for
		for(int k = 0; k < fac_cnt; k++) {
			striker[k] = strike(comp, striker[k], factor[k], right);
		}
		#pragma omp parallel for reduction(+:count)
		for(int i = left; i <= right; i++) {
			if(!comp[i]) {
				count++;
			}
		}
	}

	t = omp_get_wtime() - t;
	cout << "Time: " << t << endl;

	delete[] striker;
	delete[] factor;
	delete[] comp;
	return count;
}

int main() {
	int n;
	cout << "Enter n: ";
	cin >> n;

	int u = unfriendlySieve(n);
	cout << "Unfriendly " << u << endl;
	int f = friendlySieve(n);
	cout << "Friendly " << f << endl;
	int p = parallelySieve(n);
	cout << "Parallely " << p << endl;

	cout << "All sieves agree: " << (u == f && f == p ? "YES" : "NO") << endl;
	if(n <= 1000000) {
		int tc = trialCount(n);
		cout << "Trial division count: " << tc
		     << "  Correct: " << (u == tc ? "YES" : "NO") << endl;
	}
}
