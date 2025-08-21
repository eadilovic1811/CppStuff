#include <iostream>
#include <iomanip>
#include <algorithm>
#include <functional>
#include <cmath>
#include <stdexcept>
#include <vector>

using namespace std;

const int SKALIRANJE = 10;

//OPERATOR << ZA std::vector<Tip>
template<typename Tip>
inline std::ostream& operator << (std::ostream& izlaz, const std::vector<Tip>& v) {
    izlaz << "{";
    for (auto it = v.begin(); it != v.end(); ){
        izlaz << *it;
        if(++it != v.end()) std::cout << ", ";
    }
    izlaz << "}";
    return izlaz;
}

//OPERATOR << ZA std::pair<Tip1, Tip2>
template<typename Tip1, typename Tip2>
inline std::ostream& operator << (std::ostream& izlaz, const std::pair<Tip1, Tip2>& par) {
    izlaz << "(" << par.first << ", " << par.second << ")";
    return izlaz;
}

//APSTRAKTNA GENERICKA KLASA MAPA
template<typename Tip1, typename Tip2>
class Mapa{
    public:
        Mapa(){};
        virtual ~Mapa(){}

        virtual int brojElemenata() const = 0;
        virtual void obrisi() = 0;
        virtual void obrisi(const Tip1 &kljuc) = 0;

        virtual Tip2 operator[] (Tip1 kljuc) const = 0;
        virtual Tip2 &operator[] (Tip1 kljuc) = 0;

        virtual void dodaj(Tip1 kljuc, Tip2 vrijednost) = 0;

        virtual void ispisi() const = 0;

};

//MAPA IZVEDENA POMOCU HASHIRANJA
template<typename Tip1, typename Tip2>
class HashMapa : public Mapa<Tip1, Tip2>{

    struct El{
        Tip1 kljuc;
        Tip2 vrijednost;
        bool zauzet;
    };

    int kapacitet;
    int br_elemenata;
    El **niz;

    unsigned int (*hash_funkcija)(Tip1 ulaz, unsigned int max);

    void Dealociraj(){
        for (int i = 0; i < kapacitet; i++) {
            if(niz[i])
                delete niz[i];
        }
        delete[] niz;
    }

    void prosiri(){
        unsigned int stari_kapacitet = kapacitet;
        kapacitet *= SKALIRANJE;
        El** novi = new El* [kapacitet]{};
        try{
            for(int i = 0; i < stari_kapacitet; i++){
                if(niz[i] && niz[i]->zauzet){
                    unsigned int novi_indeks = hash_funkcija(niz[i]->kljuc, kapacitet);

                    while(novi[novi_indeks]){
                        novi_indeks = (novi_indeks + 1) % kapacitet;
                    }

                    novi[novi_indeks] = new El(*niz[i]);
                }
            }
        }catch (...){
            for(int i=0; i<kapacitet; i++) 
                if(novi[i]) delete novi[i];
            delete[] novi;
            throw;
        }

        El** stari = niz;
        niz = novi;

        for(int i=0; i<stari_kapacitet; i++)
            delete stari[i];
        delete[] stari;

    }


    public:
        HashMapa() : kapacitet(100), br_elemenata(0), niz(new El* [kapacitet]{}) {} 
        
        ~HashMapa() override { Dealociraj(); }

        HashMapa(const HashMapa &m);
        HashMapa operator =(const HashMapa &m);

        int brojElemenata() const override {return br_elemenata; }

        void obrisi() override{
            Dealociraj();
            br_elemenata = 0; kapacitet = 100;
            niz = new El* [kapacitet]{};
        }

        void obrisi(const Tip1 &kljuc) override;

        Tip2 operator[] (Tip1 kljuc) const override;
        Tip2 &operator[] (Tip1 kljuc) override;

        void dodaj(Tip1 kljuc, Tip2 vrijednost) override;

        void ispisi() const override{
            std::cout << *this;
        }

        void definisiHashFunkciju(unsigned int(*nova_hash)(Tip1 ulaz, unsigned int max)) {
            hash_funkcija = nova_hash;
        }

