#include"TablaHash.hpp"
#include<string>
#include<list>
#include<iostream>
#include<math.h>
using namespace std;

//Constructor
TablaHash::TablaHash()
{
    TablaHash::nElem = 0;
    this->T = new Pagina*[B];
    for(int i = 0;i<B;i++){
        T[i] = new Pagina;
        T[i]->setRel(-1);
    }
}

//Destructor
TablaHash::~TablaHash(){
    for(int i = 0;i<B;i++){
        delete T[i];
    }
    delete[] T;
}

Pagina* TablaHash::insertar(Pagina nueva)
{ 
    //Comprobamos si es necesaria una reestructuración
    if(nElem > 0.75*B){
        restructura();
    }

    unsigned int a = dispersa(nueva.getUrl());  
    //a es la posicion de la lista en la tabla 

    unsigned int b = a;

    //Buscamos a ver si el elemento está en la tabla
    bool encontrado = false;
    bool insertado = false;

    while(insertado == false && encontrado == false){
        if(nueva.getUrl() == T[b]->getUrl()){
            //Si la encontramos actualizamos el título y la relevancia
            encontrado = true;
            T[b]->setRel(nueva.getRelevancia());
            T[b]->setTitulo(nueva.getTitulo());
        }
        if(T[b]->getRelevancia() == -1 && !encontrado){
            //Inserción
            T[b] = new Pagina(nueva);
            nElem++;
            insertado = true;
        }
        else if(!encontrado && !insertado){
            //Redispersión
            b = redispersa(b);
        }
    }

    return T[b];
}

Pagina* TablaHash::consultar(string url)
{
    //Miramos donde tendría que estar el elemento
    int a = dispersa(url);
    bool encontrado = false;
    Pagina* p = nullptr;
    //Mientras el elemento que consultemos exista pero no sea el que buscamos
    while(T[a]->getRelevancia() != -1 && !encontrado){
        //Aplicamos la función de redispersión hasta encontrarlo
        if(T[a]->getUrl() == url){
            encontrado = true;
            p = T[a];
        }
        else{
            a = redispersa(a);
        }
    }
    //Si no lo encontramos devuelve nullptr
    return p;
}

int TablaHash::NumElem()
{
    return TablaHash::nElem;
}

unsigned int TablaHash::dispersa(string a){
    unsigned int n = 0;
    //Suma posicional
    for(int i = 0;i < a.length();i++){
        n = 31*n + a[i];
    }
    return n % B;
}

unsigned int TablaHash::redispersa(int n) {
    return (n + 103) % B;
}

void TablaHash::restructura() {
    int nuevaB = B * 2;                     // Nuevo tamaño de la tabla
    B = nuevaB;                             //Actualizar tamaño
    Pagina** nuevaT = new Pagina*[nuevaB];  // Crear nueva tabla
    for(int i = 0;i<B;i++){
        nuevaT[i] = new Pagina;
        nuevaT[i]->setRel(-1);
    }

    // Rehashing
    for (int i = 0; i < (B/2); i++) {
        if(T[i]->getRelevancia() != -1){
            unsigned int nuevaPos = dispersa(T[i]->getUrl());
            while(nuevaT[nuevaPos]->getRelevancia() != -1){
                nuevaPos = redispersa(nuevaPos);
            }
            nuevaT[nuevaPos] = T[i];
        }
    }
    // Liberar memoria
    delete[] T;
    // Asignar la nueva tabla a T
    T = nuevaT;
}