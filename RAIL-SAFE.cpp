#include <iostream>
#include <cstring>
#include <climits>
#include <ctime>
#include <iomanip>
using namespace std;

// RAILSAFE: beginner DAA simulation using fixed arrays only (no vector).
const int V=6, INF=99999;
char station[V][20]={"UBL","DWR","BGM","GDG","HVR","SMVT"};
int graph[V][V]={
 {0,20,0,35,45,0},
 {20,0,70,0,0,0},
 {0,70,0,0,0,0},
 {35,0,0,0,30,0},
 {45,0,0,30,0,110},
 {0,0,0,0,110,0}
};
void showGraph(){
 cout<<"\nAdjacency matrix (0 = no direct track):\n\t";
 for(int i=0;i<V;i++)
    cout<<station[i]<<"\t"; cout<<"\n";
 for(int i=0;i<V;i++)
 {
     cout<<station[i]<<"\t";
 for(int j=0;j<V;j++)
    cout<<graph[i][j]<<"\t";
 cout<<"\n";
 }
}
void dfs(int u,int visited[])
{visited[u]=1;
cout<<station[u]<<" ";
for(int v=0;v<V;v++)
    if(graph[u][v]&&!visited[v])
    dfs(v,visited);
}
void runDFS()
{int s,visited[V]={0};
showGraph();
cout<<"Enter start station index (0-5): ";
cin>>s;if(s<0||s>=V)
{cout<<"Invalid index\n";
return;
}
cout<<"DFS: ";
dfs(s,visited);
cout<<"\n";
}

// Floyd: shortest distance between every pair of stations.
void floyd()
{int d[V][V];
for(int i=0;i<V;i++)
    for(int j=0;j<V;j++)d[i][j]=(i==j)?0:(graph[i][j]?graph[i][j]:INF);
 for(int k=0;k<V;k++)
 for(int i=0;i<V;i++)
 for(int j=0;j<V;j++)
 if(d[i][k]!=INF&&d[k][j]!=INF&&d[i][k]+d[k][j]<d[i][j])d[i][j]=d[i][k]+d[k][j];
 cout<<"Floyd shortest-distance matrix (INF = unreachable):\n";
for(int i=0;i<V;i++)
    {for(int j=0;j<V;j++)
    {if(d[i][j]==INF)cout<<"INF\t";
else cout<<d[i][j]<<"\t";}cout<<"\n";
}}

// Warshall: tells whether a station can reach another station.
void warshall()
{int r[V][V];
for(int i=0;i<V;i++)
    for(int j=0;j<V;j++)r[i][j]=(i==j||graph[i][j]!=0);
 for(int k=0;k<V;k++)
 for(int i=0;i<V;i++)
 for(int j=0;j<V;j++)
 if(r[i][k]&&r[k][j])r[i][j]=1;
 cout<<"Warshall reachability matrix (1 = reachable):\n";
for(int i=0;i<V;i++)
    {for(int j=0;j<V;j++)
    cout<<r[i][j]<<"\t";
cout<<"\n";
}
}

// Kruskal: edges are sorted by weight. DFS checks if adding an edge makes a cycle.
struct Edge
{int u,v,w;};
 Edge edges[20];
 int edgeCount;
void makeEdges()
{edgeCount=0;
for(int i=0;i<V;i++)
    for(int j=i+1;j<V;j++)
    if(graph[i][j])
    {edges[edgeCount].u=i;
edges[edgeCount].v=j;
edges[edgeCount].w=graph[i][j];
edgeCount++;
}
}
void sortEdges()
{for(int i=0;i<edgeCount-1;i++)
for(int j=0;j<edgeCount-i-1;j++)
    if(edges[j].w>edges[j+1].w)
    {Edge t=edges[j];
edges[j]=edges[j+1];
edges[j+1]=t;
}}
bool pathDFS(int u,int target,int seen[],int selected[V][V])
{if(u==target)
return true;
seen[u]=1;
for(int v=0;v<V;v++)
    if(selected[u][v]&&!seen[v])
    if(pathDFS(v,target,seen,selected))
    return true;
return false;
}
void kruskal()
{int selected[V][V]={0},total=0,count=0;
makeEdges();
sortEdges();
cout<<"Kruskal MST edges (cycle check uses DFS):\n";
 for(int i=0;i<edgeCount&&count<V-1;i++)
    {int seen[V]={0};
if(!pathDFS(edges[i].u,edges[i].v,seen,selected))
    {int a=edges[i].u,b=edges[i].v;
    selected[a][b]=selected[b][a]=edges[i].w;
cout<<station[a]<<" - "<<station[b]<<" : "<<edges[i].w<<"\n";
total+=edges[i].w;count++;
}}
cout<<"Total MST weight = "<<total<<"\n";
}

// Merge sort: recursively divides the array and merges sorted halves.
void merge(int a[],int l,int m,int r)
{int t[50],i=l,j=m+1,k=l;
while(i<=m&&j<=r)t[k++]=(a[i]<=a[j])?a[i++]:a[j++];
while(i<=m)t[k++]=a[i++];while(j<=r)t[k++]=a[j++];
for(i=l;i<=r;i++)a[i]=t[i];}
void mergeSort(int a[],int l,int r)
{if(l<r){int m=(l+r)/2;
mergeSort(a,l,m);
mergeSort(a,m+1,r);
merge(a,l,m,r);
}
}

