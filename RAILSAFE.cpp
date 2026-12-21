#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <climits>
#include <string>
#include <unordered_map>
#include <functional>
using namespace std;

const int INF = 1000000000;

// ============================================================
// RAILSAFE: Railway Route, Schedule and Safety Analysis System
// Track weights represent travel time/cost and must be non-negative
// for Dijkstra's algorithm. Railway tracks are undirected.
// ============================================================

// ---------------- Graph representation and graph algorithms ----------------
class RailwayGraph {
public:
    int n;
    vector<string> station;
    vector<vector<pair<int,int>>> adj;
    vector<vector<int>> weight;

    RailwayGraph(int vertices) : n(vertices), station(vertices), adj(vertices),
        weight(vertices, vector<int>(vertices, INF)) {
        for (int i = 0; i < n; ++i) weight[i][i] = 0;
    }

    void addTrack(int u, int v, int w) {
        if (u < 0 || v < 0 || u >= n || v >= n || u == v || w < 0) {
            cout << "Invalid track. Use valid different station indexes and non-negative weight.\n";
            return;
        }
        adj[u].push_back({v,w});
        adj[v].push_back({u,w});
        weight[u][v] = weight[v][u] = min(weight[u][v], w);
    }

    void display() const {
        cout << "\nStation indexes:\n";
        for (int i=0; i<n; ++i) cout << i << " : " << station[i] << '\n';
        cout << "\nRailway network (adjacency list):\n";
        for (int u=0; u<n; ++u) {
            cout << station[u] << " -> ";
            for (auto edge : adj[u]) cout << station[edge.first] << "(" << edge.second << ") ";
            cout << '\n';
        }
    }

    void bfs(int start) const {
        if (start < 0 || start >= n) { cout << "Invalid station index.\n"; return; }
        vector<bool> visited(n,false); queue<int> q;
        visited[start]=true; q.push(start);
        cout << "BFS order: ";
        while (!q.empty()) {
            int u=q.front(); q.pop(); cout << station[u] << " ";
            for (auto edge : adj[u]) if (!visited[edge.first]) {
                visited[edge.first]=true; q.push(edge.first);
            }
        }
        cout << '\n';
    }

    void dfsVisit(int u, vector<bool>& visited) const {
        visited[u]=true; cout << station[u] << " ";
        for (auto edge : adj[u]) if (!visited[edge.first]) dfsVisit(edge.first,visited);
    }
    void dfs(int start) const {
        if (start < 0 || start >= n) { cout << "Invalid station index.\n"; return; }
        vector<bool> visited(n,false); cout << "DFS order: ";
        dfsVisit(start,visited); cout << '\n';
    }

    void dijkstra(int src) const {
        if (src < 0 || src >= n) { cout << "Invalid station index.\n"; return; }
        vector<int> dist(n,INF);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        dist[src]=0; pq.push({0,src});
        while (!pq.empty()) {
            int d=pq.top().first, u=pq.top().second; pq.pop();
            if (d != dist[u]) continue;
            for (auto edge : adj[u]) {
                int v=edge.first, w=edge.second;
                if (dist[u] <= INF-w && dist[v] > dist[u]+w) {
                    dist[v]=dist[u]+w; pq.push({dist[v],v});
                }
            }
        }
        cout << "Shortest travel cost from " << station[src] << ":\n";
        for (int i=0;i<n;++i)
            cout << station[i] << " : " << (dist[i]==INF ? -1 : dist[i]) << '\n';
    }

    // Floyd's algorithm (Floyd-Warshall): all-pairs shortest paths.
    void floyd() const {
        vector<vector<int>> d=weight;
        for (int k=0;k<n;++k)
            for (int i=0;i<n;++i)
                for (int j=0;j<n;++j)
                    if (d[i][k]!=INF && d[k][j]!=INF)
                        d[i][j]=min(d[i][j],d[i][k]+d[k][j]);
        cout << "All-pairs shortest travel cost (-1 = unreachable):\n";
        for (auto row:d) {
            for (int x:row) cout << (x==INF ? -1 : x) << '\t';
            cout << '\n';
        }
    }

