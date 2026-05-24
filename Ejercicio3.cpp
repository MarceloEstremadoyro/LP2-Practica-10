#include <iostream>
#include <string>
using namespace std;

// Clase ErrorSistema
class ErrorSistema {
private:
    int codigo;
    string descripcion;
    int nivel;

public:
    ErrorSistema(int c, const string& d, int n) : codigo(c), descripcion(d), nivel(n) {}
    
    int getCodigo() const { return codigo; }
    string getDescripcion() const { return descripcion; }
    int getNivel() const { return nivel; }
    string getNivelTexto() const {
        return (nivel == 1) ? "BAJO" : (nivel == 2) ? "MEDIO" : "ALTO";
    }
};

// Clase Logger genérica con especializaciones
template <typename T>
class Logger {
public:
    void log(const T& dato) { cout << "[LOG] " << dato << endl; }
};

template <>
class Logger<string> {
public:
    void log(const string& msg) { cout << "[TEXTO] " << msg << endl; }
};

template <>
class Logger<int> {
public:
    void log(const int& num) {
        string signo = (num >= 0) ? "positivo" : "negativo";
        string paridad = (num % 2 == 0) ? "par" : "impar";
        cout << "[LOG INT] " << num << " (" << signo << ", " << paridad << ")" << endl;
    }
};

template <>
class Logger<ErrorSistema> {
public:
    void log(const ErrorSistema& err) {
        cout << "[ERROR] Cod:" << err.getCodigo() << " | Desc:" << err.getDescripcion() 
             << " | Nivel:" << err.getNivelTexto() << endl;
    }
};

int main() {
    cout << "=== EJERCICIO 3: LOGGER GENERICO ===" << endl << endl;

    // Test int
    Logger<int> logInt;
    logInt.log(42);
    logInt.log(-7);

    // Test string
    Logger<string> logStr;
    logStr.log("Hola Mundo");

    // Test double
    Logger<double> logDouble;
    logDouble.log(3.14159);

    // Test ErrorSistema
    Logger<ErrorSistema> logErr;
    logErr.log(ErrorSistema(500, "Error BD", 3));
    logErr.log(ErrorSistema(404, "No encontrado", 1));

    return 0;
}
