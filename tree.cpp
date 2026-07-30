#include <cmath>
#include <cstdio>
#include <queue>
#include <vector>
#include <iostream>
#include <algorithm>
#include <stack>
using namespace std;

vector <int> parent ;
vector <int>depth  ;
vector<vector<int>>up;
vector<vector<int>>vt;   // ye globaly declared h every function is using it according to itself
vector<char> qnode;      // changed to char for speed
long long answer= 0;
vector<int> usedNodes;       // list of nodes used in current virtual tree
vector<char> inVT;
int vtRoot;
vector<int> order;
vector<int> allNodes;

// Reused per-run big buffers (allocate once)
vector<int> vtpar;            // child->parent in vt traversal (reuse across queries)
vector<long long> subSum;     // subtree sums in virtual tree (reuse across queries)
    
void bfs (vector<vector<int>>&adj) {
    queue<int>q;
    q.push(1);
    vector<char> visited(adj.size(), 0);
    parent.resize(adj.size(),-1);
    depth.resize(adj.size(),0); 
    visited[1]=1;
    int current ; 
    
    while(!q.empty()){
        current = q.front();
        q.pop();
        for (int j =0; j<(int)adj[current].size() ; j++){
            int nb = adj[current][j];
            if (visited[nb]) continue;
            visited[nb]=1;
            q.push(nb);
            depth[nb]= depth[current]+1 ;
            parent[nb]= current;
        }
    }
}

vector <int>tin;
vector<int>tout;
int timer=0  ;    
    
// iterative Euler tour (replaces recursive dfs)
void dfs(int start, vector<vector<int>>& adj, vector<char>& visited){
    int n = (int)adj.size();
    vector<int> it(n, 0);
    stack<int> st;
    st.push(start);
    while (!st.empty()){
        int u = st.top();
        if (!visited[u]) {
            visited[u] = 1;
            tin[u] = ++timer;
        }
        if (it[u] < (int)adj[u].size()){
            int v = adj[u][it[u]++];
            if (!visited[v]){
                st.push(v);
            }
        } else {
            tout[u] = ++timer;
            st.pop();
        }
    }
}

bool isancestor (int u, int v ){
    return tin[u]<=tin[v] && tout[v]<=tout[u];
}

int lca(int u, int v ){
    int diff;
    if (depth[v]>depth[u]){
        swap(u,v);
    }
    diff= depth[u]-depth[v];
    for(int j =0 ; j<20 ; j++){
        if(diff & (1<< j)){
             if (up[u][j] != -1){
            u=up[u][j];}}
        
   }
   if (u==v) return u;
        for (int i =19; i>=0 ;i--){
            if (up[u][i] != -1 && up[v][i] != -1 && up[u][i]!=up[v][i]){
                u=up[u][i];
                v=up[v][i];
            }
        }
    return parent[u];
   } 
void virtualt(int parentNode, int childNode){

    vt[parentNode].push_back(childNode);

    if(!inVT[parentNode]){
        inVT[parentNode]=1;
        usedNodes.push_back(parentNode);
    }

    if(!inVT[childNode]){
        inVT[childNode]=1;
        usedNodes.push_back(childNode);
    }
}
// (we'll compute subtree sums iteratively instead of calling dfs_vt recursively)
stack <int> st;

void buildstack(vector<int>& node){

    allNodes = node;

    // add lca of adjacent nodes
    int sz = node.size();

    for(int i=0;i<sz-1;i++){
        allNodes.push_back(lca(node[i], node[i+1]));
    }


    sort(allNodes.begin(), allNodes.end(), [](int a,int b){
        return tin[a] < tin[b];
    });


    allNodes.erase(
        unique(allNodes.begin(), allNodes.end()),
        allNodes.end()
    );


    while(!st.empty())
        st.pop();


    st.push(allNodes[0]);


    for(int i=1;i<(int)allNodes.size();i++){

        int cur = allNodes[i];


        while(!st.empty() && !isancestor(st.top(),cur)){

            int child = st.top();
            st.pop();

            virtualt(st.top(), child);
        }


        st.push(cur);
    }


    while(st.size()>1){

        int child = st.top();
        st.pop();

        virtualt(st.top(), child);
    }


    vtRoot = st.top();
}

