#include <bits/stdc++.h>
using namespace std;
const int N = 100001;

int n, m;
vector<int> G[N];
vector<int> GT[N]; // do thi nguoc
int x[N];
int idex;
int ncc; // so thanh phan lien thong
bool visited[N];
void input()
{
    cin >> n >> m;
    int u, v;
    for (int i = 1; i <= m; i++)
    {
        cin >> u >> v;
        G[u].push_back(v);
        GT[v].push_back(u);
    }
}

void DFSG(int u)
{
    visited[u] = true;
    for (int v : G[u])
    {
        if (visited[v] == false)
        {
            DFSG(v);
        }
    }
    idex++;
    x[idex] = u;
}

void DFSG()
{
    for (int i = 1; i <= n; i++)
    {
        visited[i] = false;
    }
    idex = 0;
    for (int i = 1; i <= n; i++)
    {
        if (visited[i] == false)
        {
            DFSG(i);
        }
    }
}

void DFSGT(int u)
{
    visited[u] = true;
    for (int v : GT[u])
    {
        if (visited[v] == false)
        {
            DFSGT(v);
        }
    }
}
void DFSGT()
{
    for (int i = 1; i <= n; i++)
    {
        visited[i] = false;
    }
    ncc = 0;
    for (int i = n; i >= 1; i--)
    {
        if (visited[x[i]] == false)
        {
            DFSGT(x[i]);
            ncc++;
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    input();
    DFSG();
    DFSGT();
    cout << ncc;
    return 0;
}
