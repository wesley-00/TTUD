#include <bits/stdc++.h>
using namespace std;

const int N = 1010;
int n, T, D;
int a[N], t[N];
int F[N][101] = {0};

void input()
{
    cin >> n >> T >> D;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }
    for (int i = 1; i <= n; i++)
    {
        cin >> t[i];
    }
}

void solve()
{
    int ans = 0;
    for (int i = 1; i <= n; i++)
    {
        for (int k = t[i]; k <= T; k++)
        {
            int start = max(0, i - D);
            for (int j = start; j <= i - 1; j++)
            {
                F[i][k] = max(F[i][k], F[j][k - t[i]] + a[i]);
            }
            ans = max(ans, F[i][k]);
        }
    }
    cout << ans;
}

int main()
{
    input();
    solve();
    return 0;
}