        template<typename T1, typename T2>
        friend std::ostream& operator<<(std::ostream& os, const HashMapa<T1, T2>& mapa);

};

//OPERATOR << ZA HASH-MAPU
template <typename Tip1, typename Tip2>
std::ostream& operator<<(std::ostream& os, const HashMapa<Tip1, Tip2>& mapa) {
    for (int i = 0; i < mapa.kapacitet; i++) {
        if(mapa.niz[i] && mapa.niz[i]->zauzet)
            os << "{" << mapa.niz[i]->kljuc << ", " << mapa.niz[i]->vrijednost << ", " << mapa.niz[i]->zauzet << "}" << std::endl;
    }
    return os;
}

//IMPLEMENTACIJA KONSTRUKTORA, OPERATORA I METODA ZA HASH-MAPU
template<typename Tip1, typename Tip2>
HashMapa<Tip1, Tip2>::HashMapa(const HashMapa &m) {
    br_elemenata = m.br_elemenata;
    kapacitet = m.kapacitet;
    hash_funkcija = m.hash_funkcija;
    niz = new El* [kapacitet]{};
    try {
        for (int i = 0; i < kapacitet; i++){
            if(m.niz[i] && m.niz[i]->zauzet)
                niz[i] = new El({m.niz[i]->kljuc, m.niz[i]->vrijednost, true});
            else if(m.niz[i] && !m.niz[i]->zauzet)
                niz[i] = new El({m.niz[i]->kljuc, m.niz[i]->vrijednost, false});
        }
    } catch (...) {
        Dealociraj();
        throw;
    }
}

template<typename Tip1, typename Tip2>
HashMapa<Tip1, Tip2> HashMapa<Tip1, Tip2>::operator = (const HashMapa &m){
    if(&m != this){
        Dealociraj();
        br_elemenata = m.br_elemenata;
        kapacitet = m.kapacitet;
        hash_funkcija = m.hash_funkcija;
        niz = new El* [kapacitet]{};
        try {
            for (int i = 0; i < kapacitet; i++){
                if(m.niz[i] && m.niz[i]->zauzet)
                    niz[i] = new El({m.niz[i]->kljuc, m.niz[i]->vrijednost, true});
                else if(m.niz[i] && !m.niz[i]->zauzet)
                    niz[i] = new El({m.niz[i]->kljuc, m.niz[i]->vrijednost, false});
            }
        } catch (...) {
            Dealociraj();
            throw;
        }
    }
    return *this;
}

template<typename Tip1, typename Tip2>
void HashMapa<Tip1, Tip2>::obrisi(const Tip1 &kljuc){
    unsigned int indeks = hash_funkcija(kljuc, kapacitet);

    while(niz[indeks] && niz[indeks]->kljuc != kljuc){
        indeks = (indeks + 1) % kapacitet;
    }

    if(!niz[indeks] || !niz[indeks]->zauzet)
        throw std::domain_error("Element nije pronadjen");

    niz[indeks]->zauzet = false;
    br_elemenata--;

}

template<typename Tip1, typename Tip2>
Tip2 HashMapa<Tip1, Tip2>::operator [](Tip1 kljuc) const{
    unsigned int indeks = hash_funkcija(kljuc, kapacitet);

    while(niz[indeks] && niz[indeks]->kljuc != kljuc)
        indeks = (indeks + 1) % kapacitet;

    if(!niz[indeks] || !niz[indeks]->zauzet)
        return Tip2();
        //throw std::domain_error("Element nije pronadjen");

    return niz[indeks]->vrijednost;
}

template<typename Tip1, typename Tip2>
Tip2& HashMapa<Tip1, Tip2>::operator [](Tip1 kljuc){
    if(br_elemenata > kapacitet / 5) prosiri();

    unsigned int indeks = hash_funkcija(kljuc, kapacitet);

    while(niz[indeks] && niz[indeks]->kljuc != kljuc)
        indeks = (indeks + 1) % kapacitet;

    if(!niz[indeks]){
        niz[indeks] = new El({kljuc, Tip2(), true});
        br_elemenata++;
    }
    else if(!niz[indeks]->zauzet){
        niz[indeks]->vrijednost = Tip2();
        niz[indeks]->zauzet = true;
        br_elemenata++;
    }

    return niz[indeks]->vrijednost;

}

