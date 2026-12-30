#include<bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define SZ(x) ((int)x.size())
#define ALL(x) (x).begin(),(x).end()
typedef long long ll;
typedef pair<int,int> pii;
const int MAXN=2e4+10,MAXT=7e5+50,MAXS=75e4+50;

vector<pii> g[MAXN],qs[MAXN];
int ans_q[MAXN],wt[MAXN],n,m;
char s_buf[4];

// HLD on original tree
int fa[MAXN],dep[MAXN],fc[MAXN],sz_g[MAXN],son_g[MAXN],top_g[MAXN],dfn_g[MAXN],dtot;

void dfs1(int u,int f)
{
    sz_g[u]=1;
    fa[u]=f;
    for(auto &e:g[u])if(e.fi!=f)
    {
        int v=e.fi;
        dep[v]=dep[u]+1;
        fc[v]=e.se;
        dfs1(v,u);
        sz_g[u]+=sz_g[v];
        if(sz_g[v]>sz_g[son_g[u]])son_g[u]=v;
    }
    wt[u]^=sz_g[u],wt[f]^=sz_g[u];
}

void dfs2(int u,int tp)
{
    top_g[u]=tp;
    dfn_g[u]=++dtot;
    if(son_g[u])dfs2(son_g[u],tp);
    for(auto &e:g[u])if(e.fi!=fa[u]&&e.fi!=son_g[u])dfs2(e.fi,e.fi);
}

// Global 1D string S + Suffix Array + ST Table RMQ
int S[MAXS],slen;
int sa[MAXS],rk[MAXS*2],oldrk[MAXS*2],id[MAXS],px[MAXS],cnt_sa[MAXS];
int lg2[MAXS];
unsigned short st[20][MAXS];

void build_sa()
{
    int N=slen, lim=max(N,30);
    for(int i=1;i<=lim;i++)cnt_sa[i]=0;
    for(int i=1;i<=N;i++)cnt_sa[rk[i]=S[i]]++;
    for(int i=1;i<=lim;i++)cnt_sa[i]+=cnt_sa[i-1];
    for(int i=N;i>=1;i--)sa[cnt_sa[rk[i]]--]=i;

    for(int w=1;w<N;w<<=1)
    {
        int p=0;
        for(int i=N;i>N-w;i--)id[++p]=i;
        for(int i=1;i<=N;i++)if(sa[i]>w)id[++p]=sa[i]-w;

        for(int i=1;i<=lim;i++)cnt_sa[i]=0;
        for(int i=1;i<=N;i++)cnt_sa[px[i]=rk[id[i]]]++;
        for(int i=1;i<=lim;i++)cnt_sa[i]+=cnt_sa[i-1];
        for(int i=N;i>=1;i--)sa[cnt_sa[px[i]]--]=id[i];

        memcpy(oldrk+1,rk+1,N*sizeof(int));
        p=0;
        for(int i=1;i<=N;i++)
        {
            int x=sa[i],y=sa[i-1];
            rk[x]=(i>1&&oldrk[x]==oldrk[y]&&oldrk[x+w]==oldrk[y+w])?p:++p;
        }
        if(p==N)break;
        lim=p;
    }

    for(int i=1,k=0;i<=N;i++)
    {
        if(rk[i]==1){k=0;continue;}
        if(k)k--;
        int j=sa[rk[i]-1];
        while(i+k<=N&&j+k<=N&&S[i+k]==S[j+k])k++;
        st[0][rk[i]]=(unsigned short)min(k,20005);
    }
    for(int i=2;i<=N;i++)lg2[i]=lg2[i>>1]+1;
    for(int j=1;(1<<j)<=N;j++)
    {
        int step=1<<(j-1),end_i=N-(1<<j)+1;
        for(int i=1;i<=end_i;i++)
            st[j][i]=min(st[j-1][i],st[j-1][i+step]);
    }
}

inline int lcp_S(int i,int j)
{
    if(i==j)return 20005;
    int l=rk[i],r=rk[j];
    if(l>r)swap(l,r);
    l++;
    int k=lg2[r-l+1];
    return min(st[k][l],st[k][r-(1<<k)+1]);
}

