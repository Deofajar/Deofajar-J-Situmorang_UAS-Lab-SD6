#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

void interpolationSearch(vector<int>& arr, int n, int x) {
    int lo = 0, hi = n - 1;
    
    cout << "Mencari Kursi No: " << x << endl;

    while (lo <= hi && x >= arr[lo] && x <= arr[hi]) {
        if (lo == hi) {
            if (arr[lo] == x) {
                cout << "Status: TERSEDIA" << endl;
                cout << "Detail: Ditemukan pada index [" << lo << "]" << endl;
                return;
            }
            break;
        }
        
        // Rumus Interpolation Search
        int pos = lo + (((double)(hi - lo) / (arr[hi] - arr[lo])) * (x - arr[lo]));

        if (arr[pos] == x) {
            cout << "Status: TERSEDIA" << endl;
            cout << "Detail: Ditemukan pada index [" << pos << "]" << endl;
            return;
        }

        if (arr[pos] < x)
            lo = pos + 1;
        else
            hi = pos - 1;
    }

    cout << "Status: TIDAK TERSEDIA" << endl;
    
    int closest = arr[0];
    int minDiff = abs(x - arr[0]);
    
    for(int val : arr) {
        if (abs(x - val) < minDiff) {
            minDiff = abs(x - val);
            closest = val;
        } else if (abs(x - val) == minDiff) {
             closest = max(closest, val);
        }
    }
    
    cout << "Opsi: Kursi terdekat yang tersedia adalah No. " << closest << endl;
}

int main() {
    int n;
    cin >> n;
    vector<int> arr(n);
    for(int i=0; i<n; i++) cin >> arr[i];
    
    int target;
    cin >> target;
    
    interpolationSearch(arr, n, target);
    
    return 0;
}

