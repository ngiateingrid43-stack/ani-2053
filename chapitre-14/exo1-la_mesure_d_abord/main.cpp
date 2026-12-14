#include <iostream>
#include <set>
#include <string>
int main() {
    int n; if (!(std::cin >> n)) return 0;
    long long r=0,g=0,f=0; std::set<std::string> dirs;
    for (int i=0;i<n;++i) {
        std::string path,kind; long long lines; std::cin>>path>>lines>>kind;
        if(kind=="PROJET") continue;
        ++f; if(kind=="REGLES") r+=lines; else g+=lines;
        auto pos=path.rfind('/'); dirs.insert(pos==std::string::npos?".":path.substr(0,pos));
    }
    std::cout<<"FICHIERS "<<f<<"\nLIGNES "<<r+g<<"\nREGLES "<<r<<"\nGLUE "<<g<<"\nRAPPORT ";
    if(!r&&!g) std::cout<<"AUCUN";
    else if(!r) std::cout<<"SANS_REGLES";
    else if(!g) std::cout<<"SANS_GLUE";
    else { long long a=g>=r?g:r, b=g>=r?r:g; long long k=a/b+(a%b>=b/2+b%2); if(g>=r) std::cout<<"1:"<<k; else std::cout<<k<<":1"; }
    std::cout<<"\nDOSSIERS "<<dirs.size()<<"\nLECTURE "<<(f==0?"AUCUNE":dirs.size()>=2?"PAR_DOSSIERS":"BOUT_EN_BOUT")<<'\n';
}
