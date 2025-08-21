#include <iostream>
#include <stdexcept>

using namespace std;

int nzd(int x, int y){
    if(y == 0) return x;
    return nzd(y,x%y);
}

int fib2_0(int n, int pretprosli = 0, int prosli = 1) {
    if (n <= 0) return pretprosli;
    if (n == 1) return prosli;
    return fib2_0(n - 1, prosli, pretprosli + prosli);
}

int main(){
    std::cout << "NZD(1000000007, 1000) = " << nzd(1000000007, 1000) << std::endl;
    std::cout << "NZD(1000, 350) = " << nzd(1000, 350) << std::endl;
    std::cout << "NZD(25, 100) = " << nzd(25, 100) << std::endl<< std::endl;

    std::cout << "Prvih 15 Fibonaccijevih brojeva: " << std::endl;
    for(int i=1; i<=15; i++){
        std::cout << "Fib(" << i << ") = " << fib2_0(i) << std::endl;
    }
    return 0;
}