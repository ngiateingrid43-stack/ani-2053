#include <iomanip>
#include <iostream>
int main(){unsigned long long t,p,b;if(!(std::cin>>t>>p>>b))return 0;unsigned long long n,count=0,per=t*p;while(std::cin>>n){unsigned long long cost=n*per;unsigned long long cents=(cost/1048576)*100+((cost%1048576)*100+524288)/1048576;std::cout<<n<<" COUT "<<cost<<" MIO "<<cents/100<<'.'<<std::setw(2)<<std::setfill('0')<<cents%100<<std::setfill(' ')<<" VERDICT "<<(cost<=b?"INSTANTANE":"INVERSE")<<'\n';++count;}std::cout<<"PLANCHES "<<count<<"\nPAR_ELEMENT "<<per<<"\nSEUIL "<<b/per<<'\n';}