int get_segs(int u,int v,pii *seg)
{
    static pii us[35],ds[35];
    int uc=0,dc=0;
    while(top_g[u]!=top_g[v])
    {
        if(dep[top_g[u]]>dep[top_g[v]])
        {
            int t=top_g[u];
            us[uc++]={2*n+1-dfn_g[u],2*n+1-dfn_g[t]};
            u=fa[t];
        }
        else
        {
            int t=top_g[v];
            ds[dc++]={dfn_g[t],dfn_g[v]};
            v=fa[t];
        }
    }
    if(u!=v)
    {
        if(dep[u]>dep[v])us[uc++]={2*n+1-dfn_g[u],2*n-dfn_g[v]};
        else ds[dc++]={dfn_g[u]+1,dfn_g[v]};
    }
    int tot=0;
    for(int i=0;i<uc;i++)seg[tot++]=us[i];
    for(int i=dc-1;i>=0;i--)seg[tot++]=ds[i];
    return tot;
}

// Precomputed query HLD segments
pii qseg_pool[MAXN*32];
int qseg_bg[MAXN],qseg_cnt[MAXN],qseg_len[MAXN],qpool_ptr;

// Compact persistent-across-phases Centroid Tries + Trie HLD
uint32_t cmask[MAXT];
int first_ch[MAXT],trie_ch[MAXT],tch_ptr;
int dfn_bef[MAXT],dfn_aft[MAXT];
int s_pos[MAXT],rem_hlen[MAXT],pool_pos[MAXT];
int hchain_pool[MAXT*2],hpool_ptr,gtot;

// Local scratch Trie for building one Trie of size <= N
int lch[MAXN][26],ltcnt[MAXN],ltsz[MAXN],ltson[MAXN],lson_c[MAXN],lgid[MAXN],ltot;
uint32_t lmask[MAXN];

inline int new_lnode()
{
    int u=++ltot;
    lmask[u]=0;
    ltcnt[u]=0;
    return u;
}

inline int nxt_lnode(int u,int c)
{
    if(!(lmask[u]&(1u<<c)))
    {
        lmask[u]|=(1u<<c);
        lch[u][c]=new_lnode();
    }
    return lch[u][c];
}

bool ins_sub(int u,int f,int lim_w,int tn)
{
    bool has_q=!qs[u].empty();
    ltcnt[tn]++;
    for(auto &e:g[u])if(e.fi!=f&&wt[e.fi]<lim_w)
        if(ins_sub(e.fi,u,lim_w,nxt_lnode(tn,e.se)))has_q=true;
    return has_q;
}

void dfs_trie_prep(int u,int &run)
{
    int gu=++gtot;
    lgid[u]=gu;
    cmask[gu]=lmask[u];
    dfn_bef[gu]=run;
    run+=ltcnt[u];
    ltsz[u]=1;
    ltson[u]=0;
    lson_c[u]=-1;
    int deg=__builtin_popcount(lmask[u]);
    int base=tch_ptr;
    first_ch[gu]=base;
    tch_ptr+=deg;
    int idx=0;
    for(uint32_t msk=lmask[u];msk;msk&=msk-1)
    {
        int c=__builtin_ctz(msk),v=lch[u][c];
        dfs_trie_prep(v,run);
        trie_ch[base+idx++]=lgid[v];
        ltsz[u]+=ltsz[v];
        if(ltsz[v]>ltsz[ltson[u]])ltson[u]=v,lson_c[u]=c;
    }
    dfn_aft[gu]=run;
}

void dfs_trie_hld(int u,bool is_top)
{
    if(is_top)
    {
        static int chain[MAXN];
        int clen=0,x=u;
        while(x)
        {
            chain[clen++]=x;
            x=ltson[x];
        }
        if(clen==1)
        {
            int gu=lgid[u];
            rem_hlen[gu]=0;
        }
        else
        {
            int sp=slen+1,pp=hpool_ptr+1;
            for(int i=0;i<clen-1;i++)
                S[++slen]=lson_c[chain[i]]+1;
            for(int i=0;i<clen;i++)
            {
                int gu=lgid[chain[i]];
                hchain_pool[++hpool_ptr]=gu;
                s_pos[gu]=sp+i;
                rem_hlen[gu]=clen-1-i;
                pool_pos[gu]=pp+i;
            }
        }
    }
    if(ltson[u])dfs_trie_hld(ltson[u],false);
    for(uint32_t msk=lmask[u];msk;msk&=msk-1)
    {
        int v=lch[u][__builtin_ctz(msk)];
        if(v!=ltson[u])dfs_trie_hld(v,true);
    }
}

