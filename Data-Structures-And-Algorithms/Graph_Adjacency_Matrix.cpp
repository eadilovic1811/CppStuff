#include<iostream>
#include<iomanip>
#include<algorithm>
#include<stdexcept>
#include<string>
#include<vector>
#include<queue>
#include<stack>
#include<cmath>

using namespace std;

template <typename Tip> class Grana;
template <typename Tip> class Cvor;
template <typename Tip> class GranaIterator;
template <typename Tip> class UsmjereniGraf;
template <typename Tip> class MatricaGraf;

// KLASA CVOR
template <typename Tip> class Cvor {
    int redniBroj;
    Tip oznaka;

    public:
        
        Cvor() : oznaka(Tip()), redniBroj(0) {}
        Cvor(int broj) : redniBroj(broj), oznaka(Tip()) {}
        Cvor(int broj, Tip oz) : redniBroj(broj), oznaka(oz) {}
        Cvor(UsmjereniGraf<Tip> *g, int redni_broj);

        Tip dajOznaku() const { return oznaka; }
        Tip& dajOznaku() { return oznaka; }
        void postaviOznaku(Tip novaOznaka) { oznaka = novaOznaka; }

        int dajRedniBroj() const { return redniBroj; }
        int& dajRedniBroj() { return redniBroj; }

        friend class MatricaGraf<Tip>;
        
};

// KLASA GRANA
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
        
        float dajTezinu() const { return tezina; }
        void postaviTezinu(float novaTezina) { tezina = novaTezina; }

        Cvor<Tip> dajPolazniCvor() const { return polazni; }
        Cvor<Tip>& dajPolazniCvor() { return polazni; }
        Cvor<Tip> dajDolazniCvor() const { return dolazni; }
        Cvor<Tip>& dajDolazniCvor() { return dolazni; }

        friend class MatricaGraf<Tip>;

        template <typename T>
        friend std::ostream& operator<<(std::ostream& os, const Grana<T>& grana);
        
};

// OPERATOR << ZA KLASU GRANA
template <typename Tip>
std::ostream& operator<<(std::ostream& os, const Grana<Tip>& grana) {
    os << "(" << grana.polazni.dajRedniBroj() << ", " << grana.dolazni.dajRedniBroj() << 
          ", " << grana.tezina << ")" << std::endl;
    return os;
}

// APSTRAKTNA GENERICKA KLASA USMJERENI GRAF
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

        virtual Cvor<Tip> dajCvor(int rbr) const = 0;
        virtual Cvor<Tip>& dajCvor(int rbr) = 0;
        virtual Grana<Tip> dajGranu(int polazni, int dolazni) const = 0;
        virtual Grana<Tip>& dajGranu(int polazni, int dolazni) = 0;

        virtual GranaIterator<Tip> dajGranePocetak() = 0;
        virtual GranaIterator<Tip> dajGraneKraj() = 0;

};

// GRAF IZVEDEN POMOCU MATRICE SUSJEDSTVA
template<typename Tip> class MatricaGraf : public UsmjereniGraf<Tip>{

    Grana<Tip>*** matrica;
    Cvor<Tip>** cvorovi;

    int brojCvorova;
    int brojGrana;

    void DealocirajMatricu(){
        for(int i=0; i<brojCvorova; i++) 
            for(int j=0; j<brojCvorova; j++) 
                if(matrica[i][j]) delete matrica[i][j];
        for(int i=0; i<brojCvorova; i++) 
            delete[] matrica[i];
        delete[] matrica;
    }
    void DealocirajCvorove(){
        for(int i=0; i<brojCvorova; i++) 
            if(cvorovi[i]) delete cvorovi[i];
        delete[] cvorovi;
    }
    void Dealociraj(){
        DealocirajMatricu();
        DealocirajCvorove();
    }

    public:

        MatricaGraf(int broj) : brojCvorova(broj), cvorovi(new Cvor<Tip> *[broj] {}), 
                                brojGrana(0), matrica(new Grana<Tip> **[broj] {}){
            for(int i = 0; i < brojCvorova; i++){
                matrica[i] = new Grana<Tip>*[brojCvorova]{};
            }
            for(int i = 0; i < brojCvorova; i++){
                cvorovi[i] = new Cvor<Tip>{i, Tip()};
            }
        }

        ~MatricaGraf() { Dealociraj(); }

        MatricaGraf(const MatricaGraf &m);
        MatricaGraf operator =(const MatricaGraf &m);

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

        Cvor<Tip> dajCvor(int rbr) const override;
        Cvor<Tip>& dajCvor(int rbr) override;
        Grana<Tip> dajGranu(int polazni, int dolazni) const override;
        Grana<Tip>& dajGranu(int polazni, int dolazni) override;

        GranaIterator<Tip> dajGranePocetak() override;
        GranaIterator<Tip> dajGraneKraj() override;

        void ispisi(){
            std::cout << *this;
        }

        void bfs(int polazni);
        void dfs(int polazni);

        friend class GranaIterator<Tip>;

        template<typename T>
        friend std::ostream& operator<<(std::ostream& os, const MatricaGraf<T>& graf);

};

