#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
int main(){int n;if(!(std::cin>>n))return 0;std::map<std::pair<std::string,std::string>,std::string> c;for(int i=0;i<n;++i){std::string f,p,e;std::cin>>f>>p>>e;c[{f,p}]=e;}int m;std::cin>>m;int a=0,b=0,d=0,u=0;std::set<std::string> vus;std::vector<std::string> doc;for(int i=0;i<m;++i){std::string f,p;std::cin>>f>>p;auto it=c.find({f,p});std::string v;if(it==c.end()){v="MUET";++u;if(vus.insert(f).second)doc.push_back(f);}else if(it->second=="LU"){v="PORTE";++a;}else if(it->second=="FORMAT_NON"){v="PERDU_DEFINITIF";++b;}else{v="PERDU_REVISABLE";++d;}std::cout<<f<<' '<<p<<' '<<v<<'\n';}std::cout<<"PORTEES "<<a<<"\nDEFINITIVES "<<b<<"\nREVISABLES "<<d<<"\nMUETTES "<<u<<"\nA_DOCUMENTER";if(doc.empty())std::cout<<" AUCUN";else for(const auto &x:doc)std::cout<<' '<<x;std::cout<<'\n';}
