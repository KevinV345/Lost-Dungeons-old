#ifndef VAR_H_INCLUDED
#define VAR_H_INCLUDED


namespace Datatypes{
    enum{
        Undefined,Null,Int,Float,String,Array,Object,Function,Bool
    };
    const char*to_string(unsigned char t){
        switch(t){
        case Undefined:return "undefined";
        case Null     :return "null";
        case Int      :return "int";
        case Float    :return "float";
        case String   :return "string";
        case Array    :return "array";
        case Object   :return "object";
        case Function :return "function";
        case Bool:return "bool";
        default:
            return ((string)"no se ha definido el tipo para "+itostr(t)).c_str();
        }
    }
}
class var{
    string value;
    shared_ptr<map<string,var>>object=nullptr;
    shared_ptr<vector<var>>array=nullptr;
    unsigned char Type=Datatypes::Undefined;
    shared_ptr<Function>funcion;
    public:
    string get_str_type();
    unsigned char get_type()const{return Type;};
    void execute(vector<var>values,var&r);
    var(){}
    var(shared_ptr<Function>);
    var(vector<var>);
    var(int);
    var(float);
    var(string);
    operator int();
    operator float();
    operator string();
    void asert_type(unsigned char);
    void clear();
    var&acces_to_member(string);
    var&acces_to_member(int);
    var&operator[](const char*);
    var&operator[](string);
    var&operator[](int);
    void set_as_object();
    void set_as_array();
    void push_back(var);

    void unshif(var);
    var shift();
    var pop();

    bool object_have_member(string);
    shared_ptr<Function>get_fun();
    vector<string>get_member_strings(vector<shared_ptr<map<string,var>>>parents,vector<shared_ptr<vector<var>>>array_parents);
    string get_object_string(vector<shared_ptr<map<string,var>>>parents,vector<shared_ptr<vector<var>>>array_parents);
    string get_array_string(vector<shared_ptr<vector<var>>>parents,vector<shared_ptr<map<string,var>>>object_parents);
    string to_string();
    var get_string_char(int);
    bool is_true(){
        switch(Type){
            case Datatypes::Undefined: return false;
            case Datatypes::Null:      return false;
            case Datatypes::Int:       return (int)*this;
            case Datatypes::Float:     return (float)*this;
            case Datatypes::String:    return !value.empty();
            case Datatypes::Array:     return !array->empty();
            case Datatypes::Object:    return !object->empty();
            case Datatypes::Function:  return true;
            case Datatypes::Bool:      return value[0];
        }
        return false;
    }
    void set_bool(bool v){
        clear();
        Type=Datatypes::Bool;
        value.push_back(v);
    }
    bool get_bool(){
        clear();
        asert_type(Datatypes::Bool);
        return value[0];
    }
    void set_null(){
        clear();
        Type=Datatypes::Null;
    }
    vector<string>get_object_keys(){
        asert_type(Datatypes::Object);

        vector<string>r;
        for(auto&p:*object){
            r.push_back(p.first);
        }
        return r;
    }


    int array_size(){return array->size();};
    int string_size(){return value.size();};
    var operator()(vector<var>arg);
};

/**//**//**//**//**//**//**//**//**//**//**//**/
/**//**//**//**//**//**//**//**//**//**//**//**/
#define object_tab "    "
vector<string>var::get_member_strings(vector<shared_ptr<map<string,var>>>parents,vector<shared_ptr<vector<var>>>array_parents){
    asert_type(Datatypes::Object);
    for(shared_ptr<map<string,var>>&o:parents){
        if(o==object)return {"Ref"};
    }
    parents.push_back(object);

    vector<string>r;
    r.push_back("{");
    for(pair<string,var>v:*object){
        if(v.second.get_type()==Datatypes::Object){
            if(v.second.object->empty()){
                r.push_back(v.first+":"+"{}"+",");
            }else{
                vector<string>members=v.second.get_member_strings(parents,array_parents);

                if(members[0]!="Ref"){
                    members[0]=v.first+":"+members[0];
                    r.push_back(members[0]);
                    for(int i=1;i<members.size()-1;i++){
                        r.push_back(object_tab+members[i]);
                    }
                    r.push_back(members[members.size()-1]);
                }else{
                    r.push_back(v.first+":"+"{Ref}"+",");
                }
            }

        }else {
            if(v.second.get_type()==Datatypes::String)
                r.push_back(v.first+":'"+(string)v.second+"',");
            else if(v.second.get_type()==Datatypes::Array)
                r.push_back(v.first+":"+v.second.get_array_string(array_parents,parents)+",");
            else
                r.push_back(v.first+":"+v.second.to_string()+",");
        }
    }


    r[r.size()-1].pop_back();
    r.push_back("},");


    return r;
}
string var::get_object_string(vector<shared_ptr<map<string,var>>>parents,vector<shared_ptr<vector<var>>>array_parents){
    asert_type(Datatypes::Object);
    if(object->empty())return "{}";
    string r;
    vector<string>strs=get_member_strings(parents,array_parents);
    if(strs[0]=="Ref")return "{Ref}";


    r+=strs[0]+"\n";
    for(int i=1;i<strs.size()-1;i++){
        r+=object_tab+strs[i]+"\n";
    }
    r+=strs[strs.size()-1];
    r.pop_back();
    return r;
}
string var::get_array_string(vector<shared_ptr<vector<var>>>parents,vector<shared_ptr<map<string,var>>>object_parents){
    asert_type(Datatypes::Array);
    if(array->empty())return "[]";

    for(shared_ptr<vector<var>>a:parents){
        if(array==a)return "[Ref]";
    }
    parents.push_back(array);
    string r="[";
    for(int i=0;i<array->size();i++){
        if((*array)[i].get_type()==Datatypes::String)
            r+="'"+ (string)((*array)[i])+"',";
        else if((*array)[i].get_type()==Datatypes::Array)
            r+=(*array)[i].get_array_string(parents,object_parents)+",";
        else if((*array)[i].get_type()==Datatypes::Object){
            r+=(*array)[i].get_object_string(object_parents,parents)+",";

        }else
            r+=(*array)[i].to_string()+",";
    }
    r.pop_back();
    return r+"]";
}

