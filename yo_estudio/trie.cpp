// 06_trie.cpp
//------ PLANTILLA ESTUDIO ------------------------------------------------------

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>

// =========================================================================
// LA ESPECIFICACION (un Conjunto de cadenas, con consultas por prefijo)
// =========================================================================
//  insertar(p)       pre: -  post: p esta en el conjunto
//  buscar(p)         pre: -  post: devuelve si p es una de las claves
//                                  (no basta con que sea un prefijo)
//  empiezaPor(pre)   pre: -  post: devuelve si alguna clave empieza por pre
//  autocompletar(pre) pre: - post: todas las claves que empiezan por pre

// -------------------------------------------------------------------------
// (A) Hijos en un array de 26 punteros. Solo letras 'a'..'z'.
// -------------------------------------------------------------------------
class TrieArray {
public:
    TrieArray() : raiz_(new Nodo) {}
    ~TrieArray() { liberar(raiz_); }
    TrieArray(const TrieArray&) = delete;
    TrieArray& operator=(const TrieArray&) = delete;







    //===== EJERCICIO ========================================================
    // pre: palabra solo contiene letras de la 'a' a la 'z'
    void insertar(const std::string& palabra) {
        Nodo* n = raiz_;
        for(char c : palabra){
            //creamos el indice:
            int i = c - 'a';
            // si no esta el nodo lo creamos
            if (n -> hijos[i] == nullptr){n -> hijos[i] = new Nodo; nodos_++;}
            //avanzamos el nodo:
            n = n -> hijos[i];
        }
        n -> finDePalabra = true;
    }







    bool buscar(const std::string& palabra) const {
        const Nodo* n = bajar(palabra);
        return n != nullptr && n->finDePalabra;
    }

    bool empiezaPor(const std::string& prefijo) const { return bajar(prefijo) != nullptr; }

    int nodos() const { return nodos_; }
    static std::size_t tamanioNodo() { return sizeof(Nodo); }

    // El trie dibujado en PREORDEN, una letra por linea con sangria.
    void imprimir() const { imprimirEn(raiz_, 0); }

private:
    struct Nodo {
        Nodo* hijos[26] = {};          // hijos[c - 'a'], nullptr si no hay
        bool finDePalabra = false;
    };

    // --- Invariante de la representacion ---------------------------------
    //  1. La raiz no representa ninguna letra (es el prefijo vacio).
    //  2. Una cadena s esta en el conjunto si y solo si el camino desde la
    //     raiz siguiendo sus letras existe y acaba en un nodo con
    //     finDePalabra == true.
    //  3. nodos_ = numero de nodos, raiz incluida.
    // -----------------------------------------------------------------------
    Nodo* raiz_;
    int nodos_ = 1;

    // El nodo al que se llega siguiendo las letras de s, o nullptr.
    const Nodo* bajar(const std::string& s) const {
        const Nodo* n = raiz_;
        for (char c : s) {
            if (c < 'a' || c > 'z') return nullptr;
            n = n->hijos[c - 'a'];
            if (n == nullptr) return nullptr;
        }
        return n;
    }

    static void imprimirEn(const Nodo* n, int profundidad) {
        for (int i = 0; i < 26; i++) {
            if (n->hijos[i] == nullptr) continue;
            std::cout << "    " << std::string(2 * profundidad, ' ') << static_cast<char>('a' + i)
                      << (n->hijos[i]->finDePalabra ? "  *" : "") << '\n';
            imprimirEn(n->hijos[i], profundidad + 1);
        }
    }

    static void liberar(Nodo* n) {                // postorden, como en el tema 4
        for (Nodo* h : n->hijos)
            if (h != nullptr) liberar(h);
        delete n;
    }
};



// -------------------------------------------------------------------------
// (B) y (C): los hijos en un DICCIONARIO de letra a nodo.
// La misma clase sirve para los dos: el tipo de diccionario es un
// parametro de plantilla.
//
//    Trie<std::map>             hijos en un arbol rojo-negro (con orden)
//    Trie<std::unordered_map>   hijos en una tabla hash (sin orden)
//
// "template <class...> class Mapa" quiere decir: Mapa no es un tipo, es una
// PLANTILLA a la que todavia le faltan sus parametros. Dentro de la clase
// se completa como Mapa<char, Nodo*>.
// -------------------------------------------------------------------------
template <template <class...> class Mapa>
class Trie {
public:
    Trie() : raiz_(new Nodo) {}
    ~Trie() { liberar(raiz_); }
    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;

