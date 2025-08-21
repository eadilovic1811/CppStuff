// TP 2023/2024: Zadaća 3, Zadatak 6
#include <iostream>
#include <list>
#include <memory>
#include <new>
#include <stdexcept>
#include <vector>

struct Distrikt {
  int broj_distrikta;
  std::shared_ptr<Distrikt> sljedeci;
};

std::vector<int> Razbrajanje(int N, int M) {
  if (N <= 0 || M <= 0)
    throw std::domain_error(
        "Broj blokova i korak razbrajanja su pozitivni cijeli brojevi");

  std::shared_ptr<Distrikt> pocetak, prethodni;
  for (int i = 0; i < N; i++) {
    auto novi = std::make_shared<Distrikt>();
    novi->broj_distrikta = i + 1;
    novi->sljedeci = nullptr;
    if (!pocetak)
      pocetak = novi;
    else
      prethodni->sljedeci = novi;
    prethodni = novi;
  }
  prethodni->sljedeci = pocetak;
  auto p = pocetak;
  std::vector<int> vec;
  while (p->sljedeci != p) {

    if (p->broj_distrikta == 1) {
      vec.push_back(p->broj_distrikta);
      p = p->sljedeci;
      prethodni->sljedeci = p;
    }

    for (int i = 0; i < M - 1; i++) {
      prethodni = p;
      p = p->sljedeci;
    }
    prethodni->sljedeci = p->sljedeci;
    vec.push_back(p->broj_distrikta);
    p = prethodni->sljedeci;
  }
  vec.push_back(p->broj_distrikta);
  p->sljedeci = nullptr;
  p = nullptr;
  return vec;
}

int OdabirKoraka(int N, int K) {
  if (N <= 0 || K <= 0 || K > N)
    throw std::domain_error(
        "Broj blokova i redni broj bloka su pozitivni cijeli brojevi i redni "
        "broj bloka ne moze biti veci od broja blokova");

  for (int i = 0; i < N * N; i++) {
    auto vec = Razbrajanje(N, i + 1);
    if (vec.at(N - 1) == K)
      return i + 1;
  }

  return 0;
}

int main() {
  std::cout << "Unesite broj distrikta u gradu: ";
  int N;
  std::cin >> N;
  std::cout << "Unesite redni broj distrikta u kojem se nalazi restoran: ";
  int K;
  std::cin >> K;
  int korak;
  try {
    korak = OdabirKoraka(N, K);
  } catch (std::domain_error e) {
    std::cout << e.what();
    return 0;
  }
  std::cout << "Trazeni korak: " << korak;

  return 0;
}
