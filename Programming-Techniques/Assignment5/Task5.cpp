// SAMO 1/8 TESTOVA PROŠLO!!!
//TP 2023/2024: Zadaća 5, Zadatak 5
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>

template <typename Tip>
class Matrica{

    int redovi, kolone;
    Tip **elementi;
    char ime;

    static Tip **Alociraj(int redovi, int kolone);
    static void Dealociraj(Tip **elementi, int redovi);
    void Kopiraj(Tip **elementi);

    public:

        Matrica(int br_redova, int br_kolona, char ime = 0);
        Matrica(std::string ime_datoteke, bool binarna);  // NAPRAVITI!!!
        Matrica(const Matrica &m);
        Matrica(Matrica &&m);
        ~Matrica() { Dealociraj(elementi, redovi); }
        Matrica &operator =(const Matrica &m);
        Matrica &operator =(Matrica &&m);

        template <typename Tip2>
            friend std::istream &operator >>(std::istream &tok, Matrica<Tip2> &m);
        template <typename Tip2>
            friend std::ostream &operator <<(std::ostream &tok, const Matrica<Tip2> &m);
        template <typename Tip2>
            friend Matrica<Tip2> operator +(const Matrica<Tip2> &m1, const Matrica<Tip2> &m2);
        template <typename Tip2>
            friend Matrica<Tip2> operator -(const Matrica<Tip2> &m1, const Matrica<Tip2> &m2);
        template <typename Tip2>
            friend Matrica<Tip2> operator *(const Matrica<Tip2> &m1, const Matrica<Tip2> &m2);
        template <typename Tip2>
            friend Matrica<Tip2> operator *(const Matrica<Tip2> &m, Tip2 d);
        template <typename Tip2>
            friend Matrica<Tip2> operator *(Tip2 d, const Matrica<Tip2> &m);

        Matrica &operator +=(const Matrica &m);
        Matrica &operator -=(const Matrica &m);
        Matrica &operator *=(const Matrica &m);
        Matrica &operator *=(Tip d);

        Tip *operator [](int i) { return elementi[i]; }
        const Tip *operator [](int i) const { return elementi[i]; }
        Tip &operator ()(int i, int j);
        const Tip &operator ()(int i, int j) const;
        operator std::string() const;
        // NAPRAVITI!!!
        void SacuvajUTekstualnuDatoteku(std::string ime_datoteke);
        void SacuvajUBinarnuDatoteku(std::string ime_datoteke);
        void ObnoviIzTekstualneDatoteke(std::string ime_datoteke);
        void ObnoviIzBinarneDatoteke(std::string ime_datoteke);

};

template <typename Tip>
    Tip ** Matrica<Tip>::Alociraj(int br_redova, int br_kolona) {
    Tip **elementi = new Tip*[br_redova]{};
    try { for(int i = 0; i < br_redova; i++) elementi[i] = new Tip[br_kolona]; }
    catch(...) { Dealociraj(elementi, br_redova); throw; }
    return elementi;
}

template <typename Tip>
    void Matrica<Tip>::Dealociraj(Tip **elementi, int br_redova) {
    for(int i = 0; i < br_redova; i++) delete[] elementi[i];
    delete[] elementi;
}

template <typename Tip>
Matrica<Tip>::Matrica(int br_redova, int br_kolona, char ime_matrice) :
    redovi(br_redova), kolone(br_kolona), ime(ime_matrice),
    elementi(Alociraj(br_redova, br_kolona)) {}

template <typename Tip>
void Matrica<Tip>::Kopiraj(Tip **elementi) {
    for(int i = 0; i < redovi; i++)
    for(int j = 0; j < kolone; j++) Matrica::elementi[i][j] = elementi[i][j];
}

template <typename Tip>
Matrica<Tip>::Matrica(const Matrica &m) : redovi(m.redovi),
    kolone(m.kolone), ime(m.ime),
    elementi(Alociraj(m.redovi, m.kolone)) {
    Kopiraj(m.elementi);
}

template <typename Tip>
Matrica<Tip>::Matrica(Matrica &&m) : redovi(m.redovi), kolone(m.kolone),
    elementi(m.elementi), ime(m.ime) {
    m.redovi = 0; m.elementi = nullptr;
}

template <typename Tip>
Matrica<Tip> &Matrica<Tip>::operator =(const Matrica &m) {
    if(redovi < m.redovi || kolone < m.kolone) {
        Tip **novi_prostor = Alociraj(m.redovi, m.kolone);
        Dealociraj(elementi, redovi);
        elementi = novi_prostor;
    }
    else if(redovi > m.redovi)
    for(int i = m.redovi; i < redovi; i++) delete elementi[i];
    redovi = m.redovi; kolone = m.kolone;
    ime = m.ime;
    KopirajElemente(m.elementi);
    return *this;
}

