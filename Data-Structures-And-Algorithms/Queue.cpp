#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <stdexcept>

using namespace std;

template<typename Tip>
    class Lista{
        public: 
            Lista(){};
            virtual ~Lista() {}

            virtual int brojElemenata() const = 0;
            virtual Tip trenutni() const = 0;
            virtual Tip &trenutni() = 0;
            virtual bool prethodni() = 0;
            virtual bool sljedeci() = 0;
            virtual void pocetak() = 0;
            virtual void kraj() = 0;
            virtual void obrisi() = 0;
            virtual void dodajIspred(const Tip &el) = 0;
            virtual void dodajIza(const Tip &el) = 0;
            virtual void ispisi() const = 0;
            virtual Tip operator [] (int indeks) const = 0;
            virtual Tip &operator [] (int indeks) = 0;

};

//JEDNOSTRUKA LISTA
template<typename Tip>
    class JednostrukaLista : public Lista<Tip>{
        struct Cvor{
            Tip element;
            Cvor* sljedeci;
        };

        int br_elemenata;
        Cvor* prvi;
        Cvor* zadnji;
        Cvor* tekuci;

        void prazna_lista() const{
            if(this->br_elemenata == 0) throw std::domain_error("Lista je prazna");
        }

        public:
            JednostrukaLista() : prvi(nullptr), tekuci(nullptr), zadnji(nullptr), br_elemenata(0) {}

            ~JednostrukaLista() override;

            JednostrukaLista(const JednostrukaLista &n);
            JednostrukaLista operator =(const JednostrukaLista &n);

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
                prazna_lista();
                if(tekuci == prvi) return false;
                Cvor* a = prvi;
                while(a->sljedeci != tekuci)  a = a->sljedeci;
                std::swap(a, tekuci);                
                return true;
            }
            bool sljedeci() override{
                prazna_lista();
                if(tekuci == zadnji) return false;
                tekuci = tekuci->sljedeci; return true;
            }
            void pocetak() override{ 
                prazna_lista();
                tekuci = prvi;
            }
            void kraj() override{
                prazna_lista();
                tekuci = zadnji;
            }

            void obrisi() override;
            void dodajIspred(const Tip &el) override;
            void dodajIza(const Tip &el) override;

            Tip operator [] (int indeks) const override;
            Tip &operator [] (int indeks) override;

            void ispisi() const override;

};

//METODE IZ JEDNOSTRUKE LISTE
template<typename Tip>
    JednostrukaLista<Tip>::~JednostrukaLista(){
        while(prvi != nullptr){
            Cvor* temp = prvi;
            prvi = prvi->sljedeci;
            delete temp;
        }
    }

template<typename Tip>
JednostrukaLista<Tip>::JednostrukaLista(const JednostrukaLista &n) 
    : prvi(nullptr), zadnji(nullptr), tekuci(nullptr), br_elemenata(0) {
    Cvor* temp = n.prvi;
    Cvor* prethodni = nullptr;
    while (temp != nullptr) {
        Cvor* novi = new Cvor{temp->element, nullptr};
        if (!prvi) prvi = novi;
        else prethodni->sljedeci = novi;
        prethodni = novi;
        if (temp == n.tekuci) tekuci = novi;
        temp = temp->sljedeci;
    }
    zadnji = prethodni;
    br_elemenata = n.br_elemenata;
}

template<typename Tip>
JednostrukaLista<Tip> JednostrukaLista<Tip>::operator = (const JednostrukaLista &n) {
    if (this != &n){
        while (prvi != nullptr) {
            Cvor* temp = prvi;
            prvi = prvi->sljedeci;
            delete temp;
        }
        
        prvi = nullptr;
        tekuci = nullptr;
        zadnji = nullptr;
        br_elemenata = 0;

        Cvor* temp = n.prvi;
        Cvor* prethodni = nullptr;
        while (temp != nullptr) {
            Cvor* novi = new Cvor{temp->element, nullptr};
            if (!prvi) prvi = novi;
            else prethodni->sljedeci = novi;
            prethodni = novi;
            if (temp == n.tekuci) tekuci = novi;
            temp = temp->sljedeci;
        }
        zadnji = prethodni;
        br_elemenata = n.br_elemenata;
    }

    return *this;
}


template<typename Tip>
    void JednostrukaLista<Tip>::obrisi(){
        prazna_lista();
        if(br_elemenata == 1){ 
            delete prvi;
            prvi = nullptr; tekuci = nullptr; zadnji = nullptr;
        }
        else if(tekuci == prvi){
            prvi = prvi->sljedeci; delete tekuci; tekuci = prvi;
        }
        else{
            Cvor* a = prvi;
            while(a->sljedeci != tekuci){ a = a->sljedeci; }
            if(tekuci == zadnji){
                zadnji = a; delete tekuci; tekuci = a; tekuci->sljedeci = nullptr;
            }
            else{
                a->sljedeci = tekuci->sljedeci;
                delete tekuci;
                tekuci = a->sljedeci;
            }
        }
        br_elemenata--;
}

