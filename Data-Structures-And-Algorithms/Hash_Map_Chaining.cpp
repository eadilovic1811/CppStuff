#include<iostream>
#include<iomanip>
#include<algorithm>
#include<stdexcept>
#include<string>
#include<vector>
#include<cmath>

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

//OPERATOR << ZA std::pair<Tip1, Tip2>
template<typename Tip1, typename Tip2>
inline std::ostream& operator << (std::ostream& izlaz, const std::pair<Tip1, Tip2>& Par) {
    izlaz << "(" << Par.first << ", " << Par.second << ")";
    return izlaz;
}

template <typename Tip> class Lista;
template <typename Tip> class ListaIterator;

template <typename Tip> class Red;
template <typename Tip> class Stek;

template <typename Tip1, typename Tip2> class Mapa;
template <typename Tip1, typename Tip2> class HashMapaLan;

//APSTRAKTNA GENERICKA KLASA LISTA
template<typename Tip> class Lista {
    public: 
        Lista() = default;
        virtual ~Lista() = default;

        virtual int brojElemenata() const = 0;
        virtual Tip trenutni() const = 0;
        virtual Tip& trenutni() = 0;
        virtual bool prethodni() = 0;
        virtual bool sljedeci() = 0;
        virtual void pocetak() = 0;
        virtual void kraj() = 0;
        virtual void obrisi() = 0;
        virtual void dodajIspred(const Tip& el) = 0;
        virtual void dodajIza(const Tip& el) = 0;
        virtual void ispisi() const = 0;
        virtual Tip operator[](int indeks) const = 0;
        virtual Tip& operator[](int indeks) = 0;
        virtual ListaIterator<Tip> begin() const = 0;
        virtual ListaIterator<Tip> end() const = 0;
};
//APSTRAKTNA GENERICKA KLASA MAPA
template<typename Tip1, typename Tip2> class Mapa{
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

//DVOSTRUKA LISTA
template<typename Tip>
    class DvostrukaLista : public Lista<Tip>{
            struct ListaCvor{
                Tip element;
                ListaCvor* prethodni;
                ListaCvor* sljedeci;
            };

            int br_elemenata;
            ListaCvor* prvi;
            ListaCvor* zadnji;
            ListaCvor* tekuci;

            friend class ListaIterator<Tip>;

            void prazna_lista() const{
                if(this->br_elemenata == 0) throw std::domain_error("Lista je prazna");
            }

        public:
            DvostrukaLista() : prvi(nullptr), tekuci(nullptr), zadnji(nullptr), br_elemenata(0) {}

            ~DvostrukaLista() override;

            DvostrukaLista(const DvostrukaLista &l);
            DvostrukaLista &operator =(const DvostrukaLista &l);

            int brojElemenata() const override {return br_elemenata; }
            Tip trenutni() const override {
                prazna_lista();
                return tekuci->element;
            }
            Tip &trenutni() override {
                prazna_lista();
                return tekuci->element;
            }
            bool prethodni() override{
                if(tekuci == prvi || br_elemenata == 0) return false;         
                tekuci = tekuci->prethodni; return true;
            }
            bool sljedeci() override{
                if(tekuci == zadnji || br_elemenata == 0) return false;
                tekuci = tekuci->sljedeci; return true;
            }
            void pocetak() override{ 
                tekuci = prvi;
            }
            void kraj() override{
                tekuci = zadnji;
            }

            void obrisi() override;
            void dodajIspred(const Tip &el) override;
            void dodajIza(const Tip &el) override;

            Tip operator [] (int indeks) const override;
            Tip &operator [] (int indeks) override;

            void ispisi() const override{
                std::cout << *this;
            } 

            ListaIterator<Tip> begin() const override { return ListaIterator<Tip>(prvi); }
            ListaIterator<Tip> end() const override { return ListaIterator<Tip>(nullptr); }

            template<typename T1, typename T2>
            friend class HashMapaLan;

            template<typename T>
            friend std::ostream& operator<<(std::ostream& os, const DvostrukaLista<T>& lista);

};

//OPERATOR << ZA DVOSTRUKU LISTU
template <typename Tip>
std::ostream& operator<<(std::ostream& os, const DvostrukaLista<Tip>& lista) {
    auto temp = lista.prvi;
    while(temp != lista.zadnji){
        std::cout << temp->element << ", ";
        temp = temp->sljedeci;
    }
    std::cout << temp->element;
    return os;
}

//ITERATOR ZA DVOSTRUKU LISTU
template<typename Tip>
    class ListaIterator {
        typename DvostrukaLista<Tip>::ListaCvor* trenutni;

        public:
            ListaIterator(typename DvostrukaLista<Tip>::ListaCvor* cvor) : trenutni(cvor) {}

            Tip& operator*() {
                if (!trenutni) throw std::domain_error("Iterator na kraj liste");
                return trenutni->element;
            }

            Tip operator*() const {
                if (!trenutni) throw std::domain_error("Iterator na kraj liste");
                return trenutni->element;
            }

            ListaIterator &operator ++ () { //Prefiksni
                if (!trenutni) throw std::domain_error("Iterator na kraj liste");
                trenutni = trenutni->sljedeci;
                return *this;
            }

            ListaIterator operator ++ (int) { //Postfiksni
                if (!trenutni) throw std::domain_error("Iterator na kraj liste");
                ListaIterator<Tip> temp = *this;
                trenutni = trenutni->sljedeci;
                return temp;
            }

            ListaIterator &operator -- () { //Prefiksni
                if (trenutni == DvostrukaLista<Tip>::prvi) 
                    throw std::domain_error("Iterator na pocetak liste");
                trenutni = trenutni->prethodni;
                return *this;
            }

            ListaIterator operator -- (int) { //Postfiksni
                if (trenutni == DvostrukaLista<Tip>::prvi) 
                    throw std::domain_error("Iterator na pocetak liste");                
                ListaIterator<Tip> temp = *this;
                trenutni = trenutni->prethodni;
                return temp;
            }

            bool operator != (const ListaIterator& it) const {
                return trenutni != it.trenutni;
            }

            bool operator == (const ListaIterator& it) const {
                return trenutni != it.trenutni;
            }
};

//IMPLEMENTACIJA KONSTRUKTORA, OPERATORA I METODA ZA DVOSTRUKU LISTU
template<typename Tip>
    DvostrukaLista<Tip>::~DvostrukaLista(){
        pocetak();
        while(br_elemenata){
            obrisi();
        }
    }

template<typename Tip>
DvostrukaLista<Tip>::DvostrukaLista(const DvostrukaLista &l) 
: prvi(nullptr), zadnji(nullptr), tekuci(nullptr), br_elemenata(0) {
    ListaCvor* temp = l.prvi;
    ListaCvor* prethodni = nullptr;
    while (temp != nullptr) {
        ListaCvor* novi = new ListaCvor{temp->element, nullptr, nullptr};
        if(!prvi) prvi = novi;
        else prethodni->sljedeci = novi;
        if(prethodni) novi->prethodni = prethodni;
        prethodni = novi;
        if(temp == l.tekuci) tekuci = novi;
        temp = temp->sljedeci;
    }
    zadnji = prethodni;
    br_elemenata = l.br_elemenata;
}

template<typename Tip>
DvostrukaLista<Tip> &DvostrukaLista<Tip>::operator = (const DvostrukaLista &l) {
    if (this != &l){
        while (prvi != nullptr) {
            ListaCvor* temp = prvi;
            prvi = prvi->sljedeci;
            delete temp;
        }

        prvi = nullptr;
        zadnji = nullptr;
        tekuci = nullptr;
        br_elemenata = 0;
        
        ListaCvor* temp = l.prvi;
        ListaCvor* prethodni = nullptr;
        while (temp != nullptr) {
            ListaCvor* novi = new ListaCvor{temp->element, prethodni, nullptr};
            if (!prvi) prvi = novi;
            if (prethodni){ 
                prethodni->sljedeci = novi;
                novi->prethodni = prethodni;
            }
            prethodni = novi;
            if (temp == l.tekuci) tekuci = novi;
            temp = temp->sljedeci;
        }
        zadnji = prethodni;
        br_elemenata = l.br_elemenata;
    }

    return *this;
}

template<typename Tip>
    void DvostrukaLista<Tip>::obrisi(){
        if(br_elemenata == 0) return;
        if(br_elemenata == 1){ 
            delete prvi;
            prvi = nullptr; tekuci = nullptr; zadnji = nullptr;
        }
        else if(tekuci == prvi){
            tekuci = tekuci->sljedeci;
            delete prvi;
            prvi = tekuci;
            tekuci->prethodni = nullptr;
        }
        else if(tekuci == zadnji){
            zadnji = zadnji->prethodni; 
            delete tekuci; 
            tekuci = zadnji;
            tekuci->sljedeci = nullptr;
        }
        else{
            ListaCvor* temp1 = tekuci->prethodni;
            ListaCvor* temp2 = tekuci->sljedeci;
            tekuci->prethodni = nullptr;
            tekuci->sljedeci = nullptr;
            delete tekuci;
            tekuci = temp2;
            tekuci->prethodni = temp1;
            temp1->sljedeci = tekuci;
        }
        br_elemenata--;
}

template<typename Tip>
    void DvostrukaLista<Tip>::dodajIspred(const Tip &el){
        ListaCvor* a = new ListaCvor{el, nullptr, nullptr};
        if(br_elemenata == 0){
            prvi = a; zadnji = a; tekuci = a;
        }
        else if(tekuci == prvi){
            a->sljedeci = prvi; prvi = a;
            tekuci->prethodni = a;
        }
        else{
            ListaCvor* temp = tekuci->prethodni;
            temp->sljedeci = a;
            tekuci->prethodni = a;
            a->sljedeci = tekuci;
            a->prethodni = temp;
        }
        br_elemenata++;
}

template<typename Tip>
    void DvostrukaLista<Tip>::dodajIza(const Tip &el){
        ListaCvor* a = new ListaCvor{el, nullptr, nullptr};
        if(br_elemenata == 0){
            prvi = a; zadnji = a; tekuci = a;
        }
        else if(tekuci == zadnji){
            a->prethodni = zadnji;
            zadnji = a;
            tekuci->sljedeci = a;
        }
        else{
            ListaCvor* temp1 = tekuci->sljedeci;
            tekuci->sljedeci = a;
            a->prethodni = tekuci;
            temp1->prethodni = a;
            a->sljedeci = temp1;
        }
        br_elemenata++;
}

template<typename Tip>
    Tip DvostrukaLista<Tip>::operator[](int indeks) const {
        prazna_lista();
        if(indeks >= br_elemenata) throw std::domain_error("Prekoracenje dozvoljenog opsega");
        ListaCvor* a = prvi;
        for(int i=0; i<indeks; i++) a = a->sljedeci;
        return a->element;
}

template<typename Tip>
    Tip &DvostrukaLista<Tip>::operator[](int indeks){
        prazna_lista();
        if(indeks >= br_elemenata) throw std::domain_error("Prekoracenje dozvoljenog opsega");
        ListaCvor* a = prvi;
        for(int i=0; i<indeks; i++) a = a->sljedeci;
        return a->element;
}

//MAPA IZVEDENA POMOCU HASHIRANJA
template<typename Tip1, typename Tip2>
class HashMapaLan : public Mapa<Tip1, Tip2>{
    using Par = std::pair<Tip1, Tip2>;

    static const int kapacitet = 10000;
    int br_elemenata;
    DvostrukaLista<Par> **niz;

    unsigned int (*hash_funkcija)(Tip1 ulaz, unsigned int max);

    void Dealociraj(){
        for (int i = 0; i < kapacitet; i++) {
            if(niz[i])
                delete niz[i];
        }
        delete[] niz;
    }


    public:
        HashMapaLan() : br_elemenata(0), niz(new DvostrukaLista<Par>* [kapacitet]{}) {} 
        
        ~HashMapaLan() override { Dealociraj(); }

        HashMapaLan(const HashMapaLan &m);
        HashMapaLan operator =(const HashMapaLan &m);

        int brojElemenata() const override {return br_elemenata; }

        void obrisi() override{
            Dealociraj();
            br_elemenata = 0;
            niz = new DvostrukaLista<Par>* [kapacitet]{};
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
        friend std::ostream& operator<<(std::ostream& os, const HashMapaLan<T1, T2>& mapa);

};

//OPERATOR << ZA HASH-MAPU
template <typename Tip1, typename Tip2>
std::ostream& operator<<(std::ostream& os, const HashMapaLan<Tip1, Tip2>& mapa) {
    for (int i = 0; i < mapa.kapacitet; i++) {
        if(mapa.niz[i])
            os << *(mapa.niz[i]) << std::endl;
    }
    return os;
}

//IMPLEMENTACIJA KONSTRUKTORA, OPERATORA I METODA ZA HASH-MAPU
template<typename Tip1, typename Tip2>
HashMapaLan<Tip1, Tip2>::HashMapaLan(const HashMapaLan &m) {
    br_elemenata = m.br_elemenata;
    hash_funkcija = m.hash_funkcija;
    niz = new DvostrukaLista<Par>* [kapacitet]{};
    try {
        for (int i = 0; i < kapacitet; i++)
            if(m.niz[i])
                niz[i] = new DvostrukaLista<Par>(*m.niz[i]);
    } catch (...) {
        Dealociraj();
        throw;
    }
}

template<typename Tip1, typename Tip2>
HashMapaLan<Tip1, Tip2> HashMapaLan<Tip1, Tip2>::operator = (const HashMapaLan &m){
    if(&m != this){
        Dealociraj();
        br_elemenata = m.br_elemenata;
        hash_funkcija = m.hash_funkcija;
        niz = new DvostrukaLista<Par>* [kapacitet]{};
        try {
            for (int i = 0; i < kapacitet; i++)
                if(m.niz[i])
                    niz[i] = new DvostrukaLista<Par>(*m.niz[i]);
        } catch (...) {
            Dealociraj();
            throw;
        }
    }
    return *this;
}

template<typename Tip1, typename Tip2>
void HashMapaLan<Tip1, Tip2>::dodaj(Tip1 kljuc, Tip2 vrijednost){

    unsigned int indeks = hash_funkcija(kljuc, kapacitet);

    if(!niz[indeks]){ 
        niz[indeks] = new DvostrukaLista<Par>();
        std::pair<Tip1, Tip2> novi;
        novi.first = kljuc; novi.second = vrijednost;
        niz[indeks]->dodajIza(novi);
        br_elemenata++;
        return;
    }

    niz[indeks]->pocetak();

    while(niz[indeks]->tekuci != niz[indeks]->zadnji && kljuc >= niz[indeks]->tekuci->element.first){
        if(niz[indeks]->tekuci->element.first == kljuc)
            return;
            //throw std::domain_error("Vec postoji element sa zadanim kljucem!");
        niz[indeks]->sljedeci();
    }

    if(niz[indeks]->tekuci->element.first == kljuc)
        return;
        //throw std::domain_error("Vec postoji element sa zadanim kljucem!");

    if(niz[indeks]->tekuci == niz[indeks]->zadnji && kljuc > niz[indeks]->zadnji->element.first){
        niz[indeks]->dodajIza({kljuc, vrijednost});
        br_elemenata++;
        return;
    }

    niz[indeks]->dodajIspred({kljuc, vrijednost});
    br_elemenata++;

}

template<typename Tip1, typename Tip2>
void HashMapaLan<Tip1, Tip2>::obrisi(const Tip1 &kljuc){
    unsigned int indeks = hash_funkcija(kljuc, kapacitet);

    if(!niz[indeks]) return;

    if(niz[indeks]->brojElemenata() == 0) return;

    if(niz[indeks]->zadnji->element.first == kljuc){
        niz[indeks]->kraj();
        niz[indeks]->obrisi();
        br_elemenata--;
        return;
    }

    niz[indeks]->pocetak();

    while(niz[indeks]->tekuci != niz[indeks]->zadnji){
        if(niz[indeks]->tekuci->element.first == kljuc){
            niz[indeks]->obrisi();
            br_elemenata--;
            return;
        }
        niz[indeks]->sljedeci();
    }
    
    
}

template<typename Tip1, typename Tip2>
Tip2 HashMapaLan<Tip1, Tip2>::operator [](Tip1 kljuc) const{

    unsigned int indeks = hash_funkcija(kljuc, kapacitet);

    if(!niz[indeks]) return Tip2();
    if(niz[indeks]->brojElemenata() == 0) return Tip2();

    if(niz[indeks]->zadnji->element.first == kljuc){
        niz[indeks]->kraj();
        return niz[indeks]->tekuci->element.second;
    }

    niz[indeks]->pocetak();

    while(niz[indeks]->tekuci != niz[indeks]->zadnji){
        if(niz[indeks]->tekuci->element.first == kljuc){
            return niz[indeks]->tekuci->element.second;
        }
        niz[indeks]->sljedeci();
    }

    return Tip2();

}

template<typename Tip1, typename Tip2>
Tip2& HashMapaLan<Tip1, Tip2>::operator [](Tip1 kljuc){
    unsigned int indeks = hash_funkcija(kljuc, kapacitet);

    if(!niz[indeks]){ 
        niz[indeks] = new DvostrukaLista<Par>();
        std::pair<Tip1, Tip2> novi;
        novi.first = kljuc; novi.second = Tip2();
        niz[indeks]->dodajIza(novi);        
        br_elemenata++;
        return niz[indeks]->tekuci->element.second;
    }

    if(niz[indeks]->brojElemenata() == 0){ 
        std::pair<Tip1, Tip2> novi;
        novi.first = kljuc; novi.second = Tip2();
        niz[indeks]->dodajIza(novi);        
        br_elemenata++;
        return niz[indeks]->tekuci->element.second;
    }

    niz[indeks]->pocetak();

    while(niz[indeks]->tekuci != niz[indeks]->zadnji){
        if(niz[indeks]->tekuci->element.first == kljuc){
            return niz[indeks]->tekuci->element.second;
        }
        niz[indeks]->sljedeci();
    }

    dodaj(kljuc, Tip2());

    niz[indeks]->pocetak();

    while(niz[indeks]->tekuci->element.first != kljuc){
        niz[indeks]->sljedeci();
    }

    return niz[indeks]->tekuci->element.second;

}

//FUNKCIJA ZA HASHIRANJE
unsigned int hashiranje(int a, unsigned int max) {
    return a % max;
}

int main(){
    HashMapaLan<int, int> mapa;

    mapa.definisiHashFunkciju(hashiranje);

    int vel;
    std::cout << "Unesite velicinu mape: " << std::endl;
    std::cin >> vel;

    std::srand(static_cast<unsigned>(std::time(0)));
    const int min = 1, max = 1000000;
    std::vector<int> uzorci;
    for(int i = 0; i < vel; i++) {
        int random = std::rand() % (max - min + 1) + min;
        uzorci.push_back(random);
    }

    clock_t vrijeme1, vrijeme2;
    int ukvrijeme = 0;
    vrijeme1 = clock();

    for(auto el : uzorci)
        mapa[el] = el;

    vrijeme2 = clock();
    ukvrijeme = (vrijeme2 - vrijeme1) / (CLOCKS_PER_SEC / 1000);
    std::cout << "Vrijeme umetanja " << mapa.brojElemenata() 
              << " elemenata u hash-mapu: " << ukvrijeme << " ms." << std::endl;

    int s = 0;
    vrijeme1 = clock();

    for(auto el : uzorci)
        s += mapa[el];    

    vrijeme2 = clock();
    ukvrijeme = (vrijeme2 - vrijeme1) / (CLOCKS_PER_SEC / 1000);
    std::cout << "Vrijeme pristupa svim elementima hash-mape sa " << mapa.brojElemenata() 
              << " elemenata: " << ukvrijeme << " ms." << std::endl;


    return 0;
}