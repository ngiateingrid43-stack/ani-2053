#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;
struct Fix{string name;int value,cost;};
int main(){string time,type,name,first="AUCUNE";int secs,value,cost,total=0,h=0,q=0,c=0,n=0,a=0,u=0;vector<string> grave;vector<Fix> fixes;unordered_map<string,size_t> pos;while(cin>>time>>type>>secs>>value>>cost>>name){if(type=="HESITATION"&&secs<3)continue;total++;if(type=="HESITATION")h++;else if(type=="QUESTION")q++;else if(type=="CONTOURNEMENT")c++;else if(type=="NON_ESSAYE")n++;else if(type=="ABANDON"){a++;grave.push_back(name);}else if(type=="ANNULATION"){u++;if(first=="AUCUNE")first=time;}if(!pos.count(name)){pos[name]=fixes.size();fixes.push_back({name,value,cost});}else fixes[pos[name]].value=max(fixes[pos[name]].value,value);}
 vector<size_t> next;cout<<"NOTES "<<total<<"\nHESITATIONS "<<h<<"\nQUESTIONS "<<q<<"\nCONTOURNEMENTS "<<c<<"\nNON_ESSAYES "<<n<<"\nABANDONS "<<a<<"\nANNULATIONS "<<u<<"\nPREMIERE_ANNULATION "<<first<<"\nLE_PLUS_GRAVE";if(grave.empty())cout<<" AUCUN";for(auto &s:grave)cout<<' '<<s;cout<<"\nJOUR_MEME";bool any=false;for(size_t i=0;i<fixes.size();i++)if(fixes[i].cost<=5){cout<<' '<<fixes[i].name;any=true;}else next.push_back(i);if(!any)cout<<" AUCUN";sort(next.begin(),next.end(),[&](size_t i,size_t j){if(fixes[i].value!=fixes[j].value)return fixes[i].value>fixes[j].value;if(fixes[i].cost!=fixes[j].cost)return fixes[i].cost<fixes[j].cost;return i<j;});cout<<"\nENSUITE";if(next.empty())cout<<" AUCUN";for(auto i:next)cout<<' '<<fixes[i].name;cout<<'\n';}