template<typename Tip1, typename Tip2>
void HashMapa<Tip1, Tip2>::dodaj(Tip1 kljuc, Tip2 vrijednost){
    if(br_elemenata > kapacitet / 5) prosiri();

    unsigned int indeks = hash_funkcija(kljuc, kapacitet);

    while(niz[indeks])
        indeks = (indeks + 1) % kapacitet;

    niz[indeks] = new El({kljuc, vrijednost, true});
    br_elemenata++;

}


//FUNKCIJE ZA HASHIRANJE
unsigned int hashiranje(int a, unsigned int max) {
    return a % max;
}

unsigned int hash(string ulaz, unsigned int max) {
    unsigned int suma = 0;
    for(int i=0; i<ulaz.length(); i++)
        suma += ulaz[i];
    return suma % max;
}

unsigned int djbhash(string ulaz, unsigned int max) {
    unsigned int suma = 5381; 
    for(int i=0; i<ulaz.length(); i++)
        suma = suma*33 + ulaz[i];
    return suma % max;
}

unsigned int djbhash(char* ulaz, unsigned int max) {
    unsigned int suma = 5381;
    int c = *ulaz;
    while (c == *ulaz++)
        suma = ((suma << 5) + suma) + c;
    return suma % max;
}



//MAPA SA SEKVENCIJALNOM IZVEDBOM
template<typename Tip1, typename Tip2>
class NizMapa : public Mapa<Tip1, Tip2>{
    using Par = std::pair<Tip1, Tip2>;

    int kapacitet;
    int br_elemenata;
    Par **niz;

    void Dealociraj(){
        for (int i = 0; i < br_elemenata; i++) {
            delete niz[i];
        }
        delete[] niz;
    }

    void prosiri(){
        kapacitet *= 2;
        Par** novi = new Par* [kapacitet]{};
        try {
            for (int i = 0; i < br_elemenata; i++)
                novi[i] = new Par(*niz[i]);
        } catch (...) {
            for(int i=0; i<br_elemenata; i++) delete novi[i];
            delete[] novi;
            throw;
        }
        this->Dealociraj();
        niz = novi;
    }


    public:
        NizMapa() : kapacitet(100), br_elemenata(0), niz(new Par* [kapacitet]{}) {} 
        
        ~NizMapa() override { Dealociraj(); }

        NizMapa(const NizMapa &m);
        NizMapa operator =(const NizMapa &m);

        int brojElemenata() const override {return br_elemenata; }

        void obrisi() override{
            for (int i = 0; i < br_elemenata; i++) {
                delete niz[i];
            }
            delete[] niz;
            br_elemenata = 0; kapacitet = 100;
            niz = new Par* [kapacitet]{};
        }

        void obrisi(const Tip1 &kljuc) override;

        Tip2 operator[] (Tip1 kljuc) const override;
        Tip2 &operator[] (Tip1 kljuc) override;

        void dodaj(Tip1 kljuc, Tip2 vrijednost) override;

        void ispisi() const override{
            std::cout << *this;
        }

        template<typename T1, typename T2>
        friend std::ostream& operator<<(std::ostream& os, const NizMapa<T1, T2>& mapa);

};

//OPERATOR << ZA NIZ-MAPU
template <typename Tip1, typename Tip2>
std::ostream& operator<<(std::ostream& os, const NizMapa<Tip1, Tip2>& mapa) {
    for (int i = 0; i < mapa.br_elemenata; i++) {
        os << "{" << mapa.niz[i]->first << ", " << mapa.niz[i]->second << "}" << std::endl;
    }
    return os;
}

//IMPLEMENTACIJA KONSTRUKTORA, OPERATORA I METODA ZA NIZ-MAPU
template<typename Tip1, typename Tip2>
NizMapa<Tip1, Tip2>::NizMapa(const NizMapa &m) {
    br_elemenata = m.br_elemenata;
    kapacitet = m.kapacitet;
    niz = new Par* [kapacitet]{};
    try {
        for (int i = 0; i < br_elemenata; i++)
            niz[i] = new Par(*m.niz[i]);
    } catch (...) {
        Dealociraj();
        throw;
    }
}

