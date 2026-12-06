#include <iostream>
#include <cstdlib>
#include "grafo.h"
#include "conjunto.h"
#include <queue>
#include <sstream>
#include <map>


using namespace std;

//Ejercicio 1
template <typename T>
T verticeMaxCoste(const Grafo<T, float>& G)
{
    map<T,float> D;
    Conjunto<Vertice<T>> Vertices(G.vertices());
    int c=Vertices.cardinalidad();

    for(int i=0;i<c;i++)
    {
        Vertice<T> v(Vertices.quitar());
        D[v.getObj()] = 0;
    }

    Conjunto<Arista<T,float>> Aristas(G.aristas());

    c=Aristas.cardinalidad();


    for(int i=0;i<c;i++)
    {
        Arista<T,float> a(Aristas.quitar());

        D[a.getOrigen()] += a.getEtiqueta();
    }

    float Vmax = 0;
    T devuelto;

    for(typename map<T,float>::iterator it = D.begin();it!=D.end();it++)
    {
        if(Vmax<it->second)
        {
            Vmax = it->second;
            devuelto = it->first;
        }
    }

    return devuelto;
}

//Ejercicio 2
template <typename T, typename U>
void inaccesibles(const Grafo<T, U>& G)
{
    Conjunto<Vertice<T>> Vertices(G.vertices());
    map<T,bool> D;
    int c = Vertices.cardinalidad();

    for(int i=0;i<c;i++)
    {
        Vertice <T> v(Vertices.quitar());

        D[v.getObj()] = true;
    }

    Conjunto<Arista<T,U>> Aristas(G.aristas());

    c = Aristas.cardinalidad();

    for(int i=0;i<c;i++)
    {
        Arista<T,U> a(Aristas.quitar());

        if(D[a.getDestino()]==true)
        {
            D[a.getDestino()] = false;
        }
    }

    for(typename map<T,bool>::iterator it = D.begin();it!=D.end();it++)
    {
        if(it->second)
        {
            cout<<it->first <<" ";
        }
    }

    cout<<endl;
}


// Ejercicio 3
template <typename T, typename U>
bool caminoEntreDos(const Grafo<T, U>& G, const T& vo, const T& vd)
{
    bool devolver = false;

    Conjunto<Vertice<T>> Vertices(G.vertices());
    map<T,bool> visitados;

    while(!Vertices.esVacio())
    {
        visitados[Vertices.quitar().getObj()] = false;
    }

    queue<T> cola;

    cola.push(vo);

    while(!cola.empty() && !devolver)
    {
        T actual = cola.front();
        cola.pop();

        if(actual==vd)
        {
            devolver = true;
        }
        else if(!visitados[actual])
        {
            visitados[actual] = true;

            Vertices = G.adyacentes(actual);

            while(!Vertices.esVacio())
            {
                cola.push(Vertices.quitar().getObj());
            }
        }
    }

    return devolver;
}


//Ejercicio 4
template <typename T>
void caminosAcotados(const Grafo<T, float>& G, const T& u,float maxCoste)
{
    if(G.estaVertice(u))
    {
        stringstream ss;

        caminosAcotados(G,u,maxCoste,ss);
    }
}

template <typename T,typename U>
void caminosAcotados(const Grafo<T,U>& G,const T& u,float maxCoste,const stringstream &ss)
{
    stringstream s;
    bool Accedido = false;

    s<<ss.str() <<u <<" ";

    Conjunto<Arista<T,float>> Aristas(G.aristas());

    while(!Aristas.esVacio())
    {
        Arista <T,U> Arista(Aristas.quitar());

        if(u==Arista.getOrigen())
        {
            Accedido = true;

            if(Arista.getEtiqueta()<=maxCoste)
            {
                caminosAcotados(G,Arista.getDestino(),maxCoste-Arista.getEtiqueta(),s);
            }
            else
            {
                cout<<s.str() <<endl;
            }
        }
    }

    if(!Accedido)
    {
        cout<< s.str() <<endl;
    }
}

//Ejercicio 5
template <typename T, typename U>
T outConectado(const Grafo<T, U>& G)
{
    map<T,int> D;
    Conjunto<Vertice<T>> Vertices(G.vertices());

    while(!Vertices.esVacio())
    {
        Vertice<T> vertice = Vertices.quitar();
        D[vertice.getObj()] = G.adyacentes(vertice.getObj()).cardinalidad()- G.antecesores(vertice.getObj()).cardinalidad();
    }

    typename map<T,int>::iterator i = D.begin();
    bool Salir = false;
    T Devolver;

    while(i!=D.end() && !Salir)
    {
        if(i->second>0)
        {
            Devolver = i->first;
            Salir = true;
        }

        i++;
    }

    return Devolver;
}

//Ejercicio 6
template <typename T, typename U>
void recorrido_profundidad(const Grafo<T, U>& G, const T& v)
{
    map<T,bool> D;
    Conjunto<Vertice<T>> Vertices(G.vertices());

    while(!Vertices.esVacio())
    {
        D[Vertices.quitar().getObj()] = false;
    }

    recorrido_profundidad(G,v,D);
}

template <typename T, typename U>
void recorrido_profundidad(const Grafo<T, U>& G, const T& v, map<T,bool> &D)
{
    Conjunto<Vertice<T>> Vertices(G.adyacentes(v));

    cout<< v <<" ";
    D[v] = true;

    while(!Vertices.esVacio())
    {
        T vertice = Vertices.quitar().getObj();

        if(!D[vertice])
        {
            recorrido_profundidad(G,vertice,D);
        }
    }
}