string var::to_string(){
    switch(Type){
        case Datatypes::Int:return    itostr((int)*this).c_str();
        case Datatypes::Float:return  ftostr((float)*this).c_str();
        case Datatypes::String:return (string)*this;
        case Datatypes::Array:return  get_array_string({},{});
        case Datatypes::Object:return get_object_string({},{});
        case Datatypes::Bool:return value[0]?"true":"false";
        case Datatypes::Function:return "function";


        case Datatypes::Null:return "null";
        case Datatypes::Undefined:return "undefined";
    }
    return "unexpected value";
}
/**//**//**//**//**//**//**//**//**//**//**//**/
/**//**//**//**//**//**//**//**//**//**//**//**/



shared_ptr<Function>var::get_fun(){
    asert_type(Datatypes::Function);
    return funcion;
}


var::var(vector<var>arg){
    set_as_array();
    *array=arg;
}
var::var(int v){
    clear();
    Type=Datatypes::Int;
    value.assign((char*)(&v),(char*)(&v)+sizeof(int));
}
var::var(float v){
    clear();
    Type=Datatypes::Float;
    value.assign((char*)(&v),(char*)(&v)+sizeof(float));
}

var::var(string v){
    clear();
    Type=Datatypes::String;
    value=v;
}
bool var::object_have_member(string str_){
    asert_type(Datatypes::Object);
    return object->find(str_)!=object->end();
}
string var::get_str_type(){
    return Datatypes::to_string(Type);
}

inline basic_ostream<char>&operator<<(basic_ostream<char>&o,var&v){
    o<<v.to_string();
    return o;
}

var::var(shared_ptr<Function>v){
    clear();
    Type=Datatypes::Function;
    funcion=v;
}

var&var::acces_to_member(string str){
    asert_type(Datatypes::Object);
    return (*object)[str];
}
void var::push_back(var v){
    asert_type(Datatypes::Array);
    array->push_back(v);
}
void var::unshif(var v){
    asert_type(Datatypes::Array);
    array->insert(array->begin(),v);
}
var var::shift(){
    asert_type(Datatypes::Array);
    if(array->empty())return var();
    var r=(*array)[0];
    array->erase(array->begin());
    return r;
}
var var::pop(){
    asert_type(Datatypes::Array);
    if(array->empty())return var();
    var r=(*array)[array->size()-1];
    array->pop_back();
    return r;
}





var var::get_string_char(int index){
    asert_type(Datatypes::String);
    if(index<0)throw (string)"el indice no puede ser negativo";
    if(index>=value.size())throw (string)"el indice no puede ser mayor al tamaño del string";
    string r;
    r.push_back(value[index]);
    return r;
}
var&var::acces_to_member(int index){
    asert_type(Datatypes::Array);
    if(index<0)throw (string)"el indice no puede ser negativo";
    if(index>=array->size())throw (string)"el indice no puede ser mayor al tamaño del array";
    return (*array)[index];
}
var&var::operator[](int index){
    return acces_to_member(index);
}
var&var::operator[](string str){
    return acces_to_member(str);
}
var&var::operator[](const char*str){
    return acces_to_member((string)str);
}
void var::set_as_object(){
    clear();
    Type=Datatypes::Object;
    object=shared_ptr<map<string,var>>(new map<string,var>());
}
void var::set_as_array(){
    clear();
    Type=Datatypes::Array;
    array=shared_ptr<vector<var>>(new vector<var>());
}