int finalize_local_trie(int rt,int &tot_cnt)
{
    tot_cnt=0;
    dfs_trie_prep(rt,tot_cnt);
    dfs_trie_hld(rt,true);
    return lgid[rt];
}

int root_C[MAXN],tot_C[MAXN];
struct BranchMeta
{
    int v,c,sub_sz,root_S;
    bool has_q;
};
vector<BranchMeta> br_meta[MAXN];

void collect_nodes(int u,int f,int lim_w,vector<int> &out)
{
    out.push_back(u);
    for(auto &e:g[u])if(e.fi!=f&&wt[e.fi]<lim_w)
        collect_nodes(e.fi,u,lim_w,out);
}

void build_cent_tries(int cent)
{
    int lim_w=wt[cent],ecnt[26]={},adeg=0;
    bool any_q=!qs[cent].empty();
    for(auto &e:g[cent])if(wt[e.fi]<lim_w)ecnt[e.se]++,adeg++;
    if(!adeg)return;

    ltot=0;
    int rC=new_lnode();
    ltcnt[rC]=1;
    br_meta[cent].reserve(adeg);
    for(auto &e:g[cent])if(wt[e.fi]<lim_w)
    {
        int sub_root=nxt_lnode(rC,e.se);
        bool hq=ins_sub(e.fi,cent,lim_w,sub_root);
        if(hq)any_q=true;
        br_meta[cent].push_back({e.fi,e.se,0,0,hq});
    }
    if(!any_q)
    {
        br_meta[cent].clear();
        return;
    }
    root_C[cent]=finalize_local_trie(rC,tot_C[cent]);

    for(auto &bm:br_meta[cent])
    {
        if(!bm.has_q||ecnt[bm.c]==1)continue;
        ltot=0;
        int rS=new_lnode();
        ins_sub(bm.v,cent,lim_w,nxt_lnode(rS,bm.c));
        int runS=0;
        bm.root_S=finalize_local_trie(rS,runS);
    }
}

int walk_trie(int rt,const pii *seg,int k,int idx,int off)
{
    int u=rt;
    while(idx<k)
    {
        int p=seg[idx].fi+off,rem=seg[idx].se-p+1;
        if(rem_hlen[u]>0)
        {
            int lim=min(rem,rem_hlen[u]);
            int d=min(lim,lcp_S(p,s_pos[u]));
            u=hchain_pool[pool_pos[u]+d];
            p+=d;off+=d;rem-=d;
            if(!rem){idx++;off=0;continue;}
        }
        int nc=S[p]-1;
        if(cmask[u]&(1u<<nc))
        {
            int coff=__builtin_popcount(cmask[u]&((1u<<nc)-1));
            u=trie_ch[first_ch[u]+coff];
            off++;
            if(off==seg[idx].se-seg[idx].fi+1){idx++;off=0;}
        }
        else
        {
            uint32_t gt=cmask[u]&(~0u<<(nc+1));
            if(!gt)return dfn_aft[u];
            int gc=__builtin_ctz(gt);
            int goff=__builtin_popcount(cmask[u]&((1u<<gc)-1));
            return dfn_bef[trie_ch[first_ch[u]+goff]];
        }
    }
    return dfn_bef[u];
}

