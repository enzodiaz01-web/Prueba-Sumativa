#include <iostream>
#include <string>
#include <stack>
using namespace std;
void resolver(string ecuacion){
    stack <double> nums;
    stack <char> operacion;
    for(int i =0;i<ecuacion.length();i++){
        char aux = ecuacion[i];
        if(esNum(aux)){
            double valor=0;
            while(i<ecuacion.length() && esNum(ecuacion[i])){
                valor = (valor*10) + (ecuacion[i]- '0');
                i++;
            }
            i--;
            nums.push(valor);
        }else if(aux=='('){
            operacion.push('(');
        }
        else if (aux==')'){
            while(!operacion.empty() && operacion.top()!='('){
                if(Tope(nums,operacion)==false){
                    cout<<"Ecuacion mas escrita"<<endl;
                    return;
                }
            }if(!operacion.empty())operacion.pop();
            else{
                cout<<"Parentesis desbalanceado"<<endl;
                return;
            }
        }
        else if(aux=='+' || aux=='-' || aux =='*' || aux=='/'){
            while(!operacion.empty() && Precedencia(operacion.top())>= obtenerPrecedencia(aux)){
                if (Tope(nums, operacion) == false) {
                    cout << "Error: Ecuacion mal descrita" << endl;
                    return;
                }
            }
            operacion.push(aux);
        }
         else {
            cout << "Error: Caracter invalido" << endl;
            return;
        }
    }
    while (!operacion.empty()) {
        if (operacion.top() == '(') {
            cout << "Error: Parentesis desbalanceados" << endl;
            return;
        }
        if (procesarTope(nums, operacion) == false) {
            cout << "Error: Ecuacion mal descrita" << endl;
            return;
        }
    }

    if (nums.size() == 1 && operacion.empty()) {
        cout << "Resultado: " << nums.top() << endl;
    } else {
        cout << "Error: Ecuacion mal descrita" << endl;
    }
}

bool esNum(char c) {
    if (c >= '0' && c <= '9') {
        return true;
    }
    return false;
}

int Precedencia(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

double calcular(double a, double b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    if (op == '/') {
        if (b != 0) return a / b;
    }
    return 0;
}

bool Tope(stack<double> &numeros, stack<char> &operadores) {
    if (numeros.empty()) return false;
    double b = numeros.top(); numeros.pop();

    if (numeros.empty()) return false;
    double a = numeros.top(); numeros.pop();

    if (operadores.empty()) return false;
    char op = operadores.top(); operadores.pop();

    numeros.push(calcular(a, b, op));
    return true;
}