//Ejercicio 1 - Examen
template<typename T, typename U>
void verticesSumidero(const Grafo<T, U>& G)
{
    map<T,bool> D;
    Conjunto <Vertice<T>> Vertices(G.vertices());

    while(!Vertices.esVacio())
    {
        Vertice<T> V = Vertices.quitar();
        D[V.getObj()] = true;
    }

    Vertices = G.vertices();

    while(!Vertices.esVacio())
    {
        Vertice <T> V = Vertices.quitar();

        int NumPred = G.antecesores(V.getObj()).cardinalidad();
        int NumAdy = G.adyacentes(V.getObj()).cardinalidad();

        if(NumPred==0 || NumAdy!=0)
        {
            D[V.getObj()] = false;
        }
    }

    typename map<T,bool>::iterator it = D.begin();

    while(it!=D.end())
    {
        if(it->second!=false)
        {
            cout<<it->first <<endl;
        }

        it++;
    }

}

//Ejercicio 2 - Examen
template<typename T,typename U>
void cicloMasLargo(const Grafo<T,U>& G)
{
    stringstream Actual;
    string Max;

    map<T,bool> D;
    Conjunto <Vertice<T>> Vertices(G.vertices());

    while(!Vertices.esVacio())
    {
        D[Vertices.quitar().getObj()] = false;
    }

    Vertices = G.vertices();

    while(!Vertices.esVacio())
    {
        T V = Vertices.quitar().getObj();

        cicloMasLargo(G,Actual,Max,V,V,D);
    }

    cout<<Max <<endl;
}

template <typename T,typename U>
void cicloMasLargo(const Grafo<T,U>& G,const stringstream &Actual,string &Max,const T &v1,const T &v2,map<T,bool> &Visitados)
{
    Conjunto <Vertice<T>> Vertices(G.adyacentes(v2));
    stringstream Aux;

    Aux<<Actual.str() <<v2 <<" ";

    Visitados[v2] = true;

    while(!Vertices.esVacio())
    {
        Vertice<T> V = Vertices.quitar();

        if(V.getObj()==v1)
        {
            Aux<<V.getObj();

            if(Max.length()<Aux.str().length())
            {
                Max = Aux.str();
            }
        }
        else
        {
            if(!Visitados[V.getObj()])
            {
                cicloMasLargo(G,Aux,Max,v1,V.getObj(),Visitados);
            }
        }
    }

    Visitados[v2] = false;
}

//********************************************************************//
int main()
{
    Grafo<int, float> G(7);
    for (int i = 1; i <= 7; i++) G.insertarVertice(i);
    G.insertarArista(2, 1, 4);
    G.insertarArista(1, 3, 3);
    G.insertarArista(1, 4, 2);
    G.insertarArista(1, 6, 1);
    G.insertarArista(6, 4, 5);
    G.insertarArista(4, 7, 3);
    G.insertarArista(5, 1, 6);

    Grafo<string, float> H(7);
    H.insertarVertice("Huelva"); H.insertarVertice("Lepe"); H.insertarVertice("Niebla");
    H.insertarVertice("Mazagon"); H.insertarVertice("Almonte"); H.insertarVertice("Aljaraque");
    H.insertarVertice("Matalascañas");
    H.insertarArista("Lepe", "Huelva", 4);
    H.insertarArista("Huelva", "Niebla", 3);
    H.insertarArista("Huelva", "Mazagon", 2);
    H.insertarArista("Huelva", "Aljaraque", 1);
    H.insertarArista("Mazagon", "Almonte", 3);
    H.insertarArista("Mazagon", "Matalascañas", 4);
    H.insertarArista("Aljaraque", "Mazagon", 5);
    H.insertarArista("Almonte", "Huelva", 6);

    //Grafo examen.

    Grafo<int, float> E(7);
    for (int i = 1; i <= 7; i++) E.insertarVertice(i);
    E.insertarArista(1, 3, 3);
    E.insertarArista(2, 1, 4);
    E.insertarArista(1, 6, 1);
    E.insertarArista(1, 4, 2);
    E.insertarArista(5, 1, 6);
    E.insertarArista(6, 4, 5);
    E.insertarArista(4, 5, 3);
    E.insertarArista(4, 7, 4);

    cout << " Vertice de maximo coste en G: " << verticeMaxCoste(G) << endl;
    cout << " Vertice de maximo coste en H: " << verticeMaxCoste(H) << endl;

    cout << endl << " Vertices inaccesibles en G: ";
    inaccesibles(G);

    cout << endl << " Camino entre Dos en H de Lepe a Almonte: ";
    cout << (caminoEntreDos(H, string("Lepe"), string("Almonte")) ? " SI " : " NO ") << endl;
    cout << endl << " Camino entre Dos en H de Aljaraque a Lepe: ";
    cout << (caminoEntreDos(H, string("Aljaraque"), string("Lepe")) ? " SI " : " NO ") << endl;

    cout << endl << " Caminos acotados en G a coste 9 desde el vertice 2:" << endl;
    caminosAcotados(G, 2, 9);

    cout << endl << endl << " Vertice outConectado en G: " << outConectado(G);
    cout << endl << " Vertice outConectado en H: " << outConectado(H);

    cout << endl << endl << " Recorrido en profundidad de H desde el vertice Huelva:  ";
    recorrido_profundidad(H, string("Huelva"));
    cout << endl << endl;

    cout << endl << endl << " Vertices sin salida y con entrada: " <<endl;
    verticesSumidero(H);
    verticesSumidero(G);
    verticesSumidero(E);
    cout << endl << endl;

    cout << endl << endl << " Ciclos mas largos: " <<endl;
    cicloMasLargo(H);
    cicloMasLargo(G);
    cicloMasLargo(E);
    cout << endl << endl;

    system("PAUSE");
    return EXIT_SUCCESS;
}
