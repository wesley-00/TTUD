#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 10;
int n;
pair<int, int> x[N];

void input()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        cin >> x[i].first >> x[i].second;
    }
}

bool cmp(pair<int, int> X1, pair<int, int> X2)
{
    return X1.second < X2.second;
}

int solve()
{
    int ans = 0;
    int last = 0;
    sort(x + 1, x + n + 1, cmp);
    for (int i = 1; i <= n; i++)
    {
        if (x[i].first > last)
        {
            ans++;
            last = x[i].second;
        }
    }
    return ans;
}
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    input();
    int ans = solve();
    cout << ans;
    return 0;
}