template <typename Tip>
Matrica<Tip> &Matrica<Tip>::operator =(Matrica &&m) {
    std::swap(redovi, m.redovi); std::swap(kolone, m.kolone);
    std::swap(ime, m.ime); std::swap(elementi, m.elementi);
    return *this;
}

template <typename Tip>
std::istream &operator >>(std::istream &tok, Matrica<Tip> &m) {
    for(int i = 0; i < m.redovi; i++)
    for(int j = 0; j < m.redovi; j++) {
        if(&tok == &std::cin)
            std::cout << m.ime << "(" << i + 1 << "," << j + 1 << ") = ";
        tok >> m.elementi[i][j];
    }
    return tok;
}

template <typename Tip>
std::ostream &operator <<(std::ostream &tok, const Matrica<Tip> &m) {
    int sirina_ispisa = tok.width();
    for(int i = 0; i < m.redovi; i++) {
    for(int j = 0; j < m.redovi; j++)
    std::cout << std::setw(sirina_ispisa) << m.elementi[i][j];
    std::cout << std::endl;
    }
    return tok;
}

template <typename Tip>
Matrica<Tip> operator +(const Matrica<Tip> &m1, const Matrica<Tip> &m2) {
    if(m1.redovi != m2.redovi || m1.kolone != m2.kolone)
        throw std::domain_error("Matrice nemaju jednake dimenzije!");
    Matrica<Tip> m3(m1.redovi, m1.kolone);
    for(int i = 0; i < m1.redovi; i++)
        for(int j = 0; j < m1.kolone; j++)
            m3.elementi[i][j] = m1.elementi[i][j] + m2.elementi[i][j];
    return m3;
}

template <typename Tip>
Matrica<Tip> operator -(const Matrica<Tip> &m1, const Matrica<Tip> &m2) {
    if(m1.redovi != m2.redovi || m1.kolone != m2.kolone)
        throw std::domain_error("Matrice nemaju jednake dimenzije!");
    Matrica<Tip> m3(m1.redovi, m1.kolone);
    for(int i = 0; i < m1.redovi; i++)
        for(int j = 0; j < m1.kolone; j++)
            m3.elementi[i][j] = m1.elementi[i][j] - m2.elementi[i][j];
    return m3;
}

template <typename Tip>
Matrica<Tip> operator *(const Matrica<Tip> &m1, const Matrica<Tip> &m2) {
    if(m1.kolone != m2.redovi)
        throw std::domain_error("Matrice nisu saglasne za mnozenje");
    Matrica<Tip> m3(m1.redovi, m2.kolone);
    for(int i = 0; i < m1.redovi; i++)
        for(int j = 0; j < m2.kolone; j++) {
            m3.elementi[i][j] = Tip();
            for(int k = 0; k < m1.kolone; k++)
                m3.elementi[i][j] += m1.elementi[i][k] * m2.elementi[k][j];
    }
    return m3;
}

template <typename Tip>
Matrica<Tip> operator *(const Matrica<Tip> &m, Tip d) {
    Matrica<Tip> m2(m.redovi, m.kolone);
    for(int i = 0; i < m.redovi; i++)
        for(int j = 0; j < m.kolone; j++)
            m2.elementi[i][j] = m.elementi[i][j] * d;
    return m2;
}

template <typename Tip>
inline Matrica<Tip> operator *(Tip d, const Matrica<Tip> &m) {
    return m * d;
}

template <typename Tip>
Matrica<Tip> &Matrica<Tip>::operator +=(const Matrica &m) {
    if(redovi != m.redovi || kolone != m.kolone)
        throw std::domain_error("Matrice nemaju jednake dimenzije!");
    for(int i = 0; i < redovi; i++)
        for(int j = 0; j < kolone; j++)
            elementi[i][j] += m.elementi[i][j];
    return *this;
}

template <typename Tip>
Matrica<Tip> &Matrica<Tip>::operator -=(const Matrica &m) {
    if(redovi != m.redovi || kolone != m.kolone)
        throw std::domain_error("Matrice nemaju jednake dimenzije!");
    for(int i = 0; i < redovi; i++)
        for(int j = 0; j < kolone; j++)
            elementi[i][j] -= m.elementi[i][j];
    return *this;
}

