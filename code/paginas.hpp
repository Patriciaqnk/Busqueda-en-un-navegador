#ifndef _PAGINA
#define _PAGINA
#include <string>
using namespace std;

class Pagina{
    private:
    int relevancia;
    string url, titulo; 
    public:
    void leer();
    void escribir();
    string getUrl();
    string getTitulo();
    int getRelevancia();
    void setTitulo(string s);
    void setRel(int r);
};

#endif
