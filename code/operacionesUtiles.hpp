#ifndef _OPERACIONESUTILES
#define _OPERACIONESUTILES
#include <iostream>
#include <string>
#include <list>
#include"paginas.hpp"
using namespace std;

string NormalizarTexto(string &a);
list<Pagina*> Interseccion(list<Pagina*> lista1, list<Pagina*> lista2);
list<Pagina*> Union(list<Pagina*> lista1, list<Pagina*> lista2);

#endif