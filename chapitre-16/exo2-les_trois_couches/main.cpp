#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
using namespace std;
struct Action{string type,a,b;};
int main(){unordered_map<string,int> layer;vector<Action> actions;string t,a,b;int counts[4]={};while(cin>>t>>a>>b){if(t=="COMPOSANT"){layer[a]=stoi(b);counts[layer[a]]++;}else actions.push_back({t,a,b});}int up=0,guard=0,unknown=0;vector<string> review;unordered_set<string> seen;for(const auto &x:actions){string verdict;if(!layer.count(x.a)||(x.type=="UTILISE"&&!layer.count(x.b))){verdict="INCONNU";unknown++;}else if(x.type=="UTILISE"&&layer[x.a]<layer[x.b]){verdict="MONTEE";up++;}else if(x.type=="TESTE"&&layer[x.a]<3){verdict="GARDE_FOU";guard++;}else verdict="OK";if((verdict=="MONTEE"||verdict=="GARDE_FOU")&&seen.insert(x.a).second)review.push_back(x.a);cout<<x.type<<' '<<x.a<<' '<<x.b<<' '<<verdict<<'\n';}for(int i=1;i<=3;i++)cout<<"COUCHE"<<i<<' '<<counts[i]<<'\n';cout<<"MONTEES "<<up<<"\nGARDE_FOU "<<guard<<"\nINCONNUS "<<unknown<<"\nA_REVOIR";if(review.empty())cout<<" AUCUN";for(auto &s:review)cout<<' '<<s;cout<<'\n';}
