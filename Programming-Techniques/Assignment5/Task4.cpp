//TP 2023/2024: Zadaća 5, Zadatak 4
#include <iostream>
#include <fstream>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>
#include <memory>

class Spremnik{
    double tezina;
    std::string naziv_sadrzaja;

    public:

        Spremnik(double t, std::string ime) : tezina(t), naziv_sadrzaja(ime) {}
        virtual ~Spremnik() = default;

        double DajTezinu() const { return tezina; };
        std::string DajIme() const { return naziv_sadrzaja; };
        virtual double DajUkupnuTezinu() const = 0;
        virtual void Ispisi() const = 0;

        virtual Spremnik* DajKopiju() const = 0;
};

class Sanduk : public Spremnik{
    std::vector<double> tezine;

    public:

        Sanduk(double m, std::string ime, std::vector<double> t) : Spremnik(m, ime) { tezine = t; }

        double DajUkupnuTezinu() const override {
            double suma = DajTezinu();
            for(double x : tezine) suma += x;
            return suma;
        }

        void Ispisi() const override {
            std::cout << "Vrsta spremnika: Sanduk" << std::endl << "Sadrzaj: " << DajIme() << std::endl << "Tezine predmeta: ";
            for(double x : tezine) std::cout << x << " ";
            std::cout << "(kg)" << std::endl << "Vlastita tezina: " << DajTezinu() << " (kg)" << std::endl 
                      << "Ukupna tezina: " << DajUkupnuTezinu() << " (kg)" << std::endl;
        }

        virtual Spremnik *DajKopiju() const override { return new Sanduk(*this); }

};

class Vreca : public Spremnik{
    double tezina_sadrzaja;

    public:

        Vreca(double t1, std::string ime, double t2) : Spremnik(t1, ime) { tezina_sadrzaja = t2; }

    	double DajUkupnuTezinu() const override{ return DajTezinu() + tezina_sadrzaja; }

        void Ispisi() const override {
            std::cout << "Vrsta spremnika: Vreca" << std::endl 
                      << "Sadrzaj: " << DajIme() << std::endl 
                      << "Vlastita tezina: " << DajTezinu() << " (kg)" << std::endl 
                      << "Tezina pohranjene materije: " << tezina_sadrzaja << " (kg)" << std::endl 
                      << "Ukupna tezina: " << DajUkupnuTezinu() << " (kg)" << std::endl;
        }

        virtual Spremnik *DajKopiju() const override { return new Vreca(*this); }

};

class Bure : public Spremnik{
    double gustina, zapremina;

    public:

        Bure(double t, std::string ime, double ro, double V) : Spremnik(t, ime) { gustina = ro; zapremina = V; }

        double DajUkupnuTezinu() const override{ return DajTezinu() + gustina * (zapremina/1000); }

        void Ispisi() const override {
            std::cout << "Vrsta spremnika: Bure" << std::endl 
                      << "Sadrzaj: " << DajIme() << std::endl 
                      << "Vlastita tezina: " << DajTezinu() << " (kg)" << std::endl 
                      << "Specificna tezina tecnosti: " << gustina << " (kg/m^3)" << std::endl 
                      << "Zapremina tecnosti: " << zapremina << " (l)" << std::endl 
                      << "Ukupna tezina: " << DajUkupnuTezinu() << " (kg)" << std::endl;
        }

        virtual Spremnik *DajKopiju() const override { return new Bure(*this); }

};

class PolimorfniSpremnik{
    Spremnik *s;

    void Izuzetak() const { if(s == nullptr) throw std::logic_error("Nespecificiran spremnik");}

    public:

        PolimorfniSpremnik() : s(nullptr) { };
        ~PolimorfniSpremnik() { delete s; }
        
        PolimorfniSpremnik(const Spremnik &sp) : s(sp.DajKopiju()) {}
        PolimorfniSpremnik(const PolimorfniSpremnik &sp){
            if(sp.s == nullptr) s = nullptr;
            else s = sp.s->DajKopiju();
        }
        PolimorfniSpremnik(PolimorfniSpremnik &&sp) { s = sp.s; sp.s = nullptr; }
        PolimorfniSpremnik &operator =(const PolimorfniSpremnik &sp){
            Spremnik *s_novi = nullptr;
            if(sp.s != nullptr) s_novi = sp.s->DajKopiju();
            delete s;
            s = s_novi;
            return *this;
        }
        PolimorfniSpremnik &operator =(PolimorfniSpremnik &&sp) { std::swap(s, sp.s); return *this; }

        double DajTezinu() const { Izuzetak(); return s->DajTezinu(); }
        std::string DajIme() const { Izuzetak(); return s->DajIme(); }
        double DajUkupnuTezinu() const { Izuzetak(); return s->DajUkupnuTezinu(); }
        void Ispisi() const { Izuzetak(); s->Ispisi(); }

};

class Skladiste{
    std::vector<std::shared_ptr<Spremnik>> spremnici;

    public:

        Skladiste() {};
        Skladiste operator =(const Skladiste &s);

        Spremnik* DodajSanduk(double m, std::string ime, std::vector<double> t);
        Spremnik* DodajVrecu(double t1, std::string ime, double t2);
        Spremnik* DodajBure(double t, std::string ime, double ro, double V);
        Spremnik* DodajSpremnik(Spremnik* s, bool predaja);
        Spremnik& DajNajlaksi();
        Spremnik& DajNajtezi();

        int BrojPreteskih(int t) const;
        void IzlistajSkladiste() const;
        void BrisiSpremnik(Spremnik *s);
        void UcitajIzDatoteke(std::string ime_datoteke);

};

