main.out: main.o paginas.o DicPaginas.o TablaHash.o nodo.o trie.o operacionesUtiles.o
	g++ main.o paginas.o DicPaginas.o TablaHash.o nodo.o trie.o operacionesUtiles.o

paginas.o: paginas.cpp paginas.hpp
	g++ -c paginas.cpp

DicPaginas.o: DicPaginas.cpp DicPaginas.hpp TablaHash.hpp trie.hpp
	g++ -c DicPaginas.cpp

TablaHash.o: TablaHash.cpp TablaHash.hpp paginas.hpp
	g++ -c TablaHash.cpp
	
nodo.o: nodo.cpp nodo.hpp
	g++ -c nodo.cpp
	
trie.o: trie.cpp trie.hpp nodo.hpp
	g++ -c trie.cpp

operacionesUtiles.o: operacionesUtiles.cpp operacionesUtiles.hpp paginas.hpp
	g++ -c operacionesUtiles.cpp

main.o: main.cpp DicPaginas.hpp TablaHash.hpp trie.hpp nodo.hpp paginas.hpp operacionesUtiles.hpp
	g++ -c main.cpp
