#ifndef _DICPAGINA
#define _DICPAGINA
#include"TablaHash.hpp"
#include"trie.hpp"
#include<string>
#include<list>
#include<iostream>
using namespace std;

class DicPaginas{

    private:
        Trie arbol;
        TablaHash tabla;

    public:
        Pagina* insertar(Pagina nueva);
        Pagina* consultar(string url);
        int NumElem();
        void insertar (string palabra, Pagina *pag);
        list<Pagina*> buscar (string palabra);
        list<string> autocompletar(string &palabra);
};

#endif