template<typename Tip1, typename Tip2>
NizMapa<Tip1, Tip2> NizMapa<Tip1, Tip2>::operator = (const NizMapa &m){
    if(&m != this){
        for(int i=0; i<br_elemenata; i++) delete niz[i];
        delete[] niz;
        br_elemenata = m.br_elemenata;
        kapacitet = m.kapacitet;
        niz = new Par* [kapacitet]{};
        try {
            for (int i = 0; i < br_elemenata; i++)
                niz[i] = new Par(*m.niz[i]);
        } catch (...) {
            Dealociraj();
            throw;
        }
    }
    return *this;
}

template<typename Tip1, typename Tip2>
void NizMapa<Tip1, Tip2>::dodaj(Tip1 kljuc, Tip2 vrijednost){
    for(int i=0; i<br_elemenata; i++){
        if((*niz[i]).first == kljuc)
            throw std::domain_error("Vec postoji element sa zadanim kljucem!");
    }
    if(br_elemenata == kapacitet) prosiri();
    niz[br_elemenata] = new Par(kljuc, vrijednost);
    br_elemenata++;
}

template<typename Tip1, typename Tip2>
void NizMapa<Tip1, Tip2>::obrisi(const Tip1 &kljuc){
    bool pronadjen = false;
    int indeks = 0;
    while(indeks<br_elemenata){
        if((*niz[indeks]).first == kljuc){
            pronadjen = true;
            break;
        }
        indeks++;
    }
    if(!pronadjen) return;
    for(int i=indeks; i<br_elemenata-1; i++){
        std::swap(niz[i], niz[i+1]);
    }
    delete(niz[br_elemenata-1]);
    br_elemenata--;
}

template<typename Tip1, typename Tip2>
Tip2 NizMapa<Tip1, Tip2>::operator [](Tip1 kljuc) const{
    bool pronadjen = false;
    int indeks = 0;
    while(indeks<br_elemenata){
        if((*niz[indeks]).first == kljuc){
            pronadjen = true;
            break;
        }
        indeks++;
    }
    if(!pronadjen) return Tip2();
    return niz[indeks]->second;
}

template<typename Tip1, typename Tip2>
Tip2& NizMapa<Tip1, Tip2>::operator [](Tip1 kljuc){
    bool pronadjen = false;
    int indeks = 0;
    while(indeks<br_elemenata){
        if((*niz[indeks]).first == kljuc){
            pronadjen = true;
            break;
        }
        indeks++;
    }
    if(!pronadjen){
        dodaj(kljuc, Tip2());
    }
    return niz[indeks]->second;
}



//MAPA IZVEDENA POMOĆU BINARNOG STABLA
template<typename Tip1, typename Tip2>
class BinStabloMapa : public Mapa<Tip1, Tip2>{

    struct Cvor{
        Tip1 kljuc;
        Tip2 vrijednost;
        Cvor* lijevi;
        Cvor* desni;
        Cvor* roditelj;

        Cvor(Tip1 k, Tip2 v, Cvor* l = nullptr, Cvor* d = nullptr, Cvor* r = nullptr) :
             kljuc(k), vrijednost(v), lijevi(l), desni(d), roditelj(r) {}
    };

    int br_elemenata;
    Cvor* korjen;

    void Dealociraj(Cvor* c, Cvor* roditelj = nullptr);
    Cvor* KopirajPodstablo(Cvor* original, Cvor* roditelj);
    void ispisPomocna(Cvor* k) const;

    public:
        BinStabloMapa() : br_elemenata(0), korjen(nullptr){}; 
        
        ~BinStabloMapa() override { Dealociraj(korjen); }

        BinStabloMapa(const BinStabloMapa &m);
        BinStabloMapa operator =(const BinStabloMapa &m);

        int brojElemenata() const override {return br_elemenata; }

        void obrisi() override;

        void obrisi(const Tip1 &kljuc) override;

        Tip2 operator[] (Tip1 kljuc) const override;
        Tip2 &operator[] (Tip1 kljuc) override;

