#include <iostream>
#include <cstdlib>
#include <queue>
#include "arbin.h"
#include "abb.h"
#include "Excep_Ej6.h"

// Recorridos

template <typename T>
void inorden(const Arbin<T>& a, const typename Arbin<T>::Iterador& r) {
    if (!r.arbolVacio()) {
        inorden(a, a.subIzq(r));
        cout << r.observar() << " ";
        inorden(a, a.subDer(r));
    }
}

template <typename T>
void preorden(const Arbin<T>& a, const typename Arbin<T>::Iterador& r) {
    if (!r.arbolVacio()) {
        cout << r.observar() << " ";
        preorden(a, a.subIzq(r));
        preorden(a, a.subDer(r));
    }
}

template <typename T>
void postorden(const Arbin<T>& a, const typename Arbin<T>::Iterador& r) {
    if (!r.arbolVacio()) {
        postorden(a, a.subIzq(r));
        postorden(a, a.subDer(r));
        cout << r.observar() << " ";
    }
}

template <typename T>
void anchura(const Arbin<T>& a) {
    if (!a.esVacio())
    {
        queue<typename Arbin<T>::Iterador> c;
        typename Arbin<T>::Iterador ic = a.getRaiz();
        c.push(ic);
        while (!c.empty())
        {
             ic = c.front();
             c.pop();
             cout << ic.observar() << " ";
             if (!a.subIzq(ic).arbolVacio())
                c.push(a.subIzq(ic));
             if (!a.subDer(ic).arbolVacio())
                c.push(a.subDer(ic));
        }
    }
}


/***************************************************************************/
/****************************** EJERCICIOS *********************************/
/***************************************************************************/
//Ejercicio 1

    template<typename T>
    int numHojas(const Arbin<T>& a)
    {
        return numHojas(a,a.getRaiz());
    }

    template<typename T>
    int numHojas(const Arbin<T>& a, const typename Arbin<T>::Iterador& r)
    {
        int cont=0;
        if(!r.arbolVacio())
        {
            if(a.subIzq(r).arbolVacio() && a.subDer(r).arbolVacio())
            {
                cont++;
            }
            else
            {
                cont=numHojas(a,a.subIzq(r));
                cont=cont+numHojas(a,a.subDer(r));
            }
        }
        return cont;
    }

/****************************************************************************/
//Ejercicio 2

    template<typename T>
    Arbin<T> simetrico(const Arbin<T>& A)
    {
        return simetrico(A,A.getRaiz());
    }

    template<typename T>
    Arbin<T> simetrico(const Arbin<T>& A, typename Arbin<T>::Iterador r)
    {
        Arbin<T> Aux;

        if(!r.arbolVacio())
        {
            Aux=Arbin<T>(r.observar(),simetrico(A,A.subDer(r)),simetrico(A,A.subIzq(r)));
        }

        return Aux;
    }

/****************************************************************************/
//Ejercicio 3

    template <typename T>
    void recorridoZigzag(const Arbin<T>& a ,char sentido)
    {
        recorridoZigzag(a,a.getRaiz(),sentido);
    }

    template <typename T>
    void recorridoZigzag(const Arbin<T>& a, const typename Arbin<T>::Iterador r, char sentido)
    {
        if(!r.arbolVacio())
        {
            cout<<r.observar() <<endl;
            if(sentido=='I')
            {
                sentido='D';
                recorridoZigzag(a,a.subIzq(r),sentido);
            }
            else if(sentido=='D')
            {
                sentido='I';
                recorridoZigzag(a,a.subDer(r),sentido);
            }
        }
    }

/******************************************************************************/
//Ejercicio 4

    template<typename T>
    bool compensado(const Arbin<T>& a)
    {
        return compensado(a,a.getRaiz());
    }

    template<typename T>
    bool compensado(const Arbin<T>& A, typename Arbin<T>::Iterador a)
    {
        bool Comp = true;

        if(!a.arbolVacio())
        {
            if(NumNodos(A,A.subIzq(a))-NumNodos(A,A.subDer(a))>1 || NumNodos(A,A.subIzq(a))-NumNodos(A,A.subDer(a))<-1)
            {
                Comp=false;
            }
            else if(!compensado(A,A.subIzq(a)) || !compensado(A,A.subDer(a)))
            {
                Comp=false;
            }
        }

        return Comp;
    }

    template<typename T>
    int NumNodos(const Arbin<T>& A, const typename Arbin<T>::Iterador& a)
    {
        int num=0;

        if(!a.arbolVacio())
        {
            num++;
            num+=NumNodos(A,A.subIzq(a));
            num+=NumNodos(A,A.subDer(a));
        }

        return num;
    }
