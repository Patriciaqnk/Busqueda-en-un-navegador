#include"operacionesUtiles.hpp"
#include<iostream>
#include<string>
#include<list>
using namespace std;

//Función para normalizar el texto
string NormalizarTexto(string &a){
    string anorm;
    for(unsigned int i = 0;i<a.length();i++){
        bool inserted = false;
        unsigned char c = a[i];
        //Caso mayúsculas    
        if(a[i] >= char(65) && a[i] <= char(90)){
            anorm.push_back(a[i]+32);
            inserted = true;
        }
        //Caso carácteres especiales
        if((int)c == 195){
            i++;
            c = a[i];
            switch(c){
                case 0xA1:
                case 0x81:
                    anorm.push_back('a');
                    inserted = true;
                    break;
                case 0xA9:
                case 0x89:
                    anorm.push_back('e');
                    inserted = true;
                    break;
                case 0xAD:
                case 0x8D:
                    anorm.push_back('i');
                    inserted = true;
                    break;
                case 0xB3:
                case 0x93:
                    anorm.push_back('o');
                    inserted = true;
                    break;
                case 0xBA:
                case 0x9A:
                case 0xBC:
                case 0x9C:
                    anorm.push_back('u');
                    inserted = true;
                    break;
                case 0x91:
                    anorm+=0xC3;
                    anorm+=0xB1;
                    inserted= true;
                    break;
                default:
                    anorm+=0xC3;
                    anorm.push_back(c);
                    inserted = true;
                    break;
            }
        }
        if(inserted == false){
            anorm.push_back(a[i]);
            inserted = true;
        }
    }
    //Devolvemos la cadena normalizada
    return anorm;
}

list<Pagina*> Interseccion(list<Pagina*> lista1, list<Pagina*> lista2){
    list<Pagina*>::iterator itLista1 = lista1.begin();
    list<Pagina*>::iterator itLista2 = lista2.begin();

    //Creamos una lista auxiliar
    list<Pagina*> aux;

    //Iteramos sobre las dos listas
    while(itLista1 != lista1.end() && itLista2 != lista2.end()){
        if((*itLista1) == (*itLista2)){
            //Si el elemento es común, se añade
            aux.push_back((*itLista1));
            itLista1++;
            itLista2++;
        }//Si no es común se avanza una lista u otra según relevancia o URL
        else if ((*itLista1)->getRelevancia() > (*itLista2)->getRelevancia()){
            itLista1++;
        }
        else if ((*itLista1)->getRelevancia() < (*itLista2)->getRelevancia()){
            itLista2++;
        }
        else if ((*itLista1)->getUrl() < (*itLista2)->getUrl()){
            itLista1++;
        }
        else if ((*itLista1)->getUrl() > (*itLista2)->getUrl()){
            itLista2++;
        }
    }
    //Devolvemos la lista
    return aux;
}

list<Pagina*> Union(list<Pagina*> lista1, list<Pagina*> lista2){

    //En el caso de que una lista esté vacía devuelve la otra
    if(lista1.size() == 0){
        return lista2;
    }
    if(lista2.size() == 0){
        return lista1;
    }

    list<Pagina*>::iterator itLista1 = lista1.begin();
    list<Pagina*>::iterator itLista2 = lista2.begin();

    //Creamos una lista auxiliar
    list<Pagina*> aux;
    
    //Iteramos sobre las dos listas
    while(itLista1 != lista1.end() || itLista2 != lista2.end()){
        //Si alguna de las dos listas ya se ha terminado se insertan de la otra
        if(itLista1 == lista1.end() && itLista2 != lista2.end()){
            aux.push_back(*itLista2);
            itLista2++;
        }else if(itLista2 == lista2.end() && itLista1 != lista1.end()){
            aux.push_back(*itLista1);
            itLista1++;
        }else if((*itLista1) == (*itLista2)){
            //Si el elemento es común se inserta una vez
            aux.push_back((*itLista1));
            itLista1++;
            itLista2++;
        }//Si no pues se inserta de una lista u otra según el orden de relevancia y URL
        else if ((*itLista1)->getRelevancia() > (*itLista2)->getRelevancia()){
            aux.push_back(*itLista1);
            itLista1++;
        }
        else if ((*itLista1)->getRelevancia() < (*itLista2)->getRelevancia()){
            aux.push_back(*itLista2);
            itLista2++;
        }
        else if ((*itLista1)->getUrl() < (*itLista2)->getUrl()){
            aux.push_back(*itLista1);
            itLista1++;
        }
        else if ((*itLista1)->getUrl() > (*itLista2)->getUrl()){
            aux.push_back(*itLista2);
            itLista2++;
        }
    }
    //Devolvemos la lista
    return aux;
}