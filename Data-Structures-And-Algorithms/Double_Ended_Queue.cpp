#include <iostream>
#include <stdexcept>

using namespace std;

//ITERATOR ZA DVOSTRUKU LISTU
template<typename Tip>
class ListaIterator;

//APSTRAKTNA GENERICKA KLASA LISTA
template<typename Tip>
class Lista {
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

// DVOSTRUKA LISTA
template<typename Tip>
    class DvostrukaLista : public Lista<Tip>{
        struct Cvor{
            Tip element;
            Cvor* prethodni;
            Cvor* sljedeci;
        };

        int br_elemenata;
        Cvor* prvi;
        Cvor* zadnji;
        Cvor* tekuci;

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

            void ispisi() const override; 

            ListaIterator<Tip> begin() const override { return ListaIterator<Tip>(prvi); }
            ListaIterator<Tip> end() const override { return ListaIterator<Tip>(nullptr); }          

};

// Implementacija klase ListaIterator
template<typename Tip>
    class ListaIterator {
        typename DvostrukaLista<Tip>::Cvor* trenutni;

        public:
            ListaIterator(typename DvostrukaLista<Tip>::Cvor* cvor) : trenutni(cvor) {}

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

//METODE IZ DVOSTRUKE LISTE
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
    Cvor* temp = l.prvi;
    Cvor* prethodni = nullptr;
    while (temp != nullptr) {
        Cvor* novi = new Cvor{temp->element, nullptr, nullptr};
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
            Cvor* temp = prvi;
            prvi = prvi->sljedeci;
            delete temp;
        }

        prvi = nullptr;
        zadnji = nullptr;
        tekuci = nullptr;
        br_elemenata = 0;
        
