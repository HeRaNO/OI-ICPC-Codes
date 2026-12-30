#include<bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define SZ(x) ((int)x.size())
#define lowbit(x) x&-x
#define pb push_back
#define ls (u<<1)
#define rs (u<<1|1)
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
const int MOD=1e9+7,mod=1e9+7;
ll qpow(ll a,ll b) {ll res=1;a%=MOD; assert(b>=0); for(;b;b>>=1){if(b&1)res=res*a%MOD;a=a*a%MOD;}return res;}
const int MAXN=2e6+10,MAXM=2e6+10;
const int INF=INT_MAX,SINF=0x3f3f3f3f;
const ll llINF=LLONG_MAX;
const int inv2=5e8+4;
const int Lim=1<<20;

int T[MAXN][4];
int gett(int st,int p)
{
    if(p==0)return st%10;st/=10;
    if(p==1)return st%10;st/=10;
    if(p==2)return st%10;st/=10;
    if(p==3)return st%10;
    return 0;
}
int calc(int a,int b,int st,int p)
{
    int mx=0,mi=INF;
    if(!p)return abs(a-b);
    for(int i=0;i<4;i++)if(p&(1<<i))
    {
        mx=max(mx,T[st][i]);
        mi=min(mi,T[st][i]);
    }
    return min(abs(a-mi)+abs(b-mx),abs(a-mx)+abs(b-mi))+mx-mi;
}

int n;
int a[MAXN],b[MAXN];
int dp[2005][10004];
int canon[10004],G[10004][16];
Vi states;
int Q[]={1,10,100,1000};

int gao(int st,int p)
{
    int orig=st;
    for(int j=0;j<4;j++)
        if(p&(1<<j))st-=T[orig][j]*Q[j];
    for(int i=0;i<3;i++)
    if(st/Q[i]%10==0)
    {
        for(int j=i+1;j<4;j++)
        if(st/Q[j]%10)
        {
            st+=st/Q[j]%10*Q[i];
            st-=st/Q[j]%10*Q[j];
            break;
        }
    }
    return st;
}

void solve()
{
    memset(dp,-1,sizeof(dp));
    for(int i=0;i<10000;i++)
    {
        for(int j=0;j<4;j++)T[i][j]=gett(i,j);
        int d[4]={T[i][0],T[i][1],T[i][2],T[i][3]};
        sort(d,d+4,greater<int>());
        canon[i]=d[0]+d[1]*10+d[2]*100+d[3]*1000;
        if(canon[i]==i)states.pb(i);
    }
    for(int j:states)
        for(int k=0;k<16;k++)G[j][k]=gao(j,k);
    R(n);
    for(int i=1;i<=n;i++)R(a[i],b[i]);
    dp[1][b[1]]=a[1]-1;
    for(int i=1;i<n;i++)
        for(int j:states)
        if(~dp[i][j])
        {
            int cur=0;
            for(int k=0;k<4;k++)if(T[j][k])cur|=(1<<k);
            for(int k=cur;k>=0;k=(k-1)&cur)
            {
                if(cur==15&&!k)break;
                int nxt=canon[G[j][k]+b[i+1]*1000];
                if(~dp[i+1][nxt])dp[i+1][nxt]=min(dp[i+1][nxt],dp[i][j]+calc(a[i],a[i+1],j,k));
                else dp[i+1][nxt]=dp[i][j]+calc(a[i],a[i+1],j,k);
                if(!k)break;
            }
        }
    int ans=INF;
    for(int i:states)if(~dp[n][i])
    {
        int mx=0,mi=INF;
        for(int j=0;j<4;j++)if(i/Q[j]%10)
        {
            int y=i/Q[j]%10;
            mx=max(mx,y);
            mi=min(mi,y);
        }
        ans=min(ans,dp[n][i]+mx-mi+min(abs(a[n]-mx),abs(a[n]-mi)));
    }
    W(ans+2*n);
}

int main()
{
    int T = 1;
    //R(T);
    while (T--)solve();
    return 0;
}
