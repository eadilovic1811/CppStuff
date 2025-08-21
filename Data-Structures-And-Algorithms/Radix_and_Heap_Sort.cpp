#include <iostream>
#include <algorithm>
#include <vector>
#include <exception>

using namespace std;

//OPERATOR << ZA std::vector<Tip>
template<typename Tip>
inline std::ostream& operator << (std::ostream& izlaz, const std::vector<Tip>& v) {
    izlaz << "{";
    for (auto it = v.begin(); it != v.end(); ){
        izlaz << *it;
        if(++it != v.end()) std::cout << ", ";
    }
    izlaz << "}" << std::endl;
    return izlaz;
}


// RADIX SORT
void radixSort(std::vector<int> &a) {
    int max = a[0];
    for(int i=0; i<a.size(); i++){
        if(a.at(i) > max) max = a.at(i);
    }

    for(int exp = 1; max / exp > 0; exp *= 10){

        std::vector<std::vector<int>> pomocni1{{}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
        std::vector<std::vector<int>> pomocni2{{}, {}, {}, {}, {}, {}, {}, {}, {}, {}};

        for(int i=0; i<a.size(); i++){
            if(a.at(i) >= 0){
                int cifra = (a.at(i) / exp) % 10;
                pomocni1.at(cifra).push_back(a.at(i));
            }
            else{
                int cifra = ((a.at(i) / exp) * (-1)) % 10;
                pomocni2.at(cifra).push_back(a.at(i));
            }
        }

        int indeks = 0;
        for (int i = 9; i >= 0; i--) {
            for (int j = 0; j < pomocni2.at(i).size(); j++) {
                a[indeks] = pomocni2.at(i).at(j);
                indeks++;
            }
        }
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < pomocni1.at(i).size(); j++) {
                a[indeks] = pomocni1.at(i).at(j);
                indeks++;
            }
        }
    }

}


// POMOCNE FUNKCIJE U GOMILI ZA PRISTUP RODITELJU I DJECI CVORA NA PROSLIJEDJENOM INDEKSU
int roditelj(int indeks){ return (indeks-1)/2; }

int lijevoDijete(int indeks){ return 2*indeks + 1; }

int desnoDijete(int indeks){ return 2*indeks + 2; }

// FUNKCIJA KOJA PROVJERAVA JE LI NEKI ELEMENT LIST U GOMILI
bool jeLiList(int indeks, int velicina){
    return indeks >= velicina/2 && indeks < velicina;
}

// POMOCNE FUNKCIJE ZA POPRAVLJANJE GOMILE
void popraviDolje(std::vector<int> &v, int indeks, int velicina){
    while(!jeLiList(indeks, velicina)){
        int veci = lijevoDijete(indeks);
        if(desnoDijete(indeks) < velicina && v.at(desnoDijete(indeks)) > v.at(veci))
            veci = desnoDijete(indeks);
        if(v.at(indeks) > v.at(veci))
            return;
        std::swap(v.at(indeks), v.at(veci));
        indeks = veci;
    }
}

void popraviGore(std::vector<int> &v, int indeks){
    while(indeks > 0){
        if(v.at(roditelj(indeks)) > v.at(indeks))
            return;
        std::swap(v.at(roditelj(indeks)), v.at(indeks));
        indeks = roditelj(indeks);
    }
}

// GOMILA
void stvoriGomilu(std::vector<int> &v){
    for(int i = v.size()/2 - 1; i >= 0; i--)
        popraviDolje(v, i, v.size());
}

void umetniUGomilu(std::vector<int> &v, int umetnuti, int &velicina){
    velicina++;
    v.push_back(umetnuti);
    popraviGore(v, v.size()-1);
}

int izbaciPrvi(std::vector<int> &v, int &velicina){
    if(velicina == 0)
        throw std::domain_error("Gomila je prazna!");
    int izbaceni = v.at(0);
    std::swap(v.at(0), v.at(velicina-1));
    velicina--;
    if(velicina > 0)
        popraviDolje(v, 0, velicina);
    return izbaceni;
}

// HEAP SORT
void gomilaSort(std::vector<int> &v){
    stvoriGomilu(v);
    int vel = v.size();

    for (int i = v.size() - 1; i > 0; i--) {
        std::swap(v[0], v[i]);
        popraviDolje(v, 0, i);
    }
}


int main(){

    std::vector<int> v1{4, 3, -65, 6, 2, -1, 34, 4, -7, 65, 45, -23432, -3, -54, 3240};
    std::vector<int> v2 = v1;
    radixSort(v1);
    std::cout << "Sortiran vektor (radix sort): " << std::endl << v1;
    gomilaSort(v2);
    std::cout << "Sortiran vektor (gomila sort): " << std::endl << v2;

}