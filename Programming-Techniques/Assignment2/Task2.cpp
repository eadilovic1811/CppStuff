//TP 2023/2024: Zadaća 2, Zadatak 2
#include <iostream>
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include <iomanip>
#include <iterator>
#include <vector>
#include <deque>

typedef std::vector<std::vector<int>> intMatrica; 
typedef std::vector<std::vector<double>> doubleMatrica; 

template <typename  Mat1, typename Mat2, typename Fun>
auto GeneraliziraniKroneckerovProizvod(Mat1 &m1, Mat2 &m2, Fun f) -> std::vector<std::vector<decltype(f(m1[0][0], m2[0][0]))>> {
    
    if(std::begin(m1) == std::end(m1) && std::begin(m2) == std::end(m2)){
        throw std::domain_error("Parametri nemaju formu matrice");
    }
    else if(std::begin(m1) == std::end(m1)){
        throw std::domain_error("Prvi parametar nema formu matrice");
    }
    else if(std::begin(m2) == std::end(m2)){
        throw std::domain_error("Drugi parametar nema formu matrice");
    }
    
    int redovi1 = std::distance(std::begin(m1), std::end(m1)), 
        redovi2 = std::distance(std::begin(m2), std::end(m2)),
        kolone1 = std::distance(std::begin(m1[0]), std::end(m1[0])), 
        kolone2 = std::distance(std::begin(m2[0]), std::end(m2[0]));
    int visina = redovi1*redovi2, sirina = kolone1*kolone2;

    std::vector<std::vector<decltype(f(m1[0][0], m2[0][0]))>> m3(visina); 
    int br = 0;
    for(int i=0; i<redovi1; i++){
        double n;
        for(int a=0; a<redovi2; a++){
            for(int j=0; j<kolone1; j++){
                for(int b=0; b<kolone2; b++){
                    if((std::distance(std::begin(m1[i]), std::end(m1[i])) != kolone1 && 
                        std::distance(std::begin(m2[a]), std::end(m2[a])) != kolone2)  || (redovi1==0 && redovi2==0)){
                        throw std::domain_error("Parametri nemaju formu matrice");
                    }
                    else if(std::distance(std::begin(m1[i]), std::end(m1[i])) != kolone1 || redovi1==0){
                        throw std::domain_error("Prvi parametar nema formu matrice");
                    }
                    else if(std::distance(std::begin(m2[a]), std::end(m2[a])) != kolone2 || redovi2==0){
                        throw std::domain_error("Drugi parametar nema formu matrice");
                    }
                    try{
                        n = f(m1[i][j], m2[a][b]);
                        m3.at(br).push_back(n);
                    }
                    catch(...){
                        throw std::runtime_error("Neocekivani problemi pri racunanju");
                    }
                    
                }   
            }
            br++;
        }
    }
    return m3;
}

double f(double x, double y){
    return x*y;
}

int main ()
{
    int m1, n1, m2, n2;
    std::cout << "Unesite dimenzije prve matrice: ";
    std::cin >> m1 >> n1;
    std::cout << "Unesite elemente prve matrice: ";   
    intMatrica mat1(m1);
    for(int i=0; i<mat1.size(); i++){
        for(int j=0; j<n1; j++){
            int n;
            std::cin >> n;
            mat1.at(i).push_back(n);
        }
    }
    std::cout << "Unesite dimenzije druge matrice: ";
    std::cin >> m2 >> n2;
    std::cout << "Unesite elemente druge matrice: ";
    doubleMatrica mat2(m2);
    for(int i=0; i<mat2.size(); i++){
        for(int j=0; j<n2; j++){
            double n;
            std::cin >> n;
            mat2.at(i).push_back(n);
        }
    }

    try{
        auto rez = GeneraliziraniKroneckerovProizvod(mat1, mat2, f);

        std::cout << "Njihov Kroneckerov proizvod glasi: \n";
        for(int i=0; i<rez.size(); i++){
            for(int j=0; j<rez.at(i).size(); j++){
                std::cout << std::setw(4) << rez.at(i).at(j) ;
            }
            std::cout << std::endl;
        }
    }
    catch(std::domain_error e){
        std::cout << e.what();
    }
    catch(...){
        std::cout << "Neocekivani problemi pri racunanju";
    }

    return 0;
}