var::operator int(){
    asert_type(Datatypes::Int);
    return *(int*)&value[0];
}
var::operator float(){
    asert_type(Datatypes::Float);
    return *(float*)&value[0];
}
var::operator string(){
    asert_type(Datatypes::String);
    return value;
}
void var::asert_type(unsigned char t){
    if(Type!=t)throw (string)"se intento leer un valor tipo "+Datatypes::to_string(t)+" pero la variable es tipo "+Datatypes::to_string(Type);
}
void var::clear(){
    value.clear();
    object=nullptr;
    array=nullptr;
    Type=Datatypes::Undefined;
}

var operator+(var a,var b){



    switch(a.get_type()){
        case Datatypes::Int:switch(b.get_type()){
            case Datatypes::Int   :return (int)a+(int)b;
            case Datatypes::Float :return (int)a+(float)b;
            case Datatypes::String:return itostr((int)a)+(string)b;
        }
        break;
        case Datatypes::Float:switch(b.get_type()){
            case Datatypes::Int   :return (float)a+(int)b;
            case Datatypes::Float :return (float)a+(float)b;
            case Datatypes::String:return ftostr((float)a)+(string)b;
        }
        break;
        case Datatypes::String:switch(b.get_type()){
            case Datatypes::Int   :return (string)a+itostr((int)b);
            case Datatypes::Float :return (string)a+ftostr((float)b);
            case Datatypes::String:return (string)a+(string)b;
        }
        break;
    }

    throw (string)"operacion invalida entre los tipos "+Datatypes::to_string(a.get_type())+" y "+Datatypes::to_string(b.get_type());
}
var operator-(var a,var b){
    switch(a.get_type()){
        case Datatypes::Int:switch(b.get_type()){
            case Datatypes::Int   :return (int)a-(int)b;
            case Datatypes::Float :return (int)a-(float)b;
        }
        break;
        case Datatypes::Float:switch(b.get_type()){
            case Datatypes::Int   :return (float)a-(int)b;
            case Datatypes::Float :return (float)a-(float)b;
        }
        break;
    }
    throw (string)"operacion invalida entre los tipos "+Datatypes::to_string(a.get_type())+" y "+Datatypes::to_string(b.get_type());
}
var operator*(var a,var b){
    switch(a.get_type()){
        case Datatypes::Int:switch(b.get_type()){
            case Datatypes::Int   :return (int)a*(int)b;
            case Datatypes::Float :return (int)a*(float)b;
        }
        break;
        case Datatypes::Float:switch(b.get_type()){
            case Datatypes::Int   :return (float)a*(int)b;
            case Datatypes::Float :return (float)a*(float)b;
        }
        break;
    }
    throw (string)"operacion invalida entre los tipos "+Datatypes::to_string(a.get_type())+" y "+Datatypes::to_string(b.get_type());
}
var operator/(var a,var b){
    switch(a.get_type()){
        case Datatypes::Int:switch(b.get_type()){
            case Datatypes::Int   :return (float)((int)a)/(float)((int)b);
            case Datatypes::Float :return (float)((int)a)/(float)b;
        }
        break;
        case Datatypes::Float:switch(b.get_type()){
            case Datatypes::Int   :return (float)a/(float)((int)b);
            case Datatypes::Float :return (float)a/(float)b;
        }
        break;
    }
    throw (string)"operacion invalida entre los tipos "+Datatypes::to_string(a.get_type())+" y "+Datatypes::to_string(b.get_type());
}



bool operator==(var a,var b){

    switch(a.get_type()){
        case Datatypes::Int:switch(b.get_type()){
            case Datatypes::Int   :return (int)a==(int)b;
            case Datatypes::Float :return (int)a==(float)b;
            case Datatypes::String:return (int)a==(string)b;
        }
        break;
        case Datatypes::Float:switch(b.get_type()){
            case Datatypes::Int   :return (float)a==(int)b;
            case Datatypes::Float :return (float)a==(float)b;
            case Datatypes::String:return (float)a==(string)b;
        }
        break;
        case Datatypes::String:switch(b.get_type()){
            case Datatypes::Int   :return (string)a==(int)b;
            case Datatypes::Float :return (string)a==(float)b;
            case Datatypes::String:return (string)a==(string)b;
        }
        break;
    }
    throw (string)"operacion invalida entre los tipos "+Datatypes::to_string(a.get_type())+" y "+Datatypes::to_string(b.get_type());
}
bool operator!=(var a,var b){
    switch(a.get_type()){
        case Datatypes::Int:switch(b.get_type()){
            case Datatypes::Int   :return (int)a!=(int)b;
            case Datatypes::Float :return (int)a!=(float)b;
            case Datatypes::String:return (int)a!=(string)b;
        }
        break;
        case Datatypes::Float:switch(b.get_type()){
            case Datatypes::Int   :return (float)a!=(int)b;
            case Datatypes::Float :return (float)a!=(float)b;
            case Datatypes::String:return (float)a!=(string)b;
        }
        break;
        case Datatypes::String:switch(b.get_type()){
            case Datatypes::Int   :return (string)a!=(int)b;
            case Datatypes::Float :return (string)a!=(float)b;
            case Datatypes::String:return (string)a!=(string)b;
        }
        break;
    }
    throw (string)"operacion invalida entre los tipos "+Datatypes::to_string(a.get_type())+" y "+Datatypes::to_string(b.get_type());
}

