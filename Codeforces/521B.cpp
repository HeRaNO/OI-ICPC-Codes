#include<bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define SZ(x) ((int)x.size())
#define lowbit(x) x&-x
#define pb push_back
#define ls (id<<1)
#define rs (id<<1|1)
#define Rint register int
#define ALL(x) (x).begin(),(x).end()
#define UNI(x) sort(ALL(x)),x.resize(unique(ALL(x))-x.begin())
#define GETPOS(c,x) (lower_bound(ALL(c),x)-c.begin())
#define LEN(x) strlen(x)
#define MS0(x) memset((x),0,sizeof((x)))
typedef long long ll;
typedef unsigned long long ull;
typedef double db;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef vector<int> Vi;
typedef vector<ll> Vll;
typedef vector<pii> Vpii;
template<class T> void _R(T &x) { cin >> x; }
void _R(int &x) { scanf("%d", &x); }
void _R(ll &x) { scanf("%lld", &x); }
void _R(ull &x) { scanf("%llu", &x); }
void _R(double &x) { scanf("%lf", &x); }
void _R(char &x) { scanf(" %c", &x); }
void _R(char *x) { scanf("%s", x); }
void R() {}
template<class T, class... U> void R(T &head, U &... tail) { _R(head); R(tail...); }
template<class T> void _W(const T &x) { cout << x; }
void _W(const int &x) { printf("%d", x); }
void _W(const ll &x) { printf("%lld", x); }
void _W(const double &x) { printf("%.16f", x); }
void _W(const char &x) { putchar(x); }
void _W(const char *x) { printf("%s", x); }
template<class T,class U> void _W(const pair<T,U> &x) {_W(x.fi); putchar(' '); _W(x.se);}
template<class T> void _W(const vector<T> &x) { for (auto i = x.begin(); i != x.end(); _W(*i++)) if (i != x.cbegin()) putchar(' '); }
void W() {}
template<class T, class... U> void W(const T &head, const U &... tail) { _W(head); putchar(sizeof...(tail) ? ' ' : '\n'); W(tail...); }
const int MAXN=2e6+10,MAXM=4e6+10;
const int INF=INT_MAX,SINF=0x3f3f3f3f;
const ll llINF=LLONG_MAX;
const int MOD=1e9+7,mod=1e9+9;
const int inv2=5e8+4;
const int Lim=1<<20;

Vi up[MAXN],dn[MAXN];
Vpii e[MAXN];
ll n;
set<int> s;
ll ans=0;

void chk(ll p)
{
    ans=(ans*n+(p-1))%mod;
    s.erase(p);
    for(auto j:up[p])
    {
        auto it=lower_bound(ALL(dn[j]),p);
        dn[j].erase(it);
        if(SZ(dn[j])==1)s.erase(dn[j][0]);
    }
    for(auto j:dn[p])
    {
        auto it=lower_bound(ALL(up[j]),p);
        up[j].erase(it);
        bool f=1;
        for(auto k:up[j])if(SZ(dn[k])==1)f=0;
        if(f)s.insert(j);
    }
}

void solve()
{
    R(n);
    for(int i=1;i<=n;i++)
    {
        int x,y;
        R(x,y);
        e[y].pb({x,i});
    }
    for(int i=0;i<=n;i++)sort(ALL(e[i]));
    for(int i=0;i<=n;i++)
    for(auto j:e[i])
    {
        int v=GETPOS(e[i+1],make_pair(j.fi-1,-1));
        while(v<SZ(e[i+1])&&abs(e[i+1][v].fi-j.fi)<=1)
        {
            int p=e[i+1][v].se;
            up[j.se].pb(p);
            dn[p].pb(j.se);
            v++;
        }
    }
    for(int i=1;i<=n;i++)sort(ALL(up[i])),sort(ALL(dn[i]));
    for(int i=1;i<=n;i++)
    {
        if(!SZ(up[i]))s.insert(i);
        else
        {
            bool f=1;
            for(auto j:up[i])if(SZ(dn[j])==1)f=0;
            if(f)s.insert(i);
        }
    }
    bool p=0;
    for(int i=1;i<=n;i++)
    {
        int k;
        if(!p)k=*s.rbegin();
        else k=*s.begin();
        p^=1;
        chk(k);
    }
    W(ans);
}

int main()
{
    int t=1;
    //R(t);
    while(t--)solve();
    return 0;
}