    // Warshall's algorithm: transitive closure / reachability.
    void warshall() const {
        vector<vector<int>> reach(n,vector<int>(n,0));
        for (int i=0;i<n;++i) {
            reach[i][i]=1;
            for (auto edge:adj[i]) reach[i][edge.first]=1;
        }
        for (int k=0;k<n;++k)
            for (int i=0;i<n;++i)
                for (int j=0;j<n;++j)
                    reach[i][j]=reach[i][j] || (reach[i][k] && reach[k][j]);
        cout << "Reachability matrix (1 = reachable):\n";
        for (auto row:reach) { for (int x:row) cout << x << '\t'; cout << '\n'; }
    }

    void prim() const {
        if (n==0) return;
        vector<int> key(n,INF), parent(n,-1); vector<bool> used(n,false);
        key[0]=0;
        for (int count=0;count<n;++count) {
            int u=-1;
            for (int i=0;i<n;++i) if (!used[i] && (u==-1 || key[i]<key[u])) u=i;
            if (u==-1 || key[u]==INF) { cout << "Network is disconnected; no complete MST.\n"; return; }
            used[u]=true;
            for (auto edge:adj[u]) {
                int v=edge.first,w=edge.second;
                if (!used[v] && w<key[v]) { key[v]=w; parent[v]=u; }
            }
        }
        int total=0; cout << "Prim minimum spanning tree tracks:\n";
        for (int v=1;v<n;++v) { cout << station[parent[v]] << " - " << station[v] << " : " << key[v] << '\n'; total+=key[v]; }
        cout << "Total connection cost = " << total << '\n';
    }
};

// ---------------- Disjoint Sets and Kruskal ----------------
class DisjointSet {
    vector<int> parent, rankValue;
public:
    DisjointSet(int n):parent(n),rankValue(n,0) { for(int i=0;i<n;++i) parent[i]=i; }
    int find(int x) { if(parent[x]!=x) parent[x]=find(parent[x]); return parent[x]; }
    bool unite(int a,int b) {
        a=find(a); b=find(b); if(a==b) return false;
        if(rankValue[a]<rankValue[b]) swap(a,b);
        parent[b]=a; if(rankValue[a]==rankValue[b]) ++rankValue[a];
        return true;
    }
};
struct Edge { int u,v,w; };
void kruskal(const RailwayGraph& g, vector<Edge> edges) {
    sort(edges.begin(),edges.end(),[](const Edge& a,const Edge& b){return a.w<b.w;});
    DisjointSet ds(g.n); int total=0, selected=0;
    cout << "Kruskal minimum spanning tree tracks:\n";
    for (const Edge& e:edges) if(ds.unite(e.u,e.v)) {
        cout << g.station[e.u] << " - " << g.station[e.v] << " : " << e.w << '\n';
        total+=e.w; ++selected;
    }
    if(selected!=g.n-1) cout << "Network is disconnected; displayed tracks form a minimum spanning forest.\n";
    cout << "Total selected cost = " << total << '\n';
}

// ---------------- Topological sorting ----------------
// Dependencies are directed: u must be completed before v.
void topologicalSort(int n, const vector<pair<int,int>>& dependencies) {
    vector<vector<int>> adj(n); vector<int> indegree(n,0);
    for(auto p:dependencies) { adj[p.first].push_back(p.second); ++indegree[p.second]; }
    queue<int> q; for(int i=0;i<n;++i) if(indegree[i]==0) q.push(i);
    vector<int> order;
    while(!q.empty()) {
        int u=q.front(); q.pop(); order.push_back(u);
        for(int v:adj[u]) if(--indegree[v]==0) q.push(v);
    }
    if((int)order.size()!=n) { cout << "Cycle in dependencies: no valid topological order.\n"; return; }
    cout << "Valid operation order: "; for(int x:order) cout << x << ' '; cout << '\n';
}

