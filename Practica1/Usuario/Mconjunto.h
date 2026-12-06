#ifndef __Mconjunto_H__
#define __Mconjunto_H__

template <typename Elemento>
class Mconjunto
{
private:
    Elemento e[100]; //Vector el cual contiene los elementos que vayamos a trabajar con el TAD.
    int num; //Indica el numero de elementos que contiene el TAD.
public:
    Mconjunto(); //Contructor de la clase Mconjunto.
    bool es_Vacio(); //Metodo el cual devuelve true si el objeto esta vacio y falso si no lo está.
    int cardinalidad() const; //Devuelve el numero de elementos que se encuentran dentro del objeto.
    void anade(const Elemento &e); //Añade el elemento dentro del objeto (estos pueden ser repetidos).
    void elimina(const Elemento &e); //Elimina el elemento que se le pasa por parametro de dentro del objeto.
    bool pertenece(const Elemento &e); //Devuelve true si el elemento pasado por parametro se encuentra dentro del objeto.
    void ver() const; //Nos permite comprobar los resultados
};

#endif
