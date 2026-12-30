#include<bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define SZ(x) ((int)x.size())
#define ALL(x) (x).begin(),(x).end()
typedef long long ll;
typedef pair<int,int> pii;
typedef double db;
const int MAXN=2e5+10,MAXM=2e7+10;
const int INF=INT_MAX,SINF=0x3f3f3f3f;
const ll llINF=LLONG_MAX;
const int MOD=1e9+7,mod=998244353;
#define lowbit(x) x&-x
const int inv2=5e8+4;

ll dp[MAXN][3];
vector<int> g[MAXN];

void dfs(int u,int f)
{
    ll f00=1,f01=0,f10=0,f11=0,f2=0;
    for(auto v:g[u])if(v!=f)
    {
        dfs(v,u);
        ll t=(dp[v][1]+dp[v][2])%MOD,s2=dp[v][0],s1=dp[v][1];
        f2=(f2*(s2+s1)+(f10+f11)*t)%MOD;
        f11=(f11*(s2+s1)+f10*s1+f01*t)%MOD;
        f10=(f10*s2+f00*t)%MOD;
        f01=(f01*(s2+s1)+f00*s1)%MOD;
        f00=f00*s2%MOD;
    }
    dp[u][0]=f2;
    dp[u][1]=(f00+f10)%MOD;
    dp[u][2]=f11;
}

int main()
{
    int n;
    scanf("%d",&n);
    for(int i=1;i<n;i++)
    {
        int u,v;
        scanf("%d%d",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1,0);
    printf("%lld\n",(dp[1][0]+dp[1][1])%MOD);
    return 0;
}

/*
5
1 3
2 3
3 4
4 5
4 6
*/
