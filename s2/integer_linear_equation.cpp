#include <bits/stdc++.h>
using namespace std;

const int N = 100;
int n, M, a[N];
int f;
int num_sol;
int x[N];
int t[N];

void input()
{
    cin >> n >> M;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }
}

void solution()
{
    if (f == M)
    {
        num_sol++;
    }
}

void Try(int k)
{
    for (int v = 1; v <= (M - f - (t[n] - t[k])) / a[k]; v++)
    {
        x[k] = v;
        f += a[k] * x[k];
        if (k == n)
        {
            solution();
        }
        else
        {
            Try(k + 1);
        }
        f -= a[k] * x[k];
    }
}

void solve()
{
    f = 0;
    t[1] = a[1];
    for (int i = 2; i <= n; i++)
    {
        t[i] = t[i - 1] + a[i];
    }
    Try(1);
}

int main()
{
    input();
    solve();
    cout << num_sol;
    return 0;
}