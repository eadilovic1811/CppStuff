//TP 2023/2024: Zadaća 4, Zadatak 1
#include <iostream>
#include <algorithm>
#include <new>
#include <map>
#include <cmath>
#include <stdexcept>

typedef std::pair<double, double> Tacka;
enum Pozicija {GoreLijevo, GoreDesno, DoljeLijevo, DoljeDesno};
enum Smjer {Nalijevo, Nadesno};

const double EPSILON = 0.0000000001;

class Pravougaonik{
    Tacka t1, t2;

    std::map<Pozicija, Tacka> Tjemena() const;

    public:
        Pravougaonik(const Tacka &t1, const Tacka &t2) : t1(t1), t2(t2) {};
        void Postavi(const Tacka &t1, const Tacka &t2) {
            this->t1 = t1;
            this->t2 = t2;
        }
        void Postavi(Pozicija p, const Tacka &t){
            auto mapa = Tjemena();
            Tacka suprotni, trenutni;
            suprotni = t;
            trenutni = mapa[p];
            for(auto it=mapa.begin(); it!=mapa.end(); it++){
                if(it->second.first != trenutni.first && it->second.second != trenutni.second)
                    suprotni = it->second;
            }
            if(suprotni.first == t.first && suprotni.second == t.second){
                for(auto it=mapa.begin(); it!=mapa.end(); it++){
                    if(it->second.first != trenutni.first || it->second.second != trenutni.second)
                        suprotni = it->second;
                }
            }
            Postavi(t, suprotni);
        }
        void Centriraj(const Tacka &t){
            auto stari = DajCentar();
            double dx = t.first - stari.first, dy = t.second - stari.second;
            t1.first += dx;
            t1.second += dy;
            t2.first += dx;
            t2.second += dy;
        }
        Tacka DajTjeme(Pozicija p) const{
            auto mapa = Tjemena();
            return mapa[p];
        }
        Tacka DajCentar() const{
            auto mapa = Tjemena();
            Tacka t;
            t.first = (mapa[Pozicija::DoljeLijevo].first+mapa[Pozicija::DoljeDesno].first)/2;
            t.second = (mapa[Pozicija::DoljeLijevo].second+mapa[Pozicija::GoreLijevo].second)/2;
            if(t.first>-EPSILON && t.first<0)
                t.first *= -1;
            if(t.second>-EPSILON && t.second<0)
                t.second *= -1;
            return t;
        }
        double DajHorizontalnu() const{
            auto mapa = Tjemena();
            return mapa[Pozicija::DoljeDesno].first-mapa[Pozicija::DoljeLijevo].first;
        }
        double DajVertikalnu() const{
            auto mapa = Tjemena();
            return mapa[Pozicija::GoreLijevo].second-mapa[Pozicija::DoljeLijevo].second;
        }
        double DajObim() const{
            return 2*(DajHorizontalnu()+DajVertikalnu());
        }
        double DajPovrsinu() const{
            return DajHorizontalnu()*DajVertikalnu();
        }
        static Pravougaonik Presjek(const Pravougaonik &p1, const Pravougaonik &p2){
            auto mapa1 = p1.Tjemena();
            auto mapa2 = p2.Tjemena();
            double x1min = mapa1[DoljeLijevo].first, x1max = mapa1[DoljeDesno].first, 
                   y1min = mapa1[DoljeLijevo].second, y1max = mapa1[GoreLijevo].second,
                   x2min = mapa2[DoljeLijevo].first, x2max = mapa2[DoljeDesno].first, 
                   y2min = mapa2[DoljeLijevo].second, y2max = mapa2[GoreLijevo].second;

            if(x1min>x2max || y1min>y2max || x2min>x1max || y2min>y1max)
                throw std::domain_error("Pravougaonici se ne presjecaju");

            double xmin = x1min, xmax = x1max, ymin = y1min, ymax = y1max;
            if(x2min > x1min)
                xmin = x2min; 
            if(x2max < x1max)
                xmax = x2max; 
            if(y2min > y1min)
                ymin = y2min; 
            if(y2max < y1max)
                ymax = y2max; 

            Tacka T1 = std::make_pair(xmin, ymin), T2 = std::make_pair(xmax, ymax);

            Pravougaonik puk = Pravougaonik(T1, T2);
            
            return puk;
        }
        void Transliraj(double delta_x, double delta_y){
            t1.first += delta_x;
            t1.second += delta_y;
            t2.first += delta_x;
            t2.second += delta_y;
        }
        void Rotiraj(const Tacka &t, Smjer s);
        void Ispisi() const{
            auto mapa = Tjemena();
            Tacka T1 = mapa[GoreLijevo], T2 = mapa[DoljeDesno];
            std::cout << "{{" << T1.first << "," << T1.second << "},{" << T2.first << "," << T2.second << "}}";
        }
        friend bool DaLiSePoklapaju(const Pravougaonik &p1, const Pravougaonik &p2);
        friend bool DaLiSuPodudarni(const Pravougaonik &p1, const Pravougaonik &p2);
        friend bool DaLiSuSlicni(const Pravougaonik &p1, const Pravougaonik &p2);
};

