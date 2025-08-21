#include<iostream>
#include<fstream>
#include<algorithm>
#include<stdexcept>
#include<ctime>
#include<string>
#include<vector>
#include<array>

using namespace std;

//BUBBLE SORT
template<typename Tip>
void bubble_sort(Tip* niz, int vel){
    for(int i=0; i<vel; i++){
        for(int j=0; j<vel-i-1; j++){
            if(niz[j]>niz[j+1]){
                std::swap(niz[j], niz[j+1]);
            }
        }
    }
} 

//SELECTION SORT
template<typename Tip>
void selection_sort(Tip* niz, int vel){
    for(int i=0; i<vel; i++){
        int min_indeks = i;
        for(int j=i; j<vel; j++){
            if(niz[j] < niz[min_indeks])
                min_indeks = j;
        }
        std::swap(niz[i], niz[min_indeks]);
    }
}

//QUICK SORT SA POMOCNIM FUNKCIJAMA
template<typename Tip>
int Particija(Tip* niz, int lijevo, int desno) {
    auto pivot = niz[desno-1];
    int i = lijevo - 1;

    for (int j = lijevo; j < desno-1; j++) {
        if (niz[j] < pivot) {
            i++;
            std::swap(niz[i], niz[j]);
        }
    }
    i++;
    std::swap(niz[i], niz[desno-1]);
    return i;
}

template<typename Tip>
void quick_sort_pomocna(Tip* niz, int lijevo, int desno) {
    if (desno - lijevo <= 1) return;
    int pivot = Particija(niz, lijevo, desno);
    quick_sort_pomocna(niz, lijevo, pivot);
    quick_sort_pomocna(niz, pivot + 1, desno);
}

template<typename Tip>
void quick_sort(Tip* niz, int vel) {
    quick_sort_pomocna(niz, 0, vel);
}

//MERGE SORT SA POMOCNOM FUNKCIJOM
template<typename Tip>
void Spoji(Tip* lijevi, int vel1, Tip* desni, int vel2, Tip* odredisni, int vel) {
    int br1 = 0, br2 = 0, br = 0;

    while(br1 < vel1 && br2 < vel2){
        if(lijevi[br1] < desni[br2]){
            odredisni[br] = lijevi[br1];
            br++;
            br1++;
        }
        else{
            odredisni[br] = desni[br2];
            br++;
            br2++;
        }
    }

    while(br1 < vel1){
        odredisni[br] = lijevi[br1];
        br++;
        br1++;
    }

    while(br2 < vel2){
        odredisni[br] = desni[br2];
        br++;
        br2++;
    }
}

template<typename Tip>
void merge_sort(Tip* niz, int vel) {
    if(vel <= 1) return;

    const int vel1 = vel / 2;
    const int vel2 = vel - vel1;
    Tip* lijevi = new Tip[vel1];
    Tip* desni = new Tip[vel2];
    int j=0;

    for(int i=0; i<vel; i++){
        if(i<vel1){
            lijevi[i] = niz[i];
        }
        else{
            desni[j] = niz[i];
            j++;
        }
    }

    merge_sort(lijevi, vel1);
    merge_sort(desni, vel2);
    Spoji(lijevi, vel1, desni, vel2, niz, vel);

    delete[] lijevi;
    delete[] desni;
}

//INSERTION SORT
template<typename Tip>
void insertion_sort(Tip* niz, int vel){
    for (int i = 1; i < vel; i++) {
        int trenutniElement = niz[i];
        int indeks = i - 1;

        while (indeks >= 0 && niz[indeks] > trenutniElement) {
            niz[indeks + 1] = niz[indeks];
            indeks--;
        }
        
        niz[indeks + 1] = trenutniElement;
    }
}

//COUNTING SORT ZA CIJELE BROJEVE
void counting_sort(int* niz, int vel) {
    int min = INT32_MAX, max = INT32_MIN;
    for(int i=0; i<vel; i++){
        if(niz[i] < min) min = niz[i];
        if(niz[i] > max) max = niz[i];
    }
    std::vector<int> c(max - min + 1, 0);
    int* b = new int[vel];
    for(int i=0; i<vel; i++)
        c.at(niz[i] - min)++;
    for(int i=1; i < max - min + 1; i++)
        c.at(i) += c.at(i-1);
    for(int i=vel-1; i>=0; i--){
        c.at(niz[i]-min)--;
        b[c.at(niz[i]-min)] = niz[i];
    }

    for(int i=0; i<vel; i++){
        niz[i] = b[i];
    }

    delete[] b;
}

