#include <bits/stdc++.h>
using namespace std;

const int N = 1e3 + 10;
int n, m, r, c;
int a[N][N];

typedef pair<int, int> ii;
queue<ii> qe;
int d[N][N];
int dx[] = {0, 0, -1, 1};
int dy[] = {1, -1, 0, 0};

void input()
{
    cin >> n >> m >> r >> c;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            cin >> a[i][j];
        }
    }
}

int solve()
{
    a[r][c] = 1;
    d[r][c] = 0;
    qe.push(ii(r, c));
    while (!qe.empty())
    {
        ii u = qe.front();
        qe.pop();
        for (int i = 0; i < 4; i++)
        {
            int x = u.first + dx[i];
            int y = u.second + dy[i];
            if (x < 1 || x > n || y < 1 || y > m)
            {
                return d[u.first][u.second] + 1;
            }
            if (a[x][y] == 0)
            {
                d[x][y] = d[u.first][u.second] + 1;
                a[x][y] = 1;
                qe.push(ii(x, y));
            }
        }
    }
    return -1;
}

int main()
{
    input();
    int ans = solve();
    cout << ans;
    return 0;
}