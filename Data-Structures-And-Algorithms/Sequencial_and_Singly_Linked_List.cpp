#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <stdexcept>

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

//NIZ LISTA
template<typename Tip>
    class NizLista : public Lista<Tip>{
        int kapacitet;
        int br_elemenata;
        Tip **niz;
        int tekuci;

        void Dealociraj() {
            for (int i = 0; i < br_elemenata; i++) {
                delete niz[i];
            }
            delete[] niz;
        }

        void prazna_lista() const{
            if(this->br_elemenata == 0) throw std::domain_error("Lista je prazna");
        }
        void prekoracenje() const{
            if(tekuci >= this->br_elemenata && this->br_elemenata != 0)
                throw std::domain_error("Prekoracenje dozvoljenog opsega (funkcija)");
        }

        void prosiri(){
            Tip** novi = new Tip*[kapacitet*2] {};
            try {
                for (int i = 0; i < br_elemenata; i++)
                    novi[i] = new Tip(*niz[i]);
            } catch (...) {
                for(int i=0; i<br_elemenata; i++) delete novi[i];
                delete[] novi;
                throw;
            }
            Dealociraj();
            kapacitet *= 2;
            niz = novi;
        }

        public:
            NizLista() : kapacitet(100), br_elemenata(0), tekuci(0), niz(new Tip* [kapacitet]{}) {}

            ~NizLista() override { Dealociraj(); }

            NizLista(const NizLista &n);
            NizLista operator =(const NizLista &n); 

            int brojElemenata() const override {return br_elemenata; }
            Tip trenutni() const override {
                prazna_lista(); prekoracenje();
                return *niz[tekuci];
            }
            Tip &trenutni() override {
                prazna_lista(); prekoracenje();
                return *niz[tekuci];
            }
            bool prethodni() override{
                prazna_lista(); prekoracenje();
                if(tekuci == 0) return false;
                tekuci--; return true;
            }
            bool sljedeci() override{
                prazna_lista();
                if(tekuci == br_elemenata-1) return false;
                tekuci++; return true;
            }
            void pocetak() override{
                prazna_lista();
                tekuci = 0;
            }
            void kraj() override{
                prazna_lista();
                tekuci = br_elemenata-1;
            }

            void obrisi() override;            
            void dodajIspred(const Tip &el) override;
            void dodajIza(const Tip &el) override;

            Tip operator [] (int indeks) const override{
                prazna_lista(); prekoracenje();
                return *niz[indeks];
            }
            Tip &operator [] (int indeks) override{
                prazna_lista(); prekoracenje();
                return *niz[indeks];
            }

            void ispisi() const override{
                for(int i=0; i<br_elemenata; i++){
                    std::cout << *niz[i];
                    if(i<br_elemenata-1) std::cout << ", ";
                }
                std::cout << std::endl;
            }

};

//METODE IZ NIZ LISTE
template<typename Tip>
    NizLista<Tip>::NizLista(const NizLista &n) {
        br_elemenata = n.br_elemenata;
        tekuci = n.tekuci;
        kapacitet = n.kapacitet;
        niz = new Tip*[kapacitet] {};
        try {
            for (int i = 0; i < br_elemenata; i++)
                niz[i] = new Tip(*n.niz[i]);
        } catch (...) {
            Dealociraj();
            throw;
        }
    }

template<typename Tip>
    NizLista<Tip> NizLista<Tip>::operator = (const NizLista &n){
        if(&n != this){
            for(int i=0; i<br_elemenata; i++) delete niz[i];
            delete[] niz;
            br_elemenata = n.br_elemenata;
            tekuci = n.tekuci;
            kapacitet = n.kapacitet;
            niz = new Tip*[kapacitet] {};
            try {
                for (int i = 0; i < br_elemenata; i++)
                    niz[i] = new Tip(*n.niz[i]);
            } catch (...) {
                Dealociraj();
                throw;
            }
        }
        return *this;
    }



template<typename Tip>
    void NizLista<Tip>::dodajIspred(const Tip &el) {
        if(br_elemenata >= kapacitet)
            prosiri();

        if(br_elemenata == 0){
            niz[0] = new Tip(el);
            tekuci = 0; br_elemenata++;
            return;
        }
        for(int i=br_elemenata; i>tekuci; i--){
            niz[i] = niz[i-1];
        }
        niz[tekuci] = new Tip(el);
        br_elemenata++; tekuci++;

    }

template<typename Tip>
    void NizLista<Tip>::dodajIza(const Tip &el){
        if(br_elemenata >= kapacitet)
            prosiri();

        if(br_elemenata == 0){
            niz[0] = new Tip(el);
            tekuci = 0; br_elemenata++;
            return;
        }
        for(int i=br_elemenata; i>tekuci+1; i--){
            niz[i] = niz[i-1];
        }
        niz[tekuci+1] = new Tip(el);
        br_elemenata++;
    }



