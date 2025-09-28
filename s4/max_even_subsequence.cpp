#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 10;
int n;
long long S[N], ans = -1e18, a[N];

void input()
{
    cin >> n;
    S[0] = 0;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        S[i] = S[i - 1] + a[i];
    }
}

void solve()
{
    long long oddSum = 1e18;
    long long evenSum = 0;
    for (int i = 1; i <= n; i++)
    {
        if (S[i] % 2 == 0)
        {
            ans = max(ans, S[i] - evenSum);
            evenSum = min(evenSum, S[i]);
        }
        else
        {
            ans = max(ans, S[i] - oddSum);
            oddSum = min(oddSum, S[i]);
        }
    }
    if (ans == -1e18)
        cout << "NOT_FOUND";
    else
        cout << ans;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    input();
    solve();
    return 0;
}
