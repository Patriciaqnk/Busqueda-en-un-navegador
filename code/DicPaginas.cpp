#include"DicPaginas.hpp"
#include<string>
#include<list>
#include<iostream>
using namespace std;

    Pagina* DicPaginas::insertar(Pagina nueva){
        return tabla.insertar(nueva);
    }
        
    Pagina* DicPaginas::consultar(string url){
        return tabla.consultar(url);
    }

    int DicPaginas::NumElem(){
        return tabla.NumElem();
    }
        
    void DicPaginas::insertar (string palabra, Pagina *pag){
        arbol.insertar(palabra, pag);
    }

    list<Pagina*> DicPaginas::buscar(string palabra){
        return arbol.buscar(palabra);
    }

    list<string> DicPaginas::autocompletar(string &palabra){
        return arbol.autocompletar(palabra);
    }