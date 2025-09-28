#include <bits/stdc++.h>
using namespace std;

const int N = 1010, MOD = 1e9 + 7;
int n, k1, k2, f[N][2];

void input()
{
    cin >> n >> k1 >> k2;
}

void solve()
{
    f[0][0] = f[0][1] = 1;
    for (int i = 1; i <= n; i++)
    {
        for (int j = k1; j <= k2; j++)
        {
            if (i - j >= 0)
            {
                f[i][1] = (f[i][1] + f[i - j][0]) % MOD;
            }
        }
        f[i][0] = f[i - 1][1];
    }
    cout << (f[n][0] + f[n][1]) % MOD;
}

int main()
{
    input();
    solve();
    return 0;
}