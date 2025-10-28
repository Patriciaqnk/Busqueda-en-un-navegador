#include"trie.hpp"
#include"nodo.hpp"
#include<string>
#include<list>
#include<iostream>
using namespace std;

//Constructor
Trie::Trie(){
    raiz = new Nodo('*');
}

//Destructor
Trie::~Trie(){
    delete raiz;
}

void Trie::insertar(string& palabra, Pagina* p){
    Nodo* actual = raiz;
    //Por cada carácter de la palabra
    for(int i = 0;i < palabra.size();i++){
        char c = palabra[i];
        //Comprobamos si ya existe un hijo en este nodo con este carácter
        Nodo* hijo = actual->encontrar(c);
        //Si no existe lo creamos y lo añadimos
        if(hijo == nullptr){
            hijo = new Nodo(c);
            actual->anadirHijo(hijo);
        }
        //Apuntamos al nodo hijo
        actual = hijo;
    }
    //Al final añadimos la página en el nodo correspondiente al último carácter de la palabra
    actual->anadirPagina(p);
}

Nodo* Trie::buscarNodo(string& palabra){
    Nodo* actual = raiz;
    //Por cada carácter de la palabra
    int i = 0;
    while(i < palabra.size() && actual != nullptr){
        char c = palabra[i];
        //Buscamos si se encuentra un nodo hijo con ese carácter
        actual = actual->encontrar(c);
        i++;
    }
    //Devolvemos el puntero al último carácter al final o nullptr si no lo ha encontradp
    return actual;
}

list<Pagina*> Trie::buscar(string& palabra){
    Nodo* actual = raiz;
    //Por cada caráctbraer de la palabra
    int i = 0;
    while(i < palabra.size() && actual != nullptr){
        char c = palabra[i];
        //Buscamos el caracter
        actual = actual->encontrar(c);
        //Si no encontramos la palabra devolvemos una lista vacía
        i++;
    }
    //Al final devolvemos la lista de páginas que se encuentra en el último caracter de la palabra
    if(actual != nullptr && actual->getPaginas() != nullptr){
        return *actual->getPaginas();
    }
    return {};
}

list<string> Trie::autocompletar(string &prefijo){

    //Buscamos el nodo en el que termina el prfijo
    Nodo* nodo = buscarNodo(prefijo);

    //Lista para almacenar los resultados
    list<string> resultados;

    //Si el nodo existe llamamos a la función auxiliar
    if(nodo != nullptr){
        autocompletarAux(nodo, prefijo, resultados);
    }

    //Devolvemos el número de resultados
    return resultados;
}

void Trie::autocompletarAux(Nodo* a, string palabra, list<string> &resultados){
    //Si el nodo es el final de una palabra se añade a la lista de resultados
    int tamano = 0;
    if(a->getPaginas() != nullptr){
        tamano = a->getPaginas()->size();
    }
    if(tamano>0){
        insertarLista(palabra, resultados);
    }
    
    //Construimos una lista con los hijos de este nodo
    list<Nodo*> listaNodos = a->getHijos();

    list<Nodo*>::iterator itLista = listaNodos.begin();
    //Iteramos sobre esta lista para buscar otros finales de palabra en los hijos
    while(itLista != listaNodos.end()){
        autocompletarAux((*itLista), palabra + (*itLista)->getCaracter(), resultados);
        itLista++;
    }
}

void Trie::insertarLista(string palabra, list<string>& lista){
    //Buscamos el nodo para saber el tamaño de su lista de páginas 
    Nodo* nodo = buscarNodo(palabra);
    int tamano = 0;
    if(nodo->getPaginas() != nullptr){
        tamano = nodo->getPaginas()->size();
    }

    //Iteramos sobre esa lista y insertamos en orden según el tamaño de su lista de páginas
    list<string>::iterator itLista = lista.begin();
    bool insertado = false;
    while(itLista != lista.end() && insertado == false){
        list<Pagina*>* listaPaginas = buscarNodo((*itLista))->getPaginas();
        int tamanoPaginas = 0;
        if(listaPaginas != nullptr){
            tamanoPaginas = listaPaginas->size();
        }
        if(tamanoPaginas<tamano){
            lista.insert(itLista, palabra);
            insertado = true;
        }else if(tamanoPaginas==tamano && insertado == false){
            if((*itLista) > palabra){
                lista.insert(itLista, palabra);
                insertado = true;
            }
        }
        itLista++;
    }
    
    if(itLista == lista.end() && insertado == false){
        lista.insert(itLista, palabra);
        insertado = true;
    }
}
