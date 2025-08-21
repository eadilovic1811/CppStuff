//TP 2023/2024: Zadaća 4, Zadatak 2
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <new>
#include <string>
#include <stdexcept>

enum Pol{Musko, Zensko};

class GradjaninBiH{
    std::string ime;
    long long int jmbg;
    GradjaninBiH *prethodni = nullptr;
    static GradjaninBiH *posljednji;

    bool Prestupna(int godina) const { return ((godina%4==0 && godina%100!=0) || godina%400==0); }
    int DajDan(long long int jmbg) const { return jmbg / 100000000000; }
    int DajMjesec(long long int jmbg) const { return (jmbg / 1000000000) % 100; }
    int DajRegiju(long long int jmbg) const { return (jmbg / 10000) % 100; }
    int DajKod(long long int jmbg) const { return (jmbg / 10)%1000; }

    int DajGodinu(long long int jmbg) const;
    int DajZadnji(long long int jmbg) const;

    bool IspravanDatum(int d, int m, int g);
    long long int KreirajJMBG(int d, int m, int g, int s, int p);
    void Obrisi(); 

    public:

        GradjaninBiH &operator=(const GradjaninBiH &l) = delete;
        GradjaninBiH(const GradjaninBiH &gradjanin) = delete;

        GradjaninBiH(std::string ime, long long int jmbg);
        GradjaninBiH(std::string ime, int dan, int mjesec, int godina, int sifra, Pol pol);

        ~GradjaninBiH() { Obrisi(); }

        std::string DajImeIPrezime() const{ return ime; }
        long long int DajJMBG() const{ return jmbg; }
        int DajDanRodjenja() const { return jmbg / 100000000000; }
        int DajMjesecRodjenja() const{ return (jmbg / 1000000000) % 100; }
        int DajGodinuRodjenja() const{ return DajGodinu(jmbg); }
        int DajSifruRegije() const{ return (jmbg / 10000) % 100; }
        Pol DajPol() const{
            int kod = DajKod(jmbg);
            if(kod>=0 && kod<500)
                return Pol::Musko;
            return Pol::Zensko;
        }
        GradjaninBiH* DajPrethodnog() const { return this->prethodni; }

        void PostaviPrethodnog(GradjaninBiH* g){ this->prethodni = g; }

        void PromijeniImeIPrezime(std::string i){
            if(i.empty()) throw std::logic_error("Ime ne moze biti prazno!");
            this->ime = i; }

        void Ispisi() const{
            std::cout << DajImeIPrezime() << " " << DajDanRodjenja() << "." << DajMjesecRodjenja() << "." << DajGodinuRodjenja() << " JMBG: ";
            if(std::fabs(int(std::log10(DajJMBG()) - 11) < 0.0000000001))
                std::cout << "0";
            std::cout << DajJMBG();
        }
        
};

GradjaninBiH* GradjaninBiH::posljednji = nullptr;

bool Stariji(GradjaninBiH &g1, GradjaninBiH &g2){
    int d1 = g1.DajDanRodjenja(), m1 = g1.DajMjesecRodjenja(), god1 = g1.DajGodinuRodjenja();
    int d2 = g2.DajDanRodjenja(), m2 = g2.DajMjesecRodjenja(), god2 = g2.DajGodinuRodjenja();

    if(god1<god2 || (god1 == god2 && m1 < m2) || (god1 == god2 && m1 == m2 && d1 < d2))
        return true;
    return false;
}

int main ()
{
    std::cout << "Unesite broj gradjana: " << std::endl;
    int n;
    std::cin >> n;

    GradjaninBiH **gradjani = new GradjaninBiH*[n]{};

    for(int i=0; i<n; i++){
        std::cout << "Unesite podatke za " << i+1 << ". gradjanina:" << std::endl;
        std::string ime;
        int dan, mjesec, godina, sifra, pol_int;
        std::cout << "Ime i prezime: ";
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::getline(std::cin, ime);
        std::cout << "Datum rodjenja: ";
        std::cin >> dan >> mjesec >> godina;
        std::cout << "Sifra regije: ";
        std::cin >> sifra;
        std::cout << "Pol ( 1-Musko, 2-Zensko ): " << std::endl;
        std::cin >> pol_int;

        Pol pol = Pol::Musko;
        if(pol_int == 2)
            pol = Pol::Zensko;

        try{
            gradjani[i] = new GradjaninBiH(ime, dan, mjesec, godina, sifra, pol); 
        }
        catch(std::logic_error e){
            std::cout << e.what() << ". Molimo ponovite unos." << std::endl << std::endl;
            i--;
        }
        catch(...){
            std::cout << "Nepredvidjen izuzetak!" << std::endl;
            i--;
        }
    }
    
    std::sort(gradjani, gradjani+n, [](GradjaninBiH *g1, GradjaninBiH *g2){return Stariji(*g1, *g2); });

    std::cout << "Gradjani sortirani po starosti: " << std::endl;
    for(int i=0; i<n; i++){
        gradjani[i]->Ispisi();
        std::cout << std::endl;
    } 

    for(int i=0; i<n; i++) delete gradjani[i];
    delete[] gradjani;

    //std::cout << "Kraj! ";

	return 0;
}


