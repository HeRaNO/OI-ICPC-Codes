#include<bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define SZ(x) ((int)x.size())
#define ALL(x) (x).begin(),(x).end()
#define lowbit(x) x&-x
#define pb push_back
#define ls (id<<1)
#define rs (id<<1|1)
#define Rint register int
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
const int MOD=1e9+7,mod=998244353;
const int inv2=5e8+4;
const int Lim=1<<20;

Vi x[MAXN],y[MAXN],z[MAXN];
map<pii,int> X,Y,Z;

int fa[MAXN];

int _find(int x)
{
    return fa[x]^x?fa[x]=_find(fa[x]):fa[x];
}

void dsu_union(int u,int v)
{
    u=_find(u),v=_find(v);
    fa[u]=v;
}

int dx[MAXN],dy[MAXN],dz[MAXN];

void deal(Vi &x,int p)
{
    if(p==0)sort(ALL(x),[&](int a,int b){return dy[a]^dy[b]?dy[a]<dy[b]:dz[a]<dz[b];});
    else if(p==1)sort(ALL(x),[&](int a,int b){return dx[a]^dx[b]?dx[a]<dx[b]:dz[a]<dz[b];});
    else if(p==2)sort(ALL(x),[&](int a,int b){return dx[a]^dx[b]?dx[a]<dx[b]:dy[a]<dy[b];});
    int qq=0;
    for(auto j:x)
    {
        if(dx[j]==-1)qq|=1;
        if(dy[j]==-1)qq|=2;
        if(dz[j]==-1)qq|=4;
    }
    if(__builtin_popcount(qq)==2)
    {
        for(int i=1;i<SZ(x);i++)dsu_union(x[i],x[i-1]);
    }
    else
    {
        for(int i=1;i<SZ(x);i++)
        {
            int u=x[i],v=x[i-1];
            if(abs(dx[u]-dx[v])<2&&abs(dy[u]-dy[v])<2&&abs(dz[u]-dz[v])<2)dsu_union(u,v);
        }
    }
}

void ddeal(Vi &x,Vi &y,int p)
{
    if(x.empty()||y.empty())return;
    auto tp=[&](int u){return p==0?(dy[u]==-1?0:1):(dx[u]==-1?0:1);};
    int rx[2]={0,0},ry[2]={0,0};
    for(int u:x)rx[tp(u)]=u;
    for(int v:y)ry[tp(v)]=v;
    for(int t=0;t<2;t++)if(rx[t]&&ry[t^1])
    {
        for(int u:x)if(tp(u)==t)dsu_union(rx[t],u);
        for(int v:y)if(tp(v)==(t^1))dsu_union(rx[t],v);
    }
}

int get_id(const map<pii,int> &mp,pii k)
{
    auto it=mp.find(k);
    return it==mp.end()?0:it->se;
}

void solve()
{
    int n;
    R(n);
    for(int i=1;i<=1e6;i++)
    {
        x[i].resize(0);
        y[i].resize(0);
        z[i].resize(0);
    }
    X.clear();Y.clear();Z.clear();
    for(int i=1;i<=n;i++)
    {
        int xx,yy,zz;
        R(xx,yy,zz);
        if(xx==-1)
        {
            X[{yy,zz}]=i;
            y[yy].pb(i);
            z[zz].pb(i);
        }
        else if(yy==-1)
        {
            Y[{xx,zz}]=i;
            x[xx].pb(i);
            z[zz].pb(i);
        }
        else
        {
            Z[{xx,yy}]=i;
            x[xx].pb(i);
            y[yy].pb(i);
        }
        dx[i]=xx,dy[i]=yy,dz[i]=zz;
    }
    for(int i=1;i<=n;i++)fa[i]=i;
    for(int i=1;i<=1000000;i++)
        deal(x[i],0),deal(y[i],1),deal(z[i],2);
    for(int i=1;i<=1000000;i++)
    {
        ddeal(x[i],x[i+1],0);
        ddeal(y[i],y[i+1],1);
        ddeal(z[i],z[i+1],2);
    }
    int q;
    R(q);
    while(q--)
    {
        int x1,x2,y1,y2,z1,z2;
        R(x1,y1,z1,x2,y2,z2);
        int u=max(get_id(X,{y1,z1}),max(get_id(Y,{x1,z1}),get_id(Z,{x1,y1})));
        int v=max(get_id(X,{y2,z2}),max(get_id(Y,{x2,z2}),get_id(Z,{x2,y2})));
        if(_find(u)==_find(v))W("YES");
        else W("NO");
    }
}

int main()
{
    //freopen("in.txt","r",stdin);
    //freopen("out.txt","w",stdout);
	int t=1;
	R(t);
	while(t--)solve();
	return 0;
}
