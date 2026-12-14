#include <iostream>
#include <set>
#include <string>
#include <vector>
int main() {
    std::set<std::string> ms,ps,allmethods,files,apps; std::vector<std::string> members,methods; std::string type,s; long long bodies=0; bool engine=false;
    while(std::cin>>type>>s) {
        if(type=="MEMBRE") { if(ms.insert(s).second) members.push_back(s); }
        else if(type=="METHODE") { std::string access; std::cin>>access; if(allmethods.insert(s).second) methods.push_back(s); if(access=="PUBLIQUE") ps.insert(s); }
        else if(type=="CORPS") { long long n; std::cin>>n; bodies+=n; }
        else if(type=="APPEL") { files.insert(s); if(s.rfind("Engine/",0)==0||s.rfind("Kernel/",0)==0) engine=true; else { auto pos=s.find('/',13); apps.insert(s.substr(13,pos-13)); } }
    }
    std::cout<<"POSSEDE "<<members.size(); for(const auto &x:members) std::cout<<' '<<x;
    std::cout<<"\nAPPELE_PAR "; if(files.empty()) std::cout<<"PERSONNE"; else if(engine) std::cout<<"MOTEUR"; else if(apps.size()==1) std::cout<<"UNE_APPLICATION "<<*apps.begin(); else std::cout<<"APPLICATIONS "<<apps.size();
    std::cout<<"\nAPPELANTS "<<files.size()<<"\nPROMET "<<ps.size(); for(const auto &x:methods) if(ps.count(x)) std::cout<<' '<<x;
    std::cout<<"\nCORPS_EVITES "<<bodies<<"\nVERDICT "<<(members.size()<=3?"SIMPLE":"RICHE")<<'\n';
}