bool operator>=(var a,var b){
    switch(a.get_type()){
        case Datatypes::Int:switch(b.get_type()){
            case Datatypes::Int   :return (int)a>=(int)b;
            case Datatypes::Float :return (int)a>=(float)b;
            case Datatypes::String:return (int)a>=(string)b;
        }
        break;
        case Datatypes::Float:switch(b.get_type()){
            case Datatypes::Int   :return (float)a>=(int)b;
            case Datatypes::Float :return (float)a>=(float)b;
            case Datatypes::String:return (float)a>=(string)b;
        }
        break;
        case Datatypes::String:switch(b.get_type()){
            case Datatypes::Int   :return (string)a>=(int)b;
            case Datatypes::Float :return (string)a>=(float)b;
            case Datatypes::String:return (string)a>=(string)b;
        }
        break;
    }
    throw (string)"operacion invalida entre los tipos "+Datatypes::to_string(a.get_type())+" y "+Datatypes::to_string(b.get_type());
}

bool operator<=(var a,var b){
    switch(a.get_type()){
        case Datatypes::Int:switch(b.get_type()){
            case Datatypes::Int   :return (int)a<=(int)b;
            case Datatypes::Float :return (int)a<=(float)b;
            case Datatypes::String:return (int)a<=(string)b;
        }
        break;
        case Datatypes::Float:switch(b.get_type()){
            case Datatypes::Int   :return (float)a<=(int)b;
            case Datatypes::Float :return (float)a<=(float)b;
            case Datatypes::String:return (float)a<=(string)b;
        }
        break;
        case Datatypes::String:switch(b.get_type()){
            case Datatypes::Int   :return (string)a<=(int)b;
            case Datatypes::Float :return (string)a<=(float)b;
            case Datatypes::String:return (string)a<=(string)b;
        }
        break;
    }
    throw (string)"operacion invalida entre los tipos "+Datatypes::to_string(a.get_type())+" y "+Datatypes::to_string(b.get_type());
}


bool operator>(var a,var b){
    switch(a.get_type()){
        case Datatypes::Int:switch(b.get_type()){
            case Datatypes::Int   :return (int)a>(int)b;
            case Datatypes::Float :return (int)a>(float)b;
            case Datatypes::String:return (int)a>(string)b;
        }
        break;
        case Datatypes::Float:switch(b.get_type()){
            case Datatypes::Int   :return (float)a>(int)b;
            case Datatypes::Float :return (float)a>(float)b;
            case Datatypes::String:return (float)a>(string)b;
        }
        break;
        case Datatypes::String:switch(b.get_type()){
            case Datatypes::Int   :return (string)a>(int)b;
            case Datatypes::Float :return (string)a>(float)b;
            case Datatypes::String:return (string)a>(string)b;
        }
        break;
    }
    throw (string)"operacion invalida entre los tipos "+Datatypes::to_string(a.get_type())+" y "+Datatypes::to_string(b.get_type());
}

bool operator<(var a,var b){
    switch(a.get_type()){
        case Datatypes::Int:switch(b.get_type()){
            case Datatypes::Int   :return (int)a<(int)b;
            case Datatypes::Float :return (int)a<(float)b;
            case Datatypes::String:return (int)a<(string)b;
        }
        break;
        case Datatypes::Float:switch(b.get_type()){
            case Datatypes::Int   :return (float)a<(int)b;
            case Datatypes::Float :return (float)a<(float)b;
            case Datatypes::String:return (float)a<(string)b;
        }
        break;
        case Datatypes::String:switch(b.get_type()){
            case Datatypes::Int   :return (string)a<(int)b;
            case Datatypes::Float :return (string)a<(float)b;
            case Datatypes::String:return (string)a<(string)b;
        }
        break;
    }
    throw (string)"operacion invalida entre los tipos "+Datatypes::to_string(a.get_type())+" y "+Datatypes::to_string(b.get_type());
}



#endif // VAR_H_INCLUDED