void buildup(vector<vector<int>>&adj){
    int node;
    for(node =0; node<(int)adj.size();node++){
        up[node][0]= parent[node];
    }
    for (node=0;node<(int)adj.size();node++){
        for(int j =1; j<20;j++){
            if(up[node][j-1]!=-1){
                up[node][j]=up[up[node][j-1]][j-1]; }
            else up[node][j]=-1;
        }  
    }
}
int main() {  
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N ;
    int q;
    if (!(cin >> N >> q)) return 0;
    qnode.resize(N+1,0);
    inVT.resize(N+1,0);
    vtpar.assign(N+1, -1);        // allocate once
    subSum.assign(N+1, 0);        // allocate once
    usedNodes.reserve(N);

   int u,v;
   vector<vector<int>> adj(N+1);
   for (int i =0; i<N-1 ;i++ ){
       cin>>u>>v;
       adj[u].push_back(v);
       adj[v].push_back(u);
   }
   tin.resize(N+1,-1);
   tout.resize(N+1,-1);
   up.resize(N+1,vector<int>(20,-1));
   vt.resize(N+1);
   
    bfs(adj);
    buildup(adj);
    vector<char> visited(N + 1, 0);
    timer = 0;
    dfs(1, adj, visited);
    // each query______________________________________________________________
   for (int k=1; k<= q ; k++){
    int n,i;
    cin >> n ;
    vector <int> node(n) ;
    long long totalsum=0;
    answer =0;                 // reseting 
    usedNodes.clear();           
    
    for (i=0; i<n; i++){

    cin >> node[i];

    qnode[node[i]]=1;

    totalsum += node[i];

    if(!inVT[node[i]]){
        inVT[node[i]]=1;
        usedNodes.push_back(node[i]);
    }
}
if (n <= 1) {

    cout<<0<<'\n';

    for(int x:usedNodes){
        inVT[x]=0;
    }

    for(int x:node){
        qnode[x]=0;
    }

    usedNodes.clear();

    continue;
}
    while(!st.empty()) st.pop();
    sort (node.begin(),node.end(),[](int a,int b){
        return tin[a]<tin[b] ;} );

    buildstack (node);
   
    int root=vtRoot;
    

    // iterative traversal to obtain postorder (order vector) and vtpar (reuse global vtpar)
    order.clear();
     order.reserve(usedNodes.size());
    stack<int> s2;

s2.push(root);
vtpar[root]=-1;

while(!s2.empty()){

    int cur=s2.top();
    s2.pop();

    order.push_back(cur);

    for(int child:vt[cur]){

    if(child==vtpar[cur])
        continue;

    vtpar[child]=cur;
    s2.push(child);
}
}
    // compute subtree sums and contributions in reverse (post-order), reuse subSum vector
    const long long MOD = 1000000007LL;
    
    for (int idx = (int)order.size() - 1; idx >= 0; --idx){
        int ucur = order[idx];
        long long cursum = qnode[ucur] ? ucur : 0;
        
        for (int nb : vt[ucur]){
            if (vtpar[nb] == ucur){ // nb is child
            
                long long leftsum = subSum[nb];
                long long rytsum = totalsum - leftsum;
                long long edgelength = depth[nb] - depth[ucur]; // child deeper than parent
                long long term = ( (edgelength % MOD) * ( (leftsum % MOD) * (rytsum % MOD) % MOD ) ) % MOD;
                answer = (answer + term) % MOD;
                cursum += leftsum;
            }
        }
        subSum[ucur] = cursum;
    }

    cout << answer << '\n' ;  

    // cleanup only used nodes (avoid O(N) loop)
    for (int x : usedNodes) {
        vt[x].clear();
        subSum[x] = 0;
        inVT[x] = 0;
        vtpar[x] = -1;
        
    }
    usedNodes.clear();

    for (int x : node){               // after one query clearing the qnode vector
       qnode[x]=0;
     }            
  
   }
    return 0;
}
