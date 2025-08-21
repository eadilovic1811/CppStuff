#include<iostream>
#include<stdexcept>
#include<cmath>
#include<utility>
#include<string>
#include<vector>

using namespace std;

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

//MAPA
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

//OPERATOR << ZA MAPU
template <typename Tip1, typename Tip2>
std::ostream& operator<<(std::ostream& os, const NizMapa<Tip1, Tip2>& mapa) {
    for (int i = 0; i < mapa.br_elemenata; i++) {
        os << "{" << mapa.niz[i]->first << ", " << mapa.niz[i]->second << "}" << std::endl;
    }
    return os;
}

//IMPLEMENTACIJA METODA MAPE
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

//FUNKCIJE ZA PROVJERU
void test1(NizMapa<std::string, int> &mapa1){
    if(mapa1.brojElemenata() > 0)
        mapa1.obrisi();
    mapa1.dodaj("String1", 1);
    mapa1.dodaj("String2", 2);
    mapa1.dodaj("String3", 3);
    mapa1.dodaj("String4", 4);
    mapa1.dodaj("String5", 5);
}

NizMapa<std::string, double> test2(){
    NizMapa<std::string, double> konstante;
    konstante["pi"] = 3.14;
    konstante["g"] = 9.81;
    konstante["sin(2*pi/3)"] = 0.866;
    return konstante;
}

//funkcija test3() od vektora stringova pravi mapu čiji su ključevi stringovi, a
//vrijednosti vektori cijelih brojeva koji predstavljaju redne brojeve u abecedi svakog od slova u posmatranom ključu
NizMapa<std::string, std::vector<int>> test3(std::vector<std::string> v){
    NizMapa<std::string, std::vector<int>> izlaz;
    for(auto it1 = v.begin(); it1 != v.end(); it1++){
        std::vector<int> slova;
        for(auto it2 = (*it1).begin(); it2 != (*it1).end(); it2++){
            if(*it2 >= 'a') slova.push_back((*it2)-'a'+1);
            else slova.push_back((*it2)-'A'+1);
        }
        izlaz[*it1] = slova;
    }
    return izlaz;
}

NizMapa<std::string, NizMapa<std::string, std::string>> test4(){
    NizMapa<std::string, std::string> evropa, azija, amerika;
    evropa["BiH"] = "Sarajevo"; evropa["Srbija"] = "Beograd"; evropa["Hrvatska"] = "Zagreb";
    azija["Kina"] = "Peking"; azija["Japan"] = "Tokijo";
    amerika["USA"] = "Vasington";
    NizMapa<std::string, NizMapa<std::string, std::string>> izlaz;
    izlaz["Evropa"] = evropa;
    izlaz["Azija"] = azija;
    izlaz["Amerika"] = amerika;
    return izlaz;
}

NizMapa<char, int> test5(std::string s){
    NizMapa<char, int> izlaz;
    for(auto it = s.begin(); it != s.end(); it++){
        izlaz[*it] = static_cast<int>(*it);
    }
    return izlaz;
}


int main(){

    NizMapa<std::string, int> proba;
    test1(proba);
    std::cout << "TEST1: " << std::endl << proba << std::endl;

    NizMapa<std::string, double> konstante = test2();
    std::cout << "TEST2: " << std::endl << konstante << std::endl;

    NizMapa<std::string, std::vector<int>> slova;
    slova = test3({"abc", "defgh", "IJKLMNO"});
    std::cout << "TEST3: " << std::endl << slova << std::endl;

    NizMapa<std::string, NizMapa<std::string, std::string>> drzave = test4();
    std::cout << "TEST4: " << std::endl;
    drzave.ispisi();
    std::cout << std::endl;

    NizMapa<char, int> ascii = test5("ABCabc.");
    std::cout << "TEST5: " << std::endl << ascii;

    return 0;

}