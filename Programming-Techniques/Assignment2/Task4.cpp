//TP 2023/2024: Zadaća 2, Zadatak 4
#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>

template <typename Tip>
bool Kriterij(const std::vector<Tip> &vec1, const std::vector<Tip> &vec2){
    if(*std::max_element(vec1.begin(), vec1.end()) == *std::max_element(vec2.begin(), vec2.end()))
        return vec1>vec2;
    return *std::max_element(vec1.begin(), vec1.end()) > *std::max_element(vec2.begin(), vec2.end());
}

template <typename Tip>
void SortirajPoDobrotiRedova(std::vector<std::vector<Tip>> &mat){
    std::sort(mat.begin(), mat.end(), Kriterij<Tip>); 
}

int main ()
{
    std::cout << "Unesite elemente (* za kraj reda, * na pocetku reda za kraj unosa): \n";
    std::vector<std::vector<int>> matrica;

    std::string unos;
    for(;;){
        std::vector<int> red;
        for(;;){
            std::cin >> unos;
            if(unos.at(0)<'0' || unos.at(0)>'9')
                break;
            else
                red.push_back(std::stoi(unos));
        }
        if(red.size()>0)
            matrica.push_back(red);
        else  
            break;
    }

    SortirajPoDobrotiRedova(matrica);

    std::cout << "Matrica nakon sortiranja: " << std::endl;
    for(int i=0; i<matrica.size(); i++){
        for(int j=0; j<matrica.at(i).size(); j++){
            std::cout << matrica.at(i).at(j) << " ";
        }
        std::cout << std::endl;
    }

    std::cout << "Unesite elemente sekvence koja se trazi (* za kraj reda): \n";
    std::vector<int> trazeni_red;
    for(;;){
        std::cin >> unos;
        if(unos.at(0)<'0' || unos.at(0)>'9')
            break;
        else
            trazeni_red.push_back(std::stoi(unos));
    }

    auto it = std::lower_bound(matrica.begin(), matrica.end(), trazeni_red, Kriterij<int>);

    int udaljenost = std::distance(matrica.begin(), it) + 1;

    if(*(it) == trazeni_red)
        std::cout << std::endl << "Trazena sekvenca se nalazi u " << udaljenost << ". redu (nakon sortiranja)";
    else  
        std::cout << std::endl << "Trazena sekvenca se ne nalazi u matrici";

    return 0;
}
