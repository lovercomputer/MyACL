//source:https://github.com/lovercomputer/MyACL/blob/38276cfec2efa1e87563dfdf69a539c63be7c1d2/AC_auto.cpp
struct AC_auto{
    struct node{
        int ch[26]={0};
        int cnt=0,fail=0;
        char ban=0;
    };
    vector<node>trie;
    vector<int>ord;
    AC_auto(){trie.eb();}
    int Ins(const string&s){
        int u=0;
        for(char c:s){
            int idx=c-'a';
            if(trie[u].ch[idx]==0){
                trie[u].ch[idx]=sz(trie);
                trie.eb();
            }
            u=trie[u].ch[idx];
        }
        trie[u].ban=1;
        return u;
    }
    void Build(){
        queue<int>q;
        for(int i=0;i<26;++i){
            int u=trie[0].ch[i];
            if(u)q.push(u);
        }
        while(!q.empty()){
            int u=q.front();q.pop();
            ord.pb(u);
            for(int i=0;i<26;++i){
                int v=trie[u].ch[i];
                int f=trie[u].fail;
                if(v){
                    trie[v].fail=trie[f].ch[i];
                    if(trie[trie[v].fail].ban)trie[v].ban=1;
                    q.push(v);
                }else{
                    trie[u].ch[i]=trie[f].ch[i];
                }
            }
        }
    }
    vector<int>Qpos(const string&s){//返回的是每个字符串的结束位置
        int n=sz(s);
        int u=0;
        vector<int>res(sz(trie)+1,-1);
        for(int i=0;i<n;++i){
            int idx=s[i]-'a';
            u=trie[u].ch[idx];
            res[u]=i;
        }
        for(int i=sz(ord)-1;i>=0;--i){
            int u=ord[i];
            int f=trie[u].fail;
            res[f]=max(res[f],res[u]);
        }
        return res;
    }
    vector<int>Qcnt(const string&s){//返回的是每个字符串出现次数
        int n=sz(s);
        int u=0;
        vector<int>res(sz(trie)+1,0);
        for(int i=0;i<n;++i){
            int idx=s[i]-'a';
            u=trie[u].ch[idx];
            res[u]++;
        }
        for(int i=sz(ord)-1;i>=0;--i){
            int u=ord[i];
            int f=trie[u].fail;
            res[f]+=res[u];
        }
        return res;
    }
    vector<int>Qfirst(const string&s){//第一次出现的位置
        int n=sz(s);
        int u=0;
        vector<int>res(sz(trie),n);
        for(int i=0;i<n;++i){
            int idx=s[i]-'a';
            u=trie[u].ch[idx];
            res[u]=min(res[u],i);
        }
        for(int i=sz(ord)-1;i>=0;--i){
            int u=ord[i];
            int f=trie[u].fail;
            res[f]=min(res[f],res[u]);
        }
        for(int&x:res)if(x==n)x=-1;
        return res;
    }
    vector<vector<int>>FailTree(){//建fail树
        vector<vector<int>>g(sz(trie));
        for(int i=1;i<sz(trie);++i){
            int f=trie[u].fail;
            g[f].pb(i);
        }
        return g;
    }
};