/*****************************************************************************/
//Ejercicio 5

    template<typename T>
    void palabras(const Arbin<T>& A)
    {
        string palabra;

        palabras(A,A.getRaiz(),palabra);
    }

    template<typename T>
    void palabras(const Arbin<T>& A, const typename Arbin<T>::Iterador& a, const string &palabra)
    {
        string p=palabra;

        if(!a.arbolVacio())
        {
            p=p+a.observar();
            if(!A.subIzq(a).arbolVacio() && !A.subDer(a).arbolVacio())
            {
                palabras(A,A.subIzq(a),p);
                palabras(A,A.subDer(a),p);
            }
            else if(!A.subIzq(a).arbolVacio())
            {
                palabras(A,A.subIzq(a),p);
            }
            else if(!A.subDer(a).arbolVacio())
            {
                palabras(A,A.subDer(a),p);
            }
            else
            {
                cout<<p <<endl;
            }
        }
        else
        {
            cout<<"El arbol esta vacio." <<endl;
        }
    }

/******************************************************************************/
//Ejercicio 6

    int siguienteMayor(const ABB<int>& A, const typename ABB<int>::Iterador& a, const int& num,const int &act)
    {
        int n1=-1;

        if(!a.arbolVacio())
        {
            if(num<a.observar())
            {
                n1=a.observar();

                int n2=siguienteMayor(A,A.subIzq(a),num,n1);

                if(num<n2)
                {
                    n1=n2;
                }
            }
            else
            {
                int n2=siguienteMayor(A,A.subDer(a),num,act);

                if(num<n2)
                {
                        n1=n2;
                }
                else if(A.subDer(a).arbolVacio())
                {
                    if(act<=num)
                    {
                        throw NoHaySiguienteMayor();
                    }
                }
            }
        }

        return n1;
    }

    int siguienteMayor(const ABB<int>& A, const int& num)
    {
        return siguienteMayor(A,A.getRaiz(),num,0);
    }

/******************************************************************************/
//Ejercicio 7
    /*
    bool posicionInorden(const ABB<int>& A, const typename ABB<int>::Iterador& a, const int& num, int& cont)
    {
        bool Encontrado=false;

        if(!a.arbolVacio())
        {
            Encontrado=posicionInorden(A,A.subIzq(a),num,cont);
            if(!Encontrado)
            {
                cont++;
                if(a.observar()!=num)
                {
                    Encontrado=posicionInorden(A,A.subDer(a),num,cont);
                }
                else
                {
                    Encontrado=true;
                }
            }
        }

        return Encontrado;
    }

    int posicionInorden(const ABB<int>& A, const int& num)
    {
        int cont=0;

        if(A.buscar(num))
        {
            posicionInorden(A,A.getRaiz(),num,cont);
        }

        return cont;
    }
    */

    template<typename T>
    int posicionInorden(const ABB<T>& A, const typename ABB<T>::Iterador& a, const T& num)
    {
        int cont=0;

        if(!a.arbolVacio())
        {
            if(num==a.observar())
            {
               cont=NumNodos(A,A.subIzq(a));
               cont++;
            }
            else if(num<a.observar())
            {
                cont=posicionInorden(A,A.subIzq(a),num);
            }
            else
            {
                int C=posicionInorden(A,A.subDer(a),num);
                if(C==0)
                {
                    cont=0;
                }
                else
                {
                    cont=NumNodos(A,A.subIzq(a));
                    cont++;
                    cont+=C;
                }
            }
        }

        return cont;
    }

    template<typename T>
    int posicionInorden(const ABB<T>& A, const T& object)
    {
        int cont=0;

        cont=posicionInorden(A,A.getRaiz(),object);

        return cont;
    }

/******************************************************************************/
//Ejercicio 8

    bool haySumaCamino(const Arbin<int>& A, const typename Arbin<int>::Iterador& a, const int& num, int Suma)
    {
        bool Devolver=false;

        if(!a.arbolVacio())
        {
            Suma+=a.observar();
            if(A.subIzq(a).arbolVacio() && A.subDer(a).arbolVacio())
            {
                if(Suma==num)
                {
                   Devolver=true;
                }
            }
            else
            {
                bool R1=haySumaCamino(A,A.subIzq(a),num,Suma);
                bool R2=haySumaCamino(A,A.subDer(a),num,Suma);
                if(R1 || R2)
                {
                    Devolver=true;
                }
            }
        }

        return Devolver;;
    }

    bool haySumaCamino(const Arbin<int>& A, const int& num)
    {
        return haySumaCamino(A,A.getRaiz(),num,0);
    }