        void dodaj(Tip1 kljuc, Tip2 vrijednost) override;

        void ispisi() const override{
            this->ispisPomocna(korjen);
        }

        template<typename T1, typename T2>
        friend std::ostream& operator<<(std::ostream& os, const BinStabloMapa<T1, T2>& mapa);
};

//OPERATOR << ZA BINSTABLO-MAPU
template <typename Tip1, typename Tip2>
std::ostream& operator<<(std::ostream& os, const BinStabloMapa<Tip1, Tip2>& mapa) {
    mapa.ispisPomocna(mapa.korjen);
    return os;
}

//IMPLEMENTACIJA KONSTRUKTORA, OPERATORA I METODA ZA BINSTABLO-MAPU
template<typename Tip1, typename Tip2>
BinStabloMapa<Tip1, Tip2>::BinStabloMapa(const BinStabloMapa &m){
    if (m.korjen) {
        korjen = KopirajPodstablo(m.korjen, nullptr);
        br_elemenata = m.br_elemenata;
    }
}

template<typename Tip1, typename Tip2>
BinStabloMapa<Tip1, Tip2> BinStabloMapa<Tip1, Tip2>::operator = (const BinStabloMapa &m){
    if (this == &m) return *this;

    obrisi();

    if (m.korjen) {
        korjen = KopirajPodstablo(m.korjen, nullptr);
        br_elemenata = m.br_elemenata;
    }

    return *this;
}

template<typename Tip1, typename Tip2>
void BinStabloMapa<Tip1, Tip2>::dodaj(Tip1 k, Tip2 v){
    Cvor* temp1 = korjen;
    Cvor* temp2 = nullptr;

    while(temp1){
        temp2 = temp1;
        if(k < temp1->kljuc){
            temp1 = temp1->lijevi;
        }
        else if(k > temp1->kljuc){
            temp1 = temp1->desni;
        }
        else return;
    }

    if(!temp2){
        korjen = new Cvor(k, v);
        br_elemenata++;
        return;
    }
    
    temp1 = new Cvor(k, v, nullptr, nullptr, temp2);
    if(k < temp2->kljuc) temp2->lijevi = temp1;
    else temp2->desni = temp1;

    br_elemenata++;

    return;
}

template<typename Tip1, typename Tip2>
void BinStabloMapa<Tip1, Tip2>::obrisi(const Tip1 &k){
    Cvor* temp = korjen;
    Cvor* temp2 = nullptr;
    
    while(temp != nullptr && temp->kljuc != k){
        temp2 = temp;
        if(k < temp->kljuc){
            temp = temp->lijevi;
        }
        else if(k > temp->kljuc){
            temp = temp->desni;
        }
    }

    if(!temp) return;

    if(!temp->lijevi && !temp->desni){
        if(!temp2){
            delete korjen;
            korjen = nullptr;
            br_elemenata = 0;
            return;
        }
        else{
            if(temp2->lijevi == temp) temp2->lijevi = nullptr;
            else temp2->desni = nullptr;
        }
        delete temp;
        br_elemenata--;
        return;
    }

    if(temp->lijevi && temp->desni){
        Cvor* temp3 = temp->lijevi;
        while(temp3->desni) temp3 = temp3->desni;

        Cvor* temp4 = temp3->roditelj;

        temp->kljuc = temp3->kljuc;
        temp->vrijednost = temp3->vrijednost;

        if(temp->lijevi == temp3){
            temp->lijevi = temp3->lijevi;
            if(temp3->lijevi)
                temp3->lijevi->roditelj = temp;
        }
        else{
            if(temp3->lijevi){
                temp4->desni = temp3->lijevi;
                temp3->lijevi->roditelj = temp4;
            }
            else temp4->desni = nullptr;
        }
        temp3->roditelj = nullptr;
        delete temp3;
        br_elemenata--;

        return;
    }

    if(temp->lijevi){
        if(!temp2){
            korjen->lijevi->roditelj = nullptr;
            korjen = temp->lijevi;
        }
        else{
            if(temp2->lijevi == temp){
                temp->lijevi->roditelj = temp2;
                temp2->lijevi = temp->lijevi;
            }
            else if(temp2->desni == temp){
                temp->lijevi->roditelj = temp2;
                temp2->desni = temp->lijevi;
            }
        }

        delete temp;
        br_elemenata--;
        return;
    }

    if(temp->desni){
        if(!temp2){
            korjen->desni->roditelj = nullptr;
            korjen = temp->desni;
        }
        else{
            if(temp2->lijevi == temp){
                temp->desni->roditelj = temp2;
                temp2->lijevi = temp->desni;
            }
            else if(temp2->desni == temp){
                temp->desni->roditelj = temp2;
                temp2->desni = temp->desni;
            }
        }

        delete temp;
        br_elemenata--;
        return;
    }

    return;

}

