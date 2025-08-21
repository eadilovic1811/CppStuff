// 18/20 TESTOVA PROŠLO!!!
//TP 2023/2024: Zadaća 5, Zadatak 1
#include <iostream>
#include <istream>
#include <ostream>
#include <sstream>
#include <cmath>
#include <stdexcept>
#include <limits.h>

class Razlomak{
    long long int brojnik, nazivnik;

    static long long int min(long long int a, long long int b);
    static long long int NZD(long long int a, long long int b);
    bool IspravnoMnozenje(long long int x, long long int y);
    bool IspravnoSabiranje(long long int x, long long int y);
    static void Skrati(Razlomak &r) { auto nzd = NZD(r.brojnik, r.nazivnik); r.brojnik /= nzd; r.nazivnik /= nzd; }

    public:

        Razlomak() : brojnik(0), nazivnik(1) {}
        Razlomak(long long int b) : brojnik(b), nazivnik(1) {}
        Razlomak(long long int b, long long int n){
            if(n==0) throw std::logic_error("Nekorektan razlomak"); 
            if(n<0) { n *= (-1); b *= (-1); }
            long long int nzd = NZD(b, n);
            b /= nzd; n /= nzd;
            brojnik = b; nazivnik = n;
        }

        long long int DajBrojnik() const { return brojnik; }
        long long int DajNazivnik() const { return nazivnik; }

        Razlomak operator +(Razlomak raz);
        Razlomak operator -(Razlomak raz) { return (*this)+(-raz); }
        Razlomak operator *(Razlomak raz);
        Razlomak operator /(Razlomak raz);

        Razlomak operator +() const { return Razlomak(brojnik, nazivnik); }
        Razlomak operator -() const { return Razlomak(-brojnik, nazivnik); }

        Razlomak &operator +=(Razlomak raz);
        Razlomak &operator -=(Razlomak raz);
        Razlomak &operator *=(Razlomak raz);
        Razlomak &operator /=(Razlomak raz);

        bool operator <(Razlomak raz) {return static_cast<long double>(*this) < static_cast<long double>(raz); }
        bool operator >(Razlomak raz) {return static_cast<long double>(*this) > static_cast<long double>(raz); }
        bool operator <=(Razlomak raz) {return static_cast<long double>(*this) <= static_cast<long double>(raz); }
        bool operator >=(Razlomak raz) {return static_cast<long double>(*this) >= static_cast<long double>(raz); }
        bool operator ==(Razlomak raz);
        bool operator !=(Razlomak raz);

        Razlomak &operator ++() { *this +=(1); return *this; }
        Razlomak operator ++(int) { Razlomak stari = *this; operator ++(); return stari; }
        Razlomak &operator --() { *this -=(1); return *this; }
        Razlomak operator --(int) { Razlomak stari = *this; operator --(); return stari; }

        friend std::ostream &operator <<(std::ostream &tok, const  Razlomak &raz);
        friend std::istream &operator >>(std::istream &tok,  Razlomak &raz);

        operator long double() const{ return static_cast<long double>(brojnik) / nazivnik; }

};

std::ostream &operator <<(std::ostream &tok,  const Razlomak &r){
    if(r.nazivnik == 1) return tok << r.brojnik;
    return tok << r.brojnik << "/" << r.nazivnik;
}

std::istream &operator >>(std::istream &tok,  Razlomak &r){
    long long int brojnik, nazivnik = 1;
    char znak;

    tok >> brojnik;
    if(tok.peek() == '/') tok >> znak >> nazivnik;

    if(tok.peek() != EOF && !std::isspace(tok.peek())) tok.setstate(std::ios::failbit);

    r = Razlomak(brojnik, nazivnik);
    return tok;
}

Razlomak Razlomak::operator +( Razlomak raz){
    long long int r = NZD(nazivnik, raz.nazivnik);

    if(!IspravnoMnozenje(brojnik, raz.nazivnik/r) || !IspravnoMnozenje(raz.brojnik, nazivnik/r) || !IspravnoMnozenje(nazivnik, raz.nazivnik/r) || 
       !IspravnoSabiranje(brojnik*(raz.nazivnik/r), raz.brojnik*(nazivnik/r)))
        throw std::overflow_error("Nemoguce dobiti tacan rezultat");

    long long int novi_brojnik = brojnik*(raz.nazivnik/r) + raz.brojnik*(nazivnik/r), novi_nazivnik = nazivnik*(raz.nazivnik/r);

    return Razlomak(novi_brojnik, novi_nazivnik);

}

