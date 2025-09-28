#include <bits/stdc++.h>
using namespace std;

const int N = 1e3 + 10;
int n, m, a[N][N];

int L[N], R[N];
long long h[N];

vector<int> S;

void input()
{
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            cin >> a[i][j];
        }
    }
}

int compute()
{
    h[0] = -1;
    h[m + 1] = -1;
    S.clear();

    for (int j = 1; j <= m + 1; j++)
    {
        while (!S.empty() && h[j] < h[S[S.size() - 1]])
        {
            R[S[S.size() - 1]] = j;
            S.pop_back();
        }
        S.push_back(j);
    }

    for (int j = m; j >= 0; j--)
    {
        while (!S.empty() && h[j] < h[S[S.size() - 1]])
        {
            L[S[S.size() - 1]] = j;
            S.pop_back();
        }
        S.push_back(j);
    }
    long long ans = 0;
    for (int j = 1; j <= m; j++)
    {
        long long c = (R[j] - L[j] - 1) * h[j];
        ans = ans < c ? c : ans;
    }
    return ans;
}

void solve()
{
    long long ans = 0;
    for (int j = 1; j <= m; j++)
    {
        h[j] = 0;
    }
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            if (a[i][j] == 0)
            {
                h[j] = 0;
            }
            else
            {
                h[j] = h[j] + 1;
            }
        }
        int temp = compute();
        if (temp > ans)
        {
            ans = temp;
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