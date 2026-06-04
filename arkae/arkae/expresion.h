#ifndef EXPRESION_H_INCLUDED
#define EXPRESION_H_INCLUDED

namespace ExpresionTypes{
    enum{
        UnExpected,
        LiteralUndefined,
        LiteralNull,

        LiteralBool,
        LiteralInt,
        Literalfloat,
        LiteralString,
        LiteralArray,
        LiteralObject,
        VarReference,
        FunctionExecution,
        LiteralFunction,
        Return,
        Parentesis,
        IfStatement,
        ElseStatement,
        WhileStatement
    };
    string to_string(unsigned char t){
        switch(t){
            case LiteralInt:return "LiteralInt";
            case Literalfloat:return "Literalfloat";
            case LiteralString:return "LiteralString";
            case LiteralArray:return "LiteralArray";
            case LiteralObject:return "LiteralObject";
            case VarReference:return "VarReference";
            case FunctionExecution:return "FunctionExecution";
            case LiteralFunction:return "LiteralFunction";
            case Return:return "Return";
            case Parentesis:return "Parentesis";

            case LiteralBool:return "LiteralBool";
            case LiteralNull:return "LiteralNull";
            case LiteralUndefined:return "LiteralUndefined";
            case IfStatement:return "IfStatement";
            case WhileStatement:return "WhileStatement";
            case UnExpected:return "UnExpected";
        }
        return "no se";
    }
}
namespace ExpresionOperator{
    enum{
        Nulo,
        Suma,
        Resta,
        Multiplicacion,
        Division,
        Asignacion,
        Incremento,
        Decremento,
        Aumento,
        Disminucion,
        MultiplicacionPorSiMismo,
        DivisionPorSiMismo,
        AccesMember,
        Igualdad,
        Diferencia,
        Mayor,
        Menor,
        MayorIgual,
        MenorIgual,

    };
    string to_string(unsigned char t){
        switch(t){
            case Nulo:return "Nulo";
            case Suma:return "Suma";
            case Resta:return "Resta";
            case Multiplicacion:return "Multiplicacion";
            case Division:return "Division";
            case Asignacion:return "Asignacion";
            case Incremento:return "Incremento";
            case Decremento:return "Decremento";
            case Aumento:return "Aumento";
            case Disminucion:return "Disminucion";
            case MultiplicacionPorSiMismo:return "MultiplicacionPorSiMismo";
            case DivisionPorSiMismo:return "DivisionPorSiMismo";
            case AccesMember:return "AccesMember";

            case Igualdad:return "Igualdad";
            case Diferencia:return "Diferencia";
            case Mayor:return "Mayor";
            case Menor:return "Menor";
            case MayorIgual:return "MayorIgual";
            case MenorIgual:return "MenorIgual";
        }
        return "no se";
    }
}