void solve_cent(int cent)
{
    int rC=root_C[cent];
    if(!rC)return;
    int lim_w=wt[cent],totC=tot_C[cent];

    for(auto &q:qs[cent])
    {
        int qid=q.se;
        ans_q[qid]+=walk_trie(rC,qseg_pool+qseg_bg[qid],qseg_cnt[qid],0,0)-1;
    }

    static pii seg_xc[35];
    vector<int> nodes;
    for(auto &bm:br_meta[cent])
    {
        nodes.clear();
        collect_nodes(bm.v,cent,lim_w,nodes);
        if(!bm.has_q)continue;
        int sub_sz=SZ(nodes),c0=bm.c;
        int ch_off=__builtin_popcount(cmask[rC]&((1u<<c0)-1));
        int ch_rc=trie_ch[first_ch[rC]+ch_off];

        for(int x:nodes)
        {
            if(qs[x].empty())continue;
            int k1=get_segs(x,cent,seg_xc);
            int L=0;
            for(int i=0;i<k1;i++)L+=seg_xc[i].se-seg_xc[i].fi+1;

            for(auto &q:qs[x])
            {
                int qid=q.se;
                const pii *seg2=qseg_pool+qseg_bg[qid];
                int k2=qseg_cnt[qid],D=qseg_len[qid];

                int i1=0,o1=0,i2=0,o2=0,matched=0,cmp=0;
                while(i1<k1&&i2<k2)
                {
                    int p1=seg_xc[i1].fi+o1,r1=seg_xc[i1].se-p1+1;
                    int p2=seg2[i2].fi+o2,r2=seg2[i2].se-p2+1;
                    int lim=min(r1,r2),d=min(lim,lcp_S(p1,p2));
                    matched+=d;
                    if(d<lim)
                    {
                        cmp=(S[p1+d]<S[p2+d])?-1:1;
                        break;
                    }
                    o1+=d;if(o1==seg_xc[i1].se-seg_xc[i1].fi+1)i1++,o1=0;
                    o2+=d;if(o2==seg2[i2].se-seg2[i2].fi+1)i2++,o2=0;
                }

                if(matched<min(L,D))
                {
                    if(cmp<0)ans_q[qid]+=totC-sub_sz;
                }
                else if(L<D)
                {
                    int all_lt=walk_trie(rC,seg2,k2,i2,o2);
                    if(!bm.root_S)
                    {
                        int fc0=S[seg2[i2].fi+o2]-1;
                        int sub_lt=(fc0<c0)?0:((fc0>c0)?sub_sz:(all_lt-dfn_bef[ch_rc]));
                        ans_q[qid]+=all_lt-sub_lt;
                    }
                    else
                    {
                        int sub_lt=walk_trie(bm.root_S,seg2,k2,i2,o2);
                        ans_q[qid]+=all_lt-sub_lt;
                    }
                }
            }
        }
    }
}

int main()
{
    scanf("%d%d",&n,&m);
    for(int i=1;i<n;i++)
    {
        int u,v;
        scanf("%d%d%s",&u,&v,s_buf);
        g[u].push_back({v,s_buf[0]-'a'});
        g[v].push_back({u,s_buf[0]-'a'});
    }
    for(int i=1;i<=m;i++)
    {
        int u,v;
        scanf("%d%d",&u,&v);
        qs[u].push_back({v,i});
    }
    dfs1(1,0);
    dfs2(1,1);
    for(int u=2;u<=n;u++)
    {
        S[dfn_g[u]]=fc[u]+1;
        S[2*n+1-dfn_g[u]]=fc[u]+1;
    }
    slen=2*n;

    for(int x=1;x<=n;x++)
        for(auto &q:qs[x])
        {
            int qid=q.se;
            qseg_bg[qid]=qpool_ptr;
            int cnt=get_segs(x,q.fi,qseg_pool+qpool_ptr);
            qseg_cnt[qid]=cnt;
            int tot_l=0;
            for(int j=0;j<cnt;j++)tot_l+=qseg_pool[qpool_ptr+j].se-qseg_pool[qpool_ptr+j].fi+1;
            qseg_len[qid]=tot_l;
            qpool_ptr+=cnt;
        }

    for(int c=1;c<=n;c++)build_cent_tries(c);
    build_sa();
    for(int c=1;c<=n;c++)solve_cent(c);

    for(int i=1;i<=m;i++)printf("%d\n",ans_q[i]);
    return 0;
}
