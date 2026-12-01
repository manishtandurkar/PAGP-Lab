#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <gd.h>
#include <omp.h>

using namespace std;

// One distinct colour per thread (used for the scheduling pattern images)
const int threadColors[8][3] = {
	{255, 0, 0}, {0, 200, 0}, {0, 0, 255}, {255, 220, 0},
	{0, 220, 220}, {255, 0, 255}, {255, 128, 0}, {128, 0, 255}
};

// Convert img to grayscale in place; schedule is set beforehand with omp_set_schedule
// Returns the time taken by the parallel loop only
double toGray(gdImagePtr img) {
	int w = gdImageSX(img);
	int h = gdImageSY(img);

	double t = omp_get_wtime();
	#pragma omp parallel for schedule(runtime)
	for (int y = 0; y < h; y++) {
		for (int x = 0; x < w; x++) {
			int color = gdImageGetTrueColorPixel(img, x, y);
			int avg = (gdTrueColorGetRed(color) + gdTrueColorGetGreen(color) + gdTrueColorGetBlue(color)) / 3;
			gdImageSetPixel(img, x, y, gdTrueColor(avg, avg, avg));
		}
	}
	return omp_get_wtime() - t;
}

// Paint every row of img with the colour of the thread that processed it
void threadPattern(gdImagePtr img, int counts[]) {
	int w = gdImageSX(img);
	int h = gdImageSY(img);

	#pragma omp parallel for schedule(runtime)
	for (int y = 0; y < h; y++) {
		int tid = omp_get_thread_num();
		const int *c = threadColors[tid % 8];
		for (int x = 0; x < w; x++)
			gdImageSetPixel(img, x, y, gdTrueColor(c[0], c[1], c[2]));
		#pragma omp atomic
		counts[tid]++;
	}
}

void writePng(gdImagePtr img, const string &name) {
	FILE *fp = fopen(name.c_str(), "wb");
	if (!fp) {
		cout << "Cannot write " << name << endl;
		return;
	}
	gdImagePng(img, fp);
	fclose(fp);
}

int main(int argc, char *argv[]) {
	if (argc < 3 || argc > 4) {
		cout << "Usage: " << argv[0] << " <in.png> <out.png> [threads]" << endl;
		exit(1);
	}

	int threads = (argc == 4) ? atoi(argv[3]) : 4;
	if (threads < 1 || threads > 64) threads = 4;
	omp_set_num_threads(threads);

	FILE *ifp = fopen(argv[1], "rb");
	if (!ifp) {
		cout << "Cannot open " << argv[1] << endl;
		exit(1);
	}
	gdImagePtr src = gdImageCreateFromPng(ifp);
	fclose(ifp);
	if (!src) {
		cout << argv[1] << " is not a valid PNG" << endl;
		exit(1);
	}
	gdImagePaletteToTrueColor(src);

	int w = gdImageSX(src);
	int h = gdImageSY(src);
	cout << "Image: " << w << " x " << h << ", threads: " << threads << endl;

	// Colour -> black-and-white (grayscale) conversion
	gdImagePtr gray = gdImageClone(src);
	omp_set_schedule(omp_sched_static, 0);
	double t = toGray(gray);
	writePng(gray, argv[2]);
	gdImageDestroy(gray);
	cout << "Grayscale image written to " << argv[2] << " (" << t << " s)" << endl;

	// 1. Performance of scheduling techniques for varying chunk sizes
	const char *names[3] = {"static", "dynamic", "guided"};
	omp_sched_t kinds[3] = {omp_sched_static, omp_sched_dynamic, omp_sched_guided};
	int chunks[5] = {1, 10, 50, 100, 500};

	cout << endl << "Time (s) for grayscale conversion loop" << endl;
	printf("%-10s", "chunk");
	for (int s = 0; s < 3; s++) printf("%12s", names[s]);
	printf("\n");
	for (int c = 0; c < 5; c++) {
		printf("%-10d", chunks[c]);
		for (int s = 0; s < 3; s++) {
			gdImagePtr img = gdImageClone(src);
			omp_set_schedule(kinds[s], chunks[c]);
			printf("%12.6f", toGray(img));
			gdImageDestroy(img);
		}
		printf("\n");
	}

	// 2. Scheduling pattern: each thread paints its rows with its own colour
	cout << endl << "Scheduling patterns (rows handled per thread)" << endl;
	int patternChunks[2] = {10, 100};
	for (int s = 0; s < 3; s++) {
		for (int c = 0; c < 2; c++) {
			int counts[64] = {0};
			gdImagePtr img = gdImageClone(src);
			omp_set_schedule(kinds[s], patternChunks[c]);
			threadPattern(img, counts);
			string name = string("pattern_") + names[s] + "_" + to_string(patternChunks[c]) + ".png";
			writePng(img, name);
			gdImageDestroy(img);

			printf("%-8s chunk %-4d ->", names[s], patternChunks[c]);
			for (int i = 0; i < threads; i++) printf(" T%d:%d", i, counts[i]);
			printf("  (%s)\n", name.c_str());
		}
	}

	cout << endl << "Thread colours: T0 red, T1 green, T2 blue, T3 yellow, T4 cyan, T5 magenta, T6 orange, T7 purple" << endl;

	gdImageDestroy(src);
	return 0;
}
