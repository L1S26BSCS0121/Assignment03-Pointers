/*
 * Name       : Fahad Maqbool
 * Reg No     : L1S26BSCS0121
 * Assignment : 03 - Pointers
 * Question   : Q4 - Price Window
 */

#include <iostream>
#include <fstream>
using namespace std;

int windowSum(const int* start, int len);
const int* highest(const int* first, const int* last);

int main() {
    ifstream inFile("prices.txt");
    if (!inFile) {
        cout << "prices.txt not found!" << endl;
        return 0;
    }

    int w = 0;
    if (!(inFile >> w) || w <= 0) {
        cout << "Invalid window size!" << endl;
        return 0;
    }

    int prices[60];
    int n = 0;
    while (n < 60 && inFile >> prices[n]) {
        n++;
    }
    inFile.close();

    if (n < w) {
        cout << "Not enough prices!" << endl;
        return 0;
    }

    ofstream outFile("windows.txt");
    int bestTotal = 0, bestStart = 0;

    for (int k = 0; k <= n - w; k++) {
        int total = windowSum(prices + k, w);
        outFile << "Days " << k + 1 << "-" << k + w << ": " << total << endl;

        if (k == 0 || total > bestTotal) {
            bestTotal = total;
            bestStart = k;
        }
    }
    outFile.close();

    const int* top = highest(prices, prices + n - 1);
    double average = (double)bestTotal / w;

    cout << "Days read: " << n << endl;
    cout << "Window size: " << w << endl;
    cout << "Best window: days " << bestStart + 1 << "-" << bestStart + w << ", total " << bestTotal << endl;
    cout << "Average in best window: " << average << endl;
    cout << "Highest price: " << *top << " on day " << (top - prices) + 1 << endl;

    return 0;
}

int windowSum(const int* start, int len) {
    int sum = 0;
    for (const int* p = start; p < start + len; p++) {
        sum += *p;
    }
    return sum;
}

const int* highest(const int* first, const int* last) {
    const int* best = first;
    for (const int* p = first + 1; p <= last; p++) {
        if (*p > *best) {
            best = p;
        }
    }
    return best;
}
