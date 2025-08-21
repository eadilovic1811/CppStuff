//TP 2023/2024: Zadaća 2, Zadatak 5
#include <iostream>
#include <cmath>
#include <new>
#include <stdexcept>
#include <vector>
#include <deque>

template <typename Kolekcija>
int brojElemenata(Kolekcija& niz){
    int velicina = 0;
    for(auto i=std::begin(niz); i!=std::end(niz); i++)
        velicina++;
    return velicina;
}

template <typename KonTip1, typename KonTip2>
auto KreirajTablicuMnozenja(KonTip1 niz1, KonTip2 niz2) -> decltype(*std::begin(niz1) * (*std::begin(niz2)))**{
    if(brojElemenata(niz1) != brojElemenata(niz2)){
        throw std::range_error("Kontejneri nisu iste duzine");
    }

    int velicina = brojElemenata(niz1);

    auto pok1 = std::begin(niz1);
    auto pok2 = std::begin(niz2);
    decltype(*pok1 * (*pok2))** matrica = nullptr;

    try{
        matrica = new decltype(*pok1 * (*pok2))*[velicina];
        matrica[0] = new decltype(*pok1 * (*pok2))[velicina*(velicina+1)/2];
        for(int i=1; i<velicina; i++){
            matrica[i] = matrica[i-1]+i;
        }
    }
    catch(...){
        delete[] matrica;
        throw std::range_error("Nema dovoljno memorije");
    }

    auto temp1 = matrica;
    auto pok2_temp = pok2;
    for(int i=0; i<velicina; i++){
        auto temp2 = *temp1;
        pok2 = pok2_temp;
        for(int j=0; j<=i; j++){
            if(  (*(pok1) * (*(pok2)))  !=  (*(pok2) * (*(pok1)))  ){
                auto pok = matrica;
                for(int i=0; i<velicina; i++){
                    delete[] *pok;
                    pok++;
                }
                delete[] matrica;
                throw std::logic_error("Nije ispunjena pretpostavka o komutativnosti");
            }
            *temp2 = *(pok1) * (*(pok2)); 
            pok2++;
            temp2++;
        }
        pok1++;
        temp1++;
    }

    return matrica;
}

int main ()
{
    int n;
    std::cout << "Duzina sekvenci: \n";
    std::cin >> n;
    std::vector<double> vec;
    std::deque<double> dek;

    std::cout << "Elementi prve sekvence: \n";
    for(int i=0; i<n; i++){
        double m;
        std::cin >> m;
        vec.push_back(m);
    }
    std::cout << "Elementi druge sekvence: \n";
    for(int i=0; i<n; i++){
        double m;
        std::cin >> m;
        dek.push_back(m);
    }


    double** rezultat = nullptr;
    try{
        rezultat = KreirajTablicuMnozenja(vec, dek);

        std::cout << "Tablica mnozenja: " << std::endl;

        auto pok1 = rezultat;
        for(int i=0; i<n; i++){
            auto pok2 = *pok1;
            for(int j=0; j<=i; j++){
                std::cout << *pok2 << " "; 
                pok2++;
            }
            std::cout << std::endl;
            pok1++;
        }

        pok1 = rezultat;
        for(int i=0; i<n; i++){
            delete[] *pok1;
            pok1++;
        }
        delete[] rezultat;

        rezultat = nullptr;
    }
    catch(std::range_error e){
        std::cout << e.what();
    }
    catch(std::logic_error e){
        std::cout << e.what();
    }
    catch(...){
        std::cout << "Neka greska!";
    }

    if(rezultat != nullptr){
        auto pok = rezultat;
        pok = rezultat;
        for(int i=0; i<n; i++){
            if(pok != nullptr)
                delete[] *pok;
            pok++;
        }
        delete[] rezultat;
    }

	return 0;
}
