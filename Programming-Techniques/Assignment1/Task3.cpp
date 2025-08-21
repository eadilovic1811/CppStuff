//TP 2023/2024: Zadaća 1, Zadatak 3
#include <iostream>
#include <stdexcept>
#include <vector>
#include <string>
#include <limits.h>

bool jeSlovo(char znak){
    if((znak>='A' && znak<='Z') || (znak>='a' && znak<='z'))
        return true;
    return false;
}

bool SadrziZnak(std::string str){
    for(char znak: str){
        if((znak<'0' || znak>'9') && znak!='-')
            return true;
    }
    return false;
}

bool JeIspravan(std::string str){

    std::string max =std::to_string(LONG_LONG_MAX);
    std::string min =std::to_string(LONG_LONG_MIN);

    if(str.at(0) != '-' && (str.length()>max.length() || (str.length()==max.length() && str>max) ))
        return false;

    if(str.at(0) == '-' && (str.length()>min.length() || (str.length()==min.length() && str>min) ))
        return false;    

    return true;
}

long long int MojStoll(std::string str){
    int multiplikator = 1;
    if(str.at(0) == '-')
        multiplikator = -1;
    long long int tezina = 1, broj = 0;
    for(int i=str.length()-1; i>=0; i--){
        if(str.at(i) == '-')
            continue;
        broj = broj + tezina * (str.at(i)-48);
        tezina *= 10;
    }
    broj *= multiplikator;
    return broj;
}

std::vector<long long int> BrojeviUStringu(std::string str){
    std::vector<long long int> vec;
    for(int i=0; i<str.length(); i++){
        int poc = 0, duzina = 0;
        std::string str1;

        if(str.at(i) == '-' || (str.at(i)>='0' && str.at(i)<='9') && i<str.length()){
            poc = i;
            duzina++;
            i++;
            while(i<str.length() && str.at(i)>='0' && str.at(i)<='9'){
                duzina++;
                i++;
            }
            if(i==str.length() || (i<str.length() && !jeSlovo(str.at(i))) ){
                str1 = str.substr(poc, duzina);
                if(i<str.length() && str.at(i) == '-'){
                    i--;
                }
            }
        }

        if(str1.size()>0 && !JeIspravan(str1)){
            throw std::range_error("Prevelik broj");
        }

        if(str1.length()>0 && str1!="-" && !SadrziZnak(str1)){
            long long int n = MojStoll(str1);
            vec.push_back(n);
        }
    }

    return vec;
}


int main ()
{
    std::string rec;
    std::cout << "Unesite string: ";
    getline(std::cin, rec);

    std::vector<long long int> vec;

    try{
        vec = BrojeviUStringu(rec);
    }catch(std::range_error izuzetak){
        std::cout << "PROBLEM: Uneseni string sadrzi prevelik broj!!!" ;
        return 0;
    }

    if(vec.size() == 0)
        std::cout << "Uneseni string ne sadrzi nijedan broj! \n";
    else{
        std::cout << "Brojevi unutar stringa: ";
        for(int i=0; i<vec.size(); i++){
            std::cout << vec.at(i) << " ";
        }
    }

    return 0;
}
