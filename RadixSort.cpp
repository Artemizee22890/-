#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>

using namespace std;



int FindMaximum(const vector<int>& A)
{
    int mx = A[0];
    for (int i = 1; i < A.size(); i++)
        mx = max(mx, A[i]);
    return mx;
}

void CountingSortByDigit(vector<int>& A, int exp)
{
    int N = A.size();
    vector<int> output(N);
    vector<int> C(10, 0);

    for (int i = 0; i < N; i++)
        C[(A[i] / exp) % 10]++;

    for (int i = 1; i < 10; i++)
        C[i] += C[i - 1];

    for (int i = N - 1; i >= 0; i--)
    {
        int digit = (A[i] / exp) % 10;
        output[C[digit] - 1] = A[i];
        C[digit]--;
    }

    A = output;
}

void RadixSort(vector<int>& A)
{
    int mx = FindMaximum(A);

    for (int exp = 1; mx / exp > 0; exp *= 10)
        CountingSortByDigit(A, exp);
}



vector<int> GenerateArray(int size)
{
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<int> dist(0, 99999);

    vector<int> A(size);
    for (int i = 0; i < size; i++)
        A[i] = dist(gen);

    return A;
}



long long Measure(const vector<int>& A)
{
    vector<int> copy = A;

    auto start = chrono::high_resolution_clock::now();

    RadixSort(copy);

    auto end = chrono::high_resolution_clock::now();

    volatile int sink = copy[0]; 

    return chrono::duration_cast<chrono::nanoseconds>(end - start).count();
}



int main()
{
    vector<int> sizes = { 100, 500, 1000, 5000, 10000 };
    const int TESTS = 500;

    cout << "RADIX SORT EXPERIMENT\n";
    cout << "Size\tAverage time (ns)\n";

    for (int size : sizes)
    {
        long double total = 0;

        for (int i = 0; i < TESTS; i++)
        {
            vector<int> data = GenerateArray(size);
            total += Measure(data);
        }

        cout << size << "\t" << total / TESTS << "\n";
    }

    return 0;
}