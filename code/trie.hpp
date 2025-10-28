#ifndef _TRIE
#define _TRIE
#include"nodo.hpp"
#include<string>
#include<list>
#include<iostream>
using namespace std;

class Trie{

    private:
        Nodo* raiz;
        Nodo* buscarNodo(string &palabra);
        void autocompletarAux(Nodo* a, string palabra, list<string> &r);
        void insertarLista(string palabra, list<string> &lista);
    public:
        Trie();
        ~Trie();
        void insertar(string &palabra, Pagina *pag);
        list<Pagina*> buscar (string &palabra);
        list<string> autocompletar(string &prefijo);

};
#endif