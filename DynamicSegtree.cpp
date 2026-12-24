struct DynamicSegtree{
    int ll,rr;
    struct node{
        int ls=0,rs=0,cnt=0;
    };
    vector<node>tr;
    DynamicSegtree(int _ll,int _rr){
        tr.eb();
        ll=_ll;
        rr=_rr;
    }
    int New(){
        tr.eb();
        return sz(tr)-1;
    }
    int Add(int p,int l,int r,int x){
        if(!p)p=New();
        tr[p].cnt++;
        if(l==r)return p;
        int mid=(l+r)>>1;
        if(x<=mid)tr[p].ls=Add(tr[p].ls,l,mid,x);
        else tr[p].rs=Add(tr[p].rs,mid+1,r,x);
        return p;
    }
    int Add(int p,int x){return Add(p,ll,rr,x);}
    int Merge(int a,int b){
        if(a==0)return b;
        if(b==0)return a;
        tr[a].cnt+=tr[b].cnt;
        tr[a].ls=Merge(tr[a].ls,tr[b].ls);
        tr[a].rs=Merge(tr[a].rs,tr[b].rs);
        return a;
    }
    int Kth(int p,int l,int r,int k){
        if(l==r)return l;
        int mid=(l+r)>>1;
        if(tr[tr[p].rs].cnt<k)return Kth(tr[p].ls,l,mid,k-tr[tr[p].rs].cnt);
        else return Kth(tr[p].rs,mid+1,r,k);
    }
    int Kth(int p,int k){return Kth(p,ll,rr,k);};
};