int GradjaninBiH::DajGodinu(long long int jmbg) const{
    int godina = (jmbg / 1000000)%1000;

    if(godina >= 0 && godina <= 21) 
        godina += 2000;
    else if(godina >= 921 && godina <= 1000) 
        godina += 1000;

    if(godina < 1921 || godina > 2021)
        throw std::logic_error("JMBG nije validan");

    return godina;
}

int GradjaninBiH::DajZadnji(long long int jmbg) const {
    int d = DajDan(jmbg), m = DajMjesec(jmbg), g = DajGodinu(jmbg), s = DajRegiju(jmbg), p = DajKod(jmbg);
    int c13 = 11 - ( 7*(d/10+g%10) + 6*(d%10+s/10) + 5*(m/10+s%10) + 4*(m%10+p/100) + 3*((g/100)%10+(p/10)%10) + 2*((g/10)%10+p%10) )%11;

    if(c13 == 11) c13 = 0;
        
    return c13;
}

bool GradjaninBiH::IspravanDatum(int d, int m, int g){
    if(((m==1 || m==3 || m==5 || m==7 || m==8 || m==10 || m==12) && d>31) || 
       ((m==4 || m==6 || m==9 || m==11) && d>30)  ||
       ( m==2 && ((Prestupna(g) && d>29) || (!Prestupna(g) && d>28)) ) || 
         m<1 || m>12 || g>2021)
            return false;
    return true;
}

long long int GradjaninBiH::KreirajJMBG(int d, int m, int g, int s, int p){
    if(!IspravanDatum(d, m, g)) throw std::logic_error("Neispravan datum");

    long long int jmbg = 0, d1 = d, m1 = m;
    int c13 = 10;
        
    while(c13 == 10){
        jmbg = d1*100000000000 + m1*1000000000 + (g%1000)*1000000 + s*10000 + p*10;

        c13 = 11 - ( 7*(d/10+g%10) + 6*(d%10+s/10) + 5*(m/10+s%10) + 4*(m%10+p/100) + 3*((g/100)%10+(p/10)%10) + 2*((g/10)%10+p%10) )%11;
            
        if(c13 == 11) c13 = 0;

        if(c13 == 10) jmbg = 0;

        p++;
    }

    jmbg += c13;

    return jmbg;
}

void GradjaninBiH::Obrisi(){
    if(this == posljednji) posljednji = prethodni;
    else{
        auto it = posljednji;
        while(it != nullptr && it->prethodni != this) it = it->prethodni;
        if(it != nullptr) it->prethodni = this->prethodni;
    }
    
}

GradjaninBiH::GradjaninBiH(std::string i, long long int jmbg){

    if(i.empty()) throw std::logic_error("Ime ne moze biti prazno!");

    for(auto it=posljednji; it!=nullptr; it=it->prethodni){
        if(it->jmbg == jmbg)
            throw std::logic_error("Vec postoji gradjanin sa istim JMBG");
    }
    if(!IspravanDatum(DajDan(jmbg), DajMjesec(jmbg), DajGodinu(jmbg)) || 
        DajZadnji(jmbg) != jmbg%10 || DajZadnji(jmbg) == 10)
        throw std::logic_error("JMBG nije validan"); 

    prethodni = posljednji;
    posljednji = this;

    this->ime = i;
    this->jmbg = jmbg;

}

GradjaninBiH::GradjaninBiH(std::string i, int dan, int mjesec, int godina, int sifra, Pol pol){

    if(i.empty()) throw std::logic_error("Ime ne moze biti prazno!");

    if(!IspravanDatum(dan, mjesec, godina) || sifra<0 || sifra>99)
        throw std::logic_error("Neispravni podaci");

    prethodni = posljednji;
    posljednji = this;

    int kod_pola = 0;
    if(pol == Pol::Zensko)
        kod_pola = 500;

    int min = 0;
    if(pol == Pol::Zensko)
        min = 500;

    for(auto it=posljednji; it!=nullptr; it=it->prethodni){
        if(it->DajPol() == pol && it->DajSifruRegije() == sifra && it->DajDanRodjenja() == dan && 
           it->DajMjesecRodjenja() == mjesec && it->DajGodinuRodjenja() == godina){
                min = DajKod(it->jmbg)+1;
                break;
        }
    }

    long long int JMBG = KreirajJMBG(dan, mjesec, godina, sifra, min);

    this->ime = i;
    this->jmbg = JMBG;
}
