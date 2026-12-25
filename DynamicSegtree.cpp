//sources:https://github.com/lovercomputer/MyACL/blob/a91a981cdcaa01191ff2dc79f3b468fdf008763a/DynamicSegtree.cpp
struct DynamicSegtree{
    int lll,rrr;
    struct node{
        int ls=0,rs=0,cnt=0;
    };
    vector<node>tr;
    DynamicSegtree(int _ll,int _rr){
        tr.eb();
        lll=_ll;
        rrr=_rr;
    }
    int New(){
        tr.eb();
        return sz(tr)-1;
    }
    int Add(int p,int l,int r,int x,ll val){
        if(!p)p=New();
        tr[p].cnt+=val;
        if(l==r)return p;
        int mid=(l+r)>>1;
        if(x<=mid)tr[p].ls=Add(tr[p].ls,l,mid,x,val);
        else tr[p].rs=Add(tr[p].rs,mid+1,r,x,val);
        return p;
    }
    int Add(int p,int x,ll val){return Add(p,lll,rrr,x,val);}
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
    int Kth(int p,int k){return Kth(p,lll,rrr,k);};
};
