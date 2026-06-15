#include <bits/stdc++.h>
using namespace std;

// TOFIX:
// 1. PascalCase у переменных, функций
// 2. наличие фигурных скобок у выражений в одну строку

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     ifstream in("FileName");
//     if (!in) return 0;

//     int n;
//     in >> n;

//     vector<vector<int>> m(n, vector<int>(n));
//     for (int i = 0; i < n; ++i) {
//         for (int j = 0; j < n; ++j) {
//             in >> m[i][j];
//         }
//     }

//     for (int i = 0; i < n; ++i) {
//         int deg = 0;
//         for (int j = 0; j < n; ++j) {
//             deg += m[i][j];
//         }
//         deg += m[i][i]; // петля учитывается дважды
//         cout << deg << (i + 1 == n ? '\n' : ' ');
//     }

//     return 0;
// }

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream In("FileName");
    if (!In) {
        return 0;
    }

    int N = 0;
    In >> N;

    vector<vector<int>> M(N, vector<int>(N));
    
    int I = 0;
    int J = 0;
    for (I = 0; I < N; ++I) {
        for (J = 0; J < N; ++J) {
            In >> M[I][J];
        }
    }

    for (I = 0; I < N; ++I) {
        int Deg = 0;
        for (J = 0; J < N; ++J) {
            Deg += M[I][J];
        }
        Deg += M[I][I];
        cout << Deg << (I + 1 == N ? '\n' : ' ');
    }

    return 0;
}