void runMergeSort()
{int a[8]={25,10,40,5,30,15,35,20};
cout<<"Before: ";
for(int i=0;i<8;i++)cout<<a[i]<<" ";
mergeSort(a,0,7);cout<<"\nAfter:  ";
for(int i=0;i<8;i++)cout<<a[i]<<" ";
cout<<"\n";
}

// Hash table using separate chaining. next stores the index of the next node.
const int H=10,MAXN=50;
struct HashNode
{int id,next;
};
HashNode hn[MAXN];
int head[H],used=0;
void initHash()
{
    for(int i=0;i<H;i++)head[i]=-1;used=0;
}
void insertHash(int id)
{
    if(used==MAXN){cout<<"Hash storage full\n";
    return;
}
int b=id%H;
hn[used].id=id;hn[used].next=head[b];head[b]=used++;
cout<<"Inserted in bucket "<<b<<"\n";
}
void searchHash(int id)
{
    int p=head[id%H];
while(p!=-1){if(hn[p].id==id)
    {
        cout<<"Train ID found\n";return;
}
p=hn[p].next;
}
cout<<"Train ID not found\n";
}
void showHash()
{
    for(int i=0;i<H;i++)
{
    cout<<i<<" : ";
int p=head[i];
while(p!=-1)
    {
        cout<<hn[p].id<<" -> ";p=hn[p].next;
}
cout<<"NULL\n";
}}

// Max heap: larger value means higher priority.
int heap[51],heapSize=0;
void heapInsert(int x)
{if(heapSize==50)
{
    cout<<"Heap full\n";return;
    }int i=++heapSize;
    heap[i]=x;while(i>1&&heap[i]>heap[i/2])
    {
        int t=heap[i];
        heap[i]=heap[i/2];
        heap[i/2]=t;i/=2;
        }}
void heapDelete()
{if(!heapSize)
{
    cout<<"Heap empty\n";
    return;
    }
    cout<<"Removed highest priority: "<<heap[1]<<"\n";
    heap[1]=heap[heapSize--];int i=1;
    while(2*i<=heapSize)
        {
            int c=2*i;
    if(c+1<=heapSize&&heap[c+1]>heap[c])c++;
    if(heap[i]>=heap[c])break;
    int t=heap[i];
    heap[i]=heap[c];
    heap[c]=t;i=c;
    }}
void showHeap()
{if(!heapSize)
{cout<<"Heap empty\n";
return;
}
for(int i=1;i<=heapSize;i++)
    cout<<heap[i]<<" ";
cout<<"\n";
}

// AVL tree: self-balancing binary search tree.
struct AVL
{
    int key,height;
    AVL *left,*right;
    };
    int height(AVL*p)
    {
        return p?p->height:0;
    }
    int max2(int a,int b)
    {
        return a>b?a:b;
    }
AVL* newAVL(int x)
{
    AVL*p=new AVL;
    p->key=x;
    p->height=1;
    p->left=p->right=NULL;
    return p;
    }
AVL* rotateRight(AVL*y)
{
    AVL*x=y->left;
    AVL*t=x->right;
    x->right=y;
    y->left=t;
    y->height=1+max2(height(y->left),height(y->right));
    x->height=1+max2(height(x->left),height(x->right));
    return x;}
AVL* rotateLeft(AVL*x)
{
    AVL*y=x->right;
    AVL*t=y->left;
    y->left=x;
    x->right=t;
    x->height=1+max2(height(x->left),height(x->right));
    y->height=1+max2(height(y->left),height(y->right));
    return y;
    }
AVL* insertAVL(AVL*p,int x)
{if(!p)return newAVL(x);
if(x<p->key)p->left=insertAVL(p->left,x);
else if(x>p->key)p->right=insertAVL(p->right,x);
else return p;
p->height=1+max2(height(p->left),height(p->right));
int b=height(p->left)-height(p->right);
 if(b>1&&x<p->left->key)
    return rotateRight(p);
 if(b< -1&&x>p->right->key)
    return rotateLeft(p);
 if(b>1&&x>p->left->key)
    {
        p->left=rotateLeft(p->left);
 return rotateRight(p);
 }
 if(b< -1&&x<p->right->key)
    {p->right=rotateRight(p->right);
 return rotateLeft(p);}return p;
 }
void inorder(AVL*p)
{if(p)
{inorder(p->left);
cout<<p->key<<" ";
inorder(p->right);
}}

