// TP 2023/2024: Zadaća 1, Zadatak 4
#include <cctype>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

bool ispravanKljuc(std::string str) {
  if (str.size() == 0)
    return false;
  for (char znak : str) {
    if (znak < 'A' || znak > 'Z')
      return false;
  }
  return true;
}

bool JeSlovo(char znak) {
  if ((znak >= 'A' && znak <= 'Z') || (znak >= 'a' && znak <= 'z'))
    return true;
  return false;
}

std::string ViginereSifriranje(std::string poruka, std::string kljuc) {
  if (!ispravanKljuc(kljuc))
    throw(std::domain_error("Neispravan kljuc"));

  int j = 0;
  for (int i = 0; i < poruka.length(); i++) {
    if (JeSlovo(poruka.at(i))) {
      char temp = poruka.at(i);
      poruka.at(i) = poruka.at(i) + (kljuc.at(j % kljuc.length()) - 'A');
      if (poruka.at(i) > 'z' || poruka.at(i) < 'A')
        poruka.at(i) -= 26;
      else if (poruka.at(i) > 'Z' && temp >= 'A' && temp <= 'Z')
        poruka.at(i) -= 26;
      j++;
    }
  }

  return poruka;
}

std::string ViginereDesifriranje(std::string poruka, std::string kljuc) {
  if (!ispravanKljuc(kljuc))
    throw(std::domain_error("Neispravan kljuc"));

  int j = 0;
  for (int i = 0; i < poruka.length(); i++) {
    if (JeSlovo(poruka.at(i))) {
      char temp = poruka.at(i);
      poruka.at(i) = poruka.at(i) - kljuc.at(j % kljuc.length()) + 'A';
      if (poruka.at(i) < 'A')
        poruka.at(i) += 26;
      else if (poruka.at(i) < 'a' && temp >= 'a' && temp <= 'z')
        poruka.at(i) += 26;
      j++;
    }
  }

  return poruka;
}

int main() {
  std::string kljuc_1;
  do {
    std::cout << "Unesite kljuc: ";
    std::getline(std::cin, kljuc_1);
    if (!ispravanKljuc(kljuc_1))
      std::cout << "Neispravan kljuc, ponovite unos: \n";
  } while (!ispravanKljuc(kljuc_1));

  std::cout << "Kljuc prihvacen. Unesite poruku: ";
  std::string poruka;
  std::getline(std::cin, poruka);

  std::string sifra = ViginereSifriranje(poruka, kljuc_1);
  std::cout << "Sifrirana poruka: " << sifra << std::endl << std::endl;

  std::string kljuc_2;
  do {
    std::cout << "Pokusajte pogoditi kljuc: ";
    std::getline(std::cin, kljuc_2);
    if (!ispravanKljuc(kljuc_2))
      std::cout << "Niste pogodili kljuc, probajte ponovo! \n";
    else
      std::cout << "Pokusaj desifriranja: "
                << ViginereDesifriranje(sifra, kljuc_2) << std::endl;
    if (kljuc_2 != kljuc_1 && ispravanKljuc(kljuc_2))
      std::cout << "Niste pogodili kljuc, probajte ponovo! \n";
    if (kljuc_2 == kljuc_1)
      std::cout << "Bravo, pogodili ste kljuc!\n";
  } while (kljuc_2 != kljuc_1);

  return 0;
}
