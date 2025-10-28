#include<iostream>
#include<string>
#include<cstdlib>
#include"DicPaginas.hpp"
#include"operacionesUtiles.hpp"

using namespace std;

DicPaginas* dic;

void Insertar(){
    //Leemos la página
    Pagina nueva;
    nueva.leer();
    string palabra;
    cin >> palabra;
    int contadorPalabras = 0;
    //La insertamos en la TablaHash
    Pagina* p = dic->insertar(nueva);
    //Mientras no sea el fin de la página
    while(NormalizarTexto(palabra) != "findepagina"){
        //Insertamos la palabra en el árbol
        dic->insertar(NormalizarTexto(palabra), p);
        contadorPalabras++;
        cin >> palabra;
    }
    //Imprimimos la web insertada y el número de palabras
    cout << dic->NumElem() << ". ";
    nueva.escribir();
    cout << contadorPalabras << " palabras" << endl;
}

void Salir(){
    cout << "Saliendo..." << endl;

    //Liberamos el dic páginas
    delete dic;

    exit(0);
}

void BuscarURL(){
    //Leemos la URL
    string URL;
    cin >> URL;

    int resultados = 0;

    cout << "u " << URL << endl;
    //Consultamos en la TablaHash
    Pagina *p = dic->consultar(URL);

    if (p == nullptr) {
        // Si no encuentra la página, imprime 0 resultados
        cout << "Total: 0 resultados" << endl;
    } else {
        // Si encuentra la página, muestra los resultados
        resultados++;
        cout << "1. ";
        p->escribir();
        cout << "Total: " << resultados << " resultados" << endl;
    }
}

void BuscarPalabra(){
    //Leemos la palabra
    string Pal;
    cin >> Pal;

    cout << "b " << NormalizarTexto(Pal) << endl;
    
    //La buscamos en el árbol
    list<Pagina*> lista = dic->buscar(NormalizarTexto(Pal));

    //Iteramos sobre la página y mostramos los resultados
    list<Pagina*>::iterator itLista = lista.begin();
    int i=1;
    
    while(itLista != lista.end()){
        Pagina* p = *itLista;
        cout << i << ". ";
        (*itLista)->escribir();
        itLista++;
        i++;
    }
    
    cout << "Total: " << i-1 << " resultados" << endl;
}

void BuscarAND(){
    
    //Creamos una lista de palabras y insertamos todas las palabras que son parámetros
    list<string> listapalabras;
    list<string>::iterator itLista = listapalabras.begin();
    string linea;
    
    getline(cin, linea);
    string palabra = "";
    for(int i = 0;i<linea.length()+1;i++) {
        char c = linea[i];
        if (c == ' ' || i == linea.size()) {
            if (!palabra.empty()) {
                listapalabras.push_back(NormalizarTexto(palabra));
                palabra.clear();
                itLista++;
            }
        } else {
            palabra += c;
        }
    }

    //Mostramos las palabras
    cout << "a";
    itLista = listapalabras.begin();
    while(itLista != listapalabras.end()){
        cout << " ";
        string pal = *itLista;
        cout << pal;
        itLista++;
    }
    cout << endl;

    //Iteramos sobre la lista de palabras y vamos haciendo la intersección de las listas de cada una
    itLista = listapalabras.begin();
    list<Pagina*> listapags = dic->buscar(*itLista);
    if(listapalabras.size()>=2 && listapags.size() > 0){
        itLista++;
        while(itLista != listapalabras.end()){
        list<Pagina*> listapags2 = dic->buscar(*itLista);
        listapags = Interseccion(listapags, listapags2);
        itLista++;
        }
    }

    //Mostramos las páginas
    list<Pagina*>::iterator itListapags =  listapags.begin();
    int i=1;
    while(itListapags != listapags.end()){
        Pagina* p = *itListapags;
        cout << i << ". ";
        (*itListapags)->escribir();
        itListapags++;
        i++;
    }
    cout << "Total: " << i-1 << " resultados" << endl;
}

void BuscarOR(){
    //Creamos una lista con todas las palabras que nos pasan como parámtero
    list<string> listapalabras;
    list<string>::iterator itLista = listapalabras.begin();
    string linea;
    
    getline(cin, linea);
    string palabra = "";
    for(int i = 0;i<linea.length()+1;i++) {
        char c = linea[i];
        if (c == ' ' || i == linea.size()) {
            if (!palabra.empty()) {
                listapalabras.push_back(NormalizarTexto(palabra));
                palabra.clear();
                itLista++;
            }
        } else {
            palabra += c;
        }
    }
    //Mostramos las palabras que hay en la lista
    cout << "o";
    itLista = listapalabras.begin();
    while(itLista != listapalabras.end()){
        cout << " ";
        string pal = *itLista;
        cout << pal;
        itLista++;
    }
    cout << endl;

    //Iteramos sobre la lista de palabras y haciendo la unión sobre la lista de páginas asociada a cada una
    itLista = listapalabras.begin();
    list<Pagina*> listapags = dic->buscar(*itLista);
    if(listapalabras.size()>=2){
        itLista++;
        while(itLista != listapalabras.end()){
        list<Pagina*> listapags2 = dic->buscar(*itLista);
        listapags = Union(listapags, listapags2);
        itLista++;
        }
    }

    //Iteramos sobre la lista de páginas resultante e imprimimos los resultados
    list<Pagina*>::iterator itListapags =  listapags.begin();
    int i=1;
    while(itListapags != listapags.end()){
        Pagina* p = *itListapags;
        cout << i << ". ";
        (*itListapags)->escribir();
        itListapags++;
        i++;
    }
    cout << "Total: " << i-1 << " resultados" << endl;
}

void Autocompletar(){
    //Leemos el prefijo y lo normalizamos
    string Pre;
    cin >> Pre;
    Pre = NormalizarTexto(Pre);

    //Mostramos los resultados
    cout << "p " << Pre << endl;
    list<string> resultados = dic->autocompletar(Pre);

    int i = 0;
    //Imprimimos los resultados
    list<string>::iterator itLista = resultados.begin();
    while(itLista != resultados.end()){
        i++;
        cout << i << ". " << *itLista << ", " << dic->buscar(*itLista).size() << endl;
        itLista++;
    }

    cout << "Total: " << i << " resultados" << endl;
}

//Interprete
void Interprete(char Comando){
    switch (Comando)
    {
    case 'i':
        Insertar();
        break;
    case 'u':
        BuscarURL();
        break;
    case 'b':
        BuscarPalabra();
        break;
    case 'a':
        BuscarAND();
        break;
    case 'o':
        BuscarOR();
        break;
    case 'p':
        Autocompletar();
        break;

    default:
        Salir();
        break;
    }
}

int main(){
    //Creamos el dic páginas
    dic = new DicPaginas();

    //Llamamos al intérprete
    char comando;
    while(cin >> comando){
        Interprete(comando);
    }

    delete dic;

    return 0;
}
