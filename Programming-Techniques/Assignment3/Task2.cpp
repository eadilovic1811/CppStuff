//TP 2023/2024: Zadaća 3, Zadatak 2
#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <map>
#include <set>
#include <string>
#include <vector>

typedef std::map<std::string, std::vector<std::string>> Knjiga;
typedef std::pair<std::string, std::tuple<std::string, int, int>> KaoPojam;
typedef std::map<std::string, std::set<std::tuple<std::string, int, int>>> IndeksPojmova;

bool IspravnaRijec(std::string rijec){
    if(rijec.size() == 0)
        return false;
    for(int i=0; i<rijec.size(); i++){
        if(!isalpha(rijec.at(i)) && !isdigit(rijec.at(i)))
            return false;
    }
    return true;
}

IndeksPojmova KreirajIndeksPojmova(Knjiga knjiga){
    IndeksPojmova indeks_pojmova;
    auto it = knjiga.begin();
    std::vector<KaoPojam> vec;
    while(it != knjiga.end()){
        std::string poglavlje = (*it).first;
        for(int j=0; j<knjiga[poglavlje].size(); j++){
            int k=0;
            while(k<knjiga[poglavlje][j].size()){
                while(k<knjiga[poglavlje][j].size() && !isalpha(knjiga[poglavlje][j].at(k)) && !isdigit(knjiga[poglavlje][j].at(k)))
                    k++;
                int pocetak_rijeci = k+1;
                std::string rijec;
                while(k<knjiga[poglavlje][j].size() && (isalpha(knjiga[poglavlje][j].at(k)) || isdigit(knjiga[poglavlje][j].at(k)))){
                    rijec += toupper(knjiga[poglavlje][j].at(k));
                    k++;
                }
                int broj_stranice = j+1;
                if(IspravnaRijec(rijec)){
                    std::tuple<std::string, int, int> tup;
                    std::get<0>(tup) = poglavlje;
                    std::get<1>(tup) = broj_stranice;
                    std::get<2>(tup) = pocetak_rijeci;
                    std::pair<std::string, std::tuple<std::string, int, int>> par;
                    par.first = rijec;
                    std::transform(par.first.begin(), par.first.end(), par.first.begin(), [](char c){return toupper(c);});
                    par.second = tup;
                    vec.push_back(par);
                }
            }
        }
        it++;
    }

    std::sort(vec.begin(), vec.end(), [](KaoPojam par1, KaoPojam par2)
    {return par1.first>par2.first;});

    int i=0;
    while(i<vec.size()){
        std::string trazena_rijec = vec.at(i).first;
        std::set<std::tuple<std::string, int, int>> set_za_dodati;
        while(i<vec.size() && vec.at(i).first == trazena_rijec){
            set_za_dodati.insert(vec.at(i).second);
            i++;
        }
        std::pair<std::string, std::set<std::tuple<std::string, int, int>>> par_za_dodati;
        par_za_dodati.first = trazena_rijec;
        par_za_dodati.second = set_za_dodati;
        indeks_pojmova.insert(par_za_dodati);
    }

    return indeks_pojmova;
}

std::set<std::tuple<std::string, int, int>> PretraziIndeksPojmova(std::string rijec, IndeksPojmova indeks_pojmova){
    for(int i=0; i<rijec.size(); i++){
        if(!isalpha(rijec.at(i)) && !isdigit(rijec.at(i)))
            throw std::domain_error("Neispravna rijec");
        rijec.at(i) = toupper(rijec.at(i));
    }
    auto it = indeks_pojmova.begin();
    std::set<std::tuple<std::string, int, int>> trazeni_set{};
    while(it != indeks_pojmova.end()){
        std::string trazena_rijec = (*it).first;

        if(trazena_rijec == rijec){
            trazeni_set = it->second;
            return trazeni_set;
        }

        it++;
    }
    return trazeni_set;
}

void IspisiTuple(const std::tuple<std::string, int, int> &tup){
    std::cout << std::get<0>(tup) << "/" << std::get<1>(tup) << "/" << std::get<2>(tup);
}

void IspisiIndeksPojmova(const IndeksPojmova &indeks_pojmova){
    auto it = indeks_pojmova.begin();
    while(it != indeks_pojmova.end()){
        std::string rijec = (*it).first;
        std::cout << rijec << ": ";
        int i=0;
        for(std::tuple<std::string, int, int> tup : it->second){
            IspisiTuple(tup);
            i++;
            if(i<(it->second).size())
                std::cout << ", ";
        }
        std::cout << std::endl;
        it++;
    }
}

int main ()
{
    Knjiga knjiga;
    for(int i=0; 1; i++){
        std::string pog;
        std::vector<std::string> stranice;
        std::cout << "Unesite naziv poglavlja:\n";
        getline(std::cin, pog);
        if(pog.size() == 0)
            break;
        for(int j=0; 1; j++){
            std::cout << "Unesite sadrzaj stranice " << j+1 << ":\n";
            std::string str;
            getline(std::cin, str);
            if(str.size() == 0)
                break;
            std::transform(str.begin(), str.end(), str.begin(), [](char c){return toupper(c);});
            stranice.push_back(str);
        }
        std::pair<std::string, std::vector<std::string>> par = std::make_pair(pog, stranice);
        knjiga.insert(par);
    }

    std::cout << std::endl << "Kreirani indeks pojmova:" << std::endl;
    IndeksPojmova indeks_pojmova = KreirajIndeksPojmova(knjiga);
    IspisiIndeksPojmova(indeks_pojmova);
    std::cout << std::endl;

    for(;;){
        std::string rijec;
        std::cout << "Unesite rijec:\n";
        std::getline(std::cin, rijec);
        if(rijec.size() == 0){
            std::cout << "Dovidjenja!";
            return 0;
        }
        std::transform(rijec.begin(), rijec.end(), rijec.begin(), [](char c){return toupper(c);});

        std::set<std::tuple<std::string, int, int>> pojave_rijeci;
        try{
            pojave_rijeci = PretraziIndeksPojmova(rijec, indeks_pojmova);
        }
        catch(std::domain_error e){
            std::cout << e.what() << "!" << std::endl;
            continue;
        }

        if(pojave_rijeci.size() == 0){
            std::cout << "Rijec nije nadjena!" << std::endl;
        }
        else{
            std::cout << "Rijec nadjena na pozicijama: ";
            for(std::tuple<std::string, int, int> tup : pojave_rijeci){
                IspisiTuple(tup);
                std::cout << " ";
            }
            std::cout << std::endl;
        }
    }

    return 0;
}
