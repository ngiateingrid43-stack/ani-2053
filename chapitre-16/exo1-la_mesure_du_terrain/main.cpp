#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
using namespace std;
int main(){
 int n; if(!(cin>>n)) return 0;
 vector<string> names(n),places(n), order; vector<unsigned long long> lines(n); unordered_map<string,int> ids, loc; vector<unsigned long long> sums; unsigned long long total=0;
 for(int i=0;i<n;i++){cin>>names[i]>>places[i]>>lines[i]; ids[names[i]]=i; if(!loc.count(places[i])){loc[places[i]]=order.size();order.push_back(places[i]);sums.push_back(0);} sums[loc[places[i]]]+=lines[i];total+=lines[i];}
 int m;cin>>m;vector<vector<int>> edges(n);vector<int> indeg(n);for(int i=0;i<m;i++){string a,b;cin>>a>>b;edges[ids[a]].push_back(ids[b]);indeg[ids[b]]++;}
 unsigned long long entries=0,best=0; int which=-1;
 for(int i=0;i<n;i++)if(!indeg[i]){vector<bool> seen(n,false);vector<int> stack(1,i);seen[i]=true;unsigned long long count=0;while(!stack.empty()){int u=stack.back();stack.pop_back();count+=lines[u];for(int v:edges[u])if(!seen[v]){seen[v]=true;stack.push_back(v);}}cout<<names[i]<<" SEUL "<<lines[i]<<" AVEC "<<count<<'\n';entries+=lines[i];if(which<0||count>best){which=i;best=count;}}
 for(size_t i=0;i<order.size();i++)cout<<"LIEU "<<order[i]<<' '<<sums[i]<<'\n';
 cout<<"TOTAL "<<total<<"\nENTREES "<<entries<<"\nCACHEES "<<total-entries<<"\nCOMMENCER_PAR "<<(which<0?"AUCUN":names[which])<<"\nPART ";
 if(which<0||total==0)cout<<0;else cout<<static_cast<unsigned long long>((static_cast<unsigned __int128>(best)*100)/total); cout<<'\n';
}
