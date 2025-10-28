#include"paginas.hpp"
#include<iostream>
#include<string>
using namespace std;

void Pagina::leer()
{
    cin >> relevancia;
    cin >> url;
    cin.ignore();
    getline(cin, titulo);
}

void Pagina::escribir()
{
    cout << url << ", " << titulo << ", " << "Rel. " << relevancia << endl;
}

string Pagina::getUrl(){
    return url;
}

string Pagina::getTitulo(){
    return titulo;
}

int Pagina::getRelevancia(){
    return relevancia;
}

void Pagina::setTitulo(string s){
    titulo = s;
}

void Pagina::setRel(int r){
    relevancia = r;
}
