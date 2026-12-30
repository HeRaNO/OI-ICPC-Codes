#include <bits/stdc++.h>
#define MAXN 100005
using namespace std;

int k, n, m, tp[MAXN];
long long a[MAXN];
pair<long long, int> mx[MAXN];
vector<pair<long long, int>> add[MAXN];

struct Node
{
    long long p, q;
    int id, t;
    bool operator<(const Node &o) const
    {
        return (__int128)p * o.q > (__int128)o.p * q;
    }
};

int main()
{
    scanf("%d %d %d", &k, &n, &m);
    for (int i = 1; i <= k; i++)
    {
        scanf("%lld", &a[i]);
        mx[i] = make_pair(a[i], 0);
    }
    vector<Node> ans;
    for (int i = 1; i <= n; i++)
    {
        int t, id;
        long long b;
        scanf("%d %d %lld", &t, &id, &b);
        tp[i] = t;
        if (t == 1)
        {
            if (b > mx[id].first)
                mx[id] = make_pair(b, i);
        }
        else if (t == 2)
            add[id].push_back(make_pair(b, i));
        else if (b > 1)
            ans.push_back({b, 1, i, 3});
    }
    for (int i = 1; i <= k; i++)
    {
        if (mx[i].second)
            add[i].push_back(make_pair(mx[i].first - a[i], mx[i].second));
        sort(add[i].begin(), add[i].end(), greater<pair<long long, int>>());
        long long cur = a[i];
        for (auto &x : add[i])
        {
            ans.push_back({cur + x.first, cur, x.second, tp[x.second]});
            cur += x.first;
        }
    }
    sort(ans.begin(), ans.end());
    if ((int)ans.size() > m)
        ans.resize(m);
    sort(ans.begin(), ans.end(), [](const Node &x, const Node &y)
         { return x.t < y.t; });
    printf("%d\n", (int)ans.size());
    for (int i = 0; i < (int)ans.size(); i++)
        printf("%d%c", ans[i].id, i + 1 == (int)ans.size() ? '\n' : ' ');
    // system("pause");
    return 0;
}