class Expresion{
public:
    #ifdef debug
    string expresion_original;
    #endif // debug
    unsigned char type=0;
    vector<string> str;
    unsigned char op=ExpresionOperator::Nulo;
    Expresion*siguiente;
    vector<Expresion>otras_expresiones;
    //shared_ptr<recursive_mutex>m=shared_ptr<recursive_mutex>(new recursive_mutex());
    void execute(shared_ptr<Scope>scope,var&r,var*objeto_con_la_variable_a_acceder=NULL,var**referencia=NULL){
        //lock_guard<recursive_mutex>__lock__(*m);
        #ifdef debug
        cout<<blue<<" ejecutando "<<ExpresionOperator::to_string(op)+" "+ExpresionTypes::to_string(type)<<" "<<expresion_original<<" : ";
        for(string s:str)cout<<blue<<s<<" ";
        cout<<endl<<white;
        #endif // debug
        var value2;
        var value;
        var*target=objeto_con_la_variable_a_acceder;
        switch(type){
            case ExpresionTypes::Parentesis:{
                    var*ref=NULL;
                    otras_expresiones[0].execute(scope,value,target,&ref);
                    target=&value;
                    if(ref){
                        target=ref;
                    }
                }
                break;
            case ExpresionTypes::Return:{
                    siguiente->execute(scope,r);
                    return;
                }
                break;
            case ExpresionTypes::IfStatement:{
                    var cond;
                    Expresion cond_expresion=otras_expresiones[0];
                    cond_expresion.execute(scope,cond);
                    vector<Expresion>body=otras_expresiones;
                    body.erase(body.begin());
                    if(cond.is_true()){
                        Function f;
                        f.expresiones=body;
                        f.padre=scope;
                        var null;
                        f.execute({},null);
                        return;
                    }else{
                        if(siguiente&&siguiente->type==ExpresionTypes::ElseStatement){
                            body=siguiente->otras_expresiones;
                            Function f;
                            f.expresiones=body;
                            f.padre=scope;
                            var null;
                            f.execute({},null);
                            return;
                        }
                    }
                }
                break;
            case ExpresionTypes::WhileStatement:{
                    var cond;
                    siguiente->execute(scope,cond);
                    while(cond.is_true()){
                        shared_ptr<Function>f(new Function());
                        f->expresiones=otras_expresiones;
                        f->padre=scope;
                        var null;
                        f->execute({},null);
                        siguiente->execute(scope,cond);
                    }
                    return;
                }
                break;


            case ExpresionTypes::LiteralFunction:{
                shared_ptr<Function>f(new Function());
                f->expresiones=otras_expresiones;
                f->parametros=str;
                f->padre=scope;
                value=f;
                }
                break;



            case ExpresionTypes::LiteralObject:{
                    value.set_as_object();
                    for(int i=0;i<otras_expresiones.size();i++){
                        var e;
                        otras_expresiones[i].execute(scope,e);
                        value[str[i]]=e;
                    }
                }
                break;
            case ExpresionTypes::LiteralArray:{
                    value.set_as_array();
                    for(int i=0;i<otras_expresiones.size();i++){
                        var e;
                        otras_expresiones[i].execute(scope,e);
                        value.push_back(e);
                    }
                }
                break;
            case ExpresionTypes::LiteralNull:{
                value.set_null();
                }
                break;
            case ExpresionTypes::LiteralUndefined:{
                value.clear();
                }
                break;


            case ExpresionTypes::LiteralBool:{
                value.set_bool(str[0]=="1");
                }
                break;
            case ExpresionTypes::LiteralInt:{
                value=buffer_to_number<int>(str[0]);
                }
                break;
            case ExpresionTypes::Literalfloat:{
                value=buffer_to_number<float>(str[0]);
                }
                break;
            case ExpresionTypes::LiteralString:{
                value=str[0];
                }
                break;
            case ExpresionTypes::VarReference:{
                    var index;
                    otras_expresiones[0].execute(scope,index);
                    if(objeto_con_la_variable_a_acceder){
                        unsigned char type=target->get_type();
                        unsigned char index_type=index.get_type();
                        if(index_type==Datatypes::String){


                            if(type==Datatypes::Object){
                                target=&target->acces_to_member((string)index);
                            }else
                            if((string)index=="string"){
                                var res;
                                res=target->to_string();
                                target=&res;
                            }else{



                    /**//**//**//**//**//**//**//**//*miembros personalizados*//**//**//**//**//**//**//**//**/
                                if(type==Datatypes::String){
                                    string key=(string)index;
                                    var res;
                                    if(key=="length")
                                        res=target->string_size();
                                    else{
                                        res=scope->get("__protos__")["string"][key];
                                        res.get_fun()->set_pp(*target);
                                    }
                                    target=&res;
                                }
                                if(type==Datatypes::Array){
                                    string key=(string)index;

                                    var res;
                                    if(key=="length")
                                        res=target->array_size();
                                    else{
                                        res=scope->get("__protos__")["array"][key];
                                        res.get_fun()->set_pp(*target);
                                    }
                                    target=&res;
                                }
                                if(type==Datatypes::Function){
                                    string key=(string)index;
                                    var res;
                                    res=scope->get("__protos__")["function"][key];
                                    res.get_fun()->set_pp(*target);

                                    target=&res;
                                }
                    /**//**//**//**//**//**//**//**//*miembros personalizados*//**//**//**//**//**//**//**//**/



                            }
                        }else if(index_type==Datatypes::Int){
                            if(type==Datatypes::Array){
                                target=&target->acces_to_member((int)index);
                            }
                            else if(type==Datatypes::String){
                                var cha=target->get_string_char((int)index);
                                target=&cha;
                            }
                        }
                    }
                    else
                        target=&scope->get((string)index);
                    value=*target;
                    if(referencia){
                        *referencia=target;
                    }
                }
                break;
            case ExpresionTypes::FunctionExecution:{
                    vector<var>params;
                    for(int i=1;i<otras_expresiones.size();i++){
                        var p;
                        otras_expresiones[i].execute(scope,p);
                        params.push_back(p);
                    }
                    if(objeto_con_la_variable_a_acceder){

                        var index;
                        otras_expresiones[0].execute(scope,index,target);
                        if(index.get_type()==Datatypes::Function){
                            index.execute(params,value);
                        }else{
                            otras_expresiones[0].execute(scope,index);
                            target->acces_to_member((string)index).execute(params,value);
                        }
                    }else{
                        var index;
                        otras_expresiones[0].execute(scope,index);
                        index.execute(params,value);
                    }
                }
                break;
        }
        switch(op){
            case ExpresionOperator::Nulo:
                r=value;
                break;

            case ExpresionOperator::Igualdad:
                siguiente->execute(scope,value2);
                r.set_bool(value==value2);
                break;
            case ExpresionOperator::Diferencia:
                siguiente->execute(scope,value2);
                r.set_bool(value!=value2);
                break;
            case ExpresionOperator::Mayor:
                siguiente->execute(scope,value2);
                r.set_bool(value>value2);
                break;
            case ExpresionOperator::Menor:
                siguiente->execute(scope,value2);
                r.set_bool(value<value2);
                break;
            case ExpresionOperator::MayorIgual:
                siguiente->execute(scope,value2);
                r.set_bool(value>=value2);
                break;
            case ExpresionOperator::MenorIgual:
                siguiente->execute(scope,value2);
                r.set_bool(value<=value2);
                break;



            case ExpresionOperator::Suma:
                siguiente->execute(scope,value2);
                r=value+value2;
                break;
            case ExpresionOperator::Resta:
                siguiente->execute(scope,value2);
                r=value-value2;
                break;
            case ExpresionOperator::Multiplicacion:
                siguiente->execute(scope,value2);
                r=value*value2;
                break;
            case ExpresionOperator::Division:
                siguiente->execute(scope,value2);

                r=value/value2;
                break;
            case ExpresionOperator::Asignacion:
                siguiente->execute(scope,value2);
                *target=value2;
                r=*target;
                break;
            case ExpresionOperator::Incremento:{
                    r=*target;
                    *target=(*target+(var)1);
                }
                break;
            case ExpresionOperator::Decremento:{
                    r=*target;
                    *target=(*target-(var)1);
                }
                break;
            case ExpresionOperator::Aumento:{
                    siguiente->execute(scope,value2);
                    r=*target;
                    *target=(*target+(var)value2);
                }
                break;
            case ExpresionOperator::Disminucion:{
                    siguiente->execute(scope,value2);
                    r=*target;
                    *target=(*target-(var)value2);
                }
                break;
            case ExpresionOperator::MultiplicacionPorSiMismo:{
                    siguiente->execute(scope,value2);
                    r=*target;
                    *target=(*target)*value2;
                }
                break;
            case ExpresionOperator::DivisionPorSiMismo:{
                    siguiente->execute(scope,value2);
                    r=*target;
                    *target=(*target/(var)value2);
                }
            case ExpresionOperator::AccesMember:
                siguiente->execute(scope,r,&value,referencia);
                break;
        }
    }
};

#endif // EXPRESION_H_INCLUDED