template<typename Tip1, typename Tip2>
void BinStabloMapa<Tip1, Tip2>::obrisi(){
    if(!korjen) return;
    Dealociraj(korjen->lijevi);
    Dealociraj(korjen->desni);
    delete korjen;
    korjen = nullptr;
    br_elemenata = 0;
}

template<typename Tip1, typename Tip2>
Tip2 BinStabloMapa<Tip1, Tip2>::operator[](Tip1 k) const{
    Cvor* temp = korjen;
    
    while(temp != nullptr && temp->kljuc != k){
        if(k < temp->kljuc){
            temp = temp->lijevi;
        }
        else if(k > temp->kljuc){
            temp = temp->desni;
        }
    }

    if(!temp) return Tip2();

    return temp->vrijednost;
}

template<typename Tip1, typename Tip2>
Tip2& BinStabloMapa<Tip1, Tip2>::operator[](Tip1 k){
    Cvor* temp = korjen;
    Cvor* temp2 = nullptr;
    
    while(temp != nullptr && temp->kljuc != k){
        temp2 = temp;
        if(k < temp->kljuc){
            temp = temp->lijevi;
        }
        else if(k > temp->kljuc){
            temp = temp->desni;
        }
    }

    if(!temp){
        if(!temp2){
            korjen = new Cvor(k, Tip2());
            temp = korjen;
        }
        else{
            temp = new Cvor(k, Tip2(), nullptr, nullptr, temp2);
            if(k < temp2->kljuc){
                temp2->lijevi = temp;
            }
            else{
                temp2->desni = temp;
            }
        }
        br_elemenata++;
    }

    return temp->vrijednost;
}

template<typename Tip1, typename Tip2>
void BinStabloMapa<Tip1, Tip2>::Dealociraj(Cvor* cvor, Cvor* roditelj){
    if(!cvor) return;
    Dealociraj(cvor->lijevi); 
    Dealociraj(cvor->desni);

    if(roditelj) {
        if(roditelj->lijevi == cvor) roditelj->lijevi = nullptr;
        else roditelj->desni = nullptr;
    }

    delete cvor;
    br_elemenata--;
}

template<typename Tip1, typename Tip2>
typename BinStabloMapa<Tip1, Tip2>::Cvor* 
BinStabloMapa<Tip1, Tip2>::KopirajPodstablo(Cvor* original, Cvor* roditelj) {
    if (!original) return nullptr;

    Cvor* novi = new Cvor{original->kljuc, original->vrijednost, nullptr, nullptr, roditelj};

    novi->lijevi = KopirajPodstablo(original->lijevi, novi);
    novi->desni = KopirajPodstablo(original->desni, novi);

    return novi;
}


template<typename Tip1, typename Tip2>
void BinStabloMapa<Tip1, Tip2>::ispisPomocna(Cvor* k) const{
    if(!k) return;
    std::cout << "{" << k->kljuc << ", " << k->vrijednost << "}" << std::endl;
    ispisPomocna(k->lijevi);    
    ispisPomocna(k->desni);    
}