// ---------------- Merge Sort and Quick Sort ----------------
void mergeRange(vector<int>& a,int left,int mid,int right) {
    vector<int> x(a.begin()+left,a.begin()+mid+1), y(a.begin()+mid+1,a.begin()+right+1);
    int i=0,j=0,k=left;
    while(i<(int)x.size() && j<(int)y.size()) a[k++]=(x[i]<=y[j])?x[i++]:y[j++];
    while(i<(int)x.size()) a[k++]=x[i++];
    while(j<(int)y.size()) a[k++]=y[j++];
}
void mergeSort(vector<int>& a,int l,int r) {
    if(l>=r) return; int m=l+(r-l)/2;
    mergeSort(a,l,m); mergeSort(a,m+1,r); mergeRange(a,l,m,r);
}
int partitionArray(vector<int>& a,int low,int high) {
    int pivot=a[high],i=low-1;
    for(int j=low;j<high;++j) if(a[j]<=pivot) swap(a[++i],a[j]);
    swap(a[i+1],a[high]); return i+1;
}
void quickSort(vector<int>& a,int low,int high) {
    if(low<high) { int p=partitionArray(a,low,high); quickSort(a,low,p-1); quickSort(a,p+1,high); }
}
void printArray(const vector<int>& a) { for(int x:a) cout << x << ' '; cout << '\n'; }

// ---------------- Sequential search ----------------
int sequentialSearch(const vector<int>& a,int key) {
    for(int i=0;i<(int)a.size();++i) if(a[i]==key) return i;
    return -1;
}

// ---------------- Hash table for train IDs (separate chaining) ----------------
class TrainHashTable {
    vector<vector<pair<int,string>>> table; int capacity;
public:
    TrainHashTable(int cap=11):table(cap),capacity(cap) {}
    void insert(int id,const string& name) {
        int index=(id%capacity+capacity)%capacity;
        for(auto& item:table[index]) if(item.first==id) { item.second=name; return; }
        table[index].push_back({id,name});
    }
    void search(int id) const {
        int index=(id%capacity+capacity)%capacity;
        for(const auto& item:table[index]) if(item.first==id) { cout << "Train found: " << item.second << '\n'; return; }
        cout << "Train ID not found.\n";
    }
    void display() const {
        for(int i=0;i<capacity;++i) { cout << i << " : "; for(const auto& item:table[i]) cout << '[' << item.first << ", " << item.second << "] "; cout << '\n'; }
    }
};

// ---------------- Max heap for train priority ----------------
class MaxHeap {
    vector<pair<int,string>> heap; // priority, train name
    void down(int i) {
        int largest=i,l=2*i+1,r=2*i+2;
        if(l<(int)heap.size() && heap[l].first>heap[largest].first) largest=l;
        if(r<(int)heap.size() && heap[r].first>heap[largest].first) largest=r;
        if(largest!=i) { swap(heap[i],heap[largest]); down(largest); }
    }
public:
    void insert(int priority,const string& train) {
        heap.push_back({priority,train}); int i=(int)heap.size()-1;
        while(i>0) { int p=(i-1)/2; if(heap[p].first>=heap[i].first) break; swap(heap[p],heap[i]); i=p; }
    }
    void showHighest() const {
        if(heap.empty()) cout << "Heap is empty.\n";
        else cout << "Highest priority train: " << heap[0].second << " (priority " << heap[0].first << ")\n";
    }
    void removeHighest() {
        if(heap.empty()) { cout << "Heap is empty.\n"; return; }
        cout << "Dispatched by priority: " << heap[0].second << '\n';
        heap[0]=heap.back(); heap.pop_back(); if(!heap.empty()) down(0);
    }
    void display() const { for(auto p:heap) cout << p.second << '(' << p.first << ") "; cout << '\n'; }
};