Skladiste Skladiste::operator =(const Skladiste &s){
    this->spremnici = s.spremnici;
    return *this;
}


Spremnik* Skladiste::DodajSanduk(double m, std::string ime, std::vector<double> t){
    auto novi = std::make_shared<Sanduk>(Sanduk(m, ime, t));
    spremnici.push_back(novi);
    return novi.get();
}

Spremnik* Skladiste::DodajVrecu(double t1, std::string ime, double t2){
    auto novi = std::make_shared<Vreca>(Vreca(t1, ime, t2));
    spremnici.push_back(novi);
    return novi.get();
}

Spremnik* Skladiste::DodajBure(double t, std::string ime, double ro, double V){
    auto novi = std::make_shared<Bure>(Bure(t, ime, ro, V));
    spremnici.push_back(novi);
    return novi.get();
}

Spremnik* Skladiste::DodajSpremnik(Spremnik* s, bool predaja){
    if(!predaja){
        if(auto sanduk = dynamic_cast<Sanduk*>(s)) {
            auto novi = std::make_shared<Sanduk>(*sanduk);
            spremnici.push_back(novi);
            return novi.get();
        }
        if(auto vreca = dynamic_cast<Vreca*>(s)) {
            auto novi = std::make_shared<Vreca>(*vreca);
            spremnici.push_back(novi);
            return novi.get();
        }
        if(auto bure = dynamic_cast<Bure*>(s)) {
            auto novi = std::make_shared<Bure>(*bure);
            spremnici.push_back(novi);
            return novi.get();
        }
    }
    spremnici.push_back(std::shared_ptr<Spremnik> (s));
    return s;
}

void Skladiste::BrisiSpremnik(Spremnik *s){
    for(auto it = spremnici.begin(); it != spremnici.end(); it++){
        if(it->get() == s){
            spremnici.erase(it);
            return;
        }
    }
}

Spremnik& Skladiste::DajNajlaksi(){
    if(spremnici.size() == 0) throw std::range_error("Skladiste je prazno");
    auto najlaksi = spremnici.at(0);
    for(const auto& spremnik : spremnici){
        if(spremnik->DajTezinu() < najlaksi->DajTezinu())
            najlaksi = spremnik;
    }
    return *najlaksi;
}

Spremnik& Skladiste::DajNajtezi(){
    if(spremnici.size() == 0) throw std::range_error("Skladiste je prazno");
    auto najtezi = spremnici.at(0);
    for(const auto& spremnik : spremnici){
        if(spremnik->DajTezinu() > najtezi->DajTezinu())
            najtezi = spremnik;
    }
    return *najtezi;
}

int Skladiste::BrojPreteskih(int t) const{
    int brojac = 0;
    for(const auto& spremnik : spremnici){ if(spremnik->DajUkupnuTezinu() > t) brojac++; }
    return brojac;
}

void Skladiste::IzlistajSkladiste() const{
    auto novi_spremnici = spremnici;
    for(int i=0; i<novi_spremnici.size(); i++){
        for(int j=1; j<novi_spremnici.size(); j++){
            if(novi_spremnici.at(j)->DajUkupnuTezinu() > novi_spremnici.at(j-1)->DajUkupnuTezinu())
                std::swap(novi_spremnici.at(j), novi_spremnici.at(j-1));
        }
    }
    for(const auto& spremnik : novi_spremnici) spremnik->Ispisi();
}

void Skladiste::UcitajIzDatoteke(std::string ime_datoteke){
    Skladiste kopija = *this;
    try{
        std::ifstream datoteka(ime_datoteke);
        if(!datoteka) throw std::logic_error("Trazena datoteka ne postoji");
        spremnici.clear();
        std::logic_error izuzetak("Datoteka sadrzi besmislene podatke");
        std::string red;
        while(std::getline(datoteka, red)){
            if(red.size() < 3 || red.at(1) != ' ') throw izuzetak;
            char tip = red.at(0);
            if(tip != 'S' && tip != 'V' && tip != 'B' || red.at(1) != ' ') throw izuzetak;
            red = red.substr(2);
            if(tip == 'S'){
                double s_tezina, element;
                int broj_elemenata;
                std::vector<double> tezine;
                datoteka >> s_tezina >> broj_elemenata;

                while(datoteka.peek() != '\n' && datoteka.peek() != EOF){
                    datoteka >> element;
                    tezine.push_back(element);
                }
                if(tezine.size() != broj_elemenata) throw izuzetak;
                if(datoteka.bad()) break;
                DodajSanduk(s_tezina, red, tezine);
                datoteka.ignore(1000, '\n');
            }
            else if(tip == 'V'){
                double v_tezina, v_sadrzaj;
                datoteka >> v_tezina >> v_sadrzaj;
                DodajVrecu(v_tezina, red, v_sadrzaj);
                datoteka.ignore(1000, '\n');
            }
            else if(tip == 'B'){
                double b_tezina, b_ro, b_V;
                datoteka >> b_tezina >> b_ro >> b_V;
                if(datoteka.bad()) break;
                DodajBure(b_tezina, red, b_ro, b_V);
                datoteka.ignore(1000, '\n');
            }
        }
        if(!datoteka.eof()) throw std::logic_error("Problemi pri citanju datoteke");
    }
    catch(...){
        *this = kopija;
        throw;
    }
}

int main ()
{
    Skladiste sklad;

    try{
        sklad.UcitajIzDatoteke("ROBA.TXT");
        sklad.IzlistajSkladiste();
    }
    catch(std::logic_error e){ std::cout << e.what() << std::endl << std::endl; }

    return 0;
}