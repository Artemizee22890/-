#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>

using namespace std;



vector<int> CountSort(const vector<int>& A)
{
    int N = A.size();

    int M = A[0];
    for (int i = 1; i < N; i++)
        M = max(M, A[i]);

    vector<int> C(M + 1, 0);
    vector<int> B(N);

    for (int i = 0; i < N; i++)
        C[A[i]]++;

    for (int i = 1; i <= M; i++)
        C[i] += C[i - 1];

    for (int i = N - 1; i >= 0; i--)
    {
        B[C[A[i]] - 1] = A[i];
        C[A[i]]--;
    }

    return B;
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

    vector<int> result = CountSort(copy);

    auto end = chrono::high_resolution_clock::now();

    volatile int sink = result[0]; 

    return chrono::duration_cast<chrono::nanoseconds>(end - start).count();
}



int main()
{
    vector<int> sizes = { 100, 500, 1000, 5000, 10000 };
    const int TESTS = 500;

    cout << "COUNT SORT EXPERIMENT\n";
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