/****************************************************************************/
/****************************************************************************/
int main(int argc, char *argv[])
{
    Arbin<char> A('t', Arbin<char>('m', Arbin<char>(),
                                        Arbin<char>('f', Arbin<char>(), Arbin<char>())),
                       Arbin<char>('k', Arbin<char>('d', Arbin<char>(), Arbin<char>()),
                                        Arbin<char>()));

    Arbin<char> B('t', Arbin<char>('n', Arbin<char>(),
                                        Arbin<char>('d', Arbin<char>('e', Arbin<char>(), Arbin<char>()),
                                                         Arbin<char>())),
                       Arbin<char>('m', Arbin<char>('f', Arbin<char>(), Arbin<char>()),
                                        Arbin<char>('n', Arbin<char>(), Arbin<char>())));

    Arbin<char> D('t', Arbin<char>('k', Arbin<char>('d', Arbin<char>(), Arbin<char>()),
                                        Arbin<char>()),
                       Arbin<char>('m', Arbin<char>(),
                                        Arbin<char>('f', Arbin<char>(), Arbin<char>())));

    Arbin<char> E('o', Arbin<char>('r', Arbin<char>(),
                                        Arbin<char>('o', Arbin<char>(), Arbin<char>())),
                       Arbin<char>('l', Arbin<char>('a', Arbin<char>(), Arbin<char>()),
                                        Arbin<char>('e', Arbin<char>(), Arbin<char>())));

    Arbin<int> F(2, Arbin<int>(7, Arbin<int>(2, Arbin<int>(), Arbin<int>()),
                                  Arbin<int>(6, Arbin<int>(5, Arbin<int>(), Arbin<int>()),
                                                Arbin<int>(11, Arbin<int>(), Arbin<int>()))),
                    Arbin<int>(5, Arbin<int>(),
                                  Arbin<int>(9, Arbin<int>(),
                                                  Arbin<int>(4, Arbin<int>(), Arbin<int>()))));

    ABB<int> BB6, BB7;

    // NUMERO HOJAS //

    cout << "Num. hojas del arbol B: " << numHojas(B) << endl;
    cout << "Num. hojas del arbol E: " << numHojas(E) << endl << endl;

    // COPIA SIMETRICA //

    Arbin<char> C = simetrico(B);
    cout << "Recorrido en inorden del arbol B: " << endl;
    inorden(B, B.getRaiz());
    cout << endl << "Recorrido en inorden del arbol C: " << endl;
    inorden(C, C.getRaiz());
    cout << endl << endl;

    // RECORRIDO EN ZIG-ZAG //

    cout << "Recorrido en zigzag I de B:\n";
    recorridoZigzag(B, 'I');
    cout << endl;
    cout << "Recorrido en zigzag D de C:\n";
    recorridoZigzag(C, 'D');
    cout << endl << endl;

    // COMPENSADO //

    cout << "Esta A compensado?:";
    cout << (compensado(A) ? " SI" : " NO") << endl;
    cout << "Esta B compensado?:";
    cout << (compensado(B) ? " SI" : " NO") << endl << endl;

    // PALABRAS DE UN ARBOL //

    cout << "PALABRAS DE A:\n";
    palabras(E);
    cout << "PALABRAS DE B:\n";
    palabras(B);
    cout << endl;

    // SIGUIENTE MAYOR

    BB6.insertar(8); BB6.insertar(3); BB6.insertar(10); BB6.insertar(1); BB6.insertar(6);
    BB6.insertar(14); BB6.insertar(4); BB6.insertar(7); BB6.insertar(13);
    try
    {
        cout << "Siguiente mayor en BB6 de 5: " << siguienteMayor(BB6, 5) << endl;
        cout << "Siguiente mayor en BB6 de 8: " << siguienteMayor(BB6, 8) << endl;
        cout << "Siguiente mayor en BB6 de 13: " << siguienteMayor(BB6, 13) << endl;
        cout << "Siguiente mayor en BB6 de 14: " << siguienteMayor(BB6, 14) << endl;
    }
    catch(const NoHaySiguienteMayor& e)
    {
        cout << e.Mensaje() << endl << endl;
    }

    // POSICION INORDEN //

    BB7.insertar(5); BB7.insertar(1); BB7.insertar(3); BB7.insertar(8); BB7.insertar(6);
    cout << "Posicion Inorden en BB7 de 3: ";
    cout << posicionInorden(BB7, 3);
    cout << endl << "Posicion Inorden en BB7 de 8: ";
    cout << posicionInorden(BB7, 8);
    cout << endl << "Posicion Inorden en BB7 de 7: ";
    cout << posicionInorden(BB7, 7);
    cout << endl << endl;

    // SUMA CAMINO

    cout << "Hay un camino de suma 26 en F?:";
    cout << (haySumaCamino(F, 26) ? " SI" : " NO") << endl;
    cout << "Hay un camino de suma 9 en F?:";
    cout << (haySumaCamino(F, 9) ? " SI" : " NO") << endl;

    system("PAUSE");
    return 0;
}
