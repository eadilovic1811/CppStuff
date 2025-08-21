//TP 2023/2024: Zadaća 5, Zadatak 2
#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <functional>
#include <stdexcept>
#include <iterator>
#include <vector>


class Berza{
    std::vector<int> cijene;
    int min, max;

    public:
        Berza(int najmanja, int najveca) {
            if(najmanja<0 || najveca<0 || najmanja>najveca)
                throw std::range_error("Ilegalne granicne cijene");
            min = najmanja; max = najveca;
        }
        explicit Berza(int najveca) : min(0) {
            if(najveca<0) throw std::range_error("Ilegalne granicne cijene");
            max = najveca;
        }

        void RegistrirajCijenu(int cijena){
            if(cijena<min || cijena>max) throw std::range_error("Ilegalna cijena");
            cijene.push_back(cijena);
        }
        int DajBrojRegistriranihCijena() const { return cijene.size(); }
        int DajMinimalnuCijenu() const{ 
            if(cijene.size() == 0) throw std::range_error("Nema registriranih cijena");
            return *std::min_element(cijene.begin(), cijene.end()); 
        }
        int DajMaksimalnuCijenu() const{ 
            if(cijene.size() == 0) throw std::range_error("Nema registriranih cijena");
            return *std::max_element(cijene.begin(), cijene.end()); 
        }

        void BrisiSve() { cijene.clear(); }

        bool operator !() { return cijene.size() == 0; }
        const int operator [](int i) const { 
            if(i<=0 || i>cijene.size()) throw std::range_error("Neispravan indeks");
            return cijene[i-1]; 
        }
        Berza &operator ++() { try{ *this += 100; } catch(...) { throw; } return *this; }
        Berza operator ++(int);
        Berza &operator --() { try{ *this -= 100; } catch(...) { throw; } return *this; }
        Berza operator --(int);
        Berza operator -();
        Berza operator +(Berza b);
        Berza operator +(int b);
        Berza operator -(Berza b);
        Berza operator -(int b) { return (*this) + (-b); }
        Berza &operator +=(int b);
        Berza &operator +=(Berza b);
        Berza &operator -=(int b);
        Berza &operator -=(Berza b);
        bool operator ==(const Berza &b) const { return(std::equal(cijene.begin(), cijene.end(), b.cijene.begin(), b.cijene.end())); } 
        bool operator !=(const Berza &b) const { return(!std::equal(cijene.begin(), cijene.end(), b.cijene.begin(), b.cijene.end())); } 

        int DajBrojCijenaVecihOd(int cijena){
            if(!(*this)) throw std::range_error("Nema registriranih cijena");
            return std::count_if(cijene.begin(), cijene.end(), std::bind(std::greater<int>(), std::placeholders::_1, cijena));
        }

        void Ispisi() const;

        friend Berza operator +(int broj, Berza b){ return b+broj; }
        friend Berza operator -(int broj, Berza b){ 
            std::transform(b.cijene.begin(), b.cijene.end(), b.cijene.begin(), std::bind(std::minus<int>(), broj, std::placeholders::_1));
            int najveca = b.DajMaksimalnuCijenu(), najmanja = b.DajMinimalnuCijenu();
            if(najveca > b.max || najmanja < b.min){
                std::transform(b.cijene.begin(), b.cijene.end(), b.cijene.begin(), std::bind(std::plus<int>(), std::placeholders::_1, broj));
                throw std::domain_error("Prekoracen dozvoljeni opseg cijena");
            }
            return b;
        }

};

Berza operator +(int broj, Berza b);
Berza operator -(int broj, Berza b);

void Berza::Ispisi() const{
    std::vector<double> cijene_temp(cijene.size());
    std::copy(cijene.begin(), cijene.end(), cijene_temp.begin());
    std::sort(cijene_temp.begin(), cijene_temp.end(), std::greater<int>());
    std::transform(cijene_temp.begin(), cijene_temp.end(), cijene_temp.begin(), std::bind(std::divides<double>(), std::placeholders::_1, 100.0));
    std::cout << std::setprecision(2) << std::fixed;
    std::ostream_iterator<double> it(std::cout, "\n");
    std::copy(cijene_temp.begin(), cijene_temp.end(), it);
}

