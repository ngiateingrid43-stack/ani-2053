#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
int main(){std::set<std::string> offers;std::map<std::string,size_t> index;std::vector<std::pair<std::string,long long>> calculated;long long calls=0;std::string first;
while(std::cin>>first){std::string name;if(first=="OFFRE"){std::cin>>name;offers.insert(name);}else{std::string action;std::cin>>action>>name;if(action=="APPELLE")++calls;else{if(!index.count(name)){index[name]=calculated.size();calculated.push_back({name,0});}++calculated[index[name]].second;}}}
long long missing=0,duplicate=0,best=0;std::string top="AUCUN";for(const auto &x:calculated){bool d=offers.count(x.first)>0;std::cout<<x.first<<' '<<(d?"DOUBLON":"MANQUE")<<' '<<x.second<<'\n';if(d)++duplicate;else{++missing;if(x.second>best){best=x.second;top=x.first;}}}
std::cout<<"APPELS "<<calls<<"\nMANQUES "<<missing<<"\nDOUBLONS "<<duplicate<<"\nPREMIER_MANQUE "<<top<<'\n';}
