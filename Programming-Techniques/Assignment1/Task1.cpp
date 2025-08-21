// TP 2023/2024: Zadaća 1, Zadatak 1
#include <iostream>
#include <cmath>
#include <vector>
#include <array>
#include <stdexcept>

int BrojKvadrata(int n) {
  if (n < 0)
    throw std::domain_error("Broj mora biti nenegativan");
  if (n == 0)
    return 0;
  for (int i = 1; i <= static_cast<int>(std::sqrt(n)); i++) {
    for (int j = i; j <= static_cast<int>(std::sqrt(n)); j++) {
      for (int k = j; k <= static_cast<int>(std::sqrt(n)); k++) {
        if (k * k == n)
          return 1;
        else if (k * k + j * j == n)
          return 2;
        else if (k * k + j * j + i * i == n)
          return 3;
      }
    }
  }
  return 4;
}

enum class TretmanNegativnih {
  IgnorirajZnak,
  Odbaci,
  TretirajKao0,
  PrijaviGresku
};

std::array<std::vector<int>, 5> RazvrstajPoBrojuKvadrata(std::vector<int> vec, TretmanNegativnih tretman) {
  std::array<std::vector<int>, 5> moderniNiz;
  if (tretman == TretmanNegativnih::PrijaviGresku) {
    for (int i = 0; i < vec.size(); i++) {
      if (vec.at(i) < 0)
        throw std::domain_error("Nije predvidjeno razvrstavanje negativnih brojeva");
      moderniNiz.at(BrojKvadrata(vec.at(i))).push_back(vec.at(i));
    }
  } else if (tretman == TretmanNegativnih::IgnorirajZnak) {
    for (int i = 0; i < vec.size(); i++) {
      if (vec.at(i) < 0)
        moderniNiz.at(BrojKvadrata(-vec.at(i))).push_back(vec.at(i));
      else
        moderniNiz.at(BrojKvadrata(vec.at(i))).push_back(vec.at(i));
    }
  } else if (tretman == TretmanNegativnih::Odbaci) {
    for (int i = 0; i < vec.size(); i++) {
      if (vec.at(i) >= 0)
        moderniNiz.at(BrojKvadrata(vec.at(i))).push_back(vec.at(i));
    }
  } else if (tretman == TretmanNegativnih::TretirajKao0) {
    for (int i = 0; i < vec.size(); i++) {
      if (vec.at(i) < 0)
        moderniNiz.at(0).push_back(vec.at(i));
      else
        moderniNiz.at(BrojKvadrata(vec.at(i))).push_back(vec.at(i));
    }
  }

  return moderniNiz;
}

int main() {
  std::cout << "Unesite brojeve (bilo koji ne-broj oznacava kraj): ";
  int n;
  std::vector<int> vec;
  while (std::cin >> n) {
    vec.push_back(n);
  }
  try {
    TretmanNegativnih tretman = TretmanNegativnih::PrijaviGresku;
    auto niz = RazvrstajPoBrojuKvadrata(vec, tretman);
    std::cout << std::endl << "Rezultati razvrstavanja po broju kvadrata:" << std::endl;
    for (int i = 0; i < 5; i++) {
      if (niz.at(i).size() > 0)
        std::cout << i << ": ";
      for (int j = 0; j < niz.at(i).size(); j++) {
        std::cout << niz.at(i).at(j) << " ";
      }
      if (niz.at(i).size() > 0)
        std::cout << std::endl;
    }
  } catch (std::domain_error) {
    std::cout << "Nije podrzano razvrstavanje negativnih brojeva!";
  }
  return 0;
}
