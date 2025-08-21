// 19/31 TESTOVA PROŠLO!!!
//TP 2023/2024: Zadaća 4, Zadatak 5
#include <cctype>
#include <iostream>
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>
#include <map>

class Student{
    int br_indeksa;
    std::string godina, ime, adresa, telefon;

    const static std::vector<std::string> godstd;
    
    static void IzbaciSuvisneRazmake(std::string &s);
    static void IzbaciSveRazmake(std::string &s);
    static bool IspravnaAdresa(std::string &s);
    static bool IspravanTelefon(std::string &s);

    public:
        Student(int indeks, std::string god, std::string i, std::string a, std::string tel);

        int DajIndeks() const{ return br_indeksa; }
        std::string DajGodinuStudija() const { 
            if(godina == "1" || godina == "2" || godina == "3") return (godina + "/B");
            return godina;
        }
        std::string DajImePrezime() const { return ime; }
        std::string DajAdresu() const { return adresa; }
        std::string DajTelefon() const { return telefon; }

        void Ispisi() const {
            std::cout << "Broj indeksa: " << DajIndeks() << std::endl 
                      << "Godina studija: " << DajGodinuStudija() << std::endl
                      << "Ime i prezime: " << DajImePrezime() << std::endl
                      << "Adresa: " << DajAdresu() << std::endl
                      << "Telefon: " << DajTelefon() << std::endl;
        }

};

class Laptop{
    int ev_broj;
    std::string naziv, karakteristike;
    Student *kod_koga_je;

    public:
        Laptop(int broj, std::string ime, std::string kar) : naziv(ime), karakteristike(kar), kod_koga_je(nullptr) {
            if(broj<0) throw std::domain_error("Neispravni parametri");
            ev_broj = broj;
        }

        int DajEvidencijskiBroj() const { return ev_broj; }
        std::string DajNaziv() const { return naziv; }
        std::string DajKarakteristike() const { return karakteristike; }

        void Zaduzi(Student &st){
            if(DaLiJeZaduzen()) throw std::domain_error("Laptop vec zaduzen");
            kod_koga_je = &st;
        }
        void Razduzi(){ if(DaLiJeZaduzen()) kod_koga_je = nullptr; }
        bool DaLiJeZaduzen() const { return (kod_koga_je != nullptr); }
        Student &DajKodKogaJe() {
            if(!DaLiJeZaduzen()) throw std::domain_error("Laptop nije zaduzen");
            return *kod_koga_je;
        }
        Student *DajPokKodKogaJe() {return kod_koga_je; }

        void Ispisi() const {
            std::cout << "Evidencijski broj: " << DajEvidencijskiBroj() << std::endl
                      << "Naziv: " << DajNaziv() << std::endl
                      << "Karakteristike: " << DajKarakteristike() << std::endl;
        }
};

class Administracija{
    std::map<int, Student*> studenti;
    std::map<int, Laptop*> laptopi;

    void Dealociraj();

    public: 
        Administracija(){}
        Administracija(const Administracija &a);
        Administracija(Administracija &&a);
        Administracija operator =(const Administracija &a);
        Administracija &operator =(Administracija &&a);

        ~Administracija() { Dealociraj(); }

        void RegistrirajNovogStudenta(int indeks, std::string god, std::string ime, std::string adresa, std::string tel);
        void RegistrirajNoviLaptop(int broj, std::string ime, std::string kar);

        Student &NadjiStudenta(int indeks);
        Student NadjiStudenta(int indeks) const;
        Laptop &NadjiLaptop(int broj);
        Laptop NadjiLaptop(int broj) const;

        void IzlistajStudente() const;
        void IzlistajLaptope() const;
        
        void ZaduziLaptop(int indeks, int broj);
        int NadjiSlobodniLaptop() const;
        void RazduziLaptop(int broj);

        void PrikaziZaduzenja() const;

};

const std::vector<std::string> Student::godstd{"1", "2", "3", "1/B", "2/B", "3/B", "1/M", "2/M", "1/D", "2/D", "3/D"};