//OPERATOR << ZA MATRICA-GRAF
template <typename Tip>
std::ostream& operator<<(std::ostream& os, const MatricaGraf<Tip>& graf) {
    for (int i = 0; i < graf.brojCvorova; i++) {
        for (int j = 0; j < graf.brojCvorova; j++) {
            if(graf.matrica[i][j]) os << *(graf.matrica[i][j]) ;
        }
    }
    os << std::endl;
    return os;
}

//IMPLEMENTACIJA KONSTRUKTORA, OPERATORA I METODA ZA MATRICA-GRAF
template<typename Tip> MatricaGraf<Tip>::MatricaGraf(const MatricaGraf &m){
    brojCvorova = m.brojCvorova;
    brojGrana = m.brojGrana;

    matrica = new Grana<Tip>**[brojCvorova]{};
    for(int i = 0; i < brojCvorova; i++){
        matrica[i] = new Grana<Tip>*[brojCvorova]{};
        for(int j = 0; j < brojCvorova; j++){
            if(m.matrica[i][j]) matrica[i][j] = new Grana<Tip>(m.matrica[i][j]);
        }
    }

    cvorovi = new Cvor<Tip>*[brojCvorova]{};
    for(int i = 0; i < brojCvorova; i++){
        cvorovi[i] = new Cvor<Tip>{m.cvorovi[i]->redniBroj, m.cvorovi[i]->oznaka};
    }

}

template<typename Tip> MatricaGraf<Tip> MatricaGraf<Tip>::operator =(const MatricaGraf &m){
    if(this != &m){
        brojCvorova = m.brojCvorova;
        brojGrana = m.brojGrana;

        matrica = new Grana<Tip>**[brojCvorova]{};
        for(int i = 0; i < brojCvorova; i++){
            matrica[i] = new Grana<Tip>*[brojCvorova]{};
            for(int j = 0; j < brojCvorova; j++){
                if(m.matrica[i][j]) matrica[i][j] = new Grana<Tip>(m.matrica[i][j]);
            }
        }

        cvorovi = new Cvor<Tip>*[brojCvorova]{};
        for(int i = 0; i < brojCvorova; i++){
            cvorovi[i] = new Cvor<Tip>{m.cvorovi[i]->redniBroj, m.cvorovi[i]->oznaka};
        }

    }

    return *this;
}

template<typename Tip> void MatricaGraf<Tip>::postaviBrojCvorova(int broj){
    if(broj < brojCvorova)
        throw std::domain_error("Ne smijete smanjivati broj cvorova!");

    if(broj == brojCvorova) return;
    
    Grana<Tip>*** nova = new Grana<Tip>**[broj]{};
    for(int i=0; i<broj; i++){
        nova[i] = new Grana<Tip>*[broj]{};
        for(int j=0; j<broj; j++){
            if(i < brojCvorova && j < brojCvorova && matrica[i][j])
                nova[i][j] = new Grana<Tip>{matrica[i][j]->polazni, matrica[i][j]->dolazni, matrica[i][j]->tezina, matrica[i][j]->oznaka};
        }
    }

    Cvor<Tip>** noviCvorovi = new Cvor<Tip>*[broj]{};
    for(int i = 0; i < brojCvorova; i++)
        cvorovi[i] = new Cvor<Tip>{cvorovi[i]->redniBroj, cvorovi[i]->oznaka};
    for(int i = brojCvorova; i < broj; i++)
        cvorovi[i] = new Cvor<Tip>{i, Tip()};

    DealocirajMatricu();
    DealocirajCvorove();

    matrica = nova;
    cvorovi = noviCvorovi;
    brojCvorova = broj;

}

template<typename Tip> void MatricaGraf<Tip>::dodajGranu(int p, int d, float t){
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");
    if(matrica[p][d]) throw std::domain_error("Grana vec postoji!");
    if(brojGrana == brojCvorova * brojCvorova)
        throw std::domain_error("Nemoguce dodavanje grane!");

    matrica[p][d] = new Grana<Tip>{p, d, t};
    brojGrana++;

}

