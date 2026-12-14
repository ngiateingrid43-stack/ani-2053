#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
struct Piege { std::string name; std::set<std::string> apps; long long comments=0, cost=0; bool found=false; std::string place; };
int main() {
    int n; if(!(std::cin>>n)) return 0; std::map<std::string,size_t> index; std::vector<Piege> items;
    for(int i=0;i<n;++i) { std::string app,loc,tag; std::cin>>app>>loc>>tag; if(!index.count(tag)){index[tag]=items.size(); items.push_back(Piege{}); items.back().name=tag;} auto &x=items[index[tag]]; x.apps.insert(app); ++x.comments; }
    int m; std::cin>>m; for(int i=0;i<m;++i) {std::string tag,place; long long cost; std::cin>>tag>>place>>cost; auto it=index.find(tag); if(it!=index.end()){auto &x=items[it->second]; if(!x.found||cost<x.cost){x.found=true; x.cost=cost; x.place=place;}}}
    long long b=0,l=0,c=0,t=0; for(const auto &x:items){std::cout<<x.name<<' '; if(x.apps.size()<2){++l;std::cout<<"LOCAL "<<x.apps.size();}else{++b;c+=x.comments;std::cout<<"BIBLIOTHEQUE "<<x.apps.size()<<" CORRIGER ";if(x.found){std::cout<<x.place<<" CASSE "<<x.cost;t+=x.cost;}else std::cout<<"AUCUN";}std::cout<<'\n';}
    std::cout<<"BIBLIOTHEQUE "<<b<<"\nLOCAUX "<<l<<"\nCOMMENTAIRES_EVITES "<<c<<"\nCASSE_TOTAL "<<t<<'\n';
}