// Trie stores uppercase A-Z station names.
struct Trie
{Trie*child[26]
;bool end;
};
Trie*newTrie()
{Trie*p=new Trie;
p->end=false;
for(int i=0;i<26;i++)p->child[i]=NULL;
return p;
}
void trieInsert(Trie*root,const char word[])
{Trie*p=root;
for(int i=0;word[i];i++)
    {
        char c=word[i];
        if(c<'A'||c>'Z')continue;
int x=c-'A';
if(!p->child[x])
    p->child[x]=newTrie();
p=p->child[x];
}
p->end=true;
}
bool trieSearch(Trie*root,const char word[])
{Trie*p=root;
for(int i=0;word[i];i++)
{char c=word[i];
if(c<'A'||c>'Z')continue;
int x=c-'A';
if(!p->child[x])
    return false;
p=p->child[x];
}
return p->end;
}

// Segment tree answers minimum delay in a selected index range.
const int SN=8;
int delays[SN]={12,5,20,8,15,7,18,10},seg[4*SN];
void build(int node,int l,int r)
{if(l==r)
{
    seg[node]=delays[l];
    return;
    }
    int m=(l+r)/2;build(2*node,l,m);
    build(2*node+1,m+1,r);
    seg[node]=(seg[2*node]<seg[2*node+1])?seg[2*node]:seg[2*node+1];
    }
int query(int node,int l,int r,int ql,int qr)
{
    if(qr<l||r<ql)
        return INT_MAX;
    if(ql<=l&&r<=qr)
        return seg[node];
    int m=(l+r)/2;
    int a=query(2*node,l,m,ql,qr),b=query(2*node+1,m+1,r,ql,qr);
    return a<b?a:b;
    }
void runSegment()
{
    int l,r;
build(1,0,SN-1);
cout<<"Delay array: ";
for(int i=0;i<SN;i++)cout<<delays[i]<<" ";
cout<<"\nEnter range indexes (0 to 7): ";
cin>>l>>r;
if(l<0||r>=SN||l>r)
    {cout<<"Invalid range\n";
return;
}
cout<<"Minimum delay = "<<query(1,0,SN-1,l,r)<<"\n";
}

void complexity()
{
    cout<<"\nTIME AND SPACE COMPLEXITY (V=stations, E=tracks, n=items, L=name length)\n";
 cout<<"Graph adjacency matrix: Time O(V^2), Space O(V^2)\nDFS (matrix): Time O(V^2), Space O(V)\nFloyd: Time O(V^3), Space O(V^2)\nWarshall: Time O(V^3), Space O(V^2)\nKruskal + DFS check: Time O(E^2 + E*V^2), Space O(V^2)\nMerge sort: Time O(n log n), Space O(n)\nHash chaining:           Average O(1), worst O(n), Space O(n+H)\nHeap insert/delete:      Time O(log n), Space O(n)\nAVL insert/search:       Time O(log n), Space O(n)\nTrie insert/search:      Time O(L), Space O(total characters * alphabet size)\nSegment tree build:      Time O(n), Space O(n)\nSegment range minimum:   Time O(log n), Space O(n)\n";}

int main()
{int choice,x;
AVL*root=NULL;
Trie*trie=newTrie();
initHash();
for(int i=0;i<V;i++)
    trieInsert(trie,station[i]);
 do
 {
     cout<<"\n========== RAILSAFE ==========\n1. Graph representation \n2. DFS\n3. Floyd\n4. Warshall\n5. Kruskal using DFS\n6. Merge sort\n7. Hash insert\n8. Hash search\n9. Display hash\n10. Heap insert\n11. Heap delete\n12. Display heap\n13. AVL insert\n14 AVL inorder\n15 Trie station search\n16 Segment tree range minimum\n17 Time and space complexity\n0 Exit\nEnter choice: ";cin>>choice;
 clock_t startTime = clock();
 switch(choice)
 {
case 1:showGraph();
        break;
case 2:runDFS();
        break;
case 3:floyd();
       break;
case 4:warshall();
       break;
case 5:kruskal();
       break;
case 6:runMergeSort();
       break;
case 7:cout<<"Enter train ID: ";
       cin>>x;
       insertHash(x);
       break;
case 8:cout<<"Enter train ID to search: ";
       cin>>x;
       searchHash(x);
       break;
case 9:showHash();
       break;
case 10:cout<<"Enter priority number: ";
        cin>>x;heapInsert(x);
        break;
case 11:heapDelete();
        break;
case 12:showHeap();
break;
case 13:cout<<"Enter train number: ";
        cin>>x;root=insertAVL(root,x);
        break;
case 14:cout<<"AVL inorder: ";
        inorder(root);cout<<"\n";
        break;
case 15:{
         char name[30];
         cout<<"Enter station in CAPITAL letters: ";
         cin>>name;
         cout<<(trieSearch(trie,name)?"Station found\n":"Station not found\n");
         break;
         }
case 16:runSegment();
        break;
        case 17:complexity();
        break;
        case 0:cout<<"Exiting RAILSAFE.\n";
        break;
default:cout<<"Invalid choice.\n";
}
 clock_t endTime = clock();
 double executionTime = (double)(endTime - startTime) / CLOCKS_PER_SEC;
 cout << fixed << setprecision(6);
 cout << "Execution time: " << executionTime << " seconds ("
      << executionTime * 1000 << " milliseconds)\n";
 }while(choice!=0);
 return 0;
 }
