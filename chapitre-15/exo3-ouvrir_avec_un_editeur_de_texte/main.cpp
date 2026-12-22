#include <iostream>
#include <sstream>
#include <string>
#include <vector>
int main(){long long v=0,vt=0,vn=0,f=0,t=0;bool uv=false;std::vector<std::string> objets;std::string line;while(std::getline(std::cin,line)){std::istringstream in(line);std::string type;in>>type;if(type=="v")++v;else if(type=="vt")++vt;else if(type=="vn")++vn;else if(type=="o"){std::string n;in>>n;objets.push_back(n);}else if(type=="f"){++f;long long k=0;std::string coin;while(in>>coin){if(coin[0]=='#')break;++k;auto a=coin.find('/');if(a!=std::string::npos&&a+1<coin.size()&&coin[a+1]!='/')uv=true;}if(k>=3)t+=k-2;}}std::cout<<"SOMMETS "<<v<<"\nUV "<<vt<<"\nNORMALES "<<vn<<"\nFACES "<<f<<"\nTRIANGLES "<<t<<"\nUV_UTILISEES "<<(uv?"OUI":"NON")<<"\nOBJETS "<<objets.size();for(const auto &x:objets)std::cout<<' '<<x;std::cout<<'\n';}