int main(){
  
    NizMapa<int, int> mapa1;
    BinStabloMapa<int, int> mapa2;
    HashMapa<int, int> mapa3;

    mapa3.definisiHashFunkciju(hashiranje);

    int vel;
    std::cout << "Unesite velicinu mape: " << std::endl;
    std::cin >> vel;

    std::srand(static_cast<unsigned>(std::time(0)));
    const int min = 1, max = 10000000;
    std::vector<int> uzorci;
    for(int i = 0; i < vel; i++) {
        int random = std::rand() % (max - min + 1) + min;
        uzorci.push_back(random);
    }

    clock_t vrijeme1, vrijeme2;
    int ukvrijeme;
    
    vrijeme1 = clock();

    for(auto el : uzorci)
        mapa1[el] = el;

    vrijeme2 = clock();
    ukvrijeme = (vrijeme2 - vrijeme1) / (CLOCKS_PER_SEC / 1000);
    std::cout << "Vrijeme umetanja " << mapa1.brojElemenata() 
              << " elemenata u niz-mapu: " << ukvrijeme << " ms." << std::endl;
    
    vrijeme1 = clock();

    for(auto el : uzorci)
        mapa2[el] = el;

    vrijeme2 = clock();
    ukvrijeme = (vrijeme2 - vrijeme1) / (CLOCKS_PER_SEC / 1000);
    std::cout << "Vrijeme umetanja " << mapa2.brojElemenata() 
              << " elemenata u binstablo-mapu: " << ukvrijeme << " ms." << std::endl;
    
    vrijeme1 = clock();

    for(auto el : uzorci)
        mapa3[el] = el;

    vrijeme2 = clock();
    ukvrijeme = (vrijeme2 - vrijeme1) / (CLOCKS_PER_SEC / 1000);
    std::cout << "Vrijeme umetanja " << mapa3.brojElemenata() 
              << " elemenata u hash-mapu: " << ukvrijeme << " ms." << std::endl;

    int s = 0;
    vrijeme1 = clock();

    for(auto el : uzorci)
        s += mapa1[el];    

    vrijeme2 = clock();
    ukvrijeme = (vrijeme2 - vrijeme1) / (CLOCKS_PER_SEC / 1000);
    std::cout << "Vrijeme pristupa svim elementima niz-mape sa " << mapa1.brojElemenata() 
              << " elemenata: " << ukvrijeme << " ms." << std::endl;
    
    s = 0;
    vrijeme1 = clock();

    for(auto el : uzorci)
        s += mapa2[el];

    vrijeme2 = clock();
    ukvrijeme = (vrijeme2 - vrijeme1) / (CLOCKS_PER_SEC / 1000);
    std::cout << "Vrijeme pristupa svim elementima binstablo-mape sa " << mapa2.brojElemenata()  
              << " elemenata: " << ukvrijeme << " ms." << std::endl;
    
    s = 0;
    vrijeme1 = clock();

    for(auto el : uzorci)
        s += mapa3[el];

    vrijeme2 = clock();
    ukvrijeme = (vrijeme2 - vrijeme1) / (CLOCKS_PER_SEC / 1000);
    std::cout << "Vrijeme pristupa svim elementima hash-mape sa " << mapa3.brojElemenata()  
              << " elemenata: " << ukvrijeme << " ms." << std::endl;
    

    // ZAKLJUČAK:

    // Već pri veličinama reda 10^3 osjeti se razlika niz-mape u odnosu na bin-stablo mapu i hash-mapu,
    // a sa povećanjem broja elemenata ta razlika postaje puno izraženija, 
    // dok se pri tome još pojavljuje i razlika izmedju bin-stablo mape i hash-mape

    // Za uzorak sa 100000 elemenata dobijamo približno sljedeće rezultate:

    // Umetanje u NIZ-MAPU:                 27500 ms
    // Umetanje u BINSTABLO-MAPU:           50 ms
    // Umetanje u HASH-MAPU:                25 ms
    // Pristup elementima NIZ-MAPE:         14000 ms
    // Pristup elementima BINSTABLO-MAPE:   40 ms
    // Pristup elementima HASH-MAPE:        10 ms

    // Radi dodatnog poređenja bin-stablo mape i hash-mape, 
    // za uzorak sa milion elemenata dobijamo sljedeće rezultate:

    // Umetanje u BINSTABLO-MAPU:           1100 ms
    // Umetanje u HASH-MAPU:                420 ms
    // Pristup elementima BINSTABLO-MAPE:   920 ms
    // Pristup elementima HASH-MAPE:        130 ms

}