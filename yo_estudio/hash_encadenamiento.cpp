// hash_encadenamiento.cpp  (plantilla de estudio)
// Ejercicios: implementar insertar() y rehash() de TablaHashEncadenada.
//
// Compilar:
//   g++ -std=c++17 -O2 -Wall -o hash_encad hash_encadenamiento.cpp && ./hash_encad

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>

// ----------------------------- Utilidades ---------------------------------
unsigned long long hashPolinomico(const std::string& s) {
    unsigned long long h = 0;
    for (char c : s) h = h * 31 + static_cast<unsigned char>(c);
    return h;
}

bool esPrimo(int x) {
    if (x < 2) return false;
    for (int d = 2; static_cast<long long>(d) * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

int siguientePrimo(int x) {
    while (!esPrimo(x)) x++;
    return x;
}

// ------------------------------- La tabla ---------------------------------
class TablaHashEncadenada {
public:
    explicit TablaHashEncadenada(int m = 7, bool redimensionar = true)
        : cubetas_(m, nullptr), redimensionar_(redimensionar) {}

    ~TablaHashEncadenada() {
        for (Nodo* p : cubetas_) {
            while (p != nullptr) {
                Nodo* aBorrar = p;
                p = p->siguiente;
                delete aBorrar;
            }
        }
    }

    TablaHashEncadenada(const TablaHashEncadenada&) = delete;
    TablaHashEncadenada& operator=(const TablaHashEncadenada&) = delete;

    // ======================= EJERCICIO 1: insertar =========================
    // post: la clave queda asociada a valor (si ya estaba, se sustituye).
    // Pasos:
    //   1. i = indice(clave)
    //   2. Recorrer la lista cubetas_[i]; si algun nodo tiene esa clave,
    //      cambiar su valor y SALIR (return). Suma comparaciones_++ en cada
    //      nodo visitado.
    //   3. Si no estaba: crear un Nodo al PRINCIPIO de cubetas_[i]
    //      (new Nodo{clave, valor, cubetas_[i]}) y n_++.
    //   4. Si redimensionar_ y n_ > ALFA_MAX * cubetas():
    //          rehash(siguientePrimo(2 * cubetas()));
    void insertar(const std::string& clave, int valor) {
        int i = indice(clave); 
        for (Nodo* p = cubetas_[i]; p; p = p -> siguiente){
            if (p->valor == valor){
                p -> valor = valor;
                return;
            }
        cubetas_[i] = new Nodo{clave, valor, cubetas_[i]};
        n_++;
        }
    }
//  -----------------------------------------------------------------------------------------------------

    bool buscar(const std::string& clave, int& valor) const {
        for (Nodo* p = cubetas_[indice(clave)]; p != nullptr; p = p->siguiente) {
            comparaciones_++;
            if (p->clave == clave) { valor = p->valor; return true; }
        }
        return false;
    }

    bool borrar(const std::string& clave) {
        int i = indice(clave);
        Nodo* anterior = nullptr;
        for (Nodo* p = cubetas_[i]; p != nullptr; anterior = p, p = p->siguiente) {
            comparaciones_++;
            if (p->clave == clave) {
                if (anterior == nullptr) cubetas_[i] = p->siguiente;
                else anterior->siguiente = p->siguiente;
                delete p;
                n_--;
                return true;
            }
        }
        return false;
    }

    int tamanio() const { return n_; }
    int cubetas() const { return static_cast<int>(cubetas_.size()); }
    double factorCarga() const { return static_cast<double>(n_) / cubetas(); }
    long long comparaciones() const { return comparaciones_; }
    long long nodosRecolocados() const { return recolocados_; }

    int cadenaMasLarga() const {
        int maxima = 0;
        for (Nodo* p : cubetas_) {
            int largo = 0;
            for (; p != nullptr; p = p->siguiente) largo++;
            maxima = std::max(maxima, largo);
        }
        return maxima;
    }

    void imprimir() const {
        for (int i = 0; i < cubetas(); i++) {
            std::cout << "    [" << std::setw(2) << i << "] ";
            for (Nodo* p = cubetas_[i]; p != nullptr; p = p->siguiente)
                std::cout << "-> " << p->clave << ' ';
            std::cout << '\n';
        }
    }

private:
    struct Nodo {
        std::string clave;
        int valor;
        Nodo* siguiente;
    };

    // Invariante: todo nodo de cubetas_[i] cumple
    //     hashPolinomico(nodo->clave) % cubetas() == i
    std::vector<Nodo*> cubetas_;
    int n_ = 0;
    bool redimensionar_;
    mutable long long comparaciones_ = 0;
    long long recolocados_ = 0;
    static constexpr double ALFA_MAX = 1.0;

    int indice(const std::string& clave) const {
        return static_cast<int>(hashPolinomico(clave) % cubetas_.size());
    }

    // ======================== EJERCICIO 2: rehash ==========================
    // Pasar a nuevoM cubetas SIN perder claves. No new ni delete: los nodos
    // se REENLAZAN.
    // Pasos:
    //   1. std::vector<Nodo*> nuevas(nuevoM, nullptr);
    //   2. Para cada lista de cubetas_, para cada nodo p:
    //        - guardar p->siguiente ANTES de tocar nada,
    //        - j = hashPolinomico(p->clave) % nuevoM,
    //        - p->siguiente = nuevas[j]; nuevas[j] = p;   (al principio)
    //        - recolocados_++
    //   3. cubetas_.swap(nuevas);

    //==== NOTA NUESTRA: IMPORTANTE!!! ===============================================================================
    //----------------------------------------------------------------------------------------------------------------
    //teniamos pensado hacer este ejercicio con un doble for anidado en lugar de un while 
    //dentro del for, sin embargo, esto no podemos hacerlo asi ya que el 3er elemento del for
    // (el avance) se ejecuta DESPUES del cuerpo del for, por tanto, la linea de 
    //'p -> siguiente = nuevas[j];' hace que p salte a la nueva lista en vez de al siguiente nodo viejo.
        //========================================================================================================
    void rehash(int nuevoM) {
        std::vector<Nodo*> nuevas(nuevoM, nullptr);
        for (Nodo*p : cubetas_){
            while(p != nullptr){
                Nodo* sig = p -> siguiente; //guardamos el nodo siguiente de p de la lista vieja
                int j = hashPolinomico(p->clave) % nuevoM;
                p -> siguiente = nuevas[j];
                nuevas[j] = p;
                recolocados_++;
                p = sig;
            }
        }
        cubetas_.swap(nuevas);
    }
};

// --------------------------------- Prueba ---------------------------------
int main() {
    std::cout << std::boolalpha;
    const std::vector<std::string> diez = {"sol", "mar", "luz", "casa", "mesa",
                                           "pelo", "rio", "pan", "tren", "nube"};

    TablaHashEncadenada t(7, true);
    for (std::size_t i = 0; i < diez.size(); i++) {
        int antes = t.cubetas();
        t.insertar(diez[i], static_cast<int>(i));
        if (t.cubetas() != antes)
            std::cout << "rehash al insertar '" << diez[i] << "': "
                      << antes << " -> " << t.cubetas() << " cubetas\n";
    }
    t.imprimir();
    std::cout << "n=" << t.tamanio() << "  m=" << t.cubetas()
              << "  alfa=" << std::fixed << std::setprecision(2) << t.factorCarga()
              << "  cadena mas larga=" << t.cadenaMasLarga()
              << "  recolocados=" << t.nodosRecolocados() << '\n';

    // Ninguna clave debe haberse perdido tras los rehash.
    bool todas = true;
    for (std::size_t i = 0; i < diez.size(); i++) {
        int v = -1;
        if (!t.buscar(diez[i], v) || v != static_cast<int>(i)) todas = false;
    }
    std::cout << "todas las claves encontradas con su valor: " << todas << '\n';

    // Reinsertar una clave existente: sustituye el valor y no cambia n.
    t.insertar("sol", 99);
    int v = 0;
    t.buscar("sol", v);
    std::cout << "sol=99 -> " << v << "  n sigue en " << t.tamanio() << '\n';
}