int main ()
{
    int opcija;
    Administracija ad{};
    do{
        std::cout << "Odaberite jednu od sljedecih opcija: " << std::endl
              << "1 - RegistrirajNovogStudenta" << std::endl
              << "2 - RegistrirajNoviLaptop" << std::endl
              << "3 - IzlistajStudente" << std::endl
              << "4 - IzlistajLaptope" << std::endl
              << "5 - NadjiSlobodniLaptop" << std::endl
              << "6 - ZaduziLaptop" << std::endl
              << "7 - RazduziLaptop" << std::endl
              << "8 - PrikaziZaduzenja" << std::endl
              << "K - Kraj programa" << std::endl;

        std::cin >> opcija;

        if(opcija == 1){
            int indeks;
            std::string ime, godina, adresa, telefon;
            std::cout << "Unesite broj indeksa: \n";
            std::cin >> indeks;
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Unesite godinu studija (formata A/X, gdje je A godina studija, a X prima vrijednosti B,M,D, zavisno od studija): \n";
            std::getline(std::cin, godina);
            std::cout << "Unesite ime i prezime studenta: \n";
            std::getline(std::cin, ime);
            std::cout << "Unesite adresu studenta: \n";
            std::getline(std::cin, adresa);
            std::cout << "Unesite broj telefona (formata x/x-x): \n";
            std::getline(std::cin, telefon);
            try{
                ad.RegistrirajNovogStudenta(indeks, godina, ime, adresa, telefon);
                std::cout << "Student uspjesno registrovan!" << std::endl;
            }
            catch(std::domain_error e){
                std::cout << "Izuzetak: " << e.what() << "!" << std::endl;
            }
            catch(...){
                std::cout << "Neocekivan izuzetak!\n";
            }
        }
        else if(opcija == 2){
            int broj;
            std::string ime, kar;
            std::cout << "Unesite evidencijski broj laptopa \n";
            std::cin >> broj;
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Unesite naziv laptopa \n";
            std::getline(std::cin, ime);
            std::cout << "Unesite karakteristike laptopa: \n";
            std::getline(std::cin, kar);
            try{
                ad.RegistrirajNoviLaptop(broj, ime, kar);
                std::cout << "Laptop uspjesno registrovan!" << std::endl;
            }
            catch(std::domain_error e){
                std::cout << e.what() << "!" << std::endl;
            }
            catch(...){
                std::cout << "Neocekivan izuzetak!\n";
            }
        }
        else if(opcija == 3){
            ad.IzlistajStudente();
            std::cout << std::endl;
        }
        else if(opcija == 4){
            ad.IzlistajLaptope();
            std::cout << std::endl;
        }
        else if(opcija == 5){
            int broj;
            try{
                broj = ad.NadjiSlobodniLaptop();
                std::cout << "Slobodan je laptop sa evidencijskim brojem " << broj << std::endl;
            }
            catch(std::domain_error e){
                std::cout << e.what() << "!" << std::endl;
            }
            catch(...){
                std::cout << "Neocekivan izuzetak!\n";
            }
        }
        else if(opcija == 6){
            int indeks, broj;
            std::cout << "Unesite broj indeksa studenta koji zeli zaduziti laptop: \n";
            std::cin >> indeks;
            std::cout << "Unesite evidencijski broj laptopa kojeg student zeli zaduziti: \n";
            std::cin >> broj;
            try{
                ad.ZaduziLaptop(indeks, broj);
                std::cout << "Student sa brojem indeksa " << indeks << " zaduzio je laptop " << broj << std::endl;
            }
            catch(std::domain_error e){
                std::cout << e.what() << "!" << std::endl;
            }
            catch(...){
                std::cout << "Neocekivan izuzetak!\n";
            }
        }
        else if(opcija == 7){
            int broj;
            std::cout << "Unesite evidencijski broj laptopa kojeg student zeli razduziti: \n";
            std::cin >> broj;
            try{
                ad.RazduziLaptop(broj);
                std::cout << "Laptop sa evidencijskim brojem " << broj << " je razduzen " << std::endl;
            }
            catch(std::domain_error e){
                std::cout << e.what() << "!" << std::endl;
            }
            catch(...){
                std::cout << "Neocekivan izuzetak!\n";
            }
        }
        else if(opcija == 8){
            ad.PrikaziZaduzenja();
        }
    }while(opcija>0 && opcija<9);

    return 0;
}