template<typename Tip> void MatricaGraf<Tip>::obrisiGranu(int p, int d){
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");
    if(!matrica[p][d]) throw std::domain_error("Grana ne postoji!");

    delete matrica[p][d];
    matrica[p][d] = nullptr;
    brojGrana--;

}

template<typename Tip> void MatricaGraf<Tip>::postaviTezinuGrane(int p, int d, float t){
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");
    if(!matrica[p][d]) throw std::domain_error("Grana ne postoji!");

    matrica[p][d]->tezina = t;

   
}

template<typename Tip> float MatricaGraf<Tip>::dajTezinuGrane(int p, int d) const{
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");
    if(!matrica[p][d]) throw std::domain_error("Grana ne postoji!");
    return matrica[p][d]->tezina;
}

template<typename Tip> float& MatricaGraf<Tip>::dajTezinuGrane(int p, int d){
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");
    if(!matrica[p][d]) throw std::domain_error("Grana ne postoji!");
    return matrica[p][d]->tezina;
}

template<typename Tip> bool MatricaGraf<Tip>::postojiGrana(int p, int d) const{
    return matrica[p][d] != nullptr;
}

template<typename Tip> void MatricaGraf<Tip>::postaviOznakuCvora(int brojCvora, Tip oz){
    if(brojCvora < 0 || brojCvora >= brojCvorova)
        throw std::domain_error("Ne postoji cvor sa tim brojem!");

    cvorovi[brojCvora]->oznaka = oz;
}

template<typename Tip> Tip MatricaGraf<Tip>::dajOznakuCvora(int brojCvora) const{
    if(brojCvora < 0 || brojCvora >= brojCvorova)
        throw std::domain_error("Ne postoji cvor sa tim brojem!");

    return cvorovi[brojCvora]->oznaka;
}

template<typename Tip> Tip& MatricaGraf<Tip>::dajOznakuCvora(int brojCvora){
    if(brojCvora < 0 || brojCvora >= brojCvorova)
        throw std::domain_error("Ne postoji cvor sa tim brojem!");

    return cvorovi[brojCvora]->oznaka;
}

template<typename Tip> void MatricaGraf<Tip>::postaviOznakuGrane(int p, int d, Tip oz){
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");
    if(!matrica[p][d]) throw std::domain_error("Grana ne postoji!");

    matrica[p][d]->oznaka = oz;
}

template<typename Tip> Tip MatricaGraf<Tip>::dajOznakuGrane(int p, int d) const{
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");
    if(!matrica[p][d]) throw std::domain_error("Grana ne postoji!");

    return matrica[p][d]->oznaka;
}

template<typename Tip> Tip& MatricaGraf<Tip>::dajOznakuGrane(int p, int d){
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");
    if(!matrica[p][d]) throw std::domain_error("Grana ne postoji!");

    return matrica[p][d]->oznaka;
}

template<typename Tip> Cvor<Tip> MatricaGraf<Tip>::dajCvor(int rbr) const{
    if(rbr < 0 || rbr >= brojCvorova) throw std::domain_error("Ne postoji cvor sa datim rednim brojem!");
    return *(cvorovi[rbr]);
}

template<typename Tip> Cvor<Tip>& MatricaGraf<Tip>::dajCvor(int rbr){
    if(rbr < 0 || rbr >= brojCvorova) throw std::domain_error("Ne postoji cvor sa datim rednim brojem!");
    return *(cvorovi[rbr]);
}

template<typename Tip> Grana<Tip> MatricaGraf<Tip>::dajGranu(int p, int d) const{
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");
    if(!matrica[p][d]) throw std::domain_error("Grana ne postoji!");

    return *matrica[p][d];
}

template<typename Tip> Grana<Tip>& MatricaGraf<Tip>::dajGranu(int p, int d){
    if(p >= brojCvorova || d >= brojCvorova || p < 0 || d < 0) 
        throw std::domain_error("Cvor izvan opsega!");
    if(!matrica[p][d]) throw std::domain_error("Grana ne postoji!");

    return *matrica[p][d];
}


template<typename Tip> GranaIterator<Tip> MatricaGraf<Tip>::dajGranePocetak() {
    return GranaIterator<Tip>(this);
}

template<typename Tip> GranaIterator<Tip> MatricaGraf<Tip>::dajGraneKraj() {
    return GranaIterator<Tip>(this, brojCvorova, 0);
}