// ---------------- AVL tree for train number records ----------------
struct AVLNode { int key,height; AVLNode *left,*right; AVLNode(int k):key(k),height(1),left(NULL),right(NULL){} };
int height(AVLNode* p) { return p?p->height:0; }
int balanceFactor(AVLNode* p) { return p?height(p->left)-height(p->right):0; }
void updateHeight(AVLNode* p) { p->height=1+max(height(p->left),height(p->right)); }
AVLNode* rotateRight(AVLNode* y) { AVLNode* x=y->left; AVLNode* t=x->right; x->right=y; y->left=t; updateHeight(y); updateHeight(x); return x; }
AVLNode* rotateLeft(AVLNode* x) { AVLNode* y=x->right; AVLNode* t=y->left; y->left=x; x->right=t; updateHeight(x); updateHeight(y); return y; }
AVLNode* avlInsert(AVLNode* root,int key) {
    if(!root) return new AVLNode(key);
    if(key<root->key) root->left=avlInsert(root->left,key);
    else if(key>root->key) root->right=avlInsert(root->right,key);
    else return root;
    updateHeight(root); int b=balanceFactor(root);
    if(b>1 && key<root->left->key) return rotateRight(root);
    if(b<-1 && key>root->right->key) return rotateLeft(root);
    if(b>1 && key>root->left->key) { root->left=rotateLeft(root->left); return rotateRight(root); }
    if(b<-1 && key<root->right->key) { root->right=rotateRight(root->right); return rotateLeft(root); }
    return root;
}
void avlInorder(AVLNode* root) { if(root) { avlInorder(root->left); cout << root->key << ' '; avlInorder(root->right); } }
void deleteAVL(AVLNode* root) { if(root) { deleteAVL(root->left); deleteAVL(root->right); delete root; } }

// ---------------- Trie for station-name lookup ----------------
struct TrieNode { TrieNode* child[26]; bool end; TrieNode():end(false) { fill(child,child+26,(TrieNode*)NULL); } };
class Trie {
    TrieNode* root;
public:
    Trie():root(new TrieNode()) {}
    void insert(const string& word) {
        TrieNode* p=root;
        for(char c:word) if(isalpha((unsigned char)c)) { int x=tolower((unsigned char)c)-'a'; if(!p->child[x]) p->child[x]=new TrieNode(); p=p->child[x]; }
        p->end=true;
    }
    bool search(const string& word) const {
        TrieNode* p=root;
        for(char c:word) if(isalpha((unsigned char)c)) { int x=tolower((unsigned char)c)-'a'; if(!p->child[x]) return false; p=p->child[x]; }
        return p->end;
    }
};

// ---------------- Segment tree for range minimum delay query ----------------
class SegmentTree {
    int n; vector<int> tree;
    void build(const vector<int>& a,int node,int l,int r) {
        if(l==r) { tree[node]=a[l]; return; }
        int m=(l+r)/2; build(a,node*2,l,m); build(a,node*2+1,m+1,r);
        tree[node]=min(tree[node*2],tree[node*2+1]);
    }
    int query(int node,int l,int r,int ql,int qr) const {
        if(ql<=l && r<=qr) return tree[node];
        int m=(l+r)/2, ans=INT_MAX;
        if(ql<=m) ans=min(ans,query(node*2,l,m,ql,qr));
        if(qr>m) ans=min(ans,query(node*2+1,m+1,r,ql,qr));
        return ans;
    }
public:
    SegmentTree(const vector<int>& a):n((int)a.size()),tree(4*max(1,(int)a.size()),INT_MAX) { if(n) build(a,1,0,n-1); }
    int rangeMin(int l,int r) const { if(!n || l<0 || r>=n || l>r) return -1; return query(1,0,n-1,l,r); }
};

// ---------------- Fenwick tree for prefix sums of train counts ----------------
class FenwickTree {
    int n; vector<int> bit;
public:
    FenwickTree(int size):n(size),bit(size+1,0) {}
    void add(int index,int value) { for(int i=index+1;i<=n;i+=i&-i) bit[i]+=value; }
    int prefixSum(int index) const { int sum=0; for(int i=index+1;i>0;i-=i&-i) sum+=bit[i]; return sum; }
    int rangeSum(int l,int r) const { if(l<0 || r>=n || l>r) return -1; return prefixSum(r)-(l?prefixSum(l-1):0); }
};

