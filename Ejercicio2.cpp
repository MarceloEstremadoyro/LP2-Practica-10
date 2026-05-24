#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Clase Paquete
class Paquete {
private:
    string codigo;
    double peso;
    int prioridad;

public:
    Paquete(const string& cod = "", double p = 0, int pri = 0)
        : codigo(cod), peso(p), prioridad(pri) {}

    bool operator>(const Paquete& otro) const { return peso > otro.peso; }
    bool operator<(const Paquete& otro) const { return peso < otro.peso; }
    bool operator==(const Paquete& otro) const { 
        return codigo == otro.codigo && peso == otro.peso && prioridad == otro.prioridad; 
    }

    friend ostream& operator<<(ostream& os, const Paquete& p) {
        os << "[" << p.codigo << " " << p.peso << "kg P" << p.prioridad << "]";
        return os;
    }
};

// Función plantilla de comparación
template <typename T>
struct Resultado { int mayores = 0, menores = 0, iguales = 0, total = 0; };

template <typename T>
Resultado<T> compararColecciones(const vector<T>& col1, const vector<T>& col2) {
    Resultado<T> res;
    for (size_t i = 0; i < min(col1.size(), col2.size()); i++) {
        if (col1[i] > col2[i]) res.mayores++;
        else if (col1[i] < col2[i]) res.menores++;
        else res.iguales++;
        res.total++;
    }
    return res;
}

int main() {
    cout << "=== EJERCICIO 2: COMPARADOR GENERICO ===" << endl << endl;

    // Test enteros
    vector<int> v1 = {5, 3, 8, 2}, v2 = {4, 5, 7, 3};
    auto res1 = compararColecciones(v1, v2);
    cout << "[ENTEROS] Mayor:" << res1.mayores << " | Menor:" << res1.menores 
         << " | Igual:" << res1.iguales << " | Total:" << res1.total << endl;

    // Test decimales
    vector<double> d1 = {1.5, 2.3, 4.1}, d2 = {1.5, 2.0, 4.5};
    auto res2 = compararColecciones(d1, d2);
    cout << "[DECIMALES] Mayor:" << res2.mayores << " | Menor:" << res2.menores 
         << " | Igual:" << res2.iguales << " | Total:" << res2.total << endl;

    // Test Paquetes
    vector<Paquete> p1 = {Paquete("A", 5.0, 1), Paquete("B", 3.5, 2), Paquete("C", 7.2, 1)};
    vector<Paquete> p2 = {Paquete("X", 4.5, 1), Paquete("Y", 3.5, 1), Paquete("Z", 6.0, 2)};
    auto res3 = compararColecciones(p1, p2);
    cout << "[PAQUETES] Mayor:" << res3.mayores << " | Menor:" << res3.menores 
         << " | Igual:" << res3.iguales << " | Total:" << res3.total << endl;

    return 0;
}