template<typename Tip>
    void NizLista<Tip>::obrisi(){
        prazna_lista();
        for(int i=tekuci; i<br_elemenata-1; i++)
            std::swap(niz[i], niz[i+1]);
        delete niz[br_elemenata-1];
        br_elemenata--;
        if(tekuci == br_elemenata && tekuci > 0) tekuci--;
    }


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

//Provjera metoda dodajIza() i kraj()
void listaDoN(int n, Lista<int> &l){
    for(int i=1; i<=n; i++){
        l.dodajIza(i); l.kraj();
    }
}

//Provjera metoda dodajIspred() i pocetak()
void listaUnazad(int n, Lista<int> &l){
    for(int i=1; i<=n; i++){
        l.dodajIspred(i); l.pocetak();
    }
}

//Provjera metoda trenutni(), prethodni() i sljedeci()
template<typename Tip>
void elementIspred(Lista<Tip> &l){
    Tip temp = l.trenutni();
    bool prvi = !l.prethodni();
    Tip ispred = l.trenutni();
    std::cout << "Prethodni: " << ispred << std::endl;
    std::cout << "Trenutni: " << temp << std::endl;
    // vracanje liste u prethodno stanje
    if(!prvi) l.sljedeci();
}

//Provjera metoda trenutni(), prethodni() i sljedeci()
template<typename Tip>
void elementIza(Lista<Tip> &l){
    Tip temp = l.trenutni();
    bool zadnji = !l.sljedeci();
    Tip iza = l.trenutni();
    std::cout << "Trenutni: " << temp << std::endl;
    std::cout << "Sljedeci: " << iza << std::endl;
    // vracanje liste u prethodno stanje
    if(!zadnji) l.prethodni();
}

//Provjera metode trenutni() koja vraca referencu
template<typename Tip>
void promijeniTrenutni(Lista<Tip> &l, Tip t){
    l.trenutni() = t;
}

//Provjera metode obrisi()
template<typename Tip>
void obrisiTrenutni(Lista<Tip> &l){
    l.obrisi();
}

//Provjera pristupa uglastim zagradama
template<typename Tip>
void povecajZa1(Lista<Tip> &l){
    for(int i=0; i<l.brojElemenata(); i++){
        l[i] += 1;
    }
}

//Provjera kopirajuceg konstruktora i kopirajuceg operatora dodjele
//Za klasu NizLista
template<typename Tip>
void razmijeniNizListe(NizLista<Tip> &l1, NizLista<Tip> &l2){
    NizLista<Tip> temp(l1);
    l1 = l2;
    l2 = temp;
}

//Provjera kopirajuceg konstruktora i kopirajuceg operatora dodjele
//Za klasu JednostrukaLista
template<typename Tip>
void razmijeniJednostrukeListe(JednostrukaLista<Tip> &l1, JednostrukaLista<Tip> &l2){
    JednostrukaLista<Tip> temp(l1);
    l1 = l2;
    l2 = temp;
}

int main(){
    NizLista<int> niz1;
    std::cout << "NizLista do n: " << std::endl;
    listaDoN(5, niz1);
    niz1.ispisi();
    JednostrukaLista<int> jednostruka1;
    std::cout << "JednostrukaLista do n: " << std::endl;
    listaDoN(5, jednostruka1);
    jednostruka1.ispisi();
    
    NizLista<int> niz2;
    std::cout << "NizLista unazad: " << std::endl;
    listaUnazad(5, niz2);
    niz2.ispisi();
    JednostrukaLista<int> jednostruka2;
    std::cout << "JednostrukaLista unazad: " << std::endl;
    listaUnazad(5, jednostruka2);
    jednostruka2.ispisi();
    
    std::cout << "Element ispred i trenutni: " << std::endl;
    elementIspred(niz1);
    elementIspred(jednostruka1);
    
    niz1.prethodni();
    jednostruka1.prethodni();
    
    std::cout << "Element trenutni i iza: " << std::endl;
    elementIza(niz1);
    elementIza(jednostruka1);
    
    niz1.ispisi();
    jednostruka1.ispisi();

    std::cout << "Promjena trenutnog elementa na 10: " << std::endl;    
    promijeniTrenutni(niz1, 10);
    promijeniTrenutni(jednostruka1, 10);

    niz1.ispisi();
    jednostruka1.ispisi();
    
    std::cout << "Brisanje trenutnog elementa: " << std::endl;    
    obrisiTrenutni(niz1);
    obrisiTrenutni(jednostruka1);

    niz1.ispisi();
    jednostruka1.ispisi();
    
    std::cout << "Povecanje elemenata za 1: " << std::endl;    
    povecajZa1(niz1);
    povecajZa1(jednostruka1);

    niz1.ispisi();
    jednostruka1.ispisi();

    std::cout << "Razmjena listi: " << std::endl;
    razmijeniNizListe(niz1, niz2);
    razmijeniJednostrukeListe(jednostruka1, jednostruka2);

    niz1.ispisi();
    niz2.ispisi();
    jednostruka1.ispisi();
    jednostruka2.ispisi();
}
