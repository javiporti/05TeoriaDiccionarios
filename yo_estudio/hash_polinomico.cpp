#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <set>
#include <random>
#include <cmath>
#include <algorithm>


// (c) EL EJERCICIO: el hash POLINOMICO. Cada caracter pesa distinto segun
//     su POSICION, como los digitos de un numero en base B:
//
//         h("abc") = 'a'*B^2 + 'b'*B^1 + 'c'*B^0
//
//     Calcular las potencias una a una seria O(L^2). La regla de HORNER lo
//     hace en una sola pasada, multiplicando lo acumulado por B antes de
//     sumar el siguiente caracter:
//
//         h = 0
//         para cada caracter c:  h = h * B + c
//
//     ("abc": 0 -> 'a' -> 'a'*B + 'b' -> ('a'*B + 'b')*B + 'c'). Se usa
//     B = 31 (primo e impar; es la base de java.lang.String.hashCode). El
//     resultado DESBORDA enseguida: con unsigned eso no es un error, es
//     aritmetica modulo 2^64, y el hash sigue siendo determinista.
unsigned long long hashPolinomico(const std::string& s, int B=31) {
    // Pista: igual que hashSuma(), pero multiplicando lo acumulado por B
    // ANTES de sumar cada caracter. Usa static_cast<unsigned char>(c) para
    // que los caracteres con acento (negativos en char) no resten.
    //------------------------------------------------------------------------
    unsigned long long h = 0;
    for (unsigned char c : s){
        h = h * B + c;
    }
    return h;
}