#include <bits/stdc++.h>
#define MAXN 100005
using namespace std;

int n,x[1<<19][2],ansL,ansR;
char s[MAXN];
vector <int> v[2];

inline void BuildTree(int u,int l,int r)
{
	if (l+1==r){x[u][0]=x[u][1]=s[l]=='L'?-1:1;return ;}
	int m=l+r>>1;BuildTree(u<<1,l,m);BuildTree(u<<1|1,m,r);
	x[u][0]=min(x[u<<1][0],x[u<<1|1][0]);
	x[u][1]=max(x[u<<1][1],x[u<<1|1][1]);
	return ;
}

inline void modify(int u,int p,int pl,int pr)
{
	if (pl+1==pr){x[u][0]=x[u][1]=0;return ;}
	int m=pl+pr>>1;
	if (p<m) modify(u<<1,p,pl,m);
	else modify(u<<1|1,p,m,pr);
	x[u][0]=min(x[u<<1][0],x[u<<1|1][0]);
	x[u][1]=max(x[u<<1][1],x[u<<1|1][1]);
	return ;
}

inline int qmin(int u,int l,int r,int pl,int pr)
{
	if (pl+1==pr) return x[u][0]<=-1?pl:-1;
	if (x[u][0]>-1) return -1;
	int m=pl+pr>>1;
	if (r<=m) return qmin(u<<1,l,r,pl,m);
	else if (m<=l) return qmin(u<<1|1,l,r,m,pr);
	else
	{
		int t=qmin(u<<1,l,m,pl,m);
		if (~t) return t;
		return qmin(u<<1|1,m,r,m,pr);
	}
}

inline int qmax(int u,int l,int r,int pl,int pr)
{
	if (pl+1==pr) return x[u][0]>=1?pl:-1;
	if (x[u][1]<1) return -1;
	int m=pl+pr>>1;
	if (r<=m) return qmax(u<<1,l,r,pl,m);
	else if (m<=l) return qmax(u<<1|1,l,r,m,pr);
	else
	{
		int t=qmax(u<<1,l,m,pl,m);
		if (~t) return t;
		return qmax(u<<1|1,m,r,m,pr);
	}
}

inline int goL(int x,int &ans)
{
	int y=-1;
	if (x!=n) y=qmin(1,x+1,n+1,1,n+1);
	if (~y&&(y==n||qmax(1,y+1,n+1,1,n+1)==-1))
	{
		int fy=qmin(1,1,n+1,1,n+1),fx=qmax(1,1,n+1,1,n+1);
		if (~fx&&fy<fx) y=-1;
	}
	if (y==-1)
	{
		y=qmin(1,1,n+1,1,n+1);
		++ans;
	}
	if (~y) modify(1,y,1,n+1);
	return y;
}

inline int goR(int x,int &ans)
{
	int y=-1;
	if (x!=n) y=qmax(1,x+1,n+1,1,n+1);
	if (~y&&(y==n||qmin(1,y+1,n+1,1,n+1)==-1))
	{
		int fy=qmax(1,1,n+1,1,n+1),fx=qmin(1,1,n+1,1,n+1);
		if (~fx&&fy<fx) y=-1;
	}
	if (y==-1)
	{
		y=qmax(1,1,n+1,1,n+1);
		++ans;
	}
	if (~y) modify(1,y,1,n+1);
	return y;
}

inline void jumpL()
{
	int nowL=0;
	for (int i=1;i<=n&&!nowL;i++) if (s[i]=='L') nowL=i;
	if (!nowL){ansL=~(1<<31);return ;}
	modify(1,nowL,1,n+1);v[0].push_back(nowL);
	for (int i=1;i<n&&nowL!=-1;i++)
	{
		if (i&1) nowL=goR(nowL,ansL);
		else nowL=goL(nowL,ansL);
		if (nowL==-1) ansL=~(1<<31);
		v[0].push_back(nowL);
	}
	return ;
}

inline void jumpR()
{
	int nowR=0;
	for (int i=1;i<=n&&!nowR;i++) if (s[i]=='R') nowR=i;
	if (!nowR){ansR=~(1<<31);return ;}
	modify(1,nowR,1,n+1);v[1].push_back(nowR);
	for (int i=1;i<n&&nowR!=-1;i++)
	{
		if (i&1) nowR=goL(nowR,ansR);
		else nowR=goR(nowR,ansR);
		if (nowR==-1) ansR=~(1<<31);
		v[1].push_back(nowR);
	}
	return ;
}

int main()
{
	scanf("%s",s+1);n=strlen(s+1);
	BuildTree(1,1,n+1);
	jumpL();
	BuildTree(1,1,n+1);
	jumpR();
	if (ansL<ansR)
	{
		assert(ansL!=~(1<<31));
		printf("%d\n",ansL);
		for (auto x:v[0]) printf("%d ",x);
	}
	else
	{
		assert(ansR!=~(1<<31));
		printf("%d\n",ansR);
		for (auto x:v[1]) printf("%d ",x);
	}
	return 0;
}