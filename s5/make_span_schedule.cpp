#include <bits/stdc++.h>
using namespace std;
#define MAX 10002

int n, m;
int d[MAX];
int outdegree[MAX];
int indegree[MAX];
int c[MAX];
struct Arc
{
    int v;
    int dur;
    Arc(int v_, int dur_)
    {
        v = v_;
        dur = dur_;
    }
};
vector<Arc> A[MAX];

void input()
{
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
    {
        cin >> d[i];
    }
    memset(outdegree, 0, sizeof(outdegree));
    memset(indegree, 0, sizeof(indegree));
    int u, v;
    for (int i = 1; i <= m; i++)
    {
        cin >> u >> v;
        outdegree[u]++;
        indegree[v]++;
        A[u].push_back(Arc(v, d[u]));
    }
    for (int i = 1; i <= n; i++)
    {
        if (outdegree[i] == 0)
        {
            A[i].push_back(Arc(n + 1, d[i]));
        }
    }
}
vector<int> topo_order;
void sortTopo()
{
    queue<int> Q;
    for (int i = 1; i <= n; i++)
    {
        if (indegree[i] == 0)
        {
            Q.push(i);
        }
    }
    while (!Q.empty())
    {
        int v = Q.front();
        Q.pop();
        topo_order.push_back(v);
        for (Arc e : A[v])
        {
            int end = e.v;
            indegree[end]--;
            if (indegree[end] == 0)
                Q.push(end);
        }
    }
}
void Critical_Path()
{
    memset(c, 0, sizeof(c));
    for (int u : topo_order)
    {
        for (Arc e : A[u])
        {
            c[e.v] = max(c[e.v], c[u] + e.dur);
        }
    }
    cout << c[n + 1];
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    input();
    sortTopo();
    Critical_Path();
    return 0;
}