        Cvor* temp = l.prvi;
        Cvor* prethodni = nullptr;
        while (temp != nullptr) {
            Cvor* novi = new Cvor{temp->element, prethodni, nullptr};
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
            Cvor* temp1 = tekuci->prethodni;
            Cvor* temp2 = tekuci->sljedeci;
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
        Cvor* a = new Cvor{el, nullptr, nullptr};
        if(br_elemenata == 0){
            prvi = a; zadnji = a; tekuci = a;
        }
        else if(tekuci == prvi){
            a->sljedeci = prvi; prvi = a;
            tekuci->prethodni = a;
        }
        else{
            Cvor* temp = tekuci->prethodni;
            temp->sljedeci = a;
            tekuci->prethodni = a;
            a->sljedeci = tekuci;
            a->prethodni = temp;
        }
        br_elemenata++;
}

template<typename Tip>
    void DvostrukaLista<Tip>::dodajIza(const Tip &el){
        Cvor* a = new Cvor{el, nullptr, nullptr};
        if(br_elemenata == 0){
            prvi = a; zadnji = a; tekuci = a;
        }
        else if(tekuci == zadnji){
            a->prethodni = zadnji;
            zadnji = a;
            tekuci->sljedeci = a;
        }
        else{
            Cvor* temp1 = tekuci->sljedeci;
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
        Cvor* a = prvi;
        for(int i=0; i<indeks; i++) a = a->sljedeci;
        return a->element;
}

template<typename Tip>
    Tip &DvostrukaLista<Tip>::operator[](int indeks){
        prazna_lista();
        if(indeks >= br_elemenata) throw std::domain_error("Prekoracenje dozvoljenog opsega");
        Cvor* a = prvi;
        for(int i=0; i<indeks; i++) a = a->sljedeci;
        return a->element;
}

template<typename Tip>
    void DvostrukaLista<Tip>::ispisi() const {
        prazna_lista();
        Cvor* a = prvi;
        for(auto it = begin(); it != end(); ){
            std::cout << *it;
            if(++it != end()) std::cout << ", ";
        }
        std::cout << std::endl;
}

//DVOSTRANI RED
template<typename Tip>
class DvostraniRed{

    friend class DvostrukaLista<Tip>;

    DvostrukaLista<Tip> lista;

    void Prazan() const {
        if(this->lista.brojElemenata() == 0) throw std::domain_error("Prazan red");
    }

    public:
        DvostraniRed() : lista(){}

        int brojElemenata() const { return lista.brojElemenata(); }

        void brisi() { 
            lista.pocetak();
            while(brojElemenata() > 0) lista.obrisi();
        }

        void staviNaVrh(const Tip &el){ 
            if(lista.brojElemenata() > 0) lista.kraj(); 
            lista.dodajIza(el); 
        }

        Tip skiniSaVrha(){
            Prazan();
            lista.kraj();
            Tip izlaz = lista.trenutni();
            lista.obrisi();
            return izlaz;
        }

        void staviNaCelo(const Tip &el){ 
            if(lista.brojElemenata() > 0) lista.pocetak(); 
            lista.dodajIspred(el); 
        }

        Tip skiniSaCela(){
            Prazan();
            lista.pocetak();
            Tip izlaz = lista.trenutni();
            lista.obrisi();
            return izlaz;
        }

        Tip &celo(){
            Prazan();
            lista.pocetak(); return lista.trenutni(); 
        }

        Tip &vrh(){
            Prazan();
            lista.kraj(); return lista.trenutni(); 
        }

        void ispisi() const{
            for(auto it = lista.begin(); it != lista.end(); ){
                std::cout << *it;
                if(++it != nullptr) std::cout << ", ";
            }
            std::cout << std::endl;
        }

};

//Provjera metode staviNaVrh()
void redDoNVrh(int n, DvostraniRed<int> &r){
    for(int i=n; i>=1; i--){
        r.staviNaVrh(i);
    }
}

//Provjera metode staviNaCelo()
void redDoNCelo(int n, DvostraniRed<int> &r){
    for(int i=n; i>=1; i--){
        r.staviNaCelo(i);
    }
}

//Provjera metode brisi()
template<typename Tip> void brisanjeReda(DvostraniRed<Tip> &r){
    r.brisi();
}

//Provjera metoda skiniSaCela() i staviNaCelo()
template<typename Tip> void skini_i_vrati_celo(DvostraniRed<Tip> &r){
    Tip prvi = r.skiniSaCela();
    prvi++;
    r.staviNaCelo(prvi);
}

//Provjera metode celo()
template<typename Tip> void smanjiCelo(DvostraniRed<Tip> &r){
    r.celo()--;
}

//Provjera metoda skiniSaVrha() i staviNaVrh()
template<typename Tip> void skini_i_vrati_vrh(DvostraniRed<Tip> &r){
    Tip zadnji = r.skiniSaVrha();
    zadnji++;
    r.staviNaVrh(zadnji);
}

//Provjera metode vrh()
template<typename Tip> void smanjiVrh(DvostraniRed<Tip> &r){
    r.vrh()--;
}

//Provjera kopirajuceg konstruktora i kopirajuceg operatora dodjele
template<typename Tip>
void razmijeniRedove(DvostraniRed<Tip> &r1, DvostraniRed<Tip> &r2){
    DvostraniRed<Tip> temp(r1);
    r1 = r2;
    r2 = temp;
}

int main(){

    std::cout << "PROVJERA METODA: " << std::endl;
    DvostraniRed<int> red1, red2;

    redDoNCelo(5, red1);
    redDoNVrh(5, red2);
    std::cout << "Red do n: " << std::endl;
    red1.ispisi();
    red2.ispisi();

    std::cout << std::endl;
    brisanjeReda(red2);
    redDoNCelo(10, red2);
    red1.ispisi();
    red2.ispisi();

    std::cout << std::endl;
    skini_i_vrati_celo(red2);
    skini_i_vrati_vrh(red2);
    smanjiCelo(red1);
    smanjiVrh(red1);
    red1.ispisi();
    red2.ispisi();

    razmijeniRedove(red1, red2);
    std::cout << std::endl;
    std::cout << "Razmijenjeni redovi: " << std::endl;
    red1.ispisi();
    red2.ispisi();
}