#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <cctype>
using namespace std;

class Graph {
    int V;
    vector<vector<int>> adj;

    void dfsHelper(int u, vector<bool>& seen) {
        seen[u] = true;
        cout << label(u) << " ";
        for (int v : adj[u])
            if (!seen[v]) dfsHelper(v, seen);
    }

public:
    bool letters = false;                       // print style

    explicit Graph(int n) : V(n), adj(n) {}

    string label(int x) { return letters ? string(1, 'A' + x) : to_string(x); }

    bool addEdge(int u, int v) {
        if (u < 0 || v < 0 || u >= V || v >= V) return false;
        adj[u].push_back(v);
        adj[v].push_back(u);
        return true;
    }

    void BFS(int s) {
        vector<bool> seen(V, false);
        queue<int> q;
        seen[s] = true;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            cout << label(u) << " ";
            for (int v : adj[u])
                if (!seen[v]) { seen[v] = true; q.push(v); }
        }
        cout << "\n";
    }

    void DFS(int s) {
        vector<bool> seen(V, false);
        dfsHelper(s, seen);
        cout << "\n";
    }
};

// "3" -> 3, "d" or "D" -> 3, anything else -> -1
int parse(const string& s) {
    if (isdigit((unsigned char)s[0])) {
        for (char c : s) if (!isdigit((unsigned char)c)) return -1;
        return s.size() > 9 ? -1 : stoi(s);
    }
    if (s.size() == 1 && isalpha((unsigned char)s[0]))
        return toupper(s[0]) - 'A';
    return -1;
}

int main() {
    int V, E;
    cout << "Vertices and edges: ";
    if (!(cin >> V >> E) || V <= 0 || E < 0) { cout << "Invalid input.\n"; return 1; }

    Graph g(V);
    cout << "Enter edges (e.g. 0 1  or  A B):\n";
    for (int i = 0; i < E; ) {
        string a, b;
        if (!(cin >> a >> b)) return 1;
        if (g.addEdge(parse(a), parse(b))) i++;
        else cout << "Invalid edge, try again.\n";
    }

    string s;
    int start;
    do {
        cout << "Start vertex: ";
        if (!(cin >> s)) return 1;
        start = parse(s);
    } while (start < 0 || start >= V);

    g.letters = isalpha((unsigned char)s[0]) && V <= 26;

    cout << "BFS: "; g.BFS(start);
    cout << "DFS: "; g.DFS(start);
}
