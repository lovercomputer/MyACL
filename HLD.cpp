//source: https://github.com/lovercomputer/MyACL/blob/5d5526df33d5d1155e723ddf8eaed55d4319198f/HLD.cpp
struct HLD{
    vector<int>par,son,siz,dep,top,dfn,rev;
    int timer=0;
    HLD(const vector<vector<int>>&g){
        int n=sz(g)-1;
        par.resize(n+1);
        son.resize(n+1,0);
        siz.resize(n+1,1);
        dep.resize(n+1);
        top.resize(n+1,1);
        dfn.resize(n+1);
        rev.resize(n+1);
        dfs1(1,g);
        dfs2(1,g);
    }
    void dfs1(int u,const vector<vector<int>>&g){
        int mx=0;
        for(int v:g[u]){
            if(v==par[u])continue;
            par[v]=u;
            dep[v]=dep[u]+1;
            dfs1(v,g);
            siz[u]+=siz[v];
            if(chmax(mx,siz[v]))son[u]=v;
        }
    }
    void dfs2(int u,const vector<vector<int>>&g){
        dfn[u]=++timer;
        rev[timer]=u;
        if(son[u]!=0){
            top[son[u]]=top[u];
            dfs2(son[u],g);
        }
        for(int v:g[u]){
            if(v==par[u]||v==son[u])continue;
            top[v]=v;
            dfs2(v,g);
        }
    }
};
