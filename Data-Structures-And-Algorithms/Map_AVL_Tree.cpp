#include<iostream>
#include<iomanip>
#include<stdexcept>
#include<cmath>
#include<ctime>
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

//MAPA IZVEDENA POMOĆU BALANSIRANOG STABLA
template<typename Tip1, typename Tip2>
class AVLStabloMapa : public Mapa<Tip1, Tip2>{

    struct Cvor{
        Tip1 kljuc;
        Tip2 vrijednost;
        Cvor* lijevi;
        Cvor* desni;
        Cvor* roditelj;
        int balans;     // NOVI ATRIBUT STRUKTURE CVOR

        Cvor(Tip1 k, Tip2 v, Cvor* l = nullptr, Cvor* d = nullptr, Cvor* r = nullptr, int b = 0) :
            kljuc(k), vrijednost(v), lijevi(l), desni(d), roditelj(r), balans(b) {}
    };

    int br_elemenata;
    Cvor* korjen;

    void Dealociraj(Cvor* c, Cvor* roditelj = nullptr);
    Cvor* KopirajPodstablo(Cvor* original, Cvor* roditelj);
    void ispisPomocna(Cvor* k) const;

    // POMOCNA FUNKCIJA ZA PREORDER ISPIS KLJUCEVA CVOROVA
    void ispisiKljuceve(Cvor* c){
        if(!c) return;
        std::cout << c->kljuc << ",";
        ispisiKljuceve(c->lijevi);    
        ispisiKljuceve(c->desni);   
    }

    // NOVE POMOCNE FUNKCIJE ZA ROTACIJU I AZURIRANJE BALANSA CVOROVA
    void rotirajDesno(Cvor* c);
    void rotirajLijevo(Cvor* c);
    void balansiraj(Cvor* cvor, Cvor* roditelj);
    int visina(Cvor* c);

    public:
        AVLStabloMapa() : br_elemenata(0), korjen(nullptr){}; 
        
        ~AVLStabloMapa() override { Dealociraj(korjen); }

        AVLStabloMapa(const AVLStabloMapa &m);
        AVLStabloMapa operator =(const AVLStabloMapa &m);

        int brojElemenata() const override {return br_elemenata; }

        void obrisi() override;

        void obrisi(const Tip1 &kljuc) override;

        Tip2 operator[] (Tip1 kljuc) const override;
        Tip2 &operator[] (Tip1 kljuc) override;

        void dodaj(Tip1 kljuc, Tip2 vrijednost) override;

        void ispisi() const override{
            this->ispisPomocna(korjen);
        }

        // PREORDER FUNKCIJA ZA ISPIS KLJUCEVA CVOROVA
        void Preorder(){
            ispisiKljuceve(korjen);
        }

        template<typename T1, typename T2>
        friend std::ostream& operator<<(std::ostream& os, const AVLStabloMapa<T1, T2>& mapa);
};

//OPERATOR << ZA AVLSTABLO-MAPU
template <typename Tip1, typename Tip2>
std::ostream& operator<<(std::ostream& os, const AVLStabloMapa<Tip1, Tip2>& mapa) {
    mapa.ispisPomocna(mapa.korjen);
    return os;
}

//IMPLEMENTACIJA KONSTRUKTORA, OPERATORA I METODA ZA AVLSTABLO-MAPU
template<typename Tip1, typename Tip2>
AVLStabloMapa<Tip1, Tip2>::AVLStabloMapa(const AVLStabloMapa &m){
    if (m.korjen) {
        korjen = KopirajPodstablo(m.korjen, nullptr);
        br_elemenata = m.br_elemenata;
    }
}

template<typename Tip1, typename Tip2>
AVLStabloMapa<Tip1, Tip2> AVLStabloMapa<Tip1, Tip2>::operator = (const AVLStabloMapa &m){
    if (this == &m) return *this;

    obrisi();

    if (m.korjen) {
        korjen = KopirajPodstablo(m.korjen, nullptr);
        br_elemenata = m.br_elemenata;
    }

    return *this;
}

