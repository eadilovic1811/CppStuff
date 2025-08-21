//TP 2023/2024: Zadaća 3, Zadatak 4
#include <iostream>
#include <list>
#include <vector>
#include <stdexcept>

std::vector<int> Razbrajanje(int N, int M){
    if(N<=0 || M<=0)
        throw std::domain_error("Broj blokova i korak razbrajanja su pozitivni cijeli brojevi");

    std::list<int> lista;
    for(int i=1; i<=N; i++){
        lista.push_back(i);
    }
    
    std::vector<int> vec;
    auto it = lista.begin();
    while(lista.size() > 0){
        vec.push_back(*it);
        it = lista.erase(it);
        for(int i=0; i<M-1; i++){
            if(it == lista.end())
                it = lista.begin();
            it++;
            if(it == lista.end())
                it = lista.begin();
        }
    }
    return vec;
}

int OdabirKoraka(int N, int K){
    if(N<=0 || K<=0 || K>N){
        throw std::domain_error("Broj blokova i redni broj bloka su pozitivni cijeli brojevi i redni broj bloka ne moze biti veci od broja blokova");
    }

    for(int i=0; i<N*N; i++){
        auto vec = Razbrajanje(N, i+1);
        if(vec.at(N-1) == K)
            return i+1;
    }

    return 0;
}

int main ()
{
    std::cout << "Unesite broj distrikta u gradu: ";
    int N;
    std::cin >> N;
    std::cout << "Unesite redni broj distrikta u kojem se nalazi restoran: ";
    int K;
    std::cin >> K;
    int korak;
    try{
        korak = OdabirKoraka(N, K);
    }
    catch(std::domain_error e){
        std::cout << e.what();
        return 0;
    }
    std::cout << "Trazeni korak: " << korak;

    return 0;
}
