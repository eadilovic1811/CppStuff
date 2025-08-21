#include <ios>
#include <iostream>
#include <stdexcept>
#include <memory>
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

// JEDNOSTRUKA LISTA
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

// METODE IZ JEDNOSTRUKE LISTE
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

// STEK
template<typename Tip>
class Stek{

    friend class JednostrukaLista<Tip>;

    JednostrukaLista<Tip> lista;

    void Prazan() const {
        if(this->lista.brojElemenata() == 0) throw std::domain_error("Prazan stek");
    }

    public:
        Stek() : lista(){}

        int brojElemenata() const { return lista.brojElemenata(); }

        void brisi() { 
            lista.pocetak();
            while(brojElemenata() > 0) lista.obrisi(); 
        }

        void stavi(const Tip &el){ 
            if(lista.brojElemenata() > 0) lista.pocetak(); 
            lista.dodajIspred(el); 
        }

        Tip skini(){
            Prazan();
            Tip izlaz = vrh();
            lista.pocetak();
            lista.obrisi();
            return izlaz;
        }
        Tip &vrh(){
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


template<typename Tip> int presjek(Stek<Tip> s1, Stek<Tip> s2){
    int zajednicki = 0;
    while(s1.brojElemenata() && s2.brojElemenata()){
        if(s1.vrh() > s2.vrh()) s1.skini();
        else if(s2.vrh() > s1.vrh()) s2.skini();
        else{
            zajednicki++;
            s1.skini(); s2.skini();
        }
    }
    return zajednicki;
}

bool palindrom(const Lista<char>& rijec){
    Stek<char> pal;
    for(int i=0; i<rijec.brojElemenata()/2; i++){
        pal.stavi(rijec[i]);
    }
    for(int i=rijec.brojElemenata()/2 + 1; i<rijec.brojElemenata(); i++){
        if(pal.skini() != rijec[i])
            return false;
    }
    return true;
}

int spoji(Stek<int> s1, Stek<int> s2, Stek<int>& s3){
    std::cout << "s1: ";
    s1.ispisi();
    std::cout << "s2: ";
    s2.ispisi();
    std::cout << "s3: ";
    s3.ispisi();
    while(s2.brojElemenata()){
        s3.stavi(s2.skini());
    }
    while(s1.brojElemenata() || s3.brojElemenata()){
        if(s1.vrh() > s3.vrh()) s2.stavi(s1.skini());
        else if(s3.vrh() > s1.vrh()) s2.stavi(s3.skini());
        else{
            s1.skini(); s2.stavi(s3.skini());
        }
        if(!s1.brojElemenata()){
            while(s3.brojElemenata())
                s2.stavi(s3.skini());
        }
        if(!s3.brojElemenata()){
            while(s1.brojElemenata())
                s2.stavi(s1.skini());
        }
    }
    while(s2.brojElemenata()){
        s3.stavi(s2.skini());
    }
    std::cout << "Spojeni stekovi: ";
    s3.ispisi();
    return s3.brojElemenata();
}

//Provjera metode stavi()
void stekDoN(int n, Stek<int> &s){
    for(int i=1; i<=n; i++){
        s.stavi(i);
    }
}

//Provjera metode obrisi()
template<typename Tip> void brisanjeSteka(Stek<Tip> &s){
    s.brisi();
}

//Provjera metoda skini() i stavi()
template<typename Tip> void skini_i_vrati(Stek<Tip> &s){
    Tip najgornji = s.skini();
    najgornji++;
    s.stavi(najgornji);
}

//Provjera metode vrh()
template<typename Tip> void smanjiVrh(Stek<Tip> &s){
    s.vrh()--;
}

//Provjera kopirajuceg konstruktora i kopirajuceg operatora dodjele
template<typename Tip>
void razmijeniStekove(Stek<Tip> &s1, Stek<Tip> &s2){
    Stek<Tip> temp(s1);
    s1 = s2;
    s2 = temp;
}


int main(){

    std::cout << "PROVJERA METODA: " << std::endl;
    Stek<int> stek1, stek2;

    stekDoN(5, stek1);
    stekDoN(5, stek2);
    std::cout << "Stek do n: " << std::endl;
    stek1.ispisi();
    stek2.ispisi();

    std::cout << std::endl;
    brisanjeSteka(stek2);
    stekDoN(10, stek2);
    stek1.ispisi();
    stek2.ispisi();

    std::cout << std::endl;
    //Nakon sljedece dvije linije koda stek2 treba ostati isti
    skini_i_vrati(stek2);
    smanjiVrh(stek2);
    stek1.ispisi();
    stek2.ispisi();

    razmijeniStekove(stek1, stek2);
    std::cout << std::endl;
    std::cout << "Razmijenjeni stekovi: " << std::endl;
    stek1.ispisi();
    stek2.ispisi();


    std::cout << std::endl << "PROVJERA FUNKCIJA: " << std::endl;
    Stek<int> s1;
    s1.stavi(2314);
    s1.skini();
    s1.stavi(1);
    s1.stavi(2);
    s1.stavi(7);
    s1.skini();
    s1.stavi(3);
    s1.stavi(4);
    s1.stavi(-5);
    s1.vrh() += 10;
    s1.ispisi();
    std::cout << "s1.br_elemenata = " << s1.brojElemenata() << std::endl;

    Stek<int> s2(s1);
    Stek<int> s3;
    s3 = s2;
    s3.stavi(6);
    s2.ispisi();
    s3.ispisi();


    std::cout << presjek(s2, s3) << std::endl;;
    JednostrukaLista<char> rijec;
    rijec.dodajIza('S'); rijec.kraj();
    rijec.dodajIza('I'); rijec.kraj();
    rijec.dodajIza('R'); rijec.kraj();
    rijec.dodajIza('I'); rijec.kraj();
    rijec.dodajIza('M'); rijec.kraj();
    rijec.dodajIza('A'); rijec.kraj();
    rijec.dodajIza('M'); rijec.kraj();
    rijec.dodajIza('I'); rijec.kraj();
    rijec.dodajIza('R'); rijec.kraj();
    rijec.dodajIza('I'); rijec.kraj();
    rijec.dodajIza('S'); rijec.kraj();
    std::cout << "Rijec " ;
    rijec.ispisi();
    std::cout << std::boolalpha << palindrom(rijec) << std::endl;
    rijec.dodajIspred('S');
    std::cout << "Rijec " ;
    rijec.ispisi();
    std::cout << std::boolalpha << palindrom(rijec) << std::endl;

    Stek<int> s4, s5;
    s4.stavi(12);
    s4.stavi(9);
    s4.stavi(7);
    s4.stavi(6);
    s4.stavi(3);
    s4.stavi(2);
    spoji(s1, s4, s5);

    return 0;
}