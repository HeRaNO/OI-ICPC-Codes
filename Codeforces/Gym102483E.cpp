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
typedef long long ll;
typedef pair<ll,ll> pii;
typedef double db;
const int MAXN=1e6+10,MAXM=2e6+10;
const int INF=INT_MAX,SINF=0x3f3f3f3f;
const ll llINF=LLONG_MAX;
const int MOD=1e9+7,mod=998244353;
const int inv2=5e8+4;
const double Pi=acos(-1);

char s[MAXN];
int n,cnt,len[2];
int a[2][MAXN],vcnt;
vector<int> v[2][MAXN];
int st[2][MAXN];

int getint(int u)
{
    int ans=0;
    while(s[u]<='9'&&s[u]>='0')
    {
        ans*=10;
        ans+=s[u]-'0';
        u++;
    }
    return ans;
}

int block(int p,int u)
{
    while(s[u]!=']')
    {
        if(s[u]<='9'&&s[u]>='0')
        {
            a[p][++cnt]=getint(u);
            while(s[u]<='9'&&s[u]>='0')u++;
        }
        if(s[u]!=']')
        u++;
    }
    return u;
}

int sorted(int p,int u)
{
    int b=1;
    u=u+7;
    vector<int> v;
    while(b>0)
    {
        if(s[u]=='(')b++;
        if(s[u]==')')b--;
        if(s[u]<='9'&&s[u]>='0')
        {
            v.pb(getint(u));
            while(s[u]<='9'&&s[u]>='0')u++;
        }
        if(b)
        u++;
    }
    sort(ALL(v));
    for(auto j:v)a[p][++cnt]=j;
    return u;
}

int shuffleed(int p,int u)
{
    int b=1;
    u=u+8;
    vcnt++;
    while(b>0)
    {
        if(s[u]=='(')b++;
        if(s[u]==')')b--;
        if(s[u]<='9'&&s[u]>='0')
        {
            v[p][vcnt].pb(getint(u));
            while(s[u]<='9'&&s[u]>='0')u++;
        }
        if(b)
        u++;
    }
    int lst=v[p][vcnt][0];
    bool same=1;
    for(auto j:v[p][vcnt])
    {
        if(lst!=j)same=0;
    }
    if(same)
        for(auto j:v[p][vcnt])a[p][++cnt]=lst;
    else for(auto j:v[p][vcnt])a[p][++cnt]=vcnt,st[p][cnt]=vcnt;
    sort(ALL(v[p][vcnt]));
    return u;
}

int concat(int p,int u)
{
    if(s[u+7]=='c')u=concat(p,u+7);
    else if(s[u+7]=='s')
    {
        if(s[u+8]=='o')u=sorted(p,u+7);
        else u=shuffleed(p,u+7);
    }
    else if(s[u+7]=='[')u=block(p,u+7);
    if(s[u+2]=='c')u=concat(p,u+2);
    else if(s[u+2]=='s')
    {
        if(s[u+3]=='o')u=sorted(p,u+2);
        else u=shuffleed(p,u+2);
    }
    else if(s[u+2]=='[')u=block(p,u+2);
    return u+1;
}

void solve(int p)
{
    cnt=vcnt=0;
    if(s[1]=='c')concat(p,1);
    else if(s[1]=='s')
    {
        if(s[2]=='o')sorted(p,1);
        else shuffleed(p,1);
    }
    else block(p,1);
    len[p]=cnt;
}

int main()
{
    scanf("%s",s+1);
    solve(0);
    scanf("%s",s+1);
    solve(1);
    if(len[0]!=len[1])return puts("not equal"),0;
    for(int i=1;i<=len[0];i++)
    {
        if(st[0][i]||st[1][i])
        {
            if(st[0][i]&&st[1][i])
            {
                int p1=st[0][i],p2=st[1][i];
                int u=i;
                while(u<=len[0]&&p1==st[0][u]&&p2==st[1][u])u++;
                if(u<=len[0]&&(p1==st[0][u]||p2==st[1][u]))return puts("not equal"),0;
                if(v[0][p1]!=v[1][p2])return puts("not equal"),0;
                i=u-1;
            }
            else return puts("not equal"),0;
        }
        else if(a[0][i]!=a[1][i])return puts("not equal"),0;
    }
    puts("equal");
    return 0;
}
