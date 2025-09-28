#include <bits/stdc++.h>
using namespace std;

const int N = 50;

int n, m;
vector<int> T[N]; // T[i]: Teachers who can teach course i
int conflict[N][N];
int x[N];
int load[N];
int f_best;

void input()
{
    cin >> m >> n;
    for (int t = 1; t <= m; t++)
    {
        int k;
        cin >> k;
        int i;
        for (int j = 1; j <= k; j++)
        {
            cin >> i;
            T[i].push_back(t);
        }
    }

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            conflict[i][j] = 0;
        }
    }
    int k;
    cin >> k;
    for (int k1 = 1; k1 <= k; k1++)
    {
        int i, j;
        cin >> i >> j;
        conflict[i][j] = 1;
        conflict[j][i] = 1;
    }
}

int check(int v, int k)
{
    for (int i = 1; i <= k - 1; i++)
    {
        if (x[i] == v)
        {
            if (conflict[i][k] == 1 || conflict[k][i] == 1)
            {
                return 0;
            }
        }
    }
    return 1;
}

void solution()
{
    int maxLoad = -1e9;
    for (int t = 1; t <= m; t++)
    {
        if (maxLoad < load[t])
        {
            maxLoad = load[t];
        }
    }
    if (maxLoad < f_best)
    {
        f_best = maxLoad;
    }
}

void Try(int k)
{
    for (int i = 0; i < T[k].size(); i++)
    {
        int v = T[k][i];
        if (check(v, k))
        {

            x[k] = v;
            load[v]++;
            if (k == n)
            {
                solution();
            }
            else
            {
                if (load[v] < f_best)
                {
                    Try(k + 1);
                }
            }
            load[v]--;
        }
    }
}

void solve()
{
    for (int t = 1; t <= m; t++)
    {
        load[t] = 0;
    }
    f_best = 1e9;
    Try(1);
    cout << f_best;
}

int main()
{
    input();
    solve();
    return 0;
}