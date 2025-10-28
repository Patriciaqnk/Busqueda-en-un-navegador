#ifndef _NODO
#define _NODO
#include"paginas.hpp"
#include <iostream>
#include <string>
#include <list>
using namespace std;

// Clase Nodo
class Nodo {
    private:
        char caracter;
        list<Pagina*>* paginas;
        list<Nodo*> hijos;
    public:
        Nodo(char c);
        ~Nodo();
        Nodo* encontrar(char c);
        void anadirHijo(Nodo* a);
        void anadirPagina(Pagina* p);
        char getCaracter(){return this->caracter;}
        list<Pagina*>* getPaginas(){return this->paginas;}
        list<Nodo*> getHijos(){return this->hijos;}
};

#endif
