// isort_demo
// Focus: simple code, high performance, no unnecessary allocations
// Dependency: only STL

#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <cstdint>
#include <algorithm>

// === Config ====
static constexpr int N = 50'000; // number of elements to sort

// === Utility ===
static inline void heapify(std::vector<int>& arr, int n, int i) {
	int largest = i;
	int l = 2 * i + 1; //left
	int r = 2 * i + 2; //rigth

	if (l < n && arr[l] > arr[largest]) largest = l;
	if (r < n && arr[r] > arr[largest]) largest = r;

	if (largest != i) {
		std::swap(arr[i], arr[largest]);
		heapify(arr, n, largest);
	}
}

static void heapSort(std::vector<int>& arr) {
	int n = (int)arr.size();
	
	// build heap (rearrange array)
	for (int i = n / 2 - 1; i >= 0; --i)
		heapify(arr, n, i);

	//extract elements
	for (int i = n - 1; i > 0; --i) {
		std::swap(arr[0], arr[i]);
		heapify(arr, i, 0);
	}
}

int main(int, char**) {
	//generate random numbers
	std::vector<int> data(N);
	std::mt19937 rng(12345); // fixed seed
	std::uniform_int_distribution<int> dist(0, 1'000'000);
	for (int i = 0; i < N; ++i) data[i] = dist(rng);

	//measure time
	auto start = std::chrono::high_resolution_clock::now();
	heapSort(data);
	auto end = std::chrono::high_resolution_clock::now();
	float ms = std::chrono::duration<float, std::milli>(end - start).count();

	// output result
	std::cout << "Sorted " << N << " numbers in " << ms << " ms\n";

	//print first 20 numbers as check
	for (int i = 0; i < 20; ++i)
		std::cout << data[i] << "";
	std::cout << "\n";

	return 0;
}