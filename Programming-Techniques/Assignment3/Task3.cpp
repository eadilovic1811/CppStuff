//TP 2023/2024: Zadaća 3, Zadatak 3
#include <iostream>
#include <cmath>
#include <iomanip>
#include <stdexcept>
#include <functional>
#include <new>
#include <map>
#include <vector>

template <typename TipElemenata>
struct Matrica{
    char ime_matrice;
    int br_redova, br_kolona;
    TipElemenata **elementi = nullptr;
};

template <typename TipElemenata>
void UnistiMatricu(Matrica<TipElemenata> &mat){
    if(!mat.elementi)
        return;
    for(int i=0; i<mat.br_redova; i++)
        delete[] mat.elementi[i];
    delete[] mat.elementi;
    mat.elementi = nullptr;
}

template <typename TipElemenata>
Matrica<TipElemenata> StvoriMatricu(int br_redova, int br_kolona, char ime = 0){
    Matrica<TipElemenata> mat;
    mat.br_redova = br_redova;
    mat.br_kolona = br_kolona;
    mat.ime_matrice = ime;
    mat.elementi = new TipElemenata*[br_redova]{};
    try{
        for(int i=0; i<br_redova; i++)
            mat.elementi[i] = new TipElemenata[br_kolona]{};
    }
    catch(...){
        UnistiMatricu(mat);
        throw;
    }
    return mat;
}

template <typename TipElemenata>
void UnesiMatricu(Matrica<TipElemenata> &mat){
    for(int i=0; i<mat.br_redova; i++){
        for(int j=0; j<mat.br_kolona; j++){
            std::cout << "M(" << i+1 << "," << j+1 << ") = \n";
            std::cin >> mat.elementi[i][j];
        }
    }
}

template <typename TipElemenata>
void IspisiMatricu(Matrica<TipElemenata> mat, int sirina_ispisa=4, int preciznost=2, bool treba_brisati=false){
    for(int i=0; i<mat.br_redova; i++){
        for(int j=0; j<mat.br_kolona; j++){
            std::cout << std::setw(sirina_ispisa) << std::setprecision(preciznost) << mat.elementi[i][j];
        }
        std::cout << std::endl;
    }
    if(treba_brisati)
        UnistiMatricu(mat);
}

template <typename TipElemenata>
Matrica<TipElemenata> ZbirMatrica(const Matrica<TipElemenata> &m1, const Matrica<TipElemenata> &m2){
    if(m1.br_redova != m2.br_redova || m1.br_kolona != m2.br_kolona)
        throw std::domain_error("Matrice nemaju jednake dimenzije!");
    auto m3 = StvoriMatricu<TipElemenata>(m1.br_redova, m1.br_kolona);
    for(int i=0; i<m1.br_redova; i++){
        for(int j=0; j<m1.br_kolona; j++){
            m3.elementi[i][j] = m1.elementi[i][j] + m2.elementi[i][j];
        }
    }
    return m3;
}

enum class Smjer {Desno, Dolje, Dijagonalno};

typedef std::map<Smjer, std::function<int(int)>> Mapa;

