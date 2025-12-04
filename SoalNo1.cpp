#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;
    
    vector<int> manager(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> manager[i];
    }

    int max_depth = 0;

    for (int i = 1; i <= n; i++) {
        int current_depth = 1;
        int curr = i;
        
        // Telusuri ke atas sampai manager = -1
        while (manager[curr] != -1) {
            curr = manager[curr];
            current_depth++;
        }
        
        if (current_depth > max_depth) {
            max_depth = current_depth;
        }
    }

    cout << max_depth << endl;

    return 0;
}