Berza Berza::operator -(){
    std::transform(cijene.begin(), cijene.end(), cijene.begin(), 
                   std::bind(std::minus<int>(), std::bind(std::plus<int>(), min, max), std::placeholders::_1)); 
    return *this;
}

Berza Berza::operator +(Berza b){
    if(cijene.size() != b.cijene.size() || min != b.min || max != b.max)
        throw std::domain_error("Nesaglasni operandi");
    Berza izlaz(min, max);
    izlaz.cijene.resize(cijene.size());
    std::transform(cijene.begin(), cijene.end(), b.cijene.begin(), izlaz.cijene.begin(), 
                   std::bind(std::plus<int>(), std::placeholders::_1, std::placeholders::_2));  
    int najveca = izlaz.DajMaksimalnuCijenu(), najmanja = izlaz.DajMinimalnuCijenu();
    if(najveca > max || najmanja < min){
        throw std::domain_error("Prekoracen dozvoljeni opseg cijena");
    }
    return izlaz;
}

Berza Berza::operator +(int b){
    Berza izlaz(min, max);
    izlaz.cijene.resize(cijene.size());
    std::transform(cijene.begin(), cijene.end(), izlaz.cijene.begin(), std::bind(std::plus<int>(), std::placeholders::_1, b));  
    int najveca = izlaz.DajMaksimalnuCijenu(), najmanja = izlaz.DajMinimalnuCijenu();
    if(najveca > max || najmanja < min){
        throw std::domain_error("Prekoracen dozvoljeni opseg cijena");
    }
    return izlaz;
}

Berza Berza::operator -(Berza b){
    if(cijene.size() != b.cijene.size() || min != b.min || max != b.max)
        throw std::domain_error("Nesaglasni operandi");
    Berza izlaz(min, max);
    izlaz.cijene.resize(cijene.size());
    std::transform(cijene.begin(), cijene.end(), b.cijene.begin(), izlaz.cijene.begin(), 
                   std::bind(std::minus<int>(), std::placeholders::_1, std::placeholders::_2));  
    int najveca = izlaz.DajMaksimalnuCijenu(), najmanja = izlaz.DajMinimalnuCijenu();
    if(najveca > max || najmanja < min){
        throw std::domain_error("Prekoracen dozvoljeni opseg cijena");
    }
    return izlaz;
}

Berza &Berza::operator +=(int b){
    Berza izlaz(min, max);
    try{ izlaz = *this + b; }
    catch(std::domain_error e){ throw std::range_error(e.what()); }
    *this = izlaz;
    return *this;
}

Berza &Berza::operator +=(Berza b){
    Berza izlaz(min, max);
    try{ izlaz = *this + b; }
    catch(std::domain_error e){ throw std::range_error(e.what()); }
    *this = izlaz;
    return *this;
}

Berza &Berza::operator -=(int b){
    Berza izlaz(min, max);
    try{ izlaz = *this - b; }
    catch(std::domain_error e){ throw std::range_error(e.what()); }
    *this = izlaz;
    return *this;
}

Berza &Berza::operator -=(Berza b){
    Berza izlaz(min, max);
    try{ izlaz = *this - b; }
    catch(std::domain_error e){ throw std::range_error(e.what()); }
    *this = izlaz;
    return *this;
}

Berza Berza::operator ++(int){
    Berza stari = *this;
    try{ *this += 100; }
    catch(std::domain_error e){ throw std::range_error(e.what()); }
    return stari;
}

Berza Berza::operator --(int){
    Berza stari = *this;
    try{ *this -= 100; }
    catch(std::domain_error e){ throw std::range_error(e.what()); }
    return stari;
}


int main ()
{
    Berza b1(200);
    Berza b2(200);
    Berza b3(200);
    b1.RegistrirajCijenu(40);
    b1.RegistrirajCijenu(30);
    b1.RegistrirajCijenu(60);
    b1.RegistrirajCijenu(80);
    b1.RegistrirajCijenu(10);
    b2.RegistrirajCijenu(50);
    b2.RegistrirajCijenu(20);
    b2.RegistrirajCijenu(90);
    b2.RegistrirajCijenu(100);
    b2.RegistrirajCijenu(70);
    try{ b3 = b2+b1; }
    catch(std::domain_error e){ std::cout << e.what() << std::endl; }
    b3.Ispisi();
    return 0;
}
