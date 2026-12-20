#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

const int INF = 1e9;

int main() {
    setlocale(LC_ALL, "ukr");
    while (true) {
        int n;
        cout << "\nКiлькiсть вершин (1-20): ";
        if (!(cin >> n) || n < 1 || n > 20) break;

        vector<vector<int>> d(n, vector<int>(n, INF));
        vector<vector<int>> p(n, vector<int>(n, -1));

        cout << "Введiть матрицю (INF або 999 - немає ребра):\n";
        for (int i = 0; i < n; i++) {
            cout << "Рядок " << i + 1 << ": ";
            for (int j = 0; j < n; j++) {
                string s;
                cin >> s;
                if (s == "INF" || s == "inf" || s == "999") {
                    d[i][j] = (i == j) ? 0 : INF;
                }
                else {
                    d[i][j] = stoi(s);
                }
                if (i != j && d[i][j] < INF) p[i][j] = j;
            }
        }

        // Алгоритм Флойда-Уоршелла
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (d[i][k] < INF && d[k][j] < INF && d[i][k] + d[k][j] < d[i][j]) {
                        d[i][j] = d[i][k] + d[k][j];
                        p[i][j] = p[i][k];
                    }

        // Перевірка на від'ємний цикл
        bool neg = false;
        for (int i = 0; i < n; i++) if (d[i][i] < 0) neg = true;
        if (neg) cout << "Увага: є вiд'ємний цикл!\n";

        int ch;
        do {
            cout << "\n1 - Обидвi матрицi | 2 - Шлях мiж вершинами | 3 - Нова матриця | 4 - Вихiд\nВаш вибiр: ";
            cin >> ch;

            if (ch == 1) {
                cout << "\nМатриця вiдстаней:\n";
                for (int i = 0; i < n; i++) {
                    for (int j = 0; j < n; j++)
                        cout << setw(5) << (d[i][j] >= INF / 2 ? "INF" : to_string(d[i][j]));
                    cout << "\n";
                }
                cout << "\nМатриця шляхiв:\n";
                for (int i = 0; i < n; i++) {
                    for (int j = 0; j < n; j++)
                        cout << setw(5) << (i == j ? to_string(i + 1) : (p[i][j] == -1 ? "-" : to_string(p[i][j] + 1)));
                    cout << "\n";
                }
            }
            else if (ch == 2) {
                int u, v;
                cout << "Початкова i кiнцева вершини (1-" << n << "): ";
                cin >> u >> v;
                u--; v--;

                if (u < 0 || u >= n || v < 0 || v >= n || d[u][v] >= INF / 2) {
                    cout << "Шляху немає.\n";
                }
                else {
                    cout << "Довжина: " << d[u][v] << "\nМаршрут: " << u + 1;
                    for (int cur = u; cur != v; cur = p[cur][v])
                        cout << " -> " << p[cur][v] + 1;
                    cout << "\n";
                }
            }
            else if (ch == 4) {
                return 0;
            }
        } while (ch != 3);
    }
    return 0;
}