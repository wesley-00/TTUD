#include <bits/stdc++.h>
using namespace std;
const int N = 1e6 + 10;
int n, m, a[N];

int M[30][N];

void preprocessing()
{
    for (int i = 0; (1 << i) <= n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            M[i][j] = -1;
        }
    }
    for (int j = 0; j < n; j++)
    {
        M[0][j] = j;
    }

    for (int i = 1; (1 << i) <= n; i++)
    {
        for (int j = 0; j + (1 << i) - 1 < n; j++)
        {
            if (a[M[i - 1][j]] < a[M[i - 1][j + (1 << (i - 1))]])
            {
                M[i][j] = M[i - 1][j];
            }
            else
            {
                M[i][j] = M[i - 1][j + (1 << (i - 1))];
            }
        }
    }
}

int rmq(int i, int j)
{
    int k = log2(j - i + 1);
    int p2k = 1 << k;
    if (a[M[k][i]] < a[M[k][j - p2k + 1]])
    {
        return M[k][i];
    }
    else
    {
        return M[k][j - p2k + 1];
    }
}

int main()
{
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    preprocessing();
    long long Q = 0;
    cin >> m;
    for (int k = 1; k <= m; k++)
    {
        int i, j;
        cin >> i >> j;
        Q = Q + a[rmq(i, j)];
    }
    cout << Q;
    return 0;
}