// ---------------- Brute-force string matching ----------------
int bruteForceMatch(const string& text,const string& pattern) {
    int n=(int)text.size(),m=(int)pattern.size();
    if(m==0) return 0;
    for(int i=0;i<=n-m;++i) {
        int j=0; while(j<m && text[i+j]==pattern[j]) ++j;
        if(j==m) return i;
    }
    return -1;
}

void showComplexities() {
    cout << "\nRAILSAFE complexity reference (V=stations, E=tracks, n=array size):\n"
         << "BFS / DFS: O(V+E) time, O(V) auxiliary space\n"
         << "Dijkstra (priority queue): O((V+E) log V) time, O(V+E) space\n"
         << "Floyd / Warshall: O(V^3) time, O(V^2) space\n"
         << "Kruskal: O(E log E) time; DSU operations nearly O(1) amortized\n"
         << "Prim (matrix-style implementation here): O(V^2) time, O(V+E) space\n"
         << "Merge Sort: O(n log n) time, O(n) extra space\n"
         << "Quick Sort: average O(n log n), worst O(n^2); recursion O(log n) average\n"
         << "Sequential Search: O(n) time, O(1) space\n"
         << "Hash table: average O(1), worst O(n) per operation\n"
         << "Heap insert/remove: O(log n); highest-priority lookup O(1)\n"
         << "Topological Sort: O(V+E) time, O(V+E) space\n"
         << "AVL search/insert: O(log n) time; Trie lookup: O(L) for name length L\n"
         << "Segment Tree query/update: O(log n); Fenwick update/prefix query: O(log n)\n"
         << "Brute-force string matching: worst O((n-m+1)m) time, O(1) extra space\n";
}

