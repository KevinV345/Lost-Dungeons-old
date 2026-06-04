#ifndef COMPILER_H_INCLUDED
#define COMPILER_H_INCLUDED

Expresion compilar_expresion(string exp,bool viene_de_acceso=false){
    Expresion r;
    #ifdef debug
    r.expresion_original=exp;
    #endif // debug
    string parte1,parte2;
    bool espacio_encontrado=false;
    for(char&c:exp){
        if(c==' '){
            if(!espacio_encontrado){
                espacio_encontrado=true;
                continue;
            }
        }
        if(!espacio_encontrado)parte1.push_back(c);
        else parte2.push_back(c);
    }
    if(parte1=="return"){
        r.type=ExpresionTypes::Return;
        r.siguiente=new Expresion(compilar_expresion(parte2));

        return r;
    }




    vector<string>operadores={"=>","!=","==",">=","<=","<",">","/=","*=","++","--","-=","+=","=","+","-","*","/","."};
    string str1,op,str2;
    bool punto_encontrado=false;
    /*buscando el perador*/
    for(string&operador:operadores){
        str1.clear();
        op.clear();
        str2.clear();
        char en_string=0;
        int en_array=0;
        int en_objeto=0;
        int en_parentesis=0;
        int op_encontrados=0;
        bool op_correcto=false;
        bool en_numero=false;
        bool primer_char=true;;
        for(char&c:exp){
            if(primer_char&&(c=='1'||c=='2'||c=='3'||c=='4'||c=='5'||c=='6'||c=='7'||c=='8'||c=='9'||c=='0')){
               en_numero=true;
            }else{
                if(c!='.')en_numero=false;
            }
            primer_char=false;
            if(operador!=".")en_numero=false;
            if(!en_string){
                if(c=='['){en_array++;}
                if(c==']'){en_array--;}
                if(c=='{'){en_objeto++;}
                if(c=='}'){en_objeto--;}
                if(c=='('){en_parentesis++;}
                if(c==')'){en_parentesis--;}
            }
            if(c=='"'||c=='\''){
                if(en_string==0)en_string=c;
                else if(en_string==c)en_string=0;
            }
            if(!en_numero&&!en_string&&!en_objeto&&!en_array&&!en_parentesis&&c=='.')punto_encontrado=true;
            if(!en_numero&&!op_correcto&&c==operador[op_encontrados]&&!en_string&&en_array==0&&en_objeto==0&&en_parentesis==0){

                op_encontrados++;
                op.push_back(c);
                if(op==operador)op_correcto=true;
            }else{
                if(op_encontrados){
                    if(!op_correcto)break;
                    str2.push_back(c);
                }else{
                    str1.push_back(c);
                }
            }
        }
        if(op_correcto){
            break;
        }
    }
    /*buscando el perador*/
    str1=trim(str1);
    if(str1.empty()&&op=="-"){
        str1="-"+str2;
        op="";
    }



    if(!op.empty()&&op!="."&&punto_encontrado){
        #ifdef debug
        cout<<"compilaicon->poniendole parentesis a la expresion por que tiene una operacion que obstaculiza al operador de acceso :"<<str1<<" -> ";
        #endif // debug
        str1="("+str1+")";
        #ifdef debug
        cout<<str1<<endl;
        #endif // debug
    }





    vector<string>function_values=separar_bloque_de_codigo(str1);
    string nombre,parametros,codigo,resto;
    nombre=function_values[0];
    parametros=function_values[1];
    codigo=function_values[2];
    resto=function_values[3];

    if(op=="=>"){
        op="";
        nombre="function";
        if(!(str1[0]=='('&&str1[str1.size()-1]==')')){
            parametros="("+str1+")";
        }else{
            parametros=str1;
        }
        if(!is_valid_object(str2)){
            codigo="{return "+str2+"}";
        }else{
            codigo=str2;
        }
    }


    if(op=="!=")r.op=ExpresionOperator::Diferencia;
    if(op=="==")r.op=ExpresionOperator::Igualdad;
    if(op==">=")r.op=ExpresionOperator::MayorIgual;
    if(op=="<=")r.op=ExpresionOperator::MenorIgual;;
    if(op=="<")r.op=ExpresionOperator::Menor;
    if(op==">")r.op=ExpresionOperator::Mayor;

    if(op=="/=")r.op=ExpresionOperator::DivisionPorSiMismo;
    if(op=="*=")r.op=ExpresionOperator::MultiplicacionPorSiMismo;
    if(op=="++")r.op=ExpresionOperator::Incremento;
    if(op=="--")r.op=ExpresionOperator::Decremento;
    if(op=="-=")r.op=ExpresionOperator::Disminucion;
    if(op=="+=")r.op=ExpresionOperator::Aumento;
    if(op=="=")r.op=ExpresionOperator::Asignacion;
    if(op=="+")r.op=ExpresionOperator::Suma;
    if(op=="-")r.op=ExpresionOperator::Resta;
    if(op=="*")r.op=ExpresionOperator::Multiplicacion;
    if(op=="/")r.op=ExpresionOperator::Division;
    if(op==".")r.op=ExpresionOperator::AccesMember;

    if(!parametros.empty()&&codigo!="."){
        if(nombre.empty()){
            r.type=ExpresionTypes::Parentesis;
            r.otras_expresiones.push_back(compilar_expresion(un_string(parametros)));
        }else{
            if(codigo.empty()){
                r.type=ExpresionTypes::FunctionExecution;
                if(is_valid_array(nombre))nombre=un_string(nombre);
                r.otras_expresiones.push_back( compilar_expresion(nombre));

                vector<string>params=str_to_array(parametros);
                for(string p:params){
                    r.otras_expresiones.push_back(compilar_expresion(p));
                }

            }else{
                if(nombre=="function"){
                    r.type=ExpresionTypes::LiteralFunction;
                    r.str=str_to_array(parametros);
                    vector<string>lines=code_to_lines(un_string(trim(codigo)));
                    for(string str:lines){
                        r.otras_expresiones.push_back(compilar_expresion(str));
                    }
                }
                if(nombre=="if"){
                    r.type=ExpresionTypes::IfStatement;
                    r.otras_expresiones.push_back(compilar_expresion(parametros));
                    vector<string>lines=code_to_lines(un_string(trim(codigo)));
                    for(string str:lines){
                        r.otras_expresiones.push_back(compilar_expresion(str));
                    }
                    resto=trim(resto);
                    if(!resto.empty()){
                        vector<string>vec=separar_bloque_de_codigo(resto);
                        if(vec[0]=="else"){
                            vector<string>lines=code_to_lines(un_string(trim(vec[2])));
                            r.siguiente=new Expresion();
                            r.siguiente->type=ExpresionTypes::ElseStatement;
                            for(string s:lines)
                                r.siguiente->otras_expresiones.push_back(compilar_expresion(s));
                        }
                    }

                }
                if(nombre=="while"){
                    r.type=ExpresionTypes::WhileStatement;
                    r.siguiente=new Expresion(compilar_expresion(parametros));
                    vector<string>lines=code_to_lines(un_string(trim(codigo)));
                    for(string str:lines){
                        r.otras_expresiones.push_back(compilar_expresion(str));
                    }
                }



            }
        }
    }else if(str1=="true"){
        r.type=ExpresionTypes::LiteralBool;
        r.str.push_back("1");
    }else if(str1=="false"){
        r.type=ExpresionTypes::LiteralBool;
        r.str.push_back("0");
    }else if(str1=="null"){
        r.type=ExpresionTypes::LiteralNull;
    }else if(str1=="undefined"){
        r.type=ExpresionTypes::LiteralUndefined;
    }
    else if(is_integer(str1)){
        r.type=ExpresionTypes::LiteralInt;
        r.str.push_back(number_to_buffer<int>(strtoi(str1)));
    }
    else
    if(is_float(str1)){
        r.type=ExpresionTypes::Literalfloat;
        r.str.push_back(number_to_buffer<float>(strtof(str1)));
    }
    else if(is_string(str1)){
        r.type=ExpresionTypes::LiteralString;
        r.str.push_back(un_string(str1));
    }
    else if(is_valid_var_name(str1)||(viene_de_acceso&&is_valid_array(str1)) ){
        r.type=ExpresionTypes::VarReference;
        if(is_valid_var_name(str1)){
            r.otras_expresiones.push_back(compilar_expresion("'"+str1+"'"));
        }else{
            r.otras_expresiones.push_back(compilar_expresion(un_string(str1)));
        }
    }else if(is_valid_array(str1)){
        r.type=ExpresionTypes::LiteralArray;
        vector<string>elementos=str_to_array(str1);
        for(string str:elementos){
            r.otras_expresiones.push_back(compilar_expresion(str));
        }
    }else if(is_valid_object(str1)){
        r.type=ExpresionTypes::LiteralObject;
        vector<string>elementos=str_to_array(str1);
        for(string str:elementos){
            vector<string>vec=get_key_value(str);
            string key=vec[0];
            string value=vec[1];
            if(value.empty())value=key;
            r.str.push_back(key);
            r.otras_expresiones.push_back(compilar_expresion(value));
        }
    }


    if(!str2.empty()){
        r.siguiente=new Expresion(compilar_expresion(str2,op=="."));
    }
    //cout<<"expresion "<<ExpresionOperator::to_string(r.op)<<" "<<ExpresionTypes::to_string(r.type)<<" compilada :"<<exp<<endl;
    return r;
}

#endif // COMPILER_H_INCLUDED
