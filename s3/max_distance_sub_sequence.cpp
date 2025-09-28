#include <bits/stdc++.h>
using namespace std;

const int N = 100010;
int C, n, a[N], T;

int check(int D)
{
    int last = a[1];
    int count = 1;
    for (int i = 2; i <= n; i++)
    {
        if (a[i] - last >= D)
        {
            count++;
            last = a[i];
            if (count >= C)
            {
                return 1;
            }
        }
    }
    return 0;
}

int maxDistance()
{
    int left = 0, right = a[n] - a[1];
    while (left < right)
    {
        int mid = (left + right) / 2;
        if (check(mid))
        {
            left = mid + 1;
        }
        else
        {
            right = mid;
        }
    }
    return left - 1;
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(NULL);
    cout.tie(NULL);
    cin >> T;
    for (int i = 1; i <= T; i++)
    {
        cin >> n >> C;
        for (int j = 1; j <= n; j++)
        {
            cin >> a[j];
        }
        sort(a + 1, a + n + 1);
        int res = maxDistance();
        cout << res << endl;
    }
    return 0;
}