template<typename Tip1, typename Tip2>
void AVLStabloMapa<Tip1, Tip2>::dodaj(Tip1 k, Tip2 v){
    Cvor* temp1 = korjen;
    Cvor* temp2 = nullptr;

    while(temp1){
        temp2 = temp1;
        if(k < temp1->kljuc){
            temp1 = temp1->lijevi;
        }
        else if(k > temp1->kljuc){
            temp1 = temp1->desni;
        }
        else return;
    }

    if(!temp2) korjen = new Cvor(k, v);
    else{
        temp1 = new Cvor(k, v, nullptr, nullptr, temp2);
        if(k < temp2->kljuc) temp2->lijevi = temp1;
        else temp2->desni = temp1;
    }
    br_elemenata++;

    // DODAVANJE SA PREPRAVKAMA ZBOG BALANSIRANJA STABLA
    balansiraj(temp1, temp2);

    return;
}

template<typename Tip1, typename Tip2>
void AVLStabloMapa<Tip1, Tip2>::obrisi(const Tip1 &k){
    Cvor* temp = korjen;
    Cvor* temp2 = nullptr;
    
    while(temp != nullptr && temp->kljuc != k){
        temp2 = temp;
        if(k < temp->kljuc){
            temp = temp->lijevi;
        }
        else if(k > temp->kljuc){
            temp = temp->desni;
        }
    }

    if(!temp) return;

    if(!temp->lijevi && !temp->desni){
        if(!temp2){
            delete korjen;
            korjen = nullptr;
            br_elemenata = 0;
            return;
        }
        else{
            if(temp2->lijevi == temp){ 
                temp2->lijevi = nullptr;
                temp2->balans--;
            }
            else{ 
                temp2->desni = nullptr;
                temp2->balans++;
            }
        }

        delete temp;
        br_elemenata--;

        // AZURIRANJE BALANSA NAKON BRISANJA CVORA
        balansiraj(temp2, temp2->roditelj);

        return;
    }

    if(temp->lijevi && temp->desni){
        Cvor* temp3 = temp->lijevi;
        while(temp3->desni) temp3 = temp3->desni;

        Cvor* temp4 = temp3->roditelj;

        temp->kljuc = temp3->kljuc;
        temp->vrijednost = temp3->vrijednost;

        if(temp->lijevi == temp3){
            temp->lijevi = temp3->lijevi;
            if(temp3->lijevi)
                temp3->lijevi->roditelj = temp;
        }
        else{
            if(temp3->lijevi){
                temp4->desni = temp3->lijevi;
                temp3->lijevi->roditelj = temp4;
            }
            else temp4->desni = nullptr;
        }
        temp3->roditelj = nullptr;
        delete temp3;
        br_elemenata--;

        // AZURIRANJE BALANSA NAKON BIRANJA ZAMJENSKOG CVORA
        balansiraj(temp4, temp4->roditelj);

        return;
    }

    if(temp->lijevi){
        if(!temp2){
            korjen->lijevi->roditelj = nullptr;
            korjen = temp->lijevi;
            temp->lijevi = nullptr;
            delete temp;
            br_elemenata--;
            return;
        }
        else{
            if(temp2->lijevi == temp){
                temp->lijevi->roditelj = temp2;
                temp2->lijevi = temp->lijevi;
            }
            else if(temp2->desni == temp){
                temp->lijevi->roditelj = temp2;
                temp2->desni = temp->lijevi;
            }
        }

        delete temp;
        br_elemenata--;

        // AZURIRANJE BALANSA NAKON BRISANJA CVORA
        balansiraj(temp2, temp2->roditelj);

        return;
    }

    if(temp->desni){
        if(!temp2){
            korjen->desni->roditelj = nullptr;
            korjen = temp->desni;
            temp->desni = nullptr;
            delete temp;
            br_elemenata--;
            return;
        }
        else{
            if(temp2->lijevi == temp){
                temp->desni->roditelj = temp2;
                temp2->lijevi = temp->desni;
            }
            else if(temp2->desni == temp){
                temp->desni->roditelj = temp2;
                temp2->desni = temp->desni;
            }
            temp->desni = nullptr;
        }

        delete temp;
        br_elemenata--;

        // AZURIRANJE BALANSA NAKON BRISANJA CVORA
        balansiraj(temp2, temp2->roditelj);

        return;
    }

    return;

}

template<typename Tip1, typename Tip2>
void AVLStabloMapa<Tip1, Tip2>::obrisi(){
    if(!korjen) return;
    Dealociraj(korjen->lijevi);
    Dealociraj(korjen->desni);
    delete korjen;
    korjen = nullptr;
    br_elemenata = 0;
}

