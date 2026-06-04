#ifndef FUNCTION_H_INCLUDED
#define FUNCTION_H_INCLUDED

class Function{
    var primer_parametro;
public:
    vector<Expresion>expresiones;
    function<var(var)>c_fun=nullptr;
    vector<string>parametros;
    shared_ptr<Scope>padre;
    void execute(vector<var>values,var&r);
    void set_pp(var pp){
        primer_parametro=pp;
    }
};
#include "expresion.h"
void Function::execute(vector<var>values,var&r){
    if(primer_parametro.get_type()!=Datatypes::Undefined){
        values.insert(values.begin(),primer_parametro);
    }
    if(c_fun!=nullptr){
        var arg=values;
        r=c_fun(arg);
        return;
    }
    shared_ptr<Scope> MyScope(new Scope());
    values.resize(parametros.size());
    for(int i=0;i<parametros.size();i++){
        MyScope->get(parametros[i])=values[i];
    }
    MyScope->parent=padre;
    int i=0;
    while(i<expresiones.size()){
        var ret;
        expresiones[i].execute(MyScope,ret);
        if(expresiones[i].type==ExpresionTypes::Return){
            r=ret;
            return;
        }
        i++;
    }
}
var var::operator()(vector<var>arg){
    asert_type(Datatypes::Function);
    var r;
    funcion->execute(arg,r);
    return r;
}
void var::execute(vector<var>values,var&r){
    asert_type(Datatypes::Function);
    funcion->execute(values,r);
}
#endif // FUNCTION_H_INCLUDED