// ITERATOR ZA GRANE
template <typename Tip> class GranaIterator {
    MatricaGraf<Tip>* graf;
    int trenutniRed, trenutnaKolona;

    public:
        GranaIterator(MatricaGraf<Tip>* g, int red = 0, int kolona = 0)
            : graf(g), trenutniRed(red), trenutnaKolona(kolona) {
            while (trenutniRed < graf->dajBrojCvorova() && !graf->matrica[trenutniRed][trenutnaKolona]) {
                if (trenutnaKolona < graf->dajBrojCvorova() - 1) {
                    trenutnaKolona++;
                } else {
                    trenutniRed++;
                    trenutnaKolona = 0;
                }
            }
        }

        GranaIterator& operator++() {
            do {
                if (trenutnaKolona < graf->dajBrojCvorova() - 1) {
                    trenutnaKolona++;
                } else {
                    trenutniRed++;
                    trenutnaKolona = 0;
                }
            } while (trenutniRed < graf->dajBrojCvorova() && !graf->matrica[trenutniRed][trenutnaKolona]);
            return *this;
        }

        GranaIterator operator++(int) {
            GranaIterator temp = *this;
            ++(*this);
            return temp;
        }

        Grana<Tip>& operator*() {
            return *(graf->matrica[trenutniRed][trenutnaKolona]);
        }
        
        Grana<Tip> operator*() const{
            return *(graf->matrica[trenutniRed][trenutnaKolona]);
        }

        Grana<Tip>* operator->() {
            return graf->matrica[trenutniRed][trenutnaKolona];
        }

        bool operator==(const GranaIterator& other) const {
            return graf == other.graf && trenutniRed == other.trenutniRed && trenutnaKolona == other.trenutnaKolona;
        }

        bool operator!=(const GranaIterator& other) const {
            return !(*this == other);
        }
};

// U zadaći 5 sam koristio red i stek prethodno implementirane u PZ3 i PZ4, međutim,
// u toj zadaći sam implementaciju liste koju sam koristio za stek i red svakako koristio i za implementaciju grafa.
// S obzirom da mi ovdje lista ne treba ni za šta osim reda i steka, 
// te zbog glomaznig koda kojeg sa sobom nosi implementacija liste, 
// u nastavku ću koristiti std::stack i std::queue.

//PRETRAGA GRAFA PO SIRINI
template<typename Tip>
void bfs(const UsmjereniGraf<Tip>* g, std::vector<Cvor<Tip>>& vec, Cvor<Tip> pocetni){

    if(pocetni.dajRedniBroj() >= g->dajBrojCvorova() || pocetni.dajRedniBroj() < 0)
        throw std::domain_error("Cvor nije u grafu!");

    std::vector<bool> posjeceni(g->dajBrojCvorova(), false);
    std::queue<Cvor<Tip>> red;

    red.push(pocetni);
    posjeceni.at(pocetni.dajRedniBroj()) = true;

    while(!red.empty()){
        auto trenutni = red.front();
        red.pop();
        vec.push_back(trenutni);
        for(int i = 0; i < g->dajBrojCvorova(); i++){
            if(g->postojiGrana(trenutni.dajRedniBroj(), i) && !posjeceni.at(i)){
                red.push(g->dajCvor(i));
                posjeceni.at(i) = true;
            }
        }
    }
    
}

//PRETRAGA GRAFA PO DUBINI
template<typename Tip>
void dfs(const UsmjereniGraf<Tip>* g, std::vector<Cvor<Tip>>& vec, Cvor<Tip> pocetni){

    if(pocetni.dajRedniBroj() >= g->dajBrojCvorova() || pocetni.dajRedniBroj() < 0)
        throw std::domain_error("Cvor nije u grafu!");

    std::vector<bool> posjeceni(g->dajBrojCvorova(), false);
    std::stack<Cvor<Tip>> stek;

    stek.push(pocetni);
    posjeceni.at(pocetni.dajRedniBroj()) = true;

    while(!stek.empty()){
        auto trenutni = stek.top();
        stek.pop();
        vec.push_back(trenutni);
        for(int i = g->dajBrojCvorova() - 1; i >= 0;  i--){
            if(g->postojiGrana(trenutni.dajRedniBroj(), i) && !posjeceni.at(i)){
                stek.push(g->dajCvor(i));
                posjeceni.at(i) = true;
            }
        }
    }

}

int main(){
    UsmjereniGraf<std::string> *proba = new MatricaGraf<std::string>(11);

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