int main() {
    // Sample railway network; weights are illustrative travel-time units.
    RailwayGraph g(6);
    g.station={"Hubballi","Dharwad","Belagavi","Gadag","Haveri","Bengaluru"};
    g.addTrack(0,1,20); g.addTrack(0,3,55); g.addTrack(0,4,70);
    g.addTrack(1,2,75); g.addTrack(1,3,45); g.addTrack(2,5,110);
    g.addTrack(3,4,35); g.addTrack(4,5,160); g.addTrack(1,4,90);

    vector<Edge> edges={{0,1,20},{0,3,55},{0,4,70},{1,2,75},{1,3,45},{2,5,110},{3,4,35},{4,5,160},{1,4,90}};
    vector<int> trainDelays={18,5,32,12,9,25};
    vector<int> trainIDs={12001,12002,12003,12004,12005,12006};
    TrainHashTable hashTable;
    for(int i=0;i<6;++i) hashTable.insert(trainIDs[i],g.station[i]+" Express");
    MaxHeap priorityHeap;
    AVLNode* avlRoot=NULL;
    Trie stationTrie;
    for(const string& s:g.station) stationTrie.insert(s);

    int choice;
    do {
        cout << "\n========== RAILSAFE MENU ==========\n"
             << "1. Display railway graph\n2. BFS traversal\n3. DFS traversal\n"
             << "4. Dijkstra shortest routes\n5. Floyd all-pairs shortest routes\n6. Warshall reachability\n"
             << "7. Kruskal minimum spanning tree\n8. Prim minimum spanning tree\n"
             << "9. Merge Sort train delays\n10. Quick Sort train delays\n11. Sequential search train ID\n"
             << "12. Hashing: search train ID\n13. Heap: manage train priority\n14. Topological sorting of train operations\n"
             << "15. AVL tree: insert/display train IDs\n16. Trie: search station name\n"
             << "17. Segment tree: minimum delay in range\n18. Fenwick tree: sum of train delays in range\n"
             << "19. Brute-force station-name pattern search\n20. Display time and space complexities\n0. Exit\n"
             << "Enter choice: ";
        if(!(cin>>choice)) break;
        if(choice==1) g.display();
        else if(choice==2 || choice==3) {
            int s; cout << "Enter starting station index (0-"<<g.n-1<<"): "; cin>>s;
            if(choice==2) g.bfs(s); else g.dfs(s);
        }
        else if(choice==4) { int s; cout << "Source station index: "; cin>>s; g.dijkstra(s); }
        else if(choice==5) g.floyd();
        else if(choice==6) g.warshall();
        else if(choice==7) kruskal(g,edges);
        else if(choice==8) g.prim();
        else if(choice==9) { vector<int> a=trainDelays; mergeSort(a,0,(int)a.size()-1); cout << "Sorted delays: "; printArray(a); }
        else if(choice==10) { vector<int> a=trainDelays; quickSort(a,0,(int)a.size()-1); cout << "Sorted delays: "; printArray(a); }
        else if(choice==11) {
            int id; cout << "Enter train ID to search: "; cin>>id;
            int pos=sequentialSearch(trainIDs,id);
            if(pos==-1) cout << "Train not found.\n"; else cout << "Train found at record index "<<pos<<" : "<<g.station[pos]<<" Express\n";
        }
        else if(choice==12) { int id; cout << "Enter train ID: "; cin>>id; hashTable.search(id); }
        else if(choice==13) {
            int sub; cout << "1. Add train priority  2. Show highest  3. Dispatch highest  4. Display heap: "; cin>>sub;
            if(sub==1) { int p; string name; cout << "Train name (use _ instead of spaces): "; cin>>name; cout << "Priority number (larger = higher priority): "; cin>>p; priorityHeap.insert(p,name); }
            else if(sub==2) priorityHeap.showHighest(); else if(sub==3) priorityHeap.removeHighest(); else if(sub==4) priorityHeap.display();
        }
        else if(choice==14) {
            // Example dependencies: 0=Inspect, 1=ClearTrack, 2=AssignPlatform, 3=Depart.
            cout << "Operations: 0=Inspect, 1=ClearTrack, 2=AssignPlatform, 3=Depart\n";
            vector<pair<int,int>> dep={{0,1},{1,2},{2,3}}; topologicalSort(4,dep);
        }
        else if(choice==15) {
            int sub; cout << "1. Insert train ID  2. Display IDs in sorted order: "; cin>>sub;
            if(sub==1) { int id; cout << "Train ID: "; cin>>id; avlRoot=avlInsert(avlRoot,id); }
            else if(sub==2) { cout << "AVL inorder: "; avlInorder(avlRoot); cout << '\n'; }
        }
        else if(choice==16) { string name; cout << "Station name: "; cin>>name; cout << (stationTrie.search(name)?"Station exists in Trie.\n":"Station not found in Trie.\n"); }
        else if(choice==17) {
            SegmentTree st(trainDelays); int l,r; cout << "Enter 0-based delay range (left right): "; cin>>l>>r;
            int ans=st.rangeMin(l,r); if(ans==-1) cout << "Invalid range.\n"; else cout << "Minimum delay in range = "<<ans<<'\n';
        }
        else if(choice==18) {
            FenwickTree ft((int)trainDelays.size()); for(int i=0;i<(int)trainDelays.size();++i) ft.add(i,trainDelays[i]);
            int l,r; cout << "Enter 0-based delay range (left right): "; cin>>l>>r;
            int ans=ft.rangeSum(l,r); if(ans==-1) cout << "Invalid range.\n"; else cout << "Total delay in range = "<<ans<<'\n';
        }
        else if(choice==19) {
            string text,pattern; cout << "Enter station list text (no spaces): "; cin>>text;
            cout << "Enter pattern: "; cin>>pattern;
            int pos=bruteForceMatch(text,pattern);
            if(pos==-1) cout << "Pattern not found.\n"; else cout << "Pattern found at index "<<pos<<'\n';
        }
        else if(choice==20) showComplexities();
        else if(choice!=0) cout << "Invalid choice.\n";
    } while(choice!=0);

    deleteAVL(avlRoot);
    cout << "RAILSAFE closed.\n";
    return 0;
}
