// TP 2023/2024: Zadaća 1, Zadatak 2
#include <iostream>
#include <iomanip>
#include <vector>
#include <stdexcept>

typedef std::vector<std::vector<double>> doubleMatrica;
typedef std::vector<double> doubleVektor;

doubleVektor napraviProzor(doubleMatrica mat, int red, int kol, int filter) {
  doubleVektor vec;
  int br1 = red - filter, br2 = kol - filter;
  while (br1 < 0)
    br1++;
  while (br2 < 0)
    br2++;
  int br2_temp = br2;
  while (br1 <= red + filter && br1 < mat.size()) {
    br2 = br2_temp;
    while (br2 <= kol + filter && br2 < mat.at(br1).size()) {
      vec.push_back(mat.at(br1).at(br2));
      br2++;
    }
    br1++;
  }
  return vec;
}

doubleVektor Sortiraj(doubleVektor vec) {
  for (int i = 0; i < vec.size(); i++) {
    for (int j = 1; j < vec.size(); j++) {
      if (vec.at(j - 1) > vec.at(j)) {
        double temp = vec.at(j - 1);
        vec.at(j - 1) = vec.at(j);
        vec.at(j) = temp;
      }
    }
  }
  return vec;
}

double Medijana(doubleVektor vec) {
  vec = Sortiraj(vec);
  if (vec.size() % 2 == 1)
    return vec.at(vec.size() / 2);
  return (vec.at(vec.size() / 2 - 1) + vec.at(vec.size() / 2)) / 2;
}

doubleMatrica MedijanskiFilter(doubleMatrica mat, int filter) {
  if (filter < 0)
    throw std::domain_error("Neispravan red filtriranja");
  doubleMatrica novaMat(mat.size());
  for (int i = 0; i < mat.size(); i++) {
    for (int j = 0; j < mat.at(i).size(); j++) {
      doubleVektor vec = napraviProzor(mat, i, j, filter);
      novaMat.at(i).push_back(Medijana(vec));
    }
  }
  return novaMat;
}

void ispisiMatricu(doubleMatrica mat) {
  for (int i = 0; i < mat.size(); i++) {
    for (int j = 0; j < mat.at(i).size(); j++) {
      std::cout << std::setw(7) << std::fixed << std::setprecision(2)
                << mat.at(i).at(j);
    }
    std::cout << std::endl;
  }
  std::cout.unsetf(std::ios::floatfield);
}

int main() {
  std::cout << "Unesite broj redova i kolona matrice: ";
  int m, n;
  std::cin >> m >> n;
  std::cout << "Unesite elemente matrice: \n";
  doubleMatrica mat(m);
  for (int i = 0; i < m; i++) {
    for (int j = 0; j < n; j++) {
      double element;
      std::cin >> element;
      mat.at(i).push_back(element);
    }
  }
  std::cout << "Unesite red filtriranja: ";
  int filter;
  std::cin >> filter;

  try {
    doubleMatrica novaMat = MedijanskiFilter(mat, filter);
    std::cout << std::endl << "Matrica nakon filtriranja: " << std::endl;
    ispisiMatricu(novaMat);
  } catch (std::domain_error greska) {
    std::cout << "GRESKA: " << greska.what() << "!" << std::endl;
    return 0;
  }

  return 0;
}