Razlomak Razlomak::operator *( Razlomak raz){
    long long int s = NZD(brojnik, raz.nazivnik), t = NZD(nazivnik, raz.brojnik);

    if(!IspravnoMnozenje(brojnik/s, raz.brojnik/t) || !IspravnoMnozenje(nazivnik/t, raz.nazivnik/s))
        throw std::overflow_error("Nemoguce dobiti tacan rezultat");

    long long int novi_brojnik = brojnik/s * raz.brojnik/t, novi_nazivnik = nazivnik/t * raz.nazivnik/s;

    return Razlomak(novi_brojnik, novi_nazivnik);

}

Razlomak Razlomak::operator /( Razlomak raz){
    long long int u = NZD(brojnik, raz.brojnik), r = NZD(nazivnik, raz.nazivnik);

    if(!IspravnoMnozenje(brojnik/u, raz.nazivnik/r) || !IspravnoMnozenje(nazivnik/r, raz.brojnik/u))
        throw std::overflow_error("Nemoguce dobiti tacan rezultat");

    long long int novi_brojnik = brojnik/u * raz.nazivnik/r, novi_nazivnik = nazivnik/r * raz.brojnik/u;

    return Razlomak(novi_brojnik, novi_nazivnik);

}

Razlomak &Razlomak::operator +=( Razlomak raz){
    Razlomak novi;
    try { novi = *this + raz; }
    catch(...) { throw; }
    *this = novi;    
    return *this;
}

Razlomak &Razlomak::operator -=(Razlomak raz){
    Razlomak novi;
    try { novi = *this - raz; }
    catch(...) { throw; }
    *this = novi;
    return *this;
}

Razlomak &Razlomak::operator *=( Razlomak raz){
    Razlomak novi;
    try { novi = *this * raz; }
    catch(...) { throw; }
    *this = novi;
    return *this;
}

Razlomak &Razlomak::operator /=( Razlomak raz){
    Razlomak novi;
    try { novi = *this / raz; }
    catch(...) { throw; }
    *this = novi;
    return *this;
}

bool Razlomak::operator ==(Razlomak raz){
    long long int nzd = NZD(raz.brojnik, raz.nazivnik);
    raz.brojnik /= nzd; raz.nazivnik /= nzd;
    return (brojnik == raz.brojnik && nazivnik == raz.nazivnik);
}

bool Razlomak::operator !=(Razlomak raz){
    long long int nzd = NZD(raz.brojnik, raz.nazivnik);
    raz.brojnik /= nzd; raz.nazivnik /= nzd;
    return (brojnik != raz.brojnik || nazivnik != raz.nazivnik);
}

long long int Razlomak::min(long long int a, long long int b){
    if(a<b) return a;
    return b;
}

long long int Razlomak::NZD(long long int a, long long int b){
    if(a == 0) return b;
    if(b == 0) return a;
    if(a<0) a *= -1;
    if(b<0) b *= -1;
    while(a != 0 && b != 0){
        if(a>b){
            auto temp = b;
            b = a%b;
            a = temp;
        }
        else{
            auto temp = a;
            a = b%a;
            b = temp;
        }
    }
    if(a == 0) return b;
    return a;
}

bool Razlomak::IspravnoMnozenje(long long int x, long long int y){
    if((y>0 && (x<LLONG_MIN/y || x>LLONG_MAX/y)) || 
      ((y<0 && x>0) && (y<LLONG_MIN/x || y>LLONG_MAX/x)) || 
      ((y<0 && x<0) && (y+LLONG_MAX<0 || x+LLONG_MAX<0 || -x>LLONG_MAX/(-y) || -x<LLONG_MIN/(-y))))
        return false;

    return true;
}

bool Razlomak::IspravnoSabiranje(long long int x, long long int y){
    if((y>0 && x>LLONG_MAX-y) || (y<0 && x<LLONG_MIN-y))
        return false;
    return true;
}

int main ()
{
    try{ Razlomak r(0, 0); }
    catch(std::logic_error e) { std::cout << "IZUZETAK: " << e.what() << std::endl; }

    Razlomak r1(5), r2(1, 3);
    std::cout << (r1--) << "  " << (r2++) << std::endl;
    std::cout << (--r1) << "  " << (++r2) << std::endl;
    std::cout << "Zbir: " << (r1+r2) << std::endl;
    std::cout << "Razlika: " << (r1-r2) << std::endl;
    std::cout << "Proizvod: " << (r1*r2) << std::endl;
    std::cout << "Količnik: " << (r1/r2) << std::endl;
}