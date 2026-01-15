#include <iostream>
using namespace std;
struct Pieza{
    int fila;
    int col;
    int valor;
    Pieza* next;
};
class SlidingPuzzle{
    int filas;
    int cols;
    Pieza** arreglo;
    public:
    SlidingPuzzle(int fila, int col) {
        filas = fila;
        cols = col;
        arreglo = new Pieza*[filas];
        for(int i = 0; i < filas; i++) {
            arreglo[i] = nullptr;
        }
    }
    bool moverPieza(int ID){
        Pieza* pieza = nullptr;
        Pieza* vacio =  nullptr;
        for(int i=0; i<filas;i++){
            Pieza* aux = arreglo[i];
            while(aux != nullptr){
                if(aux->valor ==ID){
                    pieza=aux;
                }if(aux->valor==0){
                    vacio=aux;
                }
                aux=aux->next;
            }
        }
        if(pieza==nullptr){
            return false;
        }
        if(vacio==nullptr){
            return false;
        }
        int difFila = pieza->fila - vacio->fila;
        int difCol = pieza->col - vacio->col;
        if(difFila<0){
            difFila=difFila*-1;
        }
        if(difCol<0){
            difCol = difCol*-1;
        }
        if(difFila + difCol==1){
            int temp = pieza->valor;
            pieza->valor=vacio->valor;
            vacio->valor=temp;
            return true;
        }
        return false;
    }
};