//Enzo Diaz Parra, 21.653.611-8


#include <iostream>
#include <string>
#include <stack>
using namespace std;
bool huboError = false;
bool esInt(char c){
    return (c>='0' && c <='9');
}
void Tope(stack<double>& vals, stack<char>& ops){
    if (vals.size() < 2) {
        cout << "Error: Faltan numeros para operar." << endl;
        huboError = true;
        return;
    }
    double val2 = vals.top(); vals.pop();
    double val1 = vals.top(); vals.pop();
    char op = ops.top(); ops.pop();
    double res = 0;
    if (op == '+') res = val1 + val2;
    else if (op == '-') res = val1 - val2;
    else if (op == '*') res = val1 * val2;
    else if (op == '/') {
        if (val2 == 0) {
            cout << "Error: Division por cero." << endl;
            huboError = true;
            return;
        }
        res = val1 / val2;
    }
    vals.push(res);
}
int Papomuda(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}
double resolverEcu(string ecuacion){
    huboError=false;
    stack<double> valores;
    stack<char> operadores;
    for(int i =0;i<ecuacion.length(); i++){
        if(huboError) return 0;
        char caracter = ecuacion[i];
        if(caracter==' ') continue;
        if(esInt(caracter)){
            string numero_string = "";
            while (i < ecuacion.length() && esInt(ecuacion[i])) {
                numero_string += ecuacion[i];
                i++;
            }
            i--;
            double valor=stoi(numero_string);
            valores.push(valor);
        }
        else if(caracter=='(') {
            operadores.push('(');
        }
        else if (caracter==')'){
            while(!operadores.empty() && operadores.top()!='('){
                Tope(valores, operadores);  
                if(huboError) return 0;
            }
            if(!operadores.empty()) operadores.pop();
            else{
                cout<<"Error: parantesis desbalanceado"<<endl;
                huboError=true;
                return 0;
            }
        }else if (caracter=='+' || caracter=='-' || caracter=='*'|| caracter=='/'){
            while(!operadores.empty() && operadores.top() !='(' && Papomuda(operadores.top())>=Papomuda(caracter)){
                Tope(valores,operadores);
                if(huboError) return 0;
            }
            operadores.push(caracter);
        }else{
            cout<<"Error: Caracter desconocido"<<endl;
            huboError=true;
            return 0;
        }
    }
    while (!operadores.empty()) {
        if (valores.size() < 2 || operadores.top() == '(') {
            cout << "Error: Parentesis sin cerrar." << endl; huboError = true; return 0;
        }
        Tope(valores,operadores);
        if (huboError) return 0;
    }
    if (valores.empty()) return 0;
    return valores.top();
}