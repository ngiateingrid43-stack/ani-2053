#include <iostream>
#include <string>
#include <vector>
int main(){int n;if(!(std::cin>>n)) return 0; std::vector<std::string> groups[4]; long long offered=0,debt=0,excluded=0;
for(int i=0;i<n;++i){std::string type,name;std::cin>>type>>name;if(type=="QUESTION"){std::string answer,value,cost;std::cin>>answer>>value>>cost;if(answer=="OUI")++offered;else {int k=value=="FORTE"?(cost=="FAIBLE"?0:1):(cost=="FAIBLE"?2:3);groups[k].push_back(name);}}else if(type=="DETTE")++debt;else ++excluded;}
const char* labels[]={"MAINTENANT","DECOUPER","EN_PASSANT","JAMAIS"}; size_t count=0;for(int i=0;i<4;++i){count+=groups[i].size();for(const auto &name:groups[i])std::cout<<name<<' '<<labels[i]<<'\n';}
std::cout<<"OFFERTS "<<offered<<"\nMANQUES "<<count<<"\nDETTES "<<debt<<"\nECARTES "<<excluded<<"\nLISTE "<<(count==0?"VIDE":count>=3&&groups[3].empty()?"SANS_REFUS":"DECIDEE")<<'\n';}
