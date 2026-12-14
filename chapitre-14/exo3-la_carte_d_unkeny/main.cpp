#include <iostream>
#include <map>
#include <string>
int main() {
    std::map<std::string,long long> dirs; std::string s; long long root=0,total=0;
    while(std::cin>>s) { ++total; auto pos=s.find('/'); if(pos==std::string::npos) ++root; else ++dirs[s.substr(0,pos)]; }
    std::string maxname; long long largest=0,second=0;
    for(const auto &d:dirs) { std::cout<<d.first<<' '<<d.second<<'\n'; if(d.second>largest){second=largest;largest=d.second;maxname=d.first;} else if(d.second>second) second=d.second; }
    std::cout<<"RACINE "<<root<<"\nDOSSIERS "<<dirs.size()<<"\nFICHIERS "<<total<<"\nDEBORDE "<<(dirs.size()>=2 && largest>=6 && second<=largest/3?maxname:"AUCUN")<<'\n';
}
