#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <omp.h>

#define SIZE 5
#define FILE "words.txt"

using namespace std;

string words[SIZE] = {"lorem", "ipsum", "dolor", "sit", "amet"};
int counts[SIZE] = {};

// lowercase and drop punctuation, so "Amet," matches "amet"
void lower(string &str) {
	string clean;
	for (int i = 0; i < str.size(); i++)
		if (isalpha((unsigned char)str[i]))
			clean += tolower((unsigned char)str[i]);
	str = clean;
}

int getCount(string fileName, string key) {
	lower(key);
	ifstream file(fileName);
	string word;
	int count = 0;
	while (file >> word) {
		lower(word);
		if(key == word) count++;
	}
	return count;
}

int main() {
	int threads;
	cout << "Enter number of threads: ";
	cin >> threads;
	omp_set_num_threads(threads);

	double t = omp_get_wtime();

	#pragma omp parallel for
	for (int i = 0; i < SIZE; i++) {
		counts[i] = getCount(FILE, words[i]);
	}

	t = omp_get_wtime() - t;
	cout << "Time: " << t << endl;

	for (int i = 0; i < SIZE; i++) {
		cout << words[i] << " " << counts[i] << endl;
	}
}
