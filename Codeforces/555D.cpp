#include <bits/stdc++.h>
#define ll long long
#define ls id << 1
#define rs id << 1 | 1
#define mem(array, value, size, type) memset(array, value, ((size) + 5) * sizeof(type))
#define memarray(array, value) memset(array, value, sizeof(array))
#define pb(x) push_back(x)
#define st(x) (1LL << (x))
#define pii pair<ll, int>
#define mp(a, b) make_pair((a), (b))
#define Flush fflush(stdout)
using namespace std;
const int N = 200050;
const int inf = 0x3f3f3f3f;
const ll mod = 998244353LL;
clock_t TIME_START, TIME_END;
void program_end()
{
#ifdef ONLINE
    printf("\nTime used: %.6lf(s)\n", ((double)TIME_END - TIME_START) / CLOCKS_PER_SEC);
    system("pause");
#endif
}
int n, m, q;
set<pii> S;
ll x[N];

void solve()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &x[i]);
        S.insert(mp(x[i], i));
    }
    while (m--)
    {
        int a;
        ll len;
        scanf("%d%lld", &a, &len);
        int L, R;
        ll las = x[a];
        L = R = -1;
        while (true)
        {
            auto it = S.upper_bound(mp(len + las, inf));
            it--;
            ll posl = x[it->second] - (len + las - x[it->second]);
            auto it2 = S.lower_bound(mp(posl, 0));
            ll shengyulen2 = x[it2->second] - posl;
            if (shengyulen2 == len)
            {
                cout << it2->second << '\n';
                break;
            }
            if (L == it2->second && R == it->second)
                len %= (len - shengyulen2);
            else
                len = shengyulen2;
            las = x[it2->second];
            L = it2->second, R = it->second;
        }
    }
}

int main()
{
    TIME_START = clock();
    int Test = 1;
    // cin >> Test;
    while (Test--)
        solve();
    TIME_END = clock();
    program_end();
    return 0;
}
