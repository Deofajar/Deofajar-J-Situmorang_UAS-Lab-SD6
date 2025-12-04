#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <queue>
#include <algorithm>

using namespace std;

// Representasi Graph
map<string, vector<pair<string, int>>> adj;
map<string, int> dist;
map<string, string> parent;   

void addEdge(string u, string v, int w) {
    adj[u].push_back({v, w});
    adj[v].push_back({u, w}); // Undirected ,karena ini nilai graphnya berarahhhh
}

int main() {
    // Inisialisasi Graf
    addEdge("Medan", "Tebing Tinggi", 70);
    addEdge("Medan", "Brastagi", 60);
    addEdge("Tebing Tinggi", "Pematangsiantar", 50);
    addEdge("Brastagi", "Sidikalang", 90);
    addEdge("Brastagi", "Pematangsiantar", 80);
    addEdge("Pematangsiantar", "Parapat", 45);
    addEdge("Pematangsiantar", "Sidikalang", 65);
    addEdge("Sidikalang", "Parapat", 120);

    // List kota untuk inisialisasi jarak
    vector<string> cities = {"Medan", "Tebing Tinggi", "Brastagi", "Pematangsiantar", "Sidikalang", "Parapat"};
    for(auto c : cities) dist[c] = 1e9;

    string startNode, endNode;
    cout << "Kota yang tersedia: Medan, Tebing Tinggi, Brastagi, Pematangsiantar, Sidikalang, Parapat" << endl;
    cout << "Masukkan Vertex Asal: "; getline(cin, startNode);
    cout << "Masukkan Vertex Tujuan: "; getline(cin, endNode);

    // Dijkstra
    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> pq; //pakcai pair agar bisa mentimpan 2 variabel sekaligus
    
    dist[startNode] = 0;
    pq.push({0, startNode});

    while(!pq.empty()) {
        string u = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if (d > dist[u]) continue;

        for(auto edge : adj[u]) {
            string v = edge.first;
            int weight = edge.second;
            
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[endNode] == 1e9) {
        cout << "Tidak ada jalur." << endl;
    } else {
        vector<string> path;
        string curr = endNode;
        while(curr != startNode) {
            path.push_back(curr);
            curr = parent[curr];
        }
        path.push_back(startNode);
        reverse(path.begin(), path.end());

        for(size_t i=0; i<path.size(); i++) {
            cout << path[i] << (i == path.size()-1 ? "" : " -> ");
        }
        cout << endl;
        cout << "Total Jarak: " << dist[endNode] << " km" << endl;
    }

    return 0;
}
