#ifndef _TABLAHASH
#define _TABLAHASH
#include"paginas.hpp"
#include<string>
#include<list>
#include<iostream>
using namespace std;

class TablaHash{

    private:
    int B = 2000;
    int nElem;
    Pagina **T;
    void restructura();
    unsigned int dispersa(string a);
    unsigned int redispersa(int n);

    public:
    TablaHash();
    ~TablaHash();
    Pagina* insertar(Pagina nueva);
    Pagina* consultar(string url);
    int NumElem();
    

};

#endif