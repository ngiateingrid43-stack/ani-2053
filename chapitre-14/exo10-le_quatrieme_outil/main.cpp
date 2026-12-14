#include <iostream>
#include <string>
#include <vector>
int main(){std::vector<std::string> names={"MESURE","CARTE","LISTE","PROPOSITION","SOURCE"};long long durations[5]={},early=0,start=0,prevtime=0,finish=0;bool seen[4]={};std::vector<int> order;std::string action,previous;long long minute;bool first=true;
while(std::cin>>minute>>action){if(first){start=minute;first=false;}else{for(int i=0;i<5;++i)if(previous==names[i]){durations[i]+=minute-prevtime;if(i==4&&!seen[1])early+=minute-prevtime;}}
if(action=="FIN"){finish=minute;break;}for(int i=0;i<4;++i)if(action==names[i]&&!seen[i]){seen[i]=true;order.push_back(i);}previous=action;prevtime=minute;}
for(int i=0;i<5;++i) { std::cout<<names[i]<<' '<<durations[i]<<'\n'; }
bool ordered=true;for(size_t i=0;i<order.size();++i)if(order[i]!=static_cast<int>(i))ordered=false;long long elapsed=finish-start;
std::cout<<"SOURCE_AVANT_CARTE "<<early<<"\nLIVRABLES "<<order.size()<<"\nTEMPS "<<elapsed<<"\nVERDICT "<<(order.size()<4?"INCOMPLET":!ordered?"DESORDRE":early>0?"SOURCE_TROP_TOT":elapsed>120?"HORS_TEMPS":"METHODE_TENUE")<<'\n';}
