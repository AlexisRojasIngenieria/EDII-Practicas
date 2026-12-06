#include <iostream>
#include "Mconjunto.h"
#include "Persona.h"

using namespace std;

int main()
{
    // ========== PRUEBAS CON ENTEROS ==========
    cout << "===== PRUEBAS CON ENTEROS =====\n";
    Mconjunto<int> conjuntoEnteros;

    cout << "Verificando si el conjunto está vacío...\n";
    if (conjuntoEnteros.es_Vacio()) cout << "El conjunto está vacío.\n";
    else cout << "El conjunto NO está vacío.\n";

    cout << "Añadiendo elementos: 5, 10, 15...\n";
    conjuntoEnteros.anade(5);
    conjuntoEnteros.anade(10);
    conjuntoEnteros.anade(15);
    conjuntoEnteros.ver();

    cout << "Cardinalidad actual: " << conjuntoEnteros.cardinalidad() << "\n";

    cout << "Verificando si 10 pertenece al conjunto...\n";
    if (conjuntoEnteros.pertenece(10)) cout << "10 está en el conjunto.\n";
    else cout << "10 NO está en el conjunto.\n";

    cout << "Eliminando 10...\n";
    conjuntoEnteros.elimina(10);
    conjuntoEnteros.ver();


    // ========== PRUEBAS CON CARACTERES ==========
    cout << "\n===== PRUEBAS CON CARACTERES =====\n";
    Mconjunto<char> conjuntoCaracteres;

    cout << "Verificando si el conjunto está vacío...\n";
    if (conjuntoCaracteres.es_Vacio()) cout << "El conjunto está vacío.\n";
    else cout << "El conjunto NO está vacío.\n";

    cout << "Añadiendo elementos: 'A', 'B', 'C'...\n";
    conjuntoCaracteres.anade('A');
    conjuntoCaracteres.anade('B');
    conjuntoCaracteres.anade('C');
    conjuntoCaracteres.ver();

    cout << "Verificando si 'B' pertenece al conjunto...\n";
    if (conjuntoCaracteres.pertenece('B')) cout << "'B' está en el conjunto.\n";
    else cout << "'B' NO está en el conjunto.\n";

    cout << "Eliminando 'B'...\n";
    conjuntoCaracteres.elimina('B');
    conjuntoCaracteres.ver();


    // ========== PRUEBAS CON OBJETOS DE PERSONA ==========
    cout << "\n===== PRUEBAS CON OBJETOS DE PERSONA =====\n";
    Mconjunto<Persona> conjuntoPersonas;

    cout << "Verificando si el conjunto de personas está vacío...\n";
    if (conjuntoPersonas.es_Vacio()) cout << "El conjunto está vacío.\n";
    else cout << "El conjunto NO está vacío.\n";

    Persona p1("Juan", 25);
    Persona p2("Maria", 30);
    Persona p3("Carlos", 28);

    cout << "Añadiendo personas...\n";
    conjuntoPersonas.anade(p1);
    conjuntoPersonas.anade(p2);
    conjuntoPersonas.anade(p3);
    conjuntoPersonas.ver();

    cout << "Verificando si Maria (30 años) pertenece al conjunto...\n";
    if (conjuntoPersonas.pertenece(p2)) cout << "Maria está en el conjunto.\n";
    else cout << "Maria NO está en el conjunto.\n";

    cout << "Eliminando a Maria...\n";
    conjuntoPersonas.elimina(p2);
    conjuntoPersonas.ver();

    return 0;
}
