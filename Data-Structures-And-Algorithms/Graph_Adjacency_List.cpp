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

template <typename Tip> class Grana;
template <typename Tip> class Cvor;
template <typename Tip> class GranaIterator;
template <typename Tip> class UsmjereniGraf;
template <typename Tip> class ListaGraf;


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
//APSTRAKTNA GENERICKA KLASA USMJERENI GRAF
template <typename Tip> class UsmjereniGraf{
    public:
        UsmjereniGraf(){};
        UsmjereniGraf(int brojCvorova);
        virtual ~UsmjereniGraf(){}

        virtual int dajBrojCvorova() const = 0;
        virtual int dajBrojGrana() const = 0;
        virtual void postaviBrojCvorova(int broj) = 0;

        virtual void dodajGranu(int polazni, int dolazni, float tezina = 0) = 0;
        virtual void obrisiGranu(int polazni, int dolazni) = 0;
        virtual void postaviTezinuGrane(int polazni, int dolazni, float tezina = 0) = 0;
        virtual float dajTezinuGrane(int polazni, int dolazni) const = 0;
        virtual float& dajTezinuGrane(int polazni, int dolazni) = 0;
        virtual bool postojiGrana(int polazni, int dolazni) const = 0;

        virtual void postaviOznakuCvora(int brojCvora, Tip oznaka) = 0;
        virtual Tip dajOznakuCvora(int brojCvora) const = 0;
        virtual Tip& dajOznakuCvora(int brojCvora) = 0;

        virtual void postaviOznakuGrane(int polazni, int dolazni, Tip oznaka) = 0;
        virtual Tip dajOznakuGrane(int polazni, int dolazni) const = 0;
        virtual Tip& dajOznakuGrane(int polazni, int dolazni) = 0;

        virtual Cvor<Tip> &dajCvor(int rbr) const = 0;
        virtual Grana<Tip> &dajGranu(int polazni, int dolazni) = 0;

        virtual GranaIterator<Tip> dajGranePocetak() = 0;
        virtual GranaIterator<Tip> dajGraneKraj() = 0;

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

            friend class Grana<Tip>;
            template<typename T>
            friend class ListaGraf;
            template<typename T>
            friend class GranaIterator;
            template<typename T1, typename T2>
            friend class HashMapaLan;

            template<typename T>
            friend void bfs(const UsmjereniGraf<T>* g, std::vector<Cvor<T>>& vec, Cvor<T> pocetni);
            template<typename T>
            friend void dfs(const UsmjereniGraf<T>* g, std::vector<Cvor<T>>& vec, Cvor<T> pocetni);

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

//RED
template<typename Tip>
class Red{

    DvostrukaLista<Tip> lista;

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

//STEK
template<typename Tip>
class Stek{

    DvostrukaLista<Tip> lista;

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


//KLASA CVOR
template <typename Tip> class Cvor {
    int redniBroj;
    Tip oznaka;
    DvostrukaLista<Grana<Tip>> grane;

    public:
        
        Cvor() : oznaka(Tip()), redniBroj(0), grane() {}
        Cvor(int broj) : redniBroj(broj), oznaka(Tip()), grane() {}
        Cvor(int broj, Tip oz) : redniBroj(broj), oznaka(oz), grane() {}
        Cvor(int broj, Tip oz, DvostrukaLista<Grana<Tip>> g) : redniBroj(broj), oznaka(oz), grane(g) {}
        Cvor(UsmjereniGraf<Tip> *g, int redni_broj) {}

        Tip dajOznaku() const { return oznaka; }
        Tip& dajOznaku() { return oznaka; }
        void postaviOznaku(Tip novaOznaka) { oznaka = novaOznaka; }

        int dajRedniBroj() const { return redniBroj; }
        int& dajRedniBroj() { return redniBroj; }

        int dajStepen() {return grane.brojElemenata(); }

        DvostrukaLista<Grana<Tip>> dajGrane() const { return grane; }

        friend class ListaGraf<Tip>;
        friend class GranaIterator<Tip>;

        template<typename T>
        friend void bfs(const UsmjereniGraf<T>* g, std::vector<Cvor<T>>& vec, Cvor<T> pocetni);
        template<typename T>
        friend void dfs(const UsmjereniGraf<T>* g, std::vector<Cvor<T>>& vec, Cvor<T> pocetni);

        template <typename T>
        friend std::ostream& operator<<(std::ostream& os, const Cvor<T>& cvor);
        
};

//OPERATOR << ZA KLASU CVOR
template <typename Tip>
std::ostream& operator<<(std::ostream& os, const Cvor<Tip>& cvor) {
    os << "(" << cvor.dajRedniBroj() << ", " << cvor.dajOznaku() << ")" << std::endl;
    return os;
}

//KLASA GRANA
template <typename Tip> class Grana {
    Tip oznaka;
    float tezina;
    Cvor<Tip> polazni, dolazni;

    public:

        Grana() : oznaka(Tip()), tezina(0), polazni(Cvor<Tip>()), dolazni(Cvor<Tip>()) {};
        Grana(Cvor<Tip> p, Cvor<Tip> d, float t) : polazni(p), dolazni(d), tezina(t), oznaka(Tip()) {};
        Grana(Cvor<Tip> p, Cvor<Tip> d, float t, Tip oz) : polazni(p), dolazni(d), tezina(t), oznaka(oz) {};
        
        Tip dajOznaku() const { return oznaka; }
        Tip& dajOznaku() { return oznaka; }
        void postaviOznaku(Tip novaOznaka) { oznaka = novaOznaka; }
        
        float dajTezinu() { return tezina; }
        void postaviTezinu(float novaTezina) { tezina = novaTezina; }

        Cvor<Tip> dajPolazniCvor() const { return polazni; }
        Cvor<Tip>& dajPolazniCvor() { return polazni; }
        Cvor<Tip> dajDolazniCvor() const { return dolazni; }
        Cvor<Tip>& dajDolazniCvor() { return dolazni; }

        bool operator ==(Grana<Tip> g){
            return polazni.oznaka == g.polazni.oznaka && dolazni.oznaka == g.dolazni.oznaka;
        }

        bool operator !=(Grana<Tip> g){
            return polazni.oznaka != g.polazni.oznaka || dolazni.oznaka != g.dolazni.oznaka;
        }

        friend class ListaGraf<Tip>;
        friend class Cvor<Tip>;
        friend class GranaIterator<Tip>;

        template<typename T>
        friend void bfs(const UsmjereniGraf<T>* g, std::vector<Cvor<T>>& vec, Cvor<T> pocetni);
        template<typename T>
        friend void dfs(const UsmjereniGraf<T>* g, std::vector<Cvor<T>>& vec, Cvor<T> pocetni);

        template <typename T>
        friend std::ostream& operator<<(std::ostream& os, const Grana<T>& grana);
        
};

//OPERATOR << ZA KLASU GRANA
template <typename Tip>
std::ostream& operator<<(std::ostream& os, const Grana<Tip>& grana) {
    os << "(" << grana.polazni.dajRedniBroj() << ", " << grana.dolazni.dajRedniBroj() << 
          ", " << grana.tezina << ")" << std::endl;
    return os;
}

//GRAF IZVEDEN POMOCU LISTE SUSJEDSTVA
template<typename Tip> class ListaGraf : public UsmjereniGraf<Tip>{

    Cvor<Tip>** cvorovi;
    int brojCvorova, brojGrana;

    void Dealociraj(){
        for(int i = 0; i < brojCvorova; i++) 
            if(cvorovi[i]) delete cvorovi[i];
        delete[] cvorovi;
    }

    public:

        ListaGraf(int broj) : brojCvorova(broj), cvorovi(new Cvor<Tip> *[broj] {}), brojGrana(0) {
            for(int i = 0; i < brojCvorova; i++){
                cvorovi[i] = new Cvor<Tip>{i, Tip()};
            }
        }

        ~ListaGraf() { Dealociraj(); }

        ListaGraf(const ListaGraf &m);
        ListaGraf operator =(const ListaGraf &m);

        int dajBrojCvorova() const override { return brojCvorova; }
        int dajBrojGrana() const override { return brojGrana; }
        void postaviBrojCvorova(int broj) override;

        void dodajGranu(int polazni, int dolazni, float tezina = 0) override;
        void obrisiGranu(int polazni, int dolazni) override;
        void postaviTezinuGrane(int polazni, int dolazni, float tezina = 0) override;
        float dajTezinuGrane(int polazni, int dolazni) const override;
        float& dajTezinuGrane(int polazni, int dolazni) override;
        bool postojiGrana(int polazni, int dolazni) const override;

        void postaviOznakuCvora(int brojCvora, Tip oznaka) override;
        Tip dajOznakuCvora(int brojCvora) const override;
        Tip& dajOznakuCvora(int brojCvora) override;

        void postaviOznakuGrane(int polazni, int dolazni, Tip oznaka) override;
        Tip dajOznakuGrane(int polazni, int dolazni) const override;
        Tip& dajOznakuGrane(int polazni, int dolazni) override;

        Cvor<Tip>& dajCvor(int rbr) const override;
        Grana<Tip>& dajGranu(int polazni, int dolazni) override;

        GranaIterator<Tip> dajGranePocetak() override;
        GranaIterator<Tip> dajGraneKraj() override;

        void ispisi(){
            std::cout << *this;
        }

        friend class GranaIterator<Tip>;
        friend class Cvor<Tip>;
        friend class Grana<Tip>;

        template<typename T>
        friend void bfs(const UsmjereniGraf<T>* g, std::vector<Cvor<T>>& vec, Cvor<T> pocetni);
        template<typename T>
        friend void dfs(const UsmjereniGraf<T>* g, std::vector<Cvor<T>>& vec, Cvor<T> pocetni);

        template<typename T>
        friend std::ostream& operator<<(std::ostream& os, const ListaGraf<T>& graf);

};

//OPERATOR << ZA LISTA-GRAF
template <typename Tip>
std::ostream& operator<<(std::ostream& os, const ListaGraf<Tip>& graf) {
    for (int i = 0; i < graf.brojCvorova; i++) {
        if(graf.cvorovi[i])
            os << (graf.cvorovi[i]->dajGrane());
    }
    os << std::endl;
    return os;
}

//IMPLEMENTACIJA KONSTRUKTORA, OPERATORA I METODA ZA GRAF
template<typename Tip> ListaGraf<Tip>::ListaGraf(const ListaGraf &m){
    brojCvorova = m.brojCvorova;
    brojGrana = m.brojGrana;

    cvorovi = new Cvor<Tip>*[brojCvorova]{};
    for(int i = 0; i < brojCvorova; i++){
        cvorovi[i] = new Cvor<Tip>{m.cvorovi[i]->redniBroj, m.cvorovi[i]->oznaka, m.cvorovi[i]->grane};
    }

}

template<typename Tip> ListaGraf<Tip> ListaGraf<Tip>::operator =(const ListaGraf &m){
    if(this != &m){
        brojCvorova = m.brojCvorova;
        brojGrana = m.brojGrana;

        cvorovi = new Cvor<Tip>*[brojCvorova]{};
        for(int i = 0; i < brojCvorova; i++){
            cvorovi[i] = new Cvor<Tip>{m.cvorovi[i]->redniBroj, m.cvorovi[i]->oznaka, m.cvorovi[i]->grane};
        }
    }
}

template<typename Tip> void ListaGraf<Tip>::postaviBrojCvorova(int broj){
    if(broj < brojCvorova)
        throw std::domain_error("Ne smijete smanjivati broj cvorova!");

    if(broj == brojCvorova) return;

    Cvor<Tip>** noviCvorovi = new Cvor<Tip>*[broj]{};
    for(int i = 0; i < brojCvorova; i++)
        cvorovi[i] = new Cvor<Tip>(cvorovi[i]->redniBroj, cvorovi[i]->oznaka, cvorovi[i]->grane);
    for(int i = brojCvorova; i < broj; i++)
        cvorovi[i] = new Cvor<Tip>{i};

    Dealociraj();

    cvorovi = noviCvorovi;
    brojCvorova = broj;

}

template<typename Tip> void ListaGraf<Tip>::dodajGranu(int p, int d, float t){
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");

    if(cvorovi[p]->dajStepen() == 0){
        cvorovi[p]->grane.dodajIza(Grana<Tip>{p, d, t});
        brojGrana++;
        return;
    }

    cvorovi[p]->grane.pocetak();
    while(cvorovi[p]->grane.tekuci != cvorovi[p]->grane.zadnji && cvorovi[p]->grane.tekuci->element.dolazni.dajRedniBroj() < d){
        cvorovi[p]->grane.sljedeci();
    }

    if(cvorovi[p]->grane.tekuci->element.dolazni.dajRedniBroj() == d)
        throw std::domain_error("Grana vec postoji!");

    if(cvorovi[p]->grane.tekuci == cvorovi[p]->grane.zadnji && cvorovi[p]->grane.tekuci->element.dolazni.dajRedniBroj() < d){
        cvorovi[p]->grane.dodajIza(Grana<Tip>{p, d, t});
        brojGrana++;
        return;
    }

    cvorovi[p]->grane.dodajIspred(Grana<Tip>{p, d, t});
    brojGrana++;
}

template<typename Tip> void ListaGraf<Tip>::obrisiGranu(int p, int d){
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");

    cvorovi[p]->grane.pocetak();
    for(auto it = cvorovi[p]->grane.begin(); it != cvorovi[p]->grane.end(); it++){
        if((*it).dolazni.redniBroj == d){
            cvorovi[p]->grane.obrisi();
            brojGrana--;
            return;
        }
        cvorovi[p]->grane.sljedeci();
    }

    throw std::domain_error("Grana ne postoji!");
}

template<typename Tip> void ListaGraf<Tip>::postaviTezinuGrane(int p, int d, float t){
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");

    for(int i = 0; i < cvorovi[p]->dajStepen(); i++){
        if(cvorovi[p]->grane[i].dolazni.redniBroj == d){
            cvorovi[p]->grane[i].tezina = t;
            return;
        }
    }

    throw std::domain_error("Grana ne postoji!");
}

template<typename Tip> float ListaGraf<Tip>::dajTezinuGrane(int p, int d) const{
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");

    for(int i = 0; i < cvorovi[p]->dajStepen(); i++){
        if(cvorovi[p]->grane[i].dolazni.redniBroj == d){
            return cvorovi[p]->grane[i].tezina;
        }
    }

    throw std::domain_error("Grana ne postoji!");
}

template<typename Tip> float& ListaGraf<Tip>::dajTezinuGrane(int p, int d){
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");

    for(int i = 0; i < cvorovi[p]->dajStepen(); i++){
        if(cvorovi[p]->grane[i].dolazni.redniBroj == d){
            return cvorovi[p]->grane[i].tezina;
        }
    }

    throw std::domain_error("Grana ne postoji!");
}

template<typename Tip> bool ListaGraf<Tip>::postojiGrana(int p, int d) const{
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");

    for(int i = 0; i < cvorovi[p]->dajStepen(); i++){
        if(cvorovi[p]->grane[i].dolazni.redniBroj == d){
            return true;
        }
    }

    return false;
}

template<typename Tip> void ListaGraf<Tip>::postaviOznakuCvora(int brojCvora, Tip oz){
    if(brojCvora < 0 || brojCvora >= brojCvorova)
        throw std::domain_error("Ne postoji cvor sa tim brojem!");

    cvorovi[brojCvora]->oznaka = oz;
}

template<typename Tip> Tip ListaGraf<Tip>::dajOznakuCvora(int brojCvora) const{
    if(brojCvora < 0 || brojCvora >= brojCvorova)
        throw std::domain_error("Ne postoji cvor sa tim brojem!");

    return cvorovi[brojCvora]->oznaka;
}

template<typename Tip> Tip& ListaGraf<Tip>::dajOznakuCvora(int brojCvora){
    if(brojCvora < 0 || brojCvora >= brojCvorova)
        throw std::domain_error("Ne postoji cvor sa tim brojem!");

    return cvorovi[brojCvora]->oznaka;
}

template<typename Tip> void ListaGraf<Tip>::postaviOznakuGrane(int p, int d, Tip oz){
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");

    for(int i = 0; i < cvorovi[p]->dajStepen(); i++){
        if(cvorovi[p]->grane[i].dolazni.dajRedniBroj() == d){
            cvorovi[p]->grane[i].oznaka = oz;
            return;
        }
    }

    throw std::domain_error("Grana ne postoji!");
}

template<typename Tip> Tip ListaGraf<Tip>::dajOznakuGrane(int p, int d) const{
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");

    for(int i = 0; i < cvorovi[p]->dajStepen(); i++){
        if(cvorovi[p]->grane[i].dolazni.dajRedniBroj() == d){
            return cvorovi[p]->grane[i].oznaka;
        }
    }

    throw std::domain_error("Grana ne postoji!");
}

template<typename Tip> Tip& ListaGraf<Tip>::dajOznakuGrane(int p, int d){
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");

    for(int i = 0; i < cvorovi[p]->dajStepen(); i++){
        if(cvorovi[p]->grane[i].dolazni.dajRedniBroj() == d){
            return cvorovi[p]->grane[i].oznaka;
        }
    }

    throw std::domain_error("Grana ne postoji!");
}

template<typename Tip> Cvor<Tip>& ListaGraf<Tip>::dajCvor(int rbr) const{
    if(rbr < 0 || rbr >= brojCvorova) throw std::domain_error("Ne postoji cvor sa datim rednim brojem!");
    return *(cvorovi[rbr]);
}

template<typename Tip> Grana<Tip>& ListaGraf<Tip>::dajGranu(int p, int d) {
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");

    for(int i = 0; i < cvorovi[p]->dajStepen(); i++){
        if(cvorovi[p]->grane[i].dolazni.dajRedniBroj() == d){
            return cvorovi[p]->grane[i];
        }
    }

    throw std::domain_error("Grana ne postoji!");
}

template<typename Tip> GranaIterator<Tip> ListaGraf<Tip>::dajGranePocetak() {
    return GranaIterator<Tip>(this);
}

template<typename Tip> GranaIterator<Tip> ListaGraf<Tip>::dajGraneKraj() {
    return GranaIterator<Tip>(this, brojCvorova, 0);
}

//ITERATOR ZA GRANE
template <typename Tip>
class GranaIterator {
    ListaGraf<Tip>* graf;
    int trenutniCvor, trenutnaGrana;

    public:
        GranaIterator(ListaGraf<Tip>* g, int pocetniCvor = 0, int pocetnaGrana = 0) 
        : graf(g), trenutniCvor(pocetniCvor), trenutnaGrana(pocetnaGrana) {
            while (trenutniCvor < graf->dajBrojCvorova() && graf->cvorovi[trenutniCvor]->dajStepen() == 0) {
                trenutniCvor++;
            }
        }

        GranaIterator& operator++() {
            trenutnaGrana++;
            while (trenutniCvor < graf->dajBrojCvorova() && trenutnaGrana >= graf->cvorovi[trenutniCvor]->dajStepen()) {
                trenutniCvor++;
                trenutnaGrana = 0;
            }
            return *this;
        }

        GranaIterator operator++(int) {
            GranaIterator temp = *this;
            ++(*this);
            return temp;
        }

        Grana<Tip>& operator*() {
            if (trenutniCvor >= graf->dajBrojCvorova() || trenutnaGrana >= graf->cvorovi[trenutniCvor]->dajStepen()) 
                throw std::domain_error("Iterator van opsega");
            return graf->cvorovi[trenutniCvor]->grane[trenutnaGrana];
        }

        Grana<Tip>* operator->() {
            if (trenutniCvor >= graf->dajBrojCvorova() || trenutnaGrana >= graf->cvorovi[trenutniCvor]->dajStepen()) 
                throw std::domain_error("Iterator van opsega");
            return &graf->cvorovi[trenutniCvor]->grane[trenutnaGrana];
        }

        bool operator==(const GranaIterator& it) const {
            return graf == it.graf && trenutniCvor == it.trenutniCvor && trenutnaGrana == it.trenutnaGrana;
        }

        bool operator!=(const GranaIterator& it) const {
            return !(*this == it);
        }
};

//PRETRAGA GRAFA PO SIRINI
template<typename Tip>
void bfs(const UsmjereniGraf<Tip>* g, std::vector<Cvor<Tip>>& vec, Cvor<Tip> pocetni){

    if(pocetni.dajRedniBroj() >= g->dajBrojCvorova() || pocetni.dajRedniBroj() < 0)
        throw std::domain_error("Cvor nije u grafu!");

    std::vector<bool> posjeceni(g->dajBrojCvorova(), false);
    Red<Cvor<Tip>> red;

    red.stavi(pocetni);
    posjeceni.at(pocetni.dajRedniBroj()) = true;

    while(red.brojElemenata()){
        auto trenutni = red.skini();
        vec.push_back(trenutni);

        trenutni.grane.pocetak();
        for(int j = 0; j < trenutni.dajStepen(); j++){
            int indeks = trenutni.grane.tekuci->element.dolazni.dajRedniBroj();
            if(!posjeceni.at(indeks)){ 
                red.stavi(g->dajCvor(indeks));
                posjeceni.at(indeks) = true;
            }
            trenutni.grane.sljedeci();
        }
    }
    
}

//PRETRAGA GRAFA PO DUBINI
template<typename Tip>
void dfs(const UsmjereniGraf<Tip>* g, std::vector<Cvor<Tip>>& vec, Cvor<Tip> pocetni){

    if(pocetni.dajRedniBroj() >= g->dajBrojCvorova() || pocetni.dajRedniBroj() < 0)
        throw std::domain_error("Cvor nije u grafu!");

    std::vector<bool> posjeceni(g->dajBrojCvorova(), false);
    Stek<Cvor<Tip>> stek;

    stek.stavi(pocetni);
    posjeceni.at(pocetni.dajRedniBroj()) = true;

    while(stek.brojElemenata()){
        Cvor<Tip> trenutni = stek.skini();
        vec.push_back(trenutni);


        for (int i = g->dajCvor(trenutni.dajRedniBroj()).dajStepen() - 1; i >= 0;  i--) {
            int indeks = g->dajCvor(trenutni.dajRedniBroj()).grane[i].dolazni.dajRedniBroj();
            if (!posjeceni[indeks]) {
                stek.stavi(g->dajCvor(indeks));
                posjeceni[indeks] = true;
            }
        }

    }

}

int main(){
    UsmjereniGraf<std::string> *proba = new ListaGraf<std::string>(11);

    proba->dodajGranu(0, 1);
    proba->dodajGranu(1, 0);
    proba->dodajGranu(0, 2);
    proba->dodajGranu(2, 0);
    proba->dodajGranu(2, 5);
    proba->dodajGranu(5, 2);
    proba->dodajGranu(1, 3);
    proba->dodajGranu(3, 1);
    proba->dodajGranu(1, 4);
    proba->dodajGranu(4, 1);
    proba->dodajGranu(3, 6);
    proba->dodajGranu(6, 3);
    proba->dodajGranu(3, 7);
    proba->dodajGranu(7, 3);
    proba->dodajGranu(4, 8);
    proba->dodajGranu(8, 4);
    proba->dodajGranu(4, 9);
    proba->dodajGranu(9, 4);
    proba->dodajGranu(7, 10);
    proba->dodajGranu(10, 7);

    std::vector<Cvor<string>> cvorovi;

    bfs(proba, cvorovi, proba->dajCvor(4));

    std::cout << "BFS: " << std::endl;
    for(auto el : cvorovi)
        std::cout << el.dajRedniBroj() << " ";
    std::cout << std::endl;

    cvorovi.clear();

    dfs(proba, cvorovi, proba->dajCvor(4));

    std::cout << "DFS: " << std::endl;
    for(auto el : cvorovi)
        std::cout << el.dajRedniBroj() << " ";

    
    delete proba;
    return 0;
}


/*	
int main() {
    UsmjereniGraf<std::string> *g = new ListaGraf<std::string>(4);

    g->dodajGranu(0, 1, 2.5);
    g->dodajGranu(1, 2, 1.2);
    g->dodajGranu(1, 3, 0.1);
    g->dodajGranu(3, 3, -4.0);

    g->postaviOznakuGrane(3, 3, "aa");

    Grana<std::string> grana = g->dajGranu(0,1);
    grana.postaviOznaku("bb");
    grana.postaviTezinu(3.5);

    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
        if (g->postojiGrana(i,j)) {
            cout << "(" << i << "," << j << ") -> '" << g->dajOznakuGrane(i, j) << "','" << g->dajGranu(i, j).dajOznaku()
                 << "'," << g->dajTezinuGrane(i, j) << "; " << std::endl;
        }
    
    delete g;
    return 0;
}
*/