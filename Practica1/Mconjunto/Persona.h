#ifndef __MAIN_H__
#define __MAIN_H__

#include <string>
#include <iostream>

using namespace std;

class Persona
{
    private:
        string nombre;
        int edad;
    public:
        Persona(const string& n = "", int e = 0); //Constructor de la clase persona.
        const string& getNombre() const;
        int getEdad() const;
        void setNombre(const string& n);
        void setEdad(int e);
        bool operator==(const Persona& p) const;
};

#endif