template<typename Tip1, typename Tip2>
Tip2 AVLStabloMapa<Tip1, Tip2>::operator[](Tip1 k) const{
    Cvor* temp = korjen;
    
    while(temp != nullptr && temp->kljuc != k){
        if(k < temp->kljuc){
            temp = temp->lijevi;
        }
        else if(k > temp->kljuc){
            temp = temp->desni;
        }
    }

    if(!temp) return Tip2();

    return temp->vrijednost;
}

template<typename Tip1, typename Tip2>
Tip2& AVLStabloMapa<Tip1, Tip2>::operator[](Tip1 k){
    Cvor* temp = korjen;
    Cvor* temp2 = nullptr;
    
    while(temp != nullptr && temp->kljuc != k){
        temp2 = temp;
        if(k < temp->kljuc){
            temp = temp->lijevi;
        }
        else if(k > temp->kljuc){
            temp = temp->desni;
        }
    }

    if(!temp){
        if(!temp2){
            korjen = new Cvor(k, Tip2());
            temp = korjen;
        }
        else{
            temp = new Cvor(k, Tip2(), nullptr, nullptr, temp2);
            if(k < temp2->kljuc){
                temp2->lijevi = temp;
            }
            else{
                temp2->desni = temp;
            }
        }
        br_elemenata++;

        // DODAVANJE SA PREPRAVKAMA ZBOG BALANSIRANJA STABLA
        balansiraj(temp, temp2);
    }

    return temp->vrijednost;
}

// POMOCNE FUNKCIJE
template<typename Tip1, typename Tip2>
void AVLStabloMapa<Tip1, Tip2>::Dealociraj(Cvor* cvor, Cvor* roditelj){
    if(!cvor) return;
    Dealociraj(cvor->lijevi); 
    Dealociraj(cvor->desni);

    if(roditelj) {
        if(roditelj->lijevi == cvor) roditelj->lijevi = nullptr;
        else roditelj->desni = nullptr;
    }

    delete cvor;
    br_elemenata--;
}

template<typename Tip1, typename Tip2>
typename AVLStabloMapa<Tip1, Tip2>::Cvor* 
AVLStabloMapa<Tip1, Tip2>::KopirajPodstablo(Cvor* original, Cvor* roditelj) {
    if (!original) return nullptr;

    Cvor* novi = new Cvor{original->kljuc, original->vrijednost, nullptr, nullptr, roditelj, original->balans};

    novi->lijevi = KopirajPodstablo(original->lijevi, novi);
    novi->desni = KopirajPodstablo(original->desni, novi);

    return novi;
}

template<typename Tip1, typename Tip2>
void AVLStabloMapa<Tip1, Tip2>::ispisPomocna(Cvor* k) const{
    if(!k) return;
    std::cout << "{" << k->kljuc << ", " << k->vrijednost << ", " << k->balans << "} " << std::endl;
    ispisPomocna(k->lijevi);    
    ispisPomocna(k->desni);    
}

// NOVA METODA ZA ROTIRANJE UDESNO ZBOG BALANSIRANJA
template<typename Tip1, typename Tip2>
void AVLStabloMapa<Tip1, Tip2>::rotirajDesno(Cvor* c) {

    Cvor* dijete = c->lijevi;

    dijete->roditelj = c->roditelj;
    c->lijevi = nullptr;
    if(!dijete->roditelj) korjen = dijete;
    else{
        if(dijete->kljuc < dijete->roditelj->kljuc) dijete->roditelj->lijevi = dijete;
        else dijete->roditelj->desni = dijete;
    }

    if(dijete->desni){
        c->lijevi = dijete->desni;
        dijete->desni->roditelj = c;
    }
    
    dijete->desni = c;
    c->roditelj = dijete;

    dijete->balans = visina(dijete->lijevi) - visina(dijete->desni);
    dijete->desni->balans = visina(dijete->desni->lijevi) - visina(dijete->desni->desni);

}