void Student::IzbaciSuvisneRazmake(std::string &s){
    int i=0;
    while(i<s.size() && s.at(i) == ' ') i++;
    s.erase(0, i);
    i=0;
    while(i<s.size()-1){
        if(s.at(i) == ' ' && s.at(i+1) == ' '){
            s.erase(i, 1);
            i--;
        }
        i++;
    }
    if(s.at(i) == ' ') s.erase(i, 1);
}

void Student::IzbaciSveRazmake(std::string &s){
    for(int i=0; i<s.size(); i++){
        if(s.at(i) == ' '){
            s.erase(i, 1);
            i--;
        }
    }
}

bool Student::IspravanTelefon(std::string &s){
    IzbaciSveRazmake(s);
    int i=0;
    
    if(!std::isdigit(s.at(i)) || !std::isdigit(s.at(s.size()-1))) return false;

    while(i<s.size() && std::isdigit(s.at(i))) i++;
    if(i == s.size() || s.at(i) != '/') return false;
    i++;
    
    while(i<s.size() && std::isdigit(s.at(i))) i++;
    if(i >= s.size() || s.at(i) != '-') return false;
    i++;

    if(i>=s.size() || !std::isdigit(s.at(i))) return false;

    while(i<s.size() && std::isdigit(s.at(i))) i++;
    if(i != s.size()) return false;
    
    return true;
}

Student::Student(int indeks, std::string god, std::string i, std::string a, std::string tel){
    IzbaciSuvisneRazmake(i);
    IzbaciSveRazmake(god);
    IzbaciSuvisneRazmake(a);
    if(std::find(godstd.begin(), godstd.end(), god) == godstd.end() ||
       indeks<10000 || indeks>99999 || !IspravanTelefon(tel))
        throw std::domain_error("Neispravni parametri");
    br_indeksa = indeks; godina = god; ime = i; adresa = a; telefon = tel;
}

void Administracija::RegistrirajNovogStudenta(int indeks, std::string god, std::string ime, std::string adresa, std::string tel){
    for(auto it=studenti.begin(); it!=studenti.end(); it++){
        if(it->first == indeks) throw std::domain_error("Student s tim indeksom vec postoji");
    }
    Student* student = new Student(indeks, god, ime, adresa, tel);
    studenti.insert(std::make_pair(indeks, student));
}

void Administracija::RegistrirajNoviLaptop(int broj, std::string ime, std::string kar){
    for(auto it=laptopi.begin(); it!=laptopi.end(); it++){
        if(it->first == broj) throw std::domain_error("Laptop s tim evidencijskim brojem vec postoji");
    }
    Laptop* laptop = new Laptop(broj, ime, kar);
    laptopi.insert(std::make_pair(broj, laptop));
}

Student &Administracija::NadjiStudenta(int indeks){
    auto it = studenti.begin();
    while(it != studenti.end() && it->first != indeks) it++;

    if(it == studenti.end())
        throw std::domain_error("Student nije nadjen");
    return *(it->second);
}

Student Administracija::NadjiStudenta(int indeks) const{
    auto it = studenti.begin();
    while(it != studenti.end() && it->first != indeks) it++;

    if(it == studenti.end())
        throw std::domain_error("Student nije nadjen");
    return *(it->second);
}

Laptop &Administracija::NadjiLaptop(int broj){
    auto it = laptopi.begin();
    while(it != laptopi.end() && it->first != broj) it++;

    if(it == laptopi.end())
        throw std::domain_error("Laptop nije nadjen");
    return *(it->second);
}

Laptop Administracija::NadjiLaptop(int broj) const{
    auto it = laptopi.begin();
    while(it != laptopi.end() && it->first != broj) it++;

    if(it == laptopi.end())
        throw std::domain_error("Laptop nije nadjen");
    return *(it->second);
}

void Administracija::IzlistajStudente() const{
    for(auto it = studenti.begin(); it != studenti.end(); it++){
        it->second->Ispisi();
        std::cout << std::endl;
    }
}