    void insertar(const std::string& palabra) {
        Nodo* n = raiz_;
        for (char c : palabra) {
            Nodo*& hijo = n->hijos[c];          // si no estaba, se crea a nullptr
            if (hijo == nullptr) { hijo = new Nodo; nodos_++; }
            n = hijo;
        }
        n->finDePalabra = true;
    }

    bool buscar(const std::string& palabra) const {
        const Nodo* n = bajar(palabra);
        return n != nullptr && n->finDePalabra;
    }

    bool empiezaPor(const std::string& prefijo) const { return bajar(prefijo) != nullptr; }

    // Todas las claves que empiezan por 'prefijo'.
    std::vector<std::string> autocompletar(const std::string& prefijo) const {
        std::vector<std::string> salida;
        const Nodo* n = bajar(prefijo);
        if (n == nullptr) return salida;        // ninguna empieza asi
        std::string palabra = prefijo;
        recoger(n, palabra, salida);
        return salida;
    }

    int nodos() const { return nodos_; }

private:
    struct Nodo {
        Mapa<char, Nodo*> hijos;                // solo las letras que existen
        bool finDePalabra = false;
    };

    // Invariante: el mismo que TrieArray.
    Nodo* raiz_;
    int nodos_ = 1;

    const Nodo* bajar(const std::string& s) const {
        const Nodo* n = raiz_;
        for (char c : s) {
            auto it = n->hijos.find(c);         // find, NO operator[]: no hay que crear nada
            if (it == n->hijos.end()) return nullptr;
            n = it->second;
        }
        return n;
    }

    
    //===== EJERCICIO: el recorrido de autocompletar ========================
    // Recorrer en PREORDEN el subarbol de n. 'palabra' lleva las letras del
    // camino desde la raiz hasta n: al bajar a un hijo se le aniade su
    // letra, y al volver se le quita (como una pila). Cada nodo con
    // finDePalabra aporta 'palabra' a la salida.
    // Pasos:
    //   1. Visitar: si n->finDePalabra, salida.push_back(palabra).
    //   2. for (const auto& par : n->hijos)   // par.first: letra, par.second: Nodo*
    //        - palabra.push_back(par.first);
    //        - recoger(par.second, palabra, salida);   (llamada recursiva)
    //        - palabra.pop_back();                      (deshacer al volver)
    static void recoger(const Nodo* n, std::string& palabra, std::vector<std::string>& salida) {
        if (n -> finDePalabra) {
            salida.push_back(palabra);}
        //bajamos:
        for (const auto& par : n->hijos){
            palabra.push_back(par.first);
            recoger(par.second, palabra, salida);
            //esta linea se ejecuta despues de 'salida.push_back(palabra)': backtracking
            palabra.pop_back();
        }
    }














    static void liberar(Nodo* n) {
        for (auto& par : n->hijos) liberar(par.second);
        delete n;
    }
};

void imprimir(const char* etiqueta, const std::vector<std::string>& v) {
    std::cout << "  " << etiqueta;
    for (const auto& s : v) std::cout << s << ' ';
    std::cout << '\n';
}

// --------------------------------- Prueba ---------------------------------
int main() {
    std::cout << std::boolalpha;
    const std::vector<std::string> palabras = {"casa", "caso", "casco", "cama", "camion",
                                               "cal", "perro", "pera", "pez", "pe"};

    TrieArray a;
    for (const auto& p : palabras) a.insertar(p);
    std::cout << "=== (A) TrieArray ===\n";
    a.imprimir();
    std::cout << "  buscar(casa)=" << a.buscar("casa") << "  buscar(cas)=" << a.buscar("cas")
              << "  empiezaPor(cas)=" << a.empiezaPor("cas") << "  nodos=" << a.nodos() << '\n';

    Trie<std::map> b;
    Trie<std::unordered_map> c;
    for (const auto& p : palabras) { b.insertar(p); c.insertar(p); }

    std::cout << "\n=== autocompletar ===\n";
    imprimir("Trie<map>,           \"ca\": ", b.autocompletar("ca"));
    imprimir("Trie<unordered_map>, \"ca\": ", c.autocompletar("ca"));
    imprimir("Trie<map>,           \"pe\": ", b.autocompletar("pe"));
    imprimir("Trie<map>,           \"x\":  ", b.autocompletar("x"));

    // Resultado esperado con Trie<map> (orden alfabetico):
    //   "ca": cal cama camion casa casco caso
    //   "pe": pe pera perro pez
    //   "x":  (vacio)
    std::cout << "\n  esperado \"ca\": cal cama camion casa casco caso\n"
              << "  esperado \"pe\": pe pera perro pez\n";
}