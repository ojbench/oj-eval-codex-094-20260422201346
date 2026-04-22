#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    if (!(cin >> m >> n)) return 0;
    vector<vector<int>> a(m, vector<int>(n));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> a[i][j];
        }
    }

    // Output is 3m x 3n grid
    const int H = m * 3;
    const int W = n * 3;
    vector<vector<int>> out(H, vector<int>(W, 0));

    auto is_center = [](int r, int c){ return (r % 3 == 1) && (c % 3 == 1); };

    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            int br = r / 3; // base block row in a
            int bc = c / 3; // base block col in a

            if (is_center(r, c)) {
                out[r][c] = a[br][bc];
                continue;
            }

            // Determine A and B classes: centers at Manhattan distance 1 and 2 respectively
            // Centers exist at coordinates (3*i+1, 3*j+1)
            vector<int> A, B;

            auto add_if_center = [&](int rr, int cc) {
                if (rr >= 0 && rr < H && cc >= 0 && cc < W && is_center(rr, cc)) {
                    int bi = rr / 3; int bj = cc / 3;
                    A.push_back(a[bi][bj]);
                }
            };
            auto add_if_center_B = [&](int rr, int cc) {
                if (rr >= 0 && rr < H && cc >= 0 && cc < W && is_center(rr, cc)) {
                    int bi = rr / 3; int bj = cc / 3;
                    B.push_back(a[bi][bj]);
                }
            };

            // Check four directions at distance 1 for A
            add_if_center(r-1, c);
            add_if_center(r+1, c);
            add_if_center(r, c-1);
            add_if_center(r, c+1);

            // Check positions at Manhattan distance exactly 2 for B
            // Patterns: (±2,0), (0,±2), (±1,±1)
            const int dr2[] = {-2, 2, 0, 0, -1, -1, 1, 1};
            const int dc2[] = {0, 0, -2, 2, -1, 1, -1, 1};
            for (int k = 0; k < 8; ++k) add_if_center_B(r + dr2[k], c + dc2[k]);

            auto avg = [](const vector<int>& v) -> double {
                long long s = 0; for (int x : v) s += x; return v.empty()?0.0: (double)s / v.size(); };

            double val = 0.0;
            if (A.empty() && B.empty()) {
                // Should not happen inside the grid, but keep safe
                val = a[br][bc];
            } else if (A.empty()) {
                val = avg(B);
            } else if (B.empty()) {
                val = avg(A);
            } else {
                val = avg(A) * 0.8 + avg(B) * 0.2;
            }

            int iv = (int)floor(val + 1e-9);
            if (iv < 0) iv = 0; if (iv > 100) iv = 100;
            out[r][c] = iv;
        }
    }

    // Print output
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cout << out[i][j] << ' ';
        }
        cout << '\n';
    }

    return 0;
}