template <typename Tip>
Matrica<Tip> &Matrica<Tip>::operator *=(const Matrica &m) {
    if(kolone != m.redovi)
        throw std::domain_error("Matrice nisu saglasne za mnozenje");
    Matrica<Tip> m1 = *this;
    for(int i = 0; i < redovi; i++)
        for(int j = 0; j < m.kolone; j++) {
        elementi[i][j] = Tip();
            for(int k = 0; k < kolone; k++)
            elementi[i][j] += m1.elementi[i][k] * m.elementi[k][j];
    }
    return *this;
}

template <typename Tip>
Matrica<Tip> &Matrica<Tip>::operator *=(Tip d) {
    for(int i = 0; i < redovi; i++)
    for(int j = 0; j < kolone; j++) elementi[i][j] *= d;
    return *this;
}

template <typename Tip>
Tip &Matrica<Tip>::operator ()(int i, int j) {
    if(i < 1 || i > redovi || j < 1 || j > kolone)
        throw std::range_error("Neispravan indeks");
    return elementi[i - 1][j - 1];
}

template <typename Tip>
const Tip &Matrica<Tip>::operator ()(int i, int j) const {
    if(i < 1 || i > redovi || j < 1 || j > kolone)
        throw std::range_error("Neispravan indeks");
    return elementi[i - 1][j - 1];
}

template <typename Tip>
Matrica<Tip>::operator std::string() const {
    using std::to_string;
    std::string s = "{";
    for(int i = 0; i < redovi; i++) {
        s += "{";
        for(int j = 0; j < kolone; j++) {
            s += to_string(elementi[i][j]);
            if(j != kolone - 1) 
                s += ",";
        }
        s += "}";
        if(i != redovi - 1) 
            s += ",";
    }
    return s += "}";
}


int main ()
{
    int red, kol;
    std::cout << "Unesite broj redova i kolona za matricu: ";
    std::cin >> red >> kol;
    Matrica<double> mat(red, kol);
    std::cout << "Unesite elemente matrice:\n";
    std::cin >> mat;
    std::string tekstualna, binarna;
    std::cout << "Unesite ime tekstualne datoteke: ";
    std::cin >> tekstualna;
    std::cout << "Unesite ime binarne datoteke: ";
    std::cin >> binarna;
    std::cout << "Ucitana matrica iz tekstualne datoteke: ";
    try{
        mat.SacuvajUTekstualnuDatoteku(tekstualna);
        mat.ObnoviIzTekstualneDatoteke(tekstualna);
        std::cout << mat;
        std::cout << "Ucitana matrica iz binarne datoteke: ";
        mat.SacuvajUTekstualnuDatoteku(tekstualna);
        mat.ObnoviIzTekstualneDatoteke(tekstualna);
    }
    catch(std::logic_error e){ std::cout << e.what() << std::endl; }
    std::cout << mat;

}

template <typename Tip>
void Matrica<Tip>::SacuvajUTekstualnuDatoteku(std::string ime_datoteke){
    std::ofstream dat(ime_datoteke);
    for(int i=0; i<redovi; i++){
        for(int j=0; j<kolone; j++){
            dat << elementi[i][j];
            if(j<kolone-1) dat << ',';
        }
        dat << std::endl;
    }
}

template <typename Tip>
void Matrica<Tip>::ObnoviIzTekstualneDatoteke(std::string ime_datoteke){
    std::ifstream dat(ime_datoteke);
    if(!dat) throw std::logic_error("Trazena datoteka ne postoji");
    std::logic_error izuzetak("Datoteka sadrzi besmislene podatke");
    Dealociraj(elementi, redovi);
    std::string red;
    std::getline(dat, red);
    int novi_redovi = 1, nove_kolone = std::count(red.begin(), red.end(), ',') + 1;
    while(std::getline(dat, red)){
        novi_redovi++;
        int nove_kolone_temp = std::count(red.begin(), red.end(), ',') + 1;
        if(nove_kolone_temp != nove_kolone) throw izuzetak;
    }
    if(!dat.eof()) throw std::logic_error("Problemi pri citanju datoteke");
    Alociraj(novi_redovi, nove_kolone);
    dat.close();
    dat.open(ime_datoteke);

    std::cout << std::endl << std::endl;

    int i = 0, j = 0;
    //POPRAVITI OSTATAK!!!
    while(std::getline(dat, red)){
        std::stringstream linija(red);
        std::string el;
        while(std::getline(linija, el, ',')){
            Tip element;
            std::stringstream(el) >> element;
            try{ 
                elementi[i][j] = element;
                std::cout << "ELEMENT[" << i << "][" << j << "] = " << element << std::endl;
                j++;
                if(j == nove_kolone){ j = 0; i++; }
            }
            catch(...) { Dealociraj(elementi, novi_redovi); throw izuzetak; }        
        }

    }
    if(!dat.eof()) throw std::logic_error("Problemi pri citanju datoteke");
}
