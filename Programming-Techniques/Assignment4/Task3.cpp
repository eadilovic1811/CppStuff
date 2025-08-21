//TP 2023/2024: Zadaća 4, Zadatak 3
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>
#include <initializer_list>

class Datum{
    int dan, mjesec, godina;

    bool IspravanDatum(int d, int m, int g);

    public:
        Datum(int d, int m, int g){ Postavi(d, m, g); };

        void Postavi(int d, int m, int g){
            if(!IspravanDatum(d, m, g))
                throw std::domain_error("Neispravan datum");
            dan = d; mjesec = m; godina = g;
        }

        std::tuple<int, int, int> Ocitaj() const{
            std::tuple<int, int, int> dat;
            std::get<0>(dat) = dan; std::get<1>(dat) = mjesec; std::get<2>(dat) = godina;
            return dat;
        }

        void Ispisi() const{ std::cout << dan << "/" << mjesec << "/" << godina; }

        friend bool Prestupna(int godina);

};

class Vrijeme{
    int sat, minuta;

    public: 
        Vrijeme(int h, int min){ Postavi(h, min); };

        void Postavi(int h, int min){
            if(h<0 || h>23 || min<0 || min>59)
                throw std::domain_error("Neispravno vrijeme");
            sat= h; minuta=min;
        }

        std::pair<int, int> Ocitaj() const { return std::make_pair(sat, minuta); }

        void Ispisi() const{
            if(sat<10) std::cout << "0";
            std::cout << sat << ":";
            if(minuta<10) std::cout << "0";
            std::cout << minuta;

        }

};

class Pregled{
    std::string pacijent;
    Datum dat;
    Vrijeme t;
    
    public:
        Pregled(std::string ime, Datum d, Vrijeme v) : pacijent(ime), dat(d), t(v) {}
        Pregled(std::string ime, int d, int m, int g, int h, int min) : pacijent(ime), dat(Datum(d, m, g)), t(Vrijeme(h, min)) {}

        Pregled &PromijeniPacijenta(std::string ime){
            pacijent = ime;
            return *this;
        }
        Pregled &PromijeniDatum(Datum d){
            auto tup = d.Ocitaj();
            dat = Datum(std::get<0>(tup), std::get<1>(tup), std::get<2>(tup));
            return *this;
        }
        Pregled &PromijeniVrijeme(Vrijeme v){
            t = Vrijeme(v.Ocitaj().first, v.Ocitaj().second);
            return *this;
        }

        void PomjeriDanUnaprijed();
        void PomjeriDanUnazad();

        std::string DajImePacijenta() const { return pacijent; }
        Datum DajDatumPregleda() const { return dat; }
        Vrijeme DajVrijemePregleda() const { return t; }

        void Ispisi() const{
            std::cout << std::setw(30) << std::left << pacijent;
            dat.Ispisi(); std::cout << " "; t.Ispisi(); std::cout << std::endl;
        }

        static bool DolaziPrije(Pregled p1, Pregled p2);

        friend bool Prestupna(int godina);

};

class Pregledi{
    int velicina;
    int kapacitet;
    Pregled **pregledi;

    void Dealociraj();

    public:

        explicit Pregledi(int n) : velicina(0), kapacitet(n), pregledi(new Pregled*[n]) {}
        Pregledi(std::initializer_list<Pregled> lista_pregleda);

        Pregledi (const Pregledi &p); 
        Pregledi (Pregledi &&p);

        Pregledi &operator =(const Pregledi &p);
        Pregledi &operator =(Pregledi &&p);

        ~Pregledi(){Dealociraj();}

        void RegistrirajPregled(std::string ime, Datum d, Vrijeme v);
        void RegistrirajPregled(std::string ime, int d, int m, int g, int h, int min);
        void RegistrirajPregled(Pregled *p);

        int DajBrojPregleda() const { return velicina; }
        int DajBrojPregledaNaDatum(Datum dat) const;

        Pregled DajNajranijiPregled() const;
        Pregled &DajNajranijiPregled();

        void IsprazniKolekciju(){ for(int i=0; i<velicina; i++) delete pregledi[i]; velicina = 0;}
        void ObrisiNajranijiPregled();
        void ObrisiPregledePacijenta(std::string ime);

        void IspisiPregledeNaDatum(Datum dat) const;
        void IspisiSvePreglede() const;

};


int main ()
{
    std::cout << "Unesite maksimalni broj pregleda: ";
    int max;
    std::cin >> max;
    Pregledi p(max);
    for(;;){
        std::cout << "1. Registriraj Pregled" << std::endl << "2. Daj Broj Pregleda" << std::endl
                << "3. Daj Broj Pregleda Na Datum" << std::endl << "4. Daj Najraniji Pregled" << std::endl
                << "5. Obrisi Najraniji Pregled" << std::endl << "6. Obrisi Preglede Pacijenta" << std::endl
                << "7. Ispisi Preglede Na Datum" << std::endl << "8. Ispisi Sve Preglede" << std::endl
                << "9. Isprazni Kolekciju" << std::endl << "10. Izlaz" << std::endl;
        std::cout << "Unesite izbor: ";
        int izbor;
        std::cin >> izbor;
        if(izbor == 1){
            std::cout << "Unesite ime pacijenta: ";
            std::string ime;
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::getline(std::cin, ime);
            std::cout << "Unesite datum i vrijeme pregleda (dan mjesec godina sati minute): ";
            int d, m, g, h, min;
            std::cin >> d >> m >> g >> h >> min;
            try{
            p.RegistrirajPregled(ime, d, m, g, h, min);
            }
            catch(std::domain_error e){
                std::cout << e.what();
            }
            catch(std::range_error e){
                std::cout << e.what() << std::endl;
            }
        }
        else if(izbor == 2){
            std::cout << "Ukupan broj pregleda: " << p.DajBrojPregleda() << std::endl;
        }
        else if(izbor == 3){
            std::cout << "Unesite datum (dan mjesec godina): ";
            int d, m, g;
            std::cin >> d >> m >> g;
            try{
                Datum dat(d, m, g);
                std::cout << "Broj pregleda na datum: " << p.DajBrojPregledaNaDatum(dat) << std::endl;
            }
            catch(std::domain_error e){
                std::cout << e.what();
            }
        }
        else if(izbor == 4){
            try{
                std::cout << "Najraniji pregled: ";
                p.DajNajranijiPregled().Ispisi();
            }
            catch(std::domain_error e){
                std::cout << e.what();
            }
        }
        else if(izbor == 5){
            try{
                p.ObrisiNajranijiPregled();
                std::cout << "Najraniji pregled je obrisan.\n";
            }
            catch(std::exception e){
                std::cout << e.what();
            }
        }
        else if(izbor == 6){
            std::cout << "Unesite ime pacijenta: ";
            std::string ime;
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::getline(std::cin, ime);
            p.ObrisiPregledePacijenta(ime);
            std::cout << "Pregledi za pacijenta " << ime << " su obrisani.\n";
        }
        else if(izbor == 7){
            std::cout << "Unesite datum: ";
            int d, m, g;
            std::cin >> d >> m >> g;
            try{
                Datum dat(d, m, g);
                p.IspisiPregledeNaDatum(dat);
            }
            catch(std::domain_error e){
                std::cout << e.what();
            }
        }
        else if(izbor == 8){
            std::cout << "Svi pregledi:\n";
            p.IspisiSvePreglede();
        }
        else if(izbor == 9){
            p.IsprazniKolekciju();
            std::cout << "Kolekcija ispraznjena.\n";
        }
        else if(izbor == 10){
            std::cout << "Kraj programa.";
            break;
        }
        else{
            std::cout << "Pogresan izbor.\n";
        }
    }
    return 0;
}


bool Prestupna(int godina){
    if((godina%4==0 && godina%100!=0) || godina%400==0)
        return true;
    return false;
}

bool Datum::IspravanDatum(int d, int m, int g){
    if(((m==1 || m==3 || m==5 || m==7 || m==8 || m==10 || m==12) && d>31) || 
       ((m==4 || m==6 || m==9 || m==11) && d>30)  ||
         (m==2 && Prestupna(g) && d>29) || (m==2 && !Prestupna(g) && d>28) || 
         d<1 || m<1 || m>12)
            return false;
    return true;
}

void Pregled::PomjeriDanUnaprijed(){
    std::vector<int> broj_dana{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    auto tup = dat.Ocitaj();
    int d = std::get<0>(tup), m = std::get<1>(tup), g = std::get<2>(tup);
    if(Prestupna(g))
        broj_dana.at(1)++;


    if(d == broj_dana.at(m-1)){
        if(m==12){
            m = 0; g++;
        }
        dat.Postavi(1, m+1, g);
    }
    else{
        dat.Postavi(d+1, m, g);
    }
}

void Pregled::PomjeriDanUnazad(){
    std::vector<int> broj_dana{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    auto tup = dat.Ocitaj();
    int d = std::get<0>(tup), m = std::get<1>(tup), g = std::get<2>(tup);
    
    if(Prestupna(g))
        broj_dana.at(1)++;

    if(d == 1){
        if(m == 1){
            m = 13; g--;
        }
        dat.Postavi(broj_dana.at(m-2), m-1, g);
    }
    else{
        dat.Postavi(d-1, m, g);
    }
}

bool Pregled::DolaziPrije(Pregled p1, Pregled p2){
    auto tup1 = p1.dat.Ocitaj(); auto tup2 = p2.dat.Ocitaj();
    auto par1 = p1.t.Ocitaj(); auto par2 = p2.t.Ocitaj();
    int d1 = std::get<0>(tup1), m1 = std::get<1>(tup1), g1 = std::get<2>(tup1);
    int d2 = std::get<0>(tup2), m2 = std::get<1>(tup2), g2 = std::get<2>(tup2);
    int h1 = par1.first, min1 = par1.second, h2 = par2.first, min2 = par2.second;
    if(g1<g2 || (g1==g2 && m1<m2) || (g1==g2 && m1==m2 && d1<d2) || (g1==g2 && m1==m2 && d1==d2 && h1<h2) ||
      (g1==g2 && m1==m2 && d1==d2 && h1==h2 && min1<min2))
        return true;
    return false;
}

void Pregledi::Dealociraj(){
    for(int i=0; i<velicina; i++)
        delete pregledi[i];
    delete[] pregledi;
}

Pregledi::Pregledi(std::initializer_list<Pregled> lista_pregleda) : 
kapacitet(lista_pregleda.size()), velicina(lista_pregleda.size()), 
pregledi(new Pregled*[lista_pregleda.size()]){
    try{
        int i=0;
        for(const Pregled &p : lista_pregleda){
            pregledi[i++] = new Pregled(p);
        }
    }
    catch(...){
        Dealociraj();
        throw;
    }    
}

Pregledi::Pregledi(const Pregledi &p) :
kapacitet(p.kapacitet), velicina(p.velicina), pregledi(new Pregled *[kapacitet]){
    try{
        for(int i=0; i<velicina; i++)
            pregledi[i] = new Pregled(*p.pregledi[i]);
    }
    catch(...){
        Dealociraj();
        throw;
    }
}

Pregledi::Pregledi(Pregledi &&p) :
kapacitet(p.kapacitet), velicina(p.velicina), pregledi(p.pregledi){
    p.velicina = 0;
    p.pregledi = nullptr;
}

Pregledi &Pregledi::operator =(const Pregledi &p){
    if(&p != this){
        Pregled** novi_pregledi = new Pregled *[p.velicina]{};
        try{
            for(int i=0; i<p.velicina; i++)
                novi_pregledi[i] = new Pregled(*p.pregledi[i]);
        }
        catch(...){
            for(int i=0; i<p.velicina; i++)
                delete novi_pregledi[i];
            delete[] novi_pregledi;
            throw;
        }
        Dealociraj();
        kapacitet = p.kapacitet;
        velicina = p.velicina;
        pregledi = novi_pregledi;   
        for(int i=0; i<p.velicina; i++)
            delete novi_pregledi[i];
        delete[] novi_pregledi;
    }
    return *this;
}

Pregledi &Pregledi::operator =(Pregledi &&p){
    if(&p != this){
        kapacitet = p.kapacitet;
        velicina = p.velicina; 
        pregledi = p.pregledi;
        p.velicina = 0;
        p.pregledi = nullptr;
    }
    return *this;
}

void Pregledi::RegistrirajPregled(Pregled *p){
    if(velicina >= kapacitet)
        throw std::range_error("Dostignut maksimalni broj pregleda");
    pregledi[velicina] = p;
    velicina++;
}

void Pregledi::RegistrirajPregled(std::string ime, Datum d, Vrijeme v){
    if(velicina >= kapacitet)
        throw std::range_error("Dostignut maksimalni broj pregleda");
    pregledi[velicina] = new Pregled(ime, d, v);
    velicina++;
}

void Pregledi::RegistrirajPregled(std::string ime, int d, int m, int g, int h, int min){
    if(velicina >= kapacitet)
        throw std::range_error("Dostignut maksimalni broj pregleda");
    velicina++;
    pregledi[velicina-1] = new Pregled(ime, d, m, g, h, min);
}

int Pregledi::DajBrojPregledaNaDatum(Datum dat) const{
    int broj =  std::count_if(pregledi, pregledi+velicina, [dat](Pregled *p){
        return((*p).DajDatumPregleda().Ocitaj() == dat.Ocitaj());
    });
    return broj;
}

Pregled Pregledi::DajNajranijiPregled() const{
    if(velicina == 0)
        throw std::domain_error("Nema registriranih pregleda");
    return(**std::min_element(pregledi, pregledi+velicina, [](Pregled *p1, Pregled *p2){
        return Pregled::DolaziPrije((*p1), (*p2));
    }));
}
        
Pregled &Pregledi::DajNajranijiPregled(){
    if(velicina == 0)
        throw std::domain_error("Nema registriranih pregleda");
    return(**std::min_element(pregledi, pregledi+velicina, [](Pregled *p1, Pregled *p2){
        return Pregled::DolaziPrije((*p1), (*p2));
    }));
}

void Pregledi::ObrisiNajranijiPregled(){
    if(kapacitet == 0)
        throw std::range_error("Prazna kolekcija");
    Pregled p = DajNajranijiPregled();
    for(int i=0; i<velicina; i++){
        if(pregledi[i]->DajImePacijenta() == p.DajImePacijenta() &&
           pregledi[i]->DajDatumPregleda().Ocitaj() == p.DajDatumPregleda().Ocitaj() &&
           pregledi[i]->DajVrijemePregleda().Ocitaj() == p.DajVrijemePregleda().Ocitaj()){
            for(int j=i+1; j<velicina; j++){
                std::swap(pregledi[j], pregledi[j-1]);
            }
            velicina--;
            delete pregledi[velicina];
        }
    }
}

void Pregledi::ObrisiPregledePacijenta(std::string ime){
    for(int i=0; i<velicina; i++){
        if(pregledi[i]->DajImePacijenta() == ime){
            for(int j=i+1; j<velicina; j++){
                std::swap(pregledi[j], pregledi[j-1]);
            }
            velicina--;
            delete pregledi[velicina];
            i--;
        }
    }
}

void Pregledi::IspisiPregledeNaDatum(Datum dat) const{
    std::vector<Pregled> PreglediNaDatum;
    for(int i=0; i<velicina; i++){
        if(pregledi[i]->DajDatumPregleda().Ocitaj() == dat.Ocitaj()){
            PreglediNaDatum.push_back(*pregledi[i]);
        }
        std::sort(PreglediNaDatum.begin(), PreglediNaDatum.end(), [](Pregled p1, Pregled p2){
            return Pregled::DolaziPrije(p1, p2);
        });
    }
    for(Pregled p : PreglediNaDatum)
        p.Ispisi();
}

void Pregledi::IspisiSvePreglede() const{
    std::vector<Pregled> NoviPregledi;
    for(int i=0; i<velicina; i++){
        NoviPregledi.push_back(*pregledi[i]);
    }
    std::sort(NoviPregledi.begin(), NoviPregledi.end(), [](Pregled p1, Pregled p2){
            return Pregled::DolaziPrije(p1, p2);
        });
    for(Pregled p : NoviPregledi)
        p.Ispisi();    
}
