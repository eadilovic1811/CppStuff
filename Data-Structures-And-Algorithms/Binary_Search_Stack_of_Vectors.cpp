#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

// OPERATOR << ZA std::vector<int>
inline std::ostream& operator << (std::ostream& izlaz, const std::vector<int>& v) 
{
    izlaz << "{";
    for (std::vector<int>::const_iterator it = v.begin(); it != v.end(); ){
        izlaz << *it;
        if(++it != v.end()) std::cout << ", ";
    }
    izlaz << "}";
    return izlaz;
}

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

//PRETRAGA STEKA VEKTORA
void pretraga(Stek<std::vector<int>>& stek, int trazeni){
    if(!stek.brojElemenata()) { 
        std::cout << "Nema elementa"; 
        return;
    }

    std::vector<int> trenutni = stek.skini();
    int lijevi = 0, desni = trenutni.size()-1, trazeni_indeks = -1;
    while(lijevi <= desni){
        int srednji = lijevi + (desni - lijevi) / 2;
        if(trenutni.at(srednji) == trazeni){
            trazeni_indeks = srednji;
            break;
        }
        else if(trenutni.at(srednji) < trazeni)
            lijevi = srednji + 1;
        else 
            desni = srednji - 1;
    }

    if(trazeni_indeks == -1)
        pretraga(stek, trazeni);
    else
        std::cout << trazeni_indeks << " " << stek.brojElemenata();
    stek.stavi(trenutni);

}

// FUNKCIJE ZA PROVJERU PRETRAGE
void testPrazanStek(){
    Stek<std::vector<int>> s;
    std::cout << std::endl << "Test za prazan stek: " << std::endl;
    pretraga(s, 5);
}

void testElementIzvanOpsega(){
    Stek<std::vector<int>> s;
    s.stavi({0, 1, 2, 3});
    s.stavi({4, 5});
    s.stavi({6, 7, 8, 9, 10});
    std::cout << std::endl << "Test za brojeve manje od najmanjeg elementa steka vektora: " << std::endl;
    pretraga(s, -1);
    std::cout << std::endl << "Test za brojeve vece od najveceg elementa steka vektora: " << std::endl;
    pretraga(s, 11);
}

void testGranicniElement(){
    Stek<std::vector<int>> s;
    s.stavi({0, 1, 2, 3});
    s.stavi({4, 5});
    s.stavi({6, 7, 8, 9, 10});
    std::cout << std::endl << "Test za najmanji i najveci element steka vektora: " << std::endl;
    pretraga(s, 0);
    std::cout << std::endl;
    pretraga(s, 10);
}

void testPrazanVektor(){
    Stek<std::vector<int>> s;
    s.stavi({});
    s.stavi({1, 2, 3});
    s.stavi({});
    s.stavi({4, 5});
    s.stavi({});
    s.stavi({6, 7, 8, 9, 10});
    s.stavi({});
    s.stavi({});
    std::cout << std::endl << "Test za stek vektora koji sadrzi i prazne vektore: " << std::endl;
    pretraga(s, 10);
}

void testNijeGranicni(){
    Stek<std::vector<int>> s;
    s.stavi({0, 3, 7, 16});
    s.stavi({29, 31, 46});
    s.stavi({50, 67, 68, 79, 105});
    s.stavi({110, 171, 203});
    std::cout << std::endl << "Test za broj iz dozvoljenog opsega koji se ne nalazi u steku vektora: " << std::endl;
    pretraga(s, 70);
    std::cout << std::endl << "Test za broj iz dozvoljenog opsega koji se nalazi u steku vektora: " << std::endl;
    pretraga(s, 79);
}



int main(){
    testPrazanStek();
    testElementIzvanOpsega();
    testGranicniElement();
    testPrazanVektor();
    testNijeGranicni();

    return 0;
}