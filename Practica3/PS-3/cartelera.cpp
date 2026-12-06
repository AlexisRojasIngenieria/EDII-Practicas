#include "cartelera.h"
#include <iostream>

using namespace std;

Cartelera::Cartelera(): espectaculos(){}

void Cartelera::insertaEspectaculo(const string& e)
{
    espectaculos.insert(PEspectaculos(e,DSalas()));
}

void Cartelera::insertaSala(const string& e, const string& s, const string& c)
{
    espectaculos[e].insert(PSalas(s,c));
}

void Cartelera::eliminaEspectaculo(const string& e)
{
    espectaculos.erase(e);
}

void Cartelera::eliminaSala(const string& e, const string& s)
{
    DEspectaculos::iterator it = espectaculos.find(e);

    if(it!=espectaculos.end())
    {
        espectaculos[e].erase(s);
    }
    else
    {
        cout<<"Dicho espectáculo no existe" <<endl;
    }
}

void Cartelera::listaEspectaculos()
{
    if(!espectaculos.empty())
    {
        cout<<endl <<"Lista de espectáculos:" <<endl;

        DEspectaculos::iterator it = espectaculos.begin();

        while(it!=espectaculos.end())
        {
            cout<<it->first <<endl;
            it++;
        }
    }
    else
    {
        cout<<"La cartelera esta vacia." <<endl;
    }
}

void Cartelera::listaSalas(const string& e)
{
    if(espectaculos.find(e)!=espectaculos.end())
    {
        cout<<endl <<"Lista de salas del espectáculo " <<e <<":" <<endl;

        DSalas::iterator it = espectaculos[e].begin();

        while(it!=espectaculos[e].end())
        {
            cout<<it->first <<" " <<it->second <<endl;
            it++;
        }
    }
    else
    {
        cout<<"Dicho espectáculo no existe" <<endl;
    }
}