//RADIX SORT ZA CIJELE BROJEVE
void radix_sort(int* niz, int vel) {
    int max = niz[0];
    for(int i=0; i<vel; i++){
        if(niz[i] > max) max = niz[i];
    }

    for(int exp = 1; max / exp > 0; exp *= 10){

        std::vector<std::vector<int>> pomocni1{{}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
        std::vector<std::vector<int>> pomocni2{{}, {}, {}, {}, {}, {}, {}, {}, {}, {}};

        for(int i=0; i<vel; i++){
            if(niz[i] >= 0){
                int cifra = (niz[i] / exp) % 10;
                pomocni1.at(cifra).push_back(niz[i]);
            }
            else{
                int cifra = ((niz[i] / exp) * (-1)) % 10;
                pomocni2.at(cifra).push_back(niz[i]);
            }
        }

        int indeks = 0;
        for (int i = 9; i >= 0; i--) {
            for (int j = 0; j < pomocni2.at(i).size(); j++) {
                niz[indeks] = pomocni2.at(i).at(j);
                indeks++;
            }
        }
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < pomocni1.at(i).size(); j++) {
                niz[indeks] = pomocni1.at(i).at(j);
                indeks++;
            }
        }
    }

}

// POMOCNE FUNKCIJE U GOMILI ZA PRISTUP RODITELJU I DJECI CVORA NA PROSLIJEDJENOM INDEKSU
int roditelj(int indeks){
    return (indeks-1)/2;
}

int lijevoDijete(int indeks){
    return 2*indeks + 1;
}

int desnoDijete(int indeks){
    return 2*indeks + 2;
}

// FUNKCIJA KOJA PROVJERAVA JE LI NEKI ELEMENT LIST U GOMILI
bool jeLiList(int indeks, int velicina){
    return indeks >= velicina/2 && indeks < velicina;
}

// POMOCNE FUNKCIJE ZA POPRAVLJANJE GOMILE
void popraviDolje(std::vector<int> &v, int indeks, int velicina){
    while(!jeLiList(indeks, velicina)){
        int veci = lijevoDijete(indeks);
        if(desnoDijete(indeks) < velicina && v.at(desnoDijete(indeks)) > v.at(veci))
            veci = desnoDijete(indeks);
        if(v.at(indeks) > v.at(veci))
            return;
        std::swap(v.at(indeks), v.at(veci));
        indeks = veci;
    }
}

// GOMILA
void stvoriGomilu(std::vector<int> &v){
    for(int i = v.size()/2 - 1; i >= 0; i--)
        popraviDolje(v, i, v.size());
}

// HEAP SORT
void heapSort(std::vector<int> &v){
    stvoriGomilu(v);
    int vel = v.size();

    for (int i = v.size() - 1; i > 0; i--) {
        std::swap(v[0], v[i]);
        popraviDolje(v, 0, i);
    }
}

//FUNKCIJA ZA UCITAVANJE NIZA IZ DATOTEKE
void ucitaj(std::string filename, int*& niz, int &vel){

    std::ifstream ulaz(filename);
    if (!ulaz) {
        niz = nullptr;
        vel = 0;
        throw std::domain_error("Greska pri otvaranju datoteke: " + filename);
        return;
    }

    std::vector<int> pomocni;

    int broj;
    while (ulaz >> broj) {
        pomocni.push_back(broj);
    }

    vel = pomocni.size();

    niz = new int[vel];
    for (int i = 0; i < vel; i++) {
        niz[i] = pomocni.at(i);
    }
}

