//TP 2023/2024: Zadaća 2, Zadatak 3
#include <iostream>
#include <cmath>
#include <vector>
#include <deque>

template <typename IterTip1, typename IterTip2, typename IterTip3>
IterTip3 UnijaBlokova(IterTip1 p1, IterTip1 p2, IterTip2 p3, IterTip2 p4, IterTip3 p5){
    IterTip3 poc = p5;
    while(p1!=p2){
        IterTip3 temp = poc;
        while(temp != p5){
            if(*temp == *p1)
                break;
            temp++;
        }
        if(temp == p5){
            *p5 = *p1;
            p5++;
        }
        p1++;
    }
    while(p3!=p4){
        IterTip3 temp = poc;
        while(temp != p5){
            if(*temp == *p3)
                break;
            temp++;
        }
        if(temp == p5){
            *p5 = *p3;
            p5++;
        }
        p3++;
    }
    return p5;
}

int main ()
{
    double niz[100];
    int n1;
    std::cout << "Unesite broj elemenata niza (max. 100): ";
    std::cin >> n1;
    std::cout << "Unesite elemente niza: ";
    for(int i=0; i<n1; i++){
        std::cin >> niz[i];
    }
    std::deque<int> dek;
    int n2;
    std::cout << "Unesite broj elemenata deka: ";
    std::cin >> n2;
    std::cout << "Unesite elemente deka: ";
    for(int i=0; i<n2; i++){
        int m;
        std::cin >> m;
        dek.push_back(m);
    }

    std::vector<double> rez(n1+n2);
    auto it = UnijaBlokova(niz, niz+n1, dek.begin(), dek.end(), rez.begin());
    int j=0;
    for(auto i=rez.begin(); i!=it; i++){
        rez.at(j) = *i;
        j++;
    }
    rez.resize(j);

    std::cout << "Njihova unija glasi:";
    for(int i=0; i<rez.size(); i++){
        std::cout << " " << rez.at(i);
    }

    return 0;
}