Matrica<int> ProsiriPremaFunkcijama(Matrica<int> &mat, Mapa mapa, int n){
    if(n<1)
        throw std::domain_error("Besmislen parametar");

    int redovi = mat.br_redova, kolone = mat.br_kolona;
    Matrica<int> mat1 = StvoriMatricu<int>(redovi, kolone);

    for(int i=0; i<redovi; i++){
        for(int j=0; j<kolone; j++){
            mat1.elementi[i][j] = mat.elementi[i][j];
        }
    }

    if(n==1 || mapa.size()==0)
        return mat1;

    bool desno = false, dolje = false, dijagonalno = false;
    auto it = mapa.begin();
    while(it != mapa.end()){
        if((*it).first == Smjer::Desno)
            desno = true;
        if((*it).first == Smjer::Dolje)
            dolje = true;
        if((*it).first == Smjer::Dijagonalno)
            dijagonalno = true;
        it++;
    }

    Matrica<int> mat2;

    for(int br=1; br<n; br++){
        UnistiMatricu(mat2);
        if(dijagonalno){
            mat2 = StvoriMatricu<int>(2*redovi, 2*kolone);
            for(int i=0; i<2*redovi; i++){
                for(int j=0; j<2*kolone; j++){
                    if(i<redovi && j<kolone){
                        mat2.elementi[i][j] = mat1.elementi[i][j];
                    }
                    if(i>=redovi && j>=kolone){
                        mat2.elementi[i][j] = mapa[Smjer::Dijagonalno](mat1.elementi[i-redovi][j-kolone]);
                    }
                    if(i<redovi && j>=kolone){
                        mat2.elementi[i][j] = mat1.elementi[i][j-kolone];
                        if(desno)                       
                            mat2.elementi[i][j] = mapa[Smjer::Desno](mat1.elementi[i][j-kolone]);                       
                    }
                    if(i>=redovi && j<kolone){
                        mat2.elementi[i][j] = mat1.elementi[i-redovi][j];
                        if(dolje)                  
                            mat2.elementi[i][j] = mapa[Smjer::Dolje](mat1.elementi[i-redovi][j]);                  
                    }
                }
            }
            redovi*=2;
            kolone*=2;
        }
        else if(desno && dolje){
            mat2 = StvoriMatricu<int>(2*redovi, 2*kolone);
            for(int i=0; i<2*redovi; i++){
                for(int j=0; j<2*kolone; j++){
                    if(i<redovi && j<kolone){
                        mat2.elementi[i][j] = mat1.elementi[i][j];
                    }
                    if(i>=redovi && j>=kolone){
                        mat2.elementi[i][j] = mat1.elementi[i-redovi][j-kolone];;
                    }
                    if(i<redovi && j>=kolone){
                        mat2.elementi[i][j] = mapa[Smjer::Desno](mat1.elementi[i][j-kolone]);                       
                    }
                    if(i>=redovi && j<kolone){
                        mat2.elementi[i][j] = mapa[Smjer::Dolje](mat1.elementi[i-redovi][j]);                       
                    }
                }
            }
            redovi*=2;
            kolone*=2;
        }
        else if(desno){
            mat2 = StvoriMatricu<int>(redovi, 2*kolone);
            for(int i=0; i<redovi; i++){
                for(int j=0; j<2*kolone; j++){
                    if(j<kolone){
                        mat2.elementi[i][j] = mat1.elementi[i][j];
                    }
                    if(j>=kolone){
                        mat2.elementi[i][j] = mapa[Smjer::Desno](mat1.elementi[i][j-kolone]);                       
                    }
                }
            }
            kolone*=2;
        }
        else if(dolje){
            mat2 = StvoriMatricu<int>(2*redovi, kolone);
            for(int i=0; i<2*redovi; i++){
                for(int j=0; j<kolone; j++){
                    if(i<redovi){
                        mat2.elementi[i][j] = mat1.elementi[i][j];
                    }
                    if(i>=redovi){
                        mat2.elementi[i][j] = mapa[Smjer::Dolje](mat1.elementi[i-redovi][j]);                       
                    }
                }
            }
            redovi*=2;
        }
        
        UnistiMatricu(mat1);
        mat1 = StvoriMatricu<int>(redovi, kolone);
        for(int i=0; i<redovi; i++){
            for(int j=0; j<kolone; j++){
                mat1.elementi[i][j] = mat2.elementi[i][j];
            }
        }
    }
    UnistiMatricu(mat1);
    return mat2;
}


int main ()
{
    std::cout << "Unesi broj redova i kolona matrice: ";
    int redovi, kolone;
    std::cin >> redovi >> kolone;
    auto A = StvoriMatricu<int>(redovi, kolone);
    UnesiMatricu(A);
    
    std::cout << "Unesite n: " << std::endl;
    int n;
    std::cin >> n;

    std::map<Smjer, std::function<int(int)>> m{
    {Smjer::Desno, [] (int x) { return x + 1; }},
    {Smjer::Dolje, [] (int x) { return x + 2; }},
    {Smjer::Dijagonalno, [] (int x) { return x + 3; }}
    };

    Matrica<int> prosirena;

    try{
        prosirena = ProsiriPremaFunkcijama(A, m, n);
    }
    catch(std::domain_error e){
        std::cout << e.what();
    }
    catch(...){
        std::cout << "Neka greska!";
    }
    IspisiMatricu(prosirena);
    UnistiMatricu(A);
    UnistiMatricu(prosirena);

    return 0;
}