template<typename Tip>
    void JednostrukaLista<Tip>::dodajIspred(const Tip &el){
        Cvor* a = new Cvor{el, nullptr};
        if(br_elemenata == 0){
            prvi = a; zadnji = a; tekuci = a;
        }
        else if(tekuci == prvi){
            a->sljedeci = prvi; prvi = a;
        }
        else{
            Cvor* temp = prvi;
            while(temp->sljedeci != tekuci) temp = temp->sljedeci; 
            temp->sljedeci = a;
            a->sljedeci = tekuci;
        }
        br_elemenata++;
}

template<typename Tip>
    void JednostrukaLista<Tip>::dodajIza(const Tip &el){
        Cvor* a = new Cvor{el, nullptr};
        if(br_elemenata == 0){
            prvi = a; zadnji = a; tekuci = a;
        }
        else if(tekuci == zadnji){
            zadnji = a;
            tekuci->sljedeci = a;
        }
        else{
            Cvor* temp = tekuci->sljedeci;
            tekuci->sljedeci = a;
            a->sljedeci = temp;
        }
        br_elemenata++;
}

template<typename Tip>
    Tip JednostrukaLista<Tip>::operator[](int indeks) const {
        prazna_lista();
        if(indeks >= br_elemenata) throw std::domain_error("Prekoracenje dozvoljenog opsega");
        Cvor* a = prvi;
        for(int i=0; i<indeks; i++) a = a->sljedeci;
        return a->element;
}

template<typename Tip>
    Tip &JednostrukaLista<Tip>::operator[](int indeks){
        prazna_lista();
        if(indeks >= br_elemenata) throw std::domain_error("Prekoracenje dozvoljenog opsega");
        Cvor* a = prvi;
        for(int i=0; i<indeks; i++) a = a->sljedeci;
        return a->element;
}

template<typename Tip>
    void JednostrukaLista<Tip>::ispisi() const {
        prazna_lista();
        Cvor* a = prvi;
        for(int i=0; i<br_elemenata; i++){
            std::cout << a->element;
            if(i<br_elemenata-1) std::cout << ", ";
            a = a->sljedeci;
        }
        std::cout << std::endl;
}


// RED
template<typename Tip>
class Red{

    friend class JednostrukaLista<Tip>;

    JednostrukaLista<Tip> lista;

    void Prazan() const {
        if(this->lista.brojElemenata() == 0) throw std::domain_error("Prazan red");
    }

    public:
        Red() : lista(){}

        int brojElemenata() const { return lista.brojElemenata(); }

        void brisi() { 
            lista.pocetak();
            while(brojElemenata() > 0) lista.obrisi();
        }

        void stavi(const Tip &el){ 
            if(lista.brojElemenata() > 0) lista.kraj(); 
            lista.dodajIza(el); 
        }

        Tip skini(){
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

        void ispisi() const{
            for(int i=lista.brojElemenata()-1; i>=0; i--){
                std::cout << lista[i];
                if(i != 0)
                    std::cout << ", ";
            }
            std::cout << std::endl;
        }

};


//Provjera metode stavi()
void redDoN(int n, Red<int> &r){
    for(int i=n; i>=1; i--){
        r.stavi(i);
    }
}

//Provjera metode brisi()
template<typename Tip> void brisanjeReda(Red<Tip> &r){
    r.brisi();
}

//Provjera metoda skini() i stavi()
template<typename Tip> void skini_i_vrati(Red<Tip> &r){
    Tip prvi = r.skini();
    prvi++;
    r.stavi(prvi);
}

//Provjera metode celo()
template<typename Tip> void smanjiCelo(Red<Tip> &r){
    r.celo()--;
}

//Provjera kopirajuceg konstruktora i kopirajuceg operatora dodjele
template<typename Tip>
void razmijeniRedove(Red<Tip> &r1, Red<Tip> &r2){
    Red<Tip> temp(r1);
    r1 = r2;
    r2 = temp;
}


int main(){

    std::cout << "PROVJERA METODA: " << std::endl;
    Red<int> red1, red2;

    redDoN(5, red1);
    redDoN(5, red2);
    std::cout << "Red do n: " << std::endl;
    red1.ispisi();
    red2.ispisi();

    std::cout << std::endl;
    brisanjeReda(red2);
    redDoN(10, red2);
    red1.ispisi();
    red2.ispisi();

    std::cout << std::endl;
    skini_i_vrati(red2);
    smanjiCelo(red2);
    red1.ispisi();
    red2.ispisi();

    razmijeniRedove(red1, red2);
    std::cout << std::endl;
    std::cout << "Razmijenjeni redovi: " << std::endl;
    red1.ispisi();
    red2.ispisi();

    return 0;
}