//FUNKCIJA ZA UPISIVANJE RANDOM NIZA U DATOTEKU
void generisi(std::string filename, int vel){

    std::srand(static_cast<unsigned>(std::time(0)));
    const int min = -1000000, max = 1000000;
    std::vector<int> upis;
    for(int i = 0; i < vel; i++) {
        int random = std::rand() % (max - min + 1) + min;
        upis.push_back(random);
    }

    std::ofstream izlaz(filename);
    if (!izlaz) {
        throw std::domain_error("Greska pri otvaranju datoteke: " + filename);
        return;
    }

    for(int i=0; i<upis.size(); i++){
        izlaz << upis.at(i) << ' ';
        if(i%10 == 9) izlaz << '\n';
    }
}

//GLAVNA FUNKCIJA ZA TESTIRANJE ISPRAVNOSTI RADA OSTALIH FUNKCIJA
void Test(std::string& ulaz, std::string& izlaz, int*& niz, int& vel){
    std::cout << "Unesite naziv ulaznog fajla: " << std::endl;
    std::cin >> ulaz;
    std::cout << "Unesite naziv izlaznog fajla: " << std::endl;
    std::cin >> izlaz;
    std::cout << "Unesite velicinu niza: " << std::endl;
    std::cin >> vel;
    generisi(ulaz, vel);
    ucitaj(ulaz, niz, vel);
    int opcija = -1;
    while(opcija < 1 || opcija > 9){
        std::cout <<    "Odaberite algoritam za sortiranje." << std::endl <<
                        "Unesite jednu od sljedecih opcija: " << std::endl <<
                        "1 za bubble sort" << std::endl <<
                        "2 za selection sort" << std::endl <<
                        "3 za quick sort" << std::endl <<
                        "4 za merge sort" << std::endl <<
                        "5 za insertion sort" << std::endl <<
                        "6 za counting sort" << std::endl <<
                        "7 za radix sort" << std::endl <<
                        "8 za heap sort" << std::endl <<
                        "9 za std::sort" << std::endl;
        std::cin >> opcija;
        if(opcija < 1 || opcija > 9) std::cout << "Pogresan unos" << std::endl;
    }

    try{ 
        int ukvrijeme;
        clock_t vrijeme2;
        clock_t vrijeme1 = clock();

        if(opcija == 1) bubble_sort(niz, vel);
        else if(opcija == 2) selection_sort(niz, vel);
        else if(opcija == 3) quick_sort(niz, vel);
        else if(opcija == 4) merge_sort(niz, vel);
        else if(opcija == 5) insertion_sort(niz, vel);
        else if(opcija == 6) counting_sort(niz, vel);
        else if(opcija == 7) radix_sort(niz, vel);
        else if(opcija == 9) std::sort(niz, niz+vel);
        else if(opcija == 8){
            std::vector<int> pomocni;
            for(int i=0; i<vel; i++)
                pomocni.push_back(niz[i]);
            
            vrijeme1 = clock();

            heapSort(pomocni);

            vrijeme2 = clock();
            ukvrijeme = (vrijeme2 - vrijeme1) / (CLOCKS_PER_SEC / 1000);

            for(int i=0; i<vel; i++)
                niz[i] = pomocni.at(i);
        }

        if(opcija != 8){
            vrijeme2 = clock();
            ukvrijeme = (vrijeme2 - vrijeme1) / (CLOCKS_PER_SEC / 1000);
        }
        std::cout << "Vrijeme izvrsenja: " << ukvrijeme << " ms." << std::endl;
    }
    catch(std::domain_error e){ std::cout << e.what(); }


    for(int i=0; i<vel-1; i++){
        if(niz[i] > niz[i+1]){
            std::cout << "GRESKA PRI SORTIRANJU!" << std::endl;
            return;
        }
    }

    std::cout << "NIZ JE USPJESNO SORTIRAN!" << std::endl;

    std::ofstream izlazni_fajl(izlaz);
    if (!izlazni_fajl) {
        throw std::domain_error("Greska pri otvaranju datoteke: " + izlaz);
        return;
    }

    for(int i=0; i<vel; i++){
        izlazni_fajl << niz[i] << ' ';
        if(i%10 == 9) izlazni_fajl << '\n';
    }

    return;
    
}

int main(){

    std::string ulazni_fajl, izlazni_fajl;
    int vel;
    int* niz = nullptr;

    Test(ulazni_fajl, izlazni_fajl, niz, vel);

    return 0;

}