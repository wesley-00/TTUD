#include <bits/stdc++.h>
using namespace std;

const int N = 100001;
int n, m;
vector<int> Adj[N];
int Num[N], Low[N];
int nbridges = 0;
bool cutVertex[N];
int parent[N];

int start_time = 0;

void input()
{
    cin >> n >> m;

    for (int i = 1; i <= m; i++)
    {
        int x, y;
        cin >> x >> y;
        Adj[x].push_back(y);
        Adj[y].push_back(x);
    }
    for (int i = 1; i <= n; i++)
    {
        Num[i] = 0;
        parent[i] = i;
        cutVertex[i] = false;
    }
}

void DFS(int u)
{
    Num[u] = Low[u] = ++start_time;
    int numChild = 0;
    for (int v : Adj[u])
    {
        if (Num[v] == 0)
        {
            numChild++;
            parent[v] = u;
            DFS(v);
            Low[u] = min(Low[v], Low[u]);
            if (Low[v] > Num[u])
            {
                nbridges++;
            }
            if (parent[u] == u && numChild > 1)
            {
                cutVertex[u] = true;
            }
            if (parent[u] != u && Low[v] >= Num[u])
            {
                cutVertex[u] = true;
            }
        }
        else if (parent[u] != v)
        {
            Low[u] = min(Low[u], Num[v]);
        }
    }
}

void DFS()
{
    int numCV = 0; // Number of cut vertexs
    for (int i = 1; i <= n; i++)
    {
        if (Num[i] == 0)
        {
            DFS(i);
        }
    }
    for (int i = 1; i <= n; i++)
    {
        if (cutVertex[i] == true)
        {
            numCV++;
        }
    }
    cout << numCV << " " << nbridges;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    input();
    DFS();
    return 0;
}
