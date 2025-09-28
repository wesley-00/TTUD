#include <bits/stdc++.h>
using namespace std;

const int N = 30;

int n, cap, c[N][N];
int x[N];
int load;
int appear[N];
int f;
int f_best;
int cmin;

void input()
{
    cin >> n >> cap;
    cmin = 1e9;
    for (int i = 0; i <= 2 * n; i++)
    {
        for (int j = 0; j <= 2 * n; j++)
        {
            cin >> c[i][j];
            if (i != j && cmin > c[i][j])
            {
                cmin = c[i][j];
            }
        }
    }
}

int check(int v, int k)
{
    if (appear[v] == 1)
    {
        return 0;
    }
    if (v > n)
    {
        if (appear[v - n] == 0)
        {
            return 0;
        }
    }
    else
    {
        if (load + 1 > cap)
        {
            return 0;
        }
    }
    return 1;
}

void solution()
{
    if (f + c[x[2 * n]][0] < f_best)
    {
        f_best = f + c[x[2 * n]][0];
    }
}

void Try(int k)
{
    for (int v = 1; v <= 2 * n; v++)
    {
        if (check(v, k))
        {
            x[k] = v;
            appear[v] = 1;
            if (v <= n)
            {
                load++;
            }
            else
            {
                load--;
            }
            f = f + c[x[k - 1]][v];
            if (k == 2 * n)
            {
                solution();
            }
            else
            {
                if (f + (2 * n - k + 1) * cmin < f_best)
                {
                    Try(k + 1);
                }
            }
            appear[v] = 0;
            if (v <= n)
            {
                load--;
            }
            else
            {
                load++;
            }
            f = f - c[x[k - 1]][v];
        }
    }
}

void solve()
{
    for (int i = 0; i <= 2 * n; i++)
    {
        appear[i] = 0;
    }
    load = 0;
    f = 0;
    f_best = 1e9;
    x[0] = 0;
    Try(1);
    cout << f_best;
}

int main()
{
    input();
    solve();
    return 0;
}