std::map<Pozicija, Tacka> Pravougaonik::Tjemena() const{

    double xmin = t1.first, xmax = t2.first, ymin = t1.second, ymax = t2.second;
    if(xmin>xmax)
        std::swap(xmin, xmax);
    if(ymin>ymax)
        std::swap(ymin, ymax);

    std::pair<Pozicija, Tacka> par1 = std::make_pair(GoreLijevo, Tacka{xmin, ymax});
    std::pair<Pozicija, Tacka> par2 = std::make_pair(GoreDesno, Tacka{xmax, ymax});
    std::pair<Pozicija, Tacka> par3 = std::make_pair(DoljeLijevo, Tacka{xmin, ymin});
    std::pair<Pozicija, Tacka> par4 = std::make_pair(DoljeDesno, Tacka{xmax, ymin});

    std::map<Pozicija, Tacka> mapa{par1, par2, par3, par4};

    return mapa;

}

void Pravougaonik::Rotiraj(const Tacka &t, Smjer s){
    Tacka stari = DajCentar(), novi;
    double dx = t.first-stari.first, dy = t.second-stari.second;
    if(s == Smjer::Nadesno)
        novi = std::make_pair(t.first-dy, t.second+dx);
    else
        novi = std::make_pair(t.first+dy, t.second-dx);
    double h = DajHorizontalnu(), v = DajVertikalnu();
    t1 = std::make_pair(novi.first-v/2, novi.second-h/2);
    t2 = std::make_pair(novi.first+v/2, novi.second+h/2);
}

bool DaLiSePoklapaju(const Pravougaonik &p1, const Pravougaonik &p2){
    auto T1 = p1.DajTjeme(Pozicija::GoreLijevo);
    auto T2 = p1.DajTjeme(Pozicija::DoljeDesno);
    auto T3 = p2.DajTjeme(Pozicija::GoreLijevo);
    auto T4 = p2.DajTjeme(Pozicija::DoljeDesno);
    if(fabs(T1.first-T3.first)<EPSILON && fabs(T1.second-T3.second)<EPSILON && 
       fabs(T2.first-T4.first)<EPSILON && fabs(T2.second-T4.second)<EPSILON)
       return true;
    return false;
}

bool DaLiSuPodudarni(const Pravougaonik &p1, const Pravougaonik &p2){
    double h1 = p1.DajHorizontalnu(), v1 = p1.DajVertikalnu();
    double h2 = p2.DajHorizontalnu(), v2 = p2.DajVertikalnu();
    if((fabs(h1-h2)<EPSILON && fabs(v1-v2)<EPSILON) ||
       (fabs(h1-v2)<EPSILON && fabs(v1-h2)<EPSILON))
       return true;
    return false;
}

bool DaLiSuSlicni(const Pravougaonik &p1, const Pravougaonik &p2){
    double h1 = p1.DajHorizontalnu(), v1 = p1.DajVertikalnu();
    double h2 = p2.DajHorizontalnu(), v2 = p2.DajVertikalnu();

    if((h1<EPSILON && v1<EPSILON) || (h2<EPSILON && v2<EPSILON) || 
        fabs(h1/h2-v1/v2)<EPSILON || fabs(h1/v2-v1/h2)<EPSILON || 
        ((h1<EPSILON || v1<EPSILON) && (h2<EPSILON || v2<EPSILON)))
        return true;
    return false;
}

int main ()
{
    std::cout << "Unesite n: ";
    int n;
    std::cin >> n;

    Pravougaonik **niz = new Pravougaonik*[n]{};
    
    for(int i=0; i<n; i++){
        std::cout << "Unesite 1. tjeme pravougaonika " << i+1 << ": ";
        double x1, y1;
        std::cin >> x1 >> y1;
        std::cout << "Unesite 2. tjeme pravougaonika " << i+1 << ": ";
        double x2, y2;
        std::cin >> x2 >> y2;
        Tacka t1 = std::make_pair(x1, y1), t2 = std::make_pair(x2, y2);
        try{
            niz[i] = new Pravougaonik(t1, t2);
        }
        catch(std::bad_alloc){
            std::cout << "Nema dovoljno memorije!";
            while(i>=0)
                delete niz[i];
            delete[] niz;
            return 0;
        }
    }

    std::cout << "Unesite podatke za transliranje (dx dy): ";
    double dx, dy;
    std::cin >> dx >> dy;

    std::transform(niz, niz+n, niz, [dx, dy](Pravougaonik* p){
        (*p).Transliraj(dx, dy); 
        (*p).Rotiraj(p->DajCentar(), Smjer::Nadesno);
        return p;});

    std::cout << "Pravougaonici, nakon transformacija:" << std::endl;
    std::for_each(niz, niz+n, [](Pravougaonik* p){(*p).Ispisi(); std::cout << std::endl;});

    Pravougaonik** p = std::max_element(niz, niz+n, [](Pravougaonik* p1, Pravougaonik* p2){return (*p1).DajPovrsinu()<(*p2).DajPovrsinu();});

    std::cout << "Pravougaonik s najvecom povrsinom: ";
    (**p).Ispisi();

    for(int i=0; i<n; i++)
        delete niz[i];
    delete[] niz;

    return 0;

}