// NOVA METODA ZA ROTIRANJE ULIJEVO ZBOG BALANSIRANJA
template<typename Tip1, typename Tip2>
void AVLStabloMapa<Tip1, Tip2>::rotirajLijevo(Cvor* c) {

    Cvor* dijete = c->desni;

    dijete->roditelj = c->roditelj;
    c->desni = nullptr;
    if(!dijete->roditelj) korjen = dijete;
    else{
        if(dijete->kljuc < dijete->roditelj->kljuc) dijete->roditelj->lijevi = dijete;
        else dijete->roditelj->desni = dijete;
    }

    if(dijete->lijevi){
        c->desni = dijete->lijevi;
        dijete->lijevi->roditelj = c;
    }

    dijete->lijevi = c;
    c->roditelj = dijete;


    dijete->balans = visina(dijete->lijevi) - visina(dijete->desni);
    dijete->lijevi->balans = visina(dijete->lijevi->lijevi) - visina(dijete->lijevi->desni);

}

// NOVA METODA ZA BALANSIRANJE NAKON DODAVANJA I BRISANJA ELEMENATA
template<typename Tip1, typename Tip2>
void AVLStabloMapa<Tip1, Tip2>::balansiraj(Cvor* c, Cvor* r){

    if(!c || !r) return;

    Cvor* dijete = c->lijevi;
    if(!dijete) dijete = c->desni;

    while(c){
        c->balans = visina(c->lijevi) - visina(c->desni);

        if (c->balans == 2) {
            if (dijete->balans == 1)
                rotirajDesno(c);
            else {
                rotirajLijevo(dijete);
                rotirajDesno(c);
            }
            return;
        } 
        else if(c->balans == -2) {
            if (dijete->balans == -1)
                rotirajLijevo(c);
            else {
                rotirajDesno(dijete);
                rotirajLijevo(c);
            }
            return;
        }

        dijete = c;
        c = c->roditelj;
    }

}

// NOVA METODA ZA RACUNANJE VISINE ZBOG RACUNANJA BALANSA
template<typename Tip1, typename Tip2>
int AVLStabloMapa<Tip1, Tip2>::visina(Cvor* c){
    if (!c) return 0;
    return 1 + max(visina(c->lijevi), visina(c->desni));
}


int main(){

    // MAPE SA CIJELIM BROJEVIMA
    AVLStabloMapa<int, int> m1, m2;

    std::srand(static_cast<unsigned>(std::time(0)));
    const int min = -1000000, max = 1000000;
    std::vector<int> uzorci;
    for(int i = 0; i < 10; i++) {
        int random = std::rand() % (max - min + 1) + min;
        uzorci.push_back(random);
    }

    std::cout << "Vektor na osnovu kojeg se prave mape: " << std::endl;
    std::cout << uzorci << std::endl << std::endl;

    for(int i=0; i<10; i++){
        m1.dodaj(i+1, uzorci.at(i));
    }
    std::cout << "Mapa 1: " << std::endl;
    m1.Preorder();
    std::cout << std::endl << std::endl;

    for(int i=0; i<10; i++){
        m2[uzorci.at(i)] = i+1;
    }
    std::cout << "Mapa 2: " << std::endl;
    m2.Preorder();
    std::cout << std::endl << std::endl;

    // MAPE SA REALNIM BROJEVIMA
    AVLStabloMapa<double, double> m3, m4;

    for(int i=9; i>=0; i--){
        m3.dodaj((i+1)/10., uzorci.at(i)/1000.);
    }
    std::cout << "Mapa 3: " << std::endl;
    m3.Preorder();
    std::cout << std::endl << std::endl;

    for(int i=9; i>=0; i--){
        m4[uzorci.at(i)/1000.] = (i+1)/10;
    }
    std::cout << "Mapa 4: " << std::endl;
    m4.Preorder();
    std::cout << std::endl << std::endl;

    // MAPA SA STRINGOVIMA
    AVLStabloMapa<std::string, std::string> m5;
    m5["BiH"] = "Sarajevo";
    m5["Srbija"] = "Beograd";
    m5["Hrvatska"] = "Zagreb";
    m5["Crna Gora"] = "Podgorica";
    m5["Slovenija"] = "Ljubljana";
    m5["Makedonija"] = "Skopje";
    m5["Grcka"] = "Atina";
    m5["Bugarska"] = "Sofija";
    m5["Rumunija"] = "Bukurest";
    m5["Madjarska"] = "Budimpesta";
    std::cout << "Mapa 5: " << std::endl;
    m5.Preorder();

    return 0;

}