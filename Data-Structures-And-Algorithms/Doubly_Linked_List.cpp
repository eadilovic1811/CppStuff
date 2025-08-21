#include <iostream>
#include <iterator>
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
        for(int i=0; i<br_elemenata; i++){
            std::cout << a->element;
            if(i<br_elemenata-1) std::cout << ", ";
            a = a->sljedeci;
        }
        std::cout << std::endl;
}


//FUNKCIJA MAKSIMUM
template<typename Tip>
Tip dajMaksimum(const Lista<Tip>& l){
    Tip maksimum = l.trenutni();
    for(auto it = l.begin(); it != l.end(); it++){
        if(*it > maksimum)
            maksimum = *it;
    }
    return maksimum;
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
void promijeniTrenutni(DvostrukaLista<Tip> &l, Tip t){
    l.trenutni() = t;
}

//Provjera metode obrisi()
template<typename Tip>
void obrisiTrenutni(DvostrukaLista<Tip> &l){
    l.obrisi();
}

//Provjera pristupa uglastim zagradama
template<typename Tip>
void povecajZa1(DvostrukaLista<Tip> &l){
    for(int i=0; i<l.brojElemenata(); i++){
        l[i] += 1;
    }
}

//Provjera kopirajuceg konstruktora i kopirajuceg operatora dodjele
//Za klasu DvostrukaLista
template<typename Tip>
void razmijeniDvostrukeListe(DvostrukaLista<Tip> &l1, DvostrukaLista<Tip> &l2){
    DvostrukaLista<Tip> temp(l1);
    l1 = l2;
    l2 = temp;
}

int main(){
    
    DvostrukaLista<int> dvostruka1;
    std::cout << "DvostrukaLista do n: " << std::endl;
    listaDoN(5, dvostruka1);
    dvostruka1.ispisi();
    
    DvostrukaLista<int> dvostruka2;
    std::cout << "DvostrukaLista unazad: " << std::endl;
    listaUnazad(5, dvostruka2);
    dvostruka2.ispisi();
    
    std::cout << "Element ispred i trenutni: " << std::endl;
    elementIspred(dvostruka1);
    
    dvostruka1.prethodni();
    std::cout << "Pomjerili smo trenutni element na prethodni. " << std::endl;
    
    std::cout << "Element trenutni i iza: " << std::endl;
    elementIza(dvostruka1);
    
    dvostruka1.ispisi();

    std::cout << "Promjena trenutnog elementa na 10: " << std::endl;    
    promijeniTrenutni(dvostruka1, 10);

    dvostruka1.ispisi();
    
    std::cout << "Brisanje trenutnog elementa: " << std::endl;    
    obrisiTrenutni(dvostruka1);

    dvostruka1.ispisi();
    
    std::cout << "Povecanje elemenata za 1: " << std::endl;    
    povecajZa1(dvostruka1);

    dvostruka1.ispisi();

    std::cout << "Razmjena listi: " << std::endl;
    razmijeniDvostrukeListe(dvostruka1, dvostruka2);

    dvostruka1.ispisi();
    dvostruka2.ispisi();

    return 0;
}
