#include <bits/stdc++.h>
using namespace std;

// Số lượng đỉnh và cạnh
int n, m;

// Mỗi đỉnh i có:
//   - c[i]: chi phí đỉnh i
//   - d[i]: số bước có thể đi sau khi trả tiền tại đỉnh i
long long c[5001], d[5001];

// f[u][rem]: chi phí tối thiểu để đến đỉnh u với rem bước còn lại
long long f[5001][5001];

// Danh sách kề của đồ thị
vector<int> X[5001];

typedef pair<long long, long long> ii; // (chi phí, bước còn lại)
typedef pair<ii, int> iii;             // ((chi phí, bước còn lại), đỉnh hiện tại)

priority_queue<iii, vector<iii>, greater<iii>> pri;

long long find_path(int start, int finish)
{
    // Khởi tạo chi phí ban đầu là vô cùng
    for (int i = 1; i <= n; i++)
    {
        for (int j = 0; j <= n; j++)
        {
            f[i][j] = 1e18;
        }
    }

    // Tại đỉnh bắt đầu: chi phí c[start] và có d[start] bước đi
    f[start][d[start]] = c[start];
    pri.push(iii(ii(f[start][d[start]], d[start]), start));

    while (!pri.empty())
    {
        // Lấy trạng thái có chi phí nhỏ nhất ra
        int u = pri.top().second;
        long long cost = pri.top().first.first;
        int remaining_des = pri.top().first.second;
        pri.pop();

        // Nếu trạng thái không còn là tối ưu (đã bị cập nhật), bỏ qua
        if (cost != f[u][remaining_des])
            continue;

        // Nếu đã tới đỉnh đích thì trả về chi phí
        if (u == finish)
            return cost;

        // Duyệt tất cả đỉnh kề v của đỉnh u
        for (int v : X[u])
        {
            if (remaining_des > 0)
            {
                // TH1: Đi tiếp sang đỉnh v nếu còn bước mà không cần trả tiền
                if (f[v][remaining_des - 1] > cost)
                {
                    f[v][remaining_des - 1] = cost;
                    pri.push(iii(ii(cost, remaining_des - 1), v));
                }

                // TH2: Trả tiền tại đỉnh v với chi phí c[v]
                if (f[v][d[v]] > cost + c[v])
                {
                    f[v][d[v]] = cost + c[v];
                    pri.push(iii(ii(cost + c[v], d[v]), v));
                }
            }
        }
    }

    // Không thể đến đỉnh đích
    return -1;
}

int main()
{
    cin >> n >> m;

    for (int i = 1; i <= n; i++)
    {
        cin >> c[i] >> d[i];
    }

    while (m--)
    {
        int a, b;
        cin >> a >> b;
        X[a].push_back(b);
        X[b].push_back(a);
    }
    cout << find_path(1, n);
    return 0;
}
