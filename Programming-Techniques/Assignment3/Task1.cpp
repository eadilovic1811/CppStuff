//TP 2023/2024: Zadaća 3, Zadatak 1
#include <iostream>
#include <cmath>
#include <type_traits>
#include <vector>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <functional>

typedef std::vector<std::pair<double, double>> vektorParova;
const double EPSILON = 0.0000000001;

std::function<double(double)> KubnaInterpolacija(vektorParova tacke){
    std::sort(tacke.begin(), tacke.end(), [](std::pair<double, double> tacka1, std::pair<double, double> tacka2)
    {return tacka1.first<tacka2.first;});

    int vel = tacke.size();

    for(int i=1; i<vel-1; i++){
        if(std::fabs(tacke.at(i-1).first - tacke.at(i).first) < EPSILON)
            throw std::domain_error("Neispravni cvorovi");
    }

    if(vel < 4)
        throw std::domain_error("Nedovoljan broj cvorova");

    return [vel, tacke](double x){
        if(x<tacke.at(0).first-EPSILON || x>tacke.at(tacke.size()-1).first+EPSILON)
            throw std::range_error("Argument izvan opsega");

        if(std::fabs(x - tacke.at(vel-1).first) < EPSILON)
            return tacke.at(vel-1).second;

        int indeks = 1;
        while(indeks < vel-1 && tacke.at(indeks+1).first + EPSILON < x)
            indeks++;
        
        if(indeks == vel-2 || indeks == vel-1){
            indeks = vel-3;
        }

        double suma = 0;

        for(int k=indeks-1; k<=indeks+2; k++){
            double proizvod = tacke.at(k).second;
            for(int j=indeks-1; j<=indeks+2; j++){
                if(j != k)
                    proizvod *= ((x - tacke.at(j).first)/(tacke.at(k).first - tacke.at(j).first));
            }
            suma += proizvod;
        }

        return suma;
        
    };

}

std::function<double(double)> KubnaInterpolacija(std::function<double(double)> f, double xmin, double xmax, double dx){
    if(xmin > xmax || dx < EPSILON)
        throw std::domain_error("Nekorektni parametri");

    vektorParova tacke;
    double min_temp = xmin;
    while(min_temp < xmax+EPSILON){
        std::pair<double, double> tacka;
        tacka.first = min_temp;
        tacka.second = f(min_temp);
        tacke.push_back(tacka);
        min_temp += dx;
    }

    return KubnaInterpolacija(tacke);

}

double fun(double x){
    return x*x + sin(x) + log(x+1);
}

int main ()
{

    std::cout << "Odaberite opciju (1 - unos cvorova, 2 - aproksimacija): \n";
    int opcija;
    std::cin >> opcija;

    if(opcija == 1){
        std::cout << "Unesite broj cvorova: \n";
        int vel;
        std::cin >> vel;
        std::cout << "Unesite cvorove kao parove x y: \n";
        vektorParova cvorovi;
        for(int i=0; i<vel; i++){
            double x, y;
            std::pair<double, double> cvor;
            std::cin >> x >> y;
            cvor.first = x;
            cvor.second = y;
            cvorovi.push_back(cvor);
        }

        std::function<double(double)> f;
        try{
            f = KubnaInterpolacija(cvorovi);
        }
        catch(std::domain_error e){
            std::cout << e.what();
            return 0;
        }
        catch(...){
            return 0;
        }

        for(;;){
            std::string unos;
            std::cout << "Unesite argument (ili \"kraj\" za kraj): \n";
            std::cin >> unos;
            try{
                double x = stod(unos);
                double vrijednost = f(x);
                std::cout << "f(" << x << ") = " << vrijednost << std::endl;
            }
            catch(std::range_error e){
                std::cout << e.what() << "!" << std::endl;
            }
            catch(...){
                return 0;
            }
        }
        
    }
    else if(opcija == 2){
        std::cout << "Unesite krajeve intervala i korak: \n";
        double xmin, xmax, dx;
        std::cin >> xmin >> xmax >> dx;

        std::function<double(double)> f;
        try{
            f = KubnaInterpolacija(fun, xmin, xmax, dx);
        }
        catch(std::domain_error e){
            std::cout << e.what();
            return 0;
        }
        catch(...){
            return 0;
        }

        for(;;){
            std::string unos;
            std::cout << "Unesite argument (ili \"kraj\" za kraj): \n";
            std::cin >> unos;

            try{
                double x = stod(unos);
                double vrijednost = f(x);
                std::cout << "f(" << x << ") = " << fun(x) << " fapprox(" << x << ") = " << vrijednost << std::endl;
            }
            catch(std::range_error e){
                std::cout << e.what() << "!" << std::endl;
            }
            catch(...){
                return 0;
            }
        }
    }

    return 0;
}
