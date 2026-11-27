// hash_direccionamiento_abierto.cpp  (plantilla de estudio)
//--------------------- NOTAS NUESTRAS ------------------------//
//- El tipo 'Casillas' NO es un puntero -> no poner '*' sino '&'
//- 'casillas_' es u n vectort -> no hace falta recorrerlo es O(1)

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
// Sondeo lineal: casilla k-esima = (h(c) + k) mod m.
class TablaHashAbierta {
public:
    explicit TablaHashAbierta(int m = 11, bool redimensionar = true)
        : casillas_(m), redimensionar_(redimensionar) {}

    void insertar(const std::string& clave, int valor) {
        int m = cubetas();
        int i = inicio(clave);
        int primeraLapida = -1, hueco = -1;
        for (int k = 0; k < m; k++, i = (i + 1) % m) {
            sondeos_++;
            Casilla& c = casillas_[i];
            if (c.estado == Estado::VACIA) { hueco = i; break; }   // no esta: aqui se acaba
            if (c.estado == Estado::BORRADA) {
                if (primeraLapida == -1) primeraLapida = i;  // reutilizable... si no esta
            } else if (c.clave == clave) {
                c.valor = valor;                             // ya estaba: sustituir
                return;
            }
        }
        // No estaba. Va a la primera lapida del camino, o al hueco vacio.
        if (primeraLapida != -1) {
            i = primeraLapida;
            lapidas_--;
        } else if (hueco != -1) {
            i = hueco;
        } else {
            return;   // tabla LLENA: solo puede pasar con redimensionar_ == false
        }
        casillas_[i] = Casilla{clave, valor, Estado::OCUPADA};
        n_++;
        if (redimensionar_ && n_ + lapidas_ > ALFA_MAX * m) rehash(siguientePrimo(2 * m));
    }

    bool buscar(const std::string& clave, int& valor) const {
        int pos = posicionDe(clave);
        if (pos == -1) return false;
        valor = casillas_[pos].valor;
        return true;
    }











    // ======================= EJERCICIO: borrar con lapida ==================
    // post: si la clave estaba, queda borrada y devuelve true; si no, false.
    // NO dejar la casilla VACIA (romperia el camino de sondeo de otras
    // claves): marcarla Estado::BORRADA.
    // Pasos:
    //   1. int pos = posicionDe(clave); si es -1 -> return false.
    //   2. Marcar casillas_[pos].estado = Estado::BORRADA
    //      (opcional: casillas_[pos].clave.clear()).
    //   3. Actualizar contadores: n_-- y lapidas_++.
    //   4. return true.
    bool borrar(const std::string& clave) {
        //buscamos la posicion (hasheamos):
        int pos = posicionDe(clave);
        if (pos == -1) return false;
        //la clave esta en casillas_ : 
        casillas_[pos].estado = Estado::BORRADA;
        n_--;
        lapidas_++;
        return true;
    }













    // El error clasico, para compararlo: deja la casilla VACIA.
    bool borrarMal(const std::string& clave) {
        int pos = posicionDe(clave);
        if (pos == -1) return false;
        casillas_[pos] = Casilla{};
        n_--;
        return true;
    }

    int tamanio() const { return n_; }
    int cubetas() const { return static_cast<int>(casillas_.size()); }
    int lapidas() const { return lapidas_; }
    double factorCarga() const { return static_cast<double>(n_ + lapidas_) / cubetas(); }
    long long sondeos() const { return sondeos_; }
    int inicio(const std::string& clave) const {
        return static_cast<int>(hashPolinomico(clave) % casillas_.size());
    }

    // Una linea por casilla: la clave, su casilla de inicio h y cuanto se desplazo.
    void imprimir() const {
        int m = cubetas();
        for (int i = 0; i < m; i++) {
            const Casilla& c = casillas_[i];
            std::cout << "    [" << std::setw(2) << i << "] ";
            if (c.estado == Estado::VACIA) std::cout << ".\n";
            else if (c.estado == Estado::BORRADA) std::cout << "x  (lapida)\n";
            else {
                int h = inicio(c.clave);
                int desplazada = (i - h + m) % m;
                std::cout << std::left << std::setw(6) << c.clave << std::right << " h=" << std::setw(2) << h;
                if (desplazada > 0) std::cout << "  (+" << desplazada << ")";
                std::cout << '\n';
            }
        }
    }

private:
    enum class Estado { VACIA, OCUPADA, BORRADA };
    struct Casilla {
        std::string clave;
        int valor = 0;
        Estado estado = Estado::VACIA;
    };

    // Invariante:
    //  1. Toda clave OCUPADA en la casilla i es alcanzable desde su inicio
    //     h = hash % m: ninguna casilla entre h e i esta VACIA.
    //     Las BORRADAS no cortan el camino.
    //  2. No hay dos casillas OCUPADAS con la misma clave.
    //  3. n_ = casillas OCUPADAS, lapidas_ = casillas BORRADAS.
    //  4. Si redimensionar_: (n_ + lapidas_) <= ALFA_MAX * m tras insertar.
    std::vector<Casilla> casillas_;
    int n_ = 0;
    int lapidas_ = 0;
    bool redimensionar_;
    mutable long long sondeos_ = 0;
    static constexpr double ALFA_MAX = 0.7;

    // Devuelve la casilla de 'clave', o -1 si no esta.
    int posicionDe(const std::string& clave) const {
        int m = cubetas();
        int i = inicio(clave);
        for (int k = 0; k < m; k++, i = (i + 1) % m) {
            sondeos_++;
            const Casilla& c = casillas_[i];
            if (c.estado == Estado::VACIA) return -1;   // hueco: no puede estar mas alla
            if (c.estado == Estado::OCUPADA && c.clave == clave) return i;
            // BORRADA, u OCUPADA por otra clave: seguir sondeando
        }
        return -1;                                      // vuelta completa
    }

    // Reinsertar solo las OCUPADAS en un array nuevo: las lapidas desaparecen.
    void rehash(int nuevoM) {
        std::vector<Casilla> viejas(nuevoM);
        viejas.swap(casillas_);
        n_ = 0;
        lapidas_ = 0;
        for (Casilla& c : viejas) {
            if (c.estado != Estado::OCUPADA) continue;
            int i = inicio(c.clave);
            while (casillas_[i].estado != Estado::VACIA) i = (i + 1) % nuevoM;
            casillas_[i] = std::move(c);
            n_++;
        }
    }
};


