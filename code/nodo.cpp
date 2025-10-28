#include"nodo.hpp"
#include<string>
#include<list>
#include<iostream>
using namespace std;

//Constructor
Nodo::Nodo(char c){
    caracter = c;
    paginas = nullptr;
}

//Destructor
Nodo::~Nodo(){
    list<Nodo*>::iterator itLista = hijos.begin();
    while(itLista != hijos.end()){
        delete (*itLista);
        itLista++;
    }
    if(paginas != nullptr){
        delete paginas;
    }
}

Nodo* Nodo::encontrar(char c){
    //Iteramos sobre la lista de nodos hijos de este nodo
    list<Nodo*>::iterator itLista = hijos.begin();
    while(itLista != hijos.end()){
        if((*itLista)->caracter == c){
            return *itLista;
        }
        itLista++;
    }
    //Si no lo encontramos devolvemos nullptr
    return nullptr;
}

void Nodo::anadirHijo(Nodo* a){
    hijos.push_back(a);
}

void Nodo::anadirPagina(Pagina* p){

    if(paginas == nullptr){
        paginas = new list<Pagina*>();
    }

    list<Pagina*>::iterator itLista = paginas->begin();
    bool encontrado = false;    
    bool insertado = false;
    
    while(itLista != paginas->end() && insertado == false && encontrado == false){
        //Buscamos si la página ya está en la lista de páginas de este nodo
        if(p->getUrl() == (*itLista)->getUrl()){
            //Si la encontramos
            encontrado = true;
        //Si no la encontramos iteramos sobre la lista de páginas para insertarla según su relevancia y orden alfabético
        }else if(p->getRelevancia()>(*itLista)->getRelevancia()){
            paginas->insert(itLista, p);
            insertado = true;
        }else if(p->getRelevancia()==(*itLista)->getRelevancia()){
            if(p->getUrl()<(*itLista)->getUrl()){
                paginas->insert(itLista, p);
                insertado = true;
            }
        }
        itLista++;
    }
    if(itLista == paginas->end() && insertado == false && encontrado == false){
        paginas->insert(itLista, p);
        insertado = true;
    }
}