void Administracija::IzlistajLaptope() const{
    for(auto it = laptopi.begin(); it != laptopi.end(); it++){
        it->second->Ispisi();
        if(it->second->DajPokKodKogaJe() != nullptr){
            std::cout << "Zaduzio(la): " << it->second->DajKodKogaJe().DajImePrezime()  
            << " (" << it->second->DajKodKogaJe().DajIndeks() << ")" << std::endl;
        }
        std::cout << std::endl;
    }
}

void Administracija::ZaduziLaptop(int indeks, int broj){
    try{
        Student& s = NadjiStudenta(indeks);
        Laptop& l = NadjiLaptop(broj);
        if(l.DajPokKodKogaJe() != nullptr) throw std::domain_error("Laptop vec zaduzen");
        for(auto it = laptopi.begin(); it != laptopi.end(); it++){
            if(it->second->DajPokKodKogaJe() == &s)
                throw std::domain_error("Student je vec zaduzio laptop");
        }
        l.Zaduzi(s);
    }
    catch(std::domain_error e){
        throw;
    }
    
}

int Administracija::NadjiSlobodniLaptop() const{
    auto it = laptopi.begin();
    while(it != laptopi.end() && it->second->DajPokKodKogaJe() != nullptr) it++;
    if(it == laptopi.end()) throw std::domain_error("Nema slobodnih laptopa");
    return it->second->DajEvidencijskiBroj();
}

void Administracija::RazduziLaptop(int broj){
    auto it = laptopi.begin();
    while(it != laptopi.end() && it->second->DajEvidencijskiBroj() != broj) it++;
    if(it == laptopi.end()) throw std::domain_error("Laptop nije nadjen");
    if(it->second->DajPokKodKogaJe() == nullptr)
        throw std::domain_error("Laptop nije zaduzen");
    it->second->Razduzi();
}

void Administracija::PrikaziZaduzenja() const{
    int zaduzeni = 0;
    for(auto it = laptopi.begin(); it != laptopi.end(); it++){
        if(it->second->DajPokKodKogaJe() !=nullptr){
            std::cout << "Student " << it->second->DajPokKodKogaJe()->DajImePrezime()
                      << " (" << it->second->DajPokKodKogaJe()->DajIndeks() << ") "
                      << "zaduzio/la laptop broj " << it->second->DajEvidencijskiBroj() << std::endl;
            zaduzeni++;
        }
    }
    if(zaduzeni == 0) std::cout << "Nema zaduzenja" << std::endl;
}


Administracija::Administracija(const Administracija &a){
    for(auto it = a.studenti.begin(); it != a.studenti.end(); it++)
        studenti[it->first] = new Student(*it->second);
    for(auto it = a.laptopi.begin(); it != a.laptopi.end(); it++)
        laptopi[it->first] = new Laptop(*it->second);
}

Administracija::Administracija(Administracija &&a){
    for(auto it = a.studenti.begin(); it != a.studenti.end(); it++)
        studenti[it->first] = new Student(*it->second);
    for(auto it = a.laptopi.begin(); it != a.laptopi.end(); it++)
        laptopi[it->first] = new Laptop(*it->second);
    //a.Dealociraj(); ???
}

Administracija &Administracija::operator =(Administracija &&a){
    if(&a != this){
        for(auto it = a.studenti.begin(); it != a.studenti.end(); it++)
            studenti[it->first] = new Student(*it->second);
        for(auto it = a.laptopi.begin(); it != a.laptopi.end(); it++)
            laptopi[it->first] = new Laptop(*it->second);
    }
    return *this;
}

Administracija Administracija::operator =(const Administracija &a){
    if(&a != this){
        for(auto it = a.studenti.begin(); it != a.studenti.end(); it++){
            studenti[it->first] = new Student(*it->second);
        }
        for(auto it = a.laptopi.begin(); it != a.laptopi.end(); it++){
            laptopi[it->first] = new Laptop(*it->second);
        }
    }
    return *this;
}

void Administracija::Dealociraj(){
    for(auto it = studenti.begin(); it != studenti.end(); it++) delete it->second;

    for(auto it = laptopi.begin(); it != laptopi.end(); it++) delete it->second;
}
