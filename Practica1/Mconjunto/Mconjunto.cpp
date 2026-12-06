#include "Mconjunto.h"
#include "Persona.h"
#include <iostream>

using namespace std;

template<typename Elemento>
Mconjunto<Elemento>::Mconjunto()
{
    num=0;
}

template<typename Elemento>
bool Mconjunto<Elemento>::es_Vacio()
{
    return num==0;
}

template<typename Elemento>
int Mconjunto<Elemento>::cardinalidad() const
{
    return num;
}

template<typename Elemento> void Mconjunto<Elemento>::anade(const Elemento &e)
{
    this->e[num]=e;
    num++;
}

template<typename Elemento>
bool Mconjunto<Elemento>::pertenece(const Elemento &e)
{
    bool encontrado=false;
    int i=0;

    while(!encontrado && i<num)
    {
        if(this->e[i]==e)
        {
            encontrado=true;
        }
        i++;
    }

    return encontrado;
}

template<typename Elemento>
void Mconjunto<Elemento>::elimina(const Elemento &e)
{
    if(pertenece(e))
    {
        for(int i=0;i<=num;)
        {
            if(this->e[i]==e)
            {
                if(i!=num)
                {
                    for(int j=i;j<num;j++)
                    {
                        this->e[j]=this->e[j+1];
                    }
                    num--;
                }
                else
                {
                    num--;
                }
            }
            else
            {
                i++;
            }
        }
    }
}

template<typename Elemento>
void Mconjunto<Elemento>::ver() const
{
    for(int i=0;i<num;i++)
    {
        cout<<e[i]<<"\t";
    }
    cout<<endl;
    cout<<"Numero de elementos: "<<num<<endl;
}

template<>
void Mconjunto<Persona>::ver() const
{
    for(int i=0;i<num;i++)
    {
        cout<<e[i].getNombre() <<" " <<e[i].getEdad() <<"\t";
    }
    cout<<endl;
    cout<<"Numero de elementos: "<<num<<endl;
}

template class Mconjunto<int>;
template class Mconjunto<char>;
template class Mconjunto<Persona>;
