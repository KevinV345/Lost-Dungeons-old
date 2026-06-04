#ifndef ARKAE_H_INCLUDED
#define ARKAE_H_INCLUDED
#include <iostream>
#include <fstream>
#include <string>
#include <string.h>
#include <sstream>
#include <windows.h>
#include <memory>
#include <map>
#include <vector>
#include <algorithm>
#include <functional>
#include <ctime>
using namespace std;
class Expresion;
class Function;
#include "color.h"
#include "string_functions.h"
#include "var.h"
#include "scope.h"
shared_ptr<Scope>global;
#include "function.h"
#include "compiler.h"
Function cargar_compilar(string path);
#include "c_functions.h"
#ifdef ALLEGRO_API
#include "allegro_functions.h"
#endif // ALLEGRO_API



Function cargar_compilar(string path){
    vector<string>lineas=code_to_lines(load_file(path));
    Function f;
    f.padre=global;
    for(string line:lineas){
        if(trim(line).empty())continue;
        f.expresiones.push_back(compilar_expresion(line));

    }
    return f;
}


void cargar_scope(){
    srand(time(nullptr));
    global=shared_ptr<Scope>(new Scope());
    global->get("console").set_as_object();
    global->get("math").set_as_object();
    global->get("system").set_as_object();
    global->get("object").set_as_object();

    global->get("system")["exit"]=c_fun_to_fun([](var arg)->var{
        if(arg.array_size()==0)arg.push_back(0);
        exit(arg[0]);
    });

    global->get("console")["write"]=c_fun_to_fun([](var arg)->var{
        cout<<blue;
        for(int i=0;i<arg.array_size();i++){
            cout<<arg[i];
        }
        cout<<white<<flush<<endl;
        return var();
    });
    global->get("bind_function")=c_fun_to_fun([](var arg)->var{
        shared_ptr<Function>f(new Function());
        f->expresiones=arg[0].get_fun()->expresiones;
        f->c_fun=arg[0].get_fun()->c_fun;
        f->parametros=arg[0].get_fun()->parametros;


        shared_ptr<Scope>nscope(new Scope(arg[1]));
        nscope->parent=arg[0].get_fun()->padre;
        f->padre=nscope;
        return f;
    });
    global->get("object")["keys"]=c_fun_to_fun([](var arg)->var{
        var r;
        r.set_as_array();
        for(string&s:arg[0].get_object_keys()){
            r.push_back(s);
        }
        return r;
    });
    global->get("object")["values"]=c_fun_to_fun([](var arg)->var{
        var r;
        r.set_as_array();
        for(string&s:arg[0].get_object_keys()){
            r.push_back(arg[0][s]);
        }
        return r;
    });




    global->get("typeof")=c_fun_to_fun([](var arg)->var{
        var r(arg[0].get_str_type());
        return r;
    });
    global->get("import")=c_fun_to_fun([](var arg)->var{
        Function f=cargar_compilar(arg[0]);
        var r;
        f.execute({},r);
        return r;
    });
    /*array operations*/
    global->get("array_push")=c_fun_to_fun([](var arg)->var{
        arg[0].push_back(arg[1]);
        return var();
    });
    global->get("array_pop")=c_fun_to_fun([](var arg)->var{
        return arg[0].pop();
    });


    global->get("array_shift")=c_fun_to_fun([](var arg)->var{
        return arg[0].shift();
    });
    global->get("array_unshift")=c_fun_to_fun([](var arg)->var{
            arg[0].unshif(arg[1]);
        return var();
    });
    /*array operations*/
    /*math*/
    global->get("math")["random"]=c_fun_to_fun([](var arg)->var{
        return ((int)arg[0])+rand()%(((int)arg[1])+1-((int)arg[0]));
    });
    /*math*/
    global->get("global")=global->storage;





    #ifdef ALLEGRO_API
    global->get("allegro")=get_allegro_funcitons();
    #endif // ALLEGRO_API

    Function f=cargar_compilar("protos.h");
    var r;
    f.execute({},r);
    global->get("__protos__")=r;
}


#endif // ARKAE_H_INCLUDED
