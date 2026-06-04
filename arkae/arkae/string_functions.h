#ifndef STRING_FUNCTIONS_H_INCLUDED
#define STRING_FUNCTIONS_H_INCLUDED
inline int strtoi(string str){
    stringstream ss;
    ss << str;
    int r;
    ss>>r;
    return r;

}
static inline string &ltrim(string &s) {
    s.erase(s.begin(), find_if(s.begin(), s.end(),
            not1(ptr_fun<int, int>(isspace))));
    return s;
}

// trim from end
static inline string &rtrim(string &s) {
    s.erase(find_if(s.rbegin(), s.rend(),
            not1(ptr_fun<int, int>(isspace))).base(), s.end());
    return s;
}

// trim from both ends
static inline string &trim(string &s) {
    return ltrim(rtrim(s));
}
inline string itostr(int num){
    stringstream ss;
    ss << num;
    return ss.str();
}
inline float strtof(string str){
    stringstream ss;
    ss << str;
    float r;
    ss>>r;
    return r;
}
inline string ftostr(float num){
    stringstream ss;
    ss << num;
    return ss.str();
}
template<typename t>
t buffer_to_number(string buf){
    return *(t*)&buf[0];
}
template<typename t>
string number_to_buffer(t number){
    string r;
    r.assign((char*)(&number),(char*)(&number)+sizeof(t));
    return r;
}
bool is_integer(const std::string & s){
      stringstream ss;
      ss << s;
      int num = 0;
      ss >> num;
      if(ss.good()) {
          return false;
      }
      else if(num == 0 && s[0] != '0') {
          return false;
      }
      else {
          return true;
      }
}
bool is_float(const std::string & s){
      stringstream ss;
      ss << s;
      float num = 0;
      ss >> num;
      if(ss.good()) {
          return false;
      }
      else if(num == 0 && s[0] != '0') {
          return false;
      }
      else {
          return true;
      }
}
bool is_string(const std::string & s){
    if(s.size()<1)return false;
    return (s[0]=='"'&&s[s.size()-1]=='"')||(s[0]=='\''&&s[s.size()-1]=='\'');
}
string valid_init_var_names="_abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUWVXYZ";
vector<string>separar_bloque_de_codigo(string str){
    string nombre,parametros,codigo;
    string resto;

    bool parentesis_encontrados=false;
    bool parentesis_terminados=false;
    bool ya_se_guardo_el_ultimo_parentesis=false;
    int cont_parentesis=0;
    char en_string=0;
    int en_array=0;
    int en_objeto=0;
    bool codigo_encontrado=false;
    for(char&c:str){
        if(!en_string){
            if(c=='['){en_array++;}
            if(c==']'){en_array--;}
            if(c=='{'){en_objeto++;}
            if(c=='}'){en_objeto--;}
        }
        if(c=='"'||c=='\''){
            if(en_string==0)en_string=c;
            else if(en_string==c)en_string=0;
        }
        if(!en_string&&!en_array&&!en_objeto){
            if(c=='('){cont_parentesis++;parentesis_encontrados=true;}
            if(c==')')cont_parentesis--;
        }
        if(!en_string&&!en_array&&en_objeto&&!cont_parentesis){
            parentesis_encontrados=true;
            ya_se_guardo_el_ultimo_parentesis=true;
        }

        if(!parentesis_encontrados){
            nombre.push_back(c);
        }else{
            if(ya_se_guardo_el_ultimo_parentesis)parentesis_terminados=true;
            if(cont_parentesis==0)ya_se_guardo_el_ultimo_parentesis=true;


            if(parentesis_terminados){
                if(codigo_encontrado)
                    resto.push_back(c);
                else
                    codigo.push_back(c);
                if(!codigo_encontrado&&!en_objeto){
                    codigo_encontrado=true;
                }
            }
            else
                parametros.push_back(c);
        }

    }
    return {trim(nombre),trim(parametros),trim(codigo),trim(resto)};
}
string un_string(string s){
    if(s.size()<1)return "";
    s.erase(s.begin());
    s.erase(s.begin()+s.size()-1);
    return s;
}
vector<string>get_key_value(string str){
    string key,value;
    char en_string=0;
    bool separador_encontrado=false;
    int en_array=0;
    int en_objeto=0;
    int en_parentesis=0;
    for(char&c:str){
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
        if(c==':'&&!en_string&&!en_objeto&&!en_array&&!en_parentesis){
            separador_encontrado=true;
            continue;
        }
        if(separador_encontrado)
            value.push_back(c);
        else
            key.push_back(c);

    }
    if(is_string(key))key=un_string(key);

    return {key,value};

}
bool is_valid_array(string & s){
    if(s.size()<1)return false;
    return s[0]=='['&&s[s.size()-1]==']';
}
bool is_valid_var_name(string name){
    if(name.empty())return false;
    for(char&c:valid_init_var_names)if(c==name[0])return true;
    return false;
}

bool is_valid_object(string & s){
    if(s.size()<1)return false;
    return s[0]=='{'&&s[s.size()-1]=='}';
}
vector<string> str_to_array(string s){
    vector<string>r;
    string buf;
    s=un_string(s);
    char en_string=0;
    int en_array=0;
    int en_objeto=0;
    int en_parentesis=0;
    for(char&c:s){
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
        if(c==','&&!en_string&&en_array==0&&en_objeto==0&&en_parentesis==0){
            r.push_back(trim(buf));
            buf.clear();
        }else{
            if(c!=';'||en_string||en_array||en_objeto||en_parentesis)
            buf.push_back(c);
        }
    }
    if(!buf.empty())r.push_back(trim(buf));

    int i=0;
    while(i<r.size()){
        if(r[i].empty()){
            r.erase(r.begin()+i);
        }
        else
        i++;
    }

    return r;
}
vector<string>code_to_lines(string code){
    vector<string> lineas;
    string buf;
    char en_string=0;
    int en_array=0;
    int en_objeto=0;
    int en_parentesis=0;
    bool bloqueado_por_comentario=false;
    for(char&c:code){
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
        if(!en_string){
            if(!en_objeto&&!en_array&&!en_parentesis&&c=='#'&&!buf.empty()){
                bloqueado_por_comentario=true;
            }
            if(c==';'||c=='\n'||c=='\r'){
                if(  en_array==0&&en_parentesis==0&&en_objeto==0&&!en_string){
                    bloqueado_por_comentario=false;
                    lineas.push_back(buf);
                    buf.clear();
                }else if(!buf.empty()&&buf[buf.size()-1]!=';'&&buf[buf.size()-1]!='{')buf.push_back(';');

                continue;
            }
        }

        if(!bloqueado_por_comentario)buf.push_back(c);

    }
    lineas.push_back(buf);
    int i=0;
    while(i<lineas.size()){
        lineas[i]=trim(lineas[i]);
        if(lineas[i].empty()){
            lineas.erase(lineas.begin()+i);
        }else{
            i++;
        }
    }

    return lineas;
}
inline string load_file(string path){
    ifstream t(path.c_str());
    stringstream buffer;
    buffer << t.rdbuf();
    return buffer.str();
}
inline void save_file(string path,string data){
    ofstream t(path.c_str());
    t<<data;
    t.close();
}
#endif // STRING_FUNCTIONS_H_INCLUDED
