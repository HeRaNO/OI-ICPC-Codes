#include<bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define SZ(x) ((int)x.size())
#define ALL(x) (x).begin(),(x).end()
#define lowbit(x) x&-x
#define pb emplace_back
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
typedef pair<ll,int> pii;
void _R(int& x){scanf("%d",&x);}
void _R(ll& x){scanf("%lld",&x);}
void _R(db& x){scanf("%lf",&x);}
void _R(char *x){scanf("%s",x);}
void _W(const int &x){printf("%d ",x);}
void _W(const ll &x){printf("%lld ",x);}
void _W(const db &x){printf("%lf ",x);}
void _W(const char *x){printf("%s",x);}
void _WC(const char &x){putchar(x);}
void _WL(){puts("");}
const int MAXN=2e6+10,MAXM=4e6+10;
const int INF=INT_MAX,SINF=0x3f3f3f3f;
const ll llINF=LLONG_MAX;
const int MOD=1e9+7,mod=998244353;
const int inv2=5e8+4;
const int Lim=1<<20;

int head[MAXN],_next[MAXM],to[MAXM],ecnt;
void add_Edge(int u,int v)
{
    _next[++ecnt]=head[u];
    to[ecnt]=v;
    head[u]=ecnt;
}
int tot,dfn[MAXN],low[MAXN];
int cir[MAXN],cirnum;
stack<int> st;
void tarjan(int u)
{
    dfn[u]=low[u]=++tot;
    st.push(u);
    for(int i=head[u];i;i=_next[i])
    {
        int v=to[i];
        if(!dfn[v])
        {
            tarjan(v);
            low[u]=min(low[u],low[v]);
        }
        else if(!cir[v])low[u]=min(low[u],dfn[v]);
    }
    if(dfn[u]==low[u])
    {
        cir[u]=++cirnum;
        while(st.top()!=u)
        {
            cir[st.top()]=cirnum;
            st.pop();
        }
        st.pop();
    }
}

char s[MAXN],num[30];
char t[MAXN];
bool tag[505],bak[505];
int n,m,l,nxt[2][30];
int F[5];

vector<int> g[MAXN];

void dfs(int u)
{
    tag[u]=1;
    for(auto j:g[u])if(!tag[j])dfs(j);
}

bool ok_tag()
{
    for(int i=1;i<=n;i++)if(tag[cir[i]]&&tag[cir[i+n]])return false;
    return true;
}

bool check(int u,int p)
{
    for(int i=1;i<=n;i++)t[i]=s[i];
    if(u<=n)
    {
        if(nxt[p][s[u]-'a']==l+1)return false;
        t[u]=nxt[p][s[u]-'a']+'a';
    }
    memset(tag,0,sizeof(tag));
    for(int i=1;i<=min(u,n);i++)dfs(cir[i+n*(num[t[i]-'a']=='C')]);
    if(!ok_tag())return false;
    for(int i=u+1;i<=n;i++)
    {
        if(tag[cir[i]])
        {
            t[i]=F[0]+'a';
        }
        else if(tag[cir[i+n]])
        {
            t[i]=F[1]+'a';
        }
        else
        {
            int tp=(num[0]=='C');
            memcpy(bak,tag,sizeof(tag));
            dfs(cir[i+n*tp]);
            if(ok_tag())t[i]='a';
            else
            {
                memcpy(tag,bak,sizeof(tag));
                t[i]=F[tp^1]+'a';
                dfs(cir[i+n*(tp^1)]);
                if(!ok_tag())return false;
            }
        }
    }
    return true;
}

void solve()
{
    _R(num);_R(n);_R(m);
    l=LEN(num);
    memset(F,-1,sizeof(F));
    for(int i=0;i<l;i++)
    {
        nxt[0][i]=nxt[1][i]=l+1;
        if(num[i]=='V'&&F[0]==-1)F[0]=i;
        if(num[i]=='C'&&F[1]==-1)F[1]=i;
        for(int j=i+1;j<l;j++)
        {
            if(num[j]=='V')nxt[0][i]=min(j,nxt[0][i]);
            if(num[j]=='C')nxt[1][i]=min(j,nxt[1][i]);
        }
    }
    for(int i=1;i<=m;i++)
    {
        int p1,p2;
        char c1,c2;
        scanf("%d %c %d %c",&p1,&c1,&p2,&c2);
        add_Edge(p1+n*(c1=='C'),p2+n*(c2=='C'));
        add_Edge(p2+n*(c2!='C'),p1+n*(c1!='C'));
    }
    if(F[0]==-1)for(int i=1;i<=n;i++)add_Edge(i,i+n);
    if(F[1]==-1)for(int i=1;i<=n;i++)add_Edge(i+n,i);
    _R(s+1);
    for(int i=1;i<=n*2;i++)
        if(!dfn[i])tarjan(i);
    for(int i=1;i<=n;i++)
        if(cir[i]==cir[i+n])
        {
            puts("-1");
            return;
        }
    for(int i=1;i<=n*2;i++)
        for(int j=head[i];j;j=_next[j])
        {
            int v=to[j];if(cir[i]==cir[v])continue;
            g[cir[i]].pb(cir[v]);
        }
    for(int i=1;i<=cirnum;i++)UNI(g[i]);
    if(check(n+1,0))
    {
        _W(t+1);
        return;
    }
    for(int i=n;i;i--)
    {
        if(nxt[0][s[i]-'a']<nxt[1][s[i]-'a'])
        {
            if(check(i,0))
            {
                _W(t+1);
                return;
            }
            if(check(i,1))
            {
                _W(t+1);
                return;
            }
        }
        else
        {
            if(check(i,1))
            {
                _W(t+1);
                return;
            }
            if(check(i,0))
            {
                _W(t+1);
                return;
            }
        }
    }
    puts("-1");
}

int main()
{
    int T=1;
    //_R(T);
    while(T--)solve();
    return 0;
}
