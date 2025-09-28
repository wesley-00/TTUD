#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 10;
int n, a[N];
int temp[N];

int MOD = 1e9 + 7;

void input()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }
}

int merge(int left, int mid, int right)
{
    int i = left, j = mid + 1, k = left;
    int count = 0;
    while (i <= mid && j <= right)
    {
        if (a[i] <= a[j])
        {
            temp[k] = a[i];
            i++;
            k++;
        }
        else
        {
            temp[k] = a[j];
            k++;
            j++;
            count = (count + (mid - i + 1)) % MOD;
        }
    }
    while (i <= mid)
    {
        temp[k++] = a[i++];
    }
    while (j <= right)
    {
        temp[k++] = a[j++];
    }
    for (int i = left; i <= right; i++)
    {
        a[i] = temp[i];
    }
    return count;
}

int countInversions(int left, int right)
{

    int inversion_count = 0;
    if (left < right)
    {
        int mid = (left + right) / 2;
        inversion_count = (inversion_count + countInversions(left, mid)) % MOD;
        inversion_count = (inversion_count + countInversions(mid + 1, right)) % MOD;
        inversion_count = (inversion_count + merge(left, mid, right)) % MOD;
    }
    return inversion_count;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    input();
    int ans = countInversions(1, n);
    cout << ans;
    return 0;
}