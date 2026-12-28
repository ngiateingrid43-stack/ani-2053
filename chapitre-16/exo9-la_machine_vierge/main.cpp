#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <sstream>
using namespace std;
struct Need{string name,when;};
int main(){vector<Need> needs;vector<string> moments={"LANCEMENT"};unordered_set<string> present;string line;while(getline(cin,line)){istringstream s(line);string t,a,b;s>>t;if(t=="BESOIN"){s>>a>>b;needs.push_back({a,b});}else if(t=="LIVRE"){s>>a;present.insert(a);}else if(t=="SEANCE")while(s>>a)moments.push_back(a);}int tries=0,added=0;while(true){tries++;bool found=false;for(const auto &when:moments){for(const auto &need:needs)if(need.when==when&&!present.count(need.name)){cout<<"ESSAI "<<tries<<' '<<when<<" MANQUE "<<need.name<<'\n';present.insert(need.name);added++;found=true;break;}if(found)break;}if(!found){cout<<"ESSAI "<<tries<<" OK\n";break;}}unordered_set<string> tested(moments.begin(),moments.end()),seen;vector<string> risks;for(auto &need:needs)if(!tested.count(need.when)&&!present.count(need.name)&&seen.insert(need.name).second)risks.push_back(need.name);cout<<"ESSAIS "<<tries<<"\nAJOUTES "<<added<<"\nRISQUES";if(risks.empty())cout<<" AUCUN";for(auto &r:risks)cout<<' '<<r;cout<<'\n';}
