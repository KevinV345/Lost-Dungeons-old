#include <fstream>
#include <string>
#include <cstdlib>
#include <cstdio>

void guardar_ultime_niebla();
bool test_dns(string url){
    hostent *lh = gethostbyname(url.c_str());
    return lh!=nullptr;
}
inline void salir();

using namespace std;
static inline string &ltrim(string &s) {
    s.erase(s.begin(), find_if(s.begin(), s.end(),
                               not1(std::function<int(int)>{ [](int c) { return isspace(c); } })));
    return s;
}

// trim from end
static inline string &rtrim(string &s) {
    s.erase(find_if(s.rbegin(), s.rend(),
                    not1(std::function<int(int)>{ [](int c) { return isspace(c); } })).base(), s.end());
    return s;
}
vector<string>split(string str,char d){
    vector<string>r;
    string buf;
    for(char&c:str){
        if(c==d){
            r.push_back(buf);
            buf.clear();
        }else{
            buf.push_back(c);
        }
    }
    if(!buf.empty())r.push_back(buf);



    return r;
}
std::vector<std::string> split(std::string s, std::string delimiter) {
    size_t pos_start = 0, pos_end, delim_len = delimiter.length();
    std::string token;
    std::vector<std::string> res;

    while ((pos_end = s.find(delimiter, pos_start)) != std::string::npos) {
        token = s.substr (pos_start, pos_end - pos_start);
        pos_start = pos_end + delim_len;
        res.push_back (token);
    }

    res.push_back (s.substr (pos_start));
    return res;
}
// trim from both ends
static inline string &trim(string &s) {
    return ltrim(rtrim(s));
}
inline unsigned long strtoul(string str){
    return strtoull (str.c_str(),nullptr,0);
}
inline string ultostr(unsigned long v){
    stringstream ss;
    ss << v;
    return ss.str();
}

inline int strtoi(string str){
    stringstream ss;
    ss << str;
    int r;
    ss>>r;
    return r;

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

#ifdef PC
class Pio{
public:

    inline string get_error(){
        return cmd("error");
    }
    inline string get_value(string key){
        return cmd("get_value|"+key);
    }
    inline void set_value(string key,string value){
        cmd("set_value|"+key+"|"+value);
    }

    inline bool registrar(string name,string contra){
        if(!nombre_es_valido(name))return false;
        return cmd("registrar|"+name+"|"+contra)=="true";
    }
    inline void set_development_server(){
        cmd("set_development_server");
    }
    inline bool iniciar(string name,string contra){
        if(!nombre_es_valido(name))return false;
        return cmd("iniciar|"+name+"|"+contra)=="true";
    }
    inline void set_game_id(string id){
        cmd("game_id|"+id);
    }
    inline bool conectar(string tipo_room,string mapa,string roomid){
        return cmd("conectar|"+tipo_room+"|"+mapa+"|"+roomid)=="true";
    }
    inline void desconectar(){
        cmd("desconectar");
    }
    inline bool is_conected(){
        return cmd("is_conected")=="true";
    }
    inline bool hay_mensaje(){
        return cmd("hay_mensaje")=="true";
    }
    inline void borrar_mensaje(){
        cmd("borrar_mensaje");
    }
    inline string mensaje_get_tipo(){
        return cmd("mensaje_get_tipo");
    }
    inline string mensaje_get_string(int index){
        return cmd("mensaje_get_string|"+itostr(index));
    }
    inline float mensaje_get_float(int index){
        return strtof(cmd("mensaje_get_float|"+itostr(index)));
    }
    inline int mensaje_get_int(int index){
        return strtoi(cmd("mensaje_get_int|"+itostr(index)));
    }
    inline bool mensaje_get_bool(int index){
        return cmd("mensaje_get_bool|"+itostr(index))=="true";
    }
    inline void mensaje_enviar(){
        cmd("mensaje_enviar");
    }
    inline void mensaje_create(string tipo){
        cmd("mensaje_create|"+tipo);
    }
    inline void mensaje_add_string(string value){
        cmd("mensaje_add_string|"+value);
    }
    inline void mensaje_add_int(int value){
        cmd("mensaje_add_int|"+itostr(value));
    }
    inline void mensaje_add_float(float value){
        cmd("mensaje_add_float|"+ftostr(value));
    }
    inline void mensaje_add_bool(bool value){
        cmd("mensaje_add_bool|"+(value?(string)"true":(string)"false"));
    }
    inline int get_mensaje_queue_size(){
        return strtoi(cmd("mensaje_queue_size"));
    }
    inline string load_rooms(){
        return cmd("load_rooms");
    }
    typedef const char* (*CmdFun)(const char*);
    CmdFun _cmd;
    string cmd(string c){
        return _cmd(c.c_str());
    }
    inline void carga(){


        HMODULE hDll = LoadLibrary(TEXT("PlayerIOMid.dll"));
        if (hDll == NULL){
            std::cout << "No se pudo cargar la DLL" << std::endl;
            system("pause");
            salir();
        }

        _cmd= (CmdFun)GetProcAddress(hDll, "Cmd");

        if (_cmd == NULL){
            std::cout << "No se pudo encontrar una de las funciones" << std::endl;
            system("pause");
            salir();
        }else{
            cout<<"pio cargado"<<endl;
        }
    }

}pio;
inline void open_url(string url){
    ShellExecute(0, 0, url.c_str(), 0, 0 , SW_SHOW );
}
#else
JNIEnv*env=NULL;
JavaVM *g_jvm = NULL;
jobject activity=NULL;
jobject cls=NULL;
jclass localcls=NULL;
bool viendo_taclado=false;
jmethodID m_esconder_teclado;
jmethodID m_mostrar_teclado;
jmethodID m_open_link;
jmethodID m_ver_anuncio;
jmethodID m_usuario_vio_anuncio;
inline bool usuario_vio_anuncio(){
    return env->CallBooleanMethod(activity,m_usuario_vio_anuncio);
}
inline void open_url(string url){
    jstring _url=env->NewStringUTF(url.c_str());
    env->CallVoidMethod(activity,m_open_link,_url);
}
inline void esconder_teclado(){
    env->CallVoidMethod(activity,m_esconder_teclado);
    viendo_taclado=false;
}
inline void mostrar_teclado(){
    env->CallVoidMethod(activity,m_mostrar_teclado);
    viendo_taclado=true;
}
inline void ver_anuncio(){
    env->CallVoidMethod(activity,m_ver_anuncio);
}
inline string jstring2string(jstring jStr) {
    if (!jStr)
        return "";

    const jclass stringClass = env->GetObjectClass(jStr);
    const jmethodID getBytes = env->GetMethodID(stringClass, "getBytes", "(Ljava/lang/String;)[B");
    const jbyteArray stringJbytes = (jbyteArray) env->CallObjectMethod(jStr, getBytes, env->NewStringUTF("UTF-8"));

    size_t length = (size_t) env->GetArrayLength(stringJbytes);
    jbyte* pBytes = env->GetByteArrayElements(stringJbytes, nullptr);

    std::string ret = std::string((char *)pBytes, length);
    env->ReleaseByteArrayElements(stringJbytes, pBytes, JNI_ABORT);

    env->DeleteLocalRef(stringJbytes);
    env->DeleteLocalRef(stringClass);
    return ret;
}
class Pio{



    jmethodID m_set_value;
    jmethodID m_get_value;


    jmethodID m_registrar;
    jmethodID m_set_development_server;
    jmethodID m_iniciar;
    jmethodID m_set_game_id;
    jmethodID m_conectar;
    jmethodID m_desconectar;
    jmethodID m_is_conected;
    jmethodID m_hay_mensaje;
    jmethodID m_borrar_mensaje;
    jmethodID m_mensaje_get_tipo;
    jmethodID m_mensaje_get_string;
    jmethodID m_mensaje_get_float;
    jmethodID m_mensaje_get_int;
    jmethodID m_mensaje_get_bool;
    jmethodID m_mensaje_enviar;
    jmethodID m_mensaje_create;
    jmethodID m_mensaje_add_string;
    jmethodID m_mensaje_add_int;
    jmethodID m_mensaje_add_float;
    jmethodID m_mensaje_add_bool;

    jmethodID m_mensaje_queue_size;
    jmethodID m_load_rooms;
    jmethodID m_get_error;


public:
    inline string get_error(){
        jstring re=(jstring)env->CallObjectMethod(activity,m_get_error);
        return jstring2string(re);
    }
    inline string load_rooms(){
        jstring re=(jstring)env->CallObjectMethod(activity,m_load_rooms);
        return jstring2string(re);
    }

    inline bool registrar(string name,string contra){
        if(!nombre_es_valido(name))return false;
        jstring _name=env->NewStringUTF(name.c_str());
        jstring _contra=env->NewStringUTF(contra.c_str());
        return env->CallBooleanMethod(activity,m_registrar,_name,_contra);
    }
    inline void set_development_server(){
        env->CallVoidMethod(activity,m_set_development_server);
    }
    inline bool iniciar(string name,string contra){
        if(!nombre_es_valido(name))return false;
        jstring _name=env->NewStringUTF(name.c_str());
        jstring _contra=env->NewStringUTF(contra.c_str());
        return env->CallBooleanMethod(activity,m_iniciar,_name,_contra);
    }
    inline void set_game_id(string id){
        jstring _id=env->NewStringUTF(id.c_str());
        env->CallVoidMethod(activity,m_set_game_id,_id);
    }
    inline bool is_conected(){
        return env->CallBooleanMethod(activity,m_is_conected);
    }
    inline bool conectar(string tipo_room,string mapa,string roomid){
        JNIEnv*env2=NULL;
        if(g_jvm->AttachCurrentThread(&env2, NULL) != JNI_OK){
            LOGI("%s: AttachCurrentThread() failed", __FUNCTION__);
        }
        jstring _tipo_room=env2->NewStringUTF(tipo_room.c_str());
        jstring _mapa=env2->NewStringUTF(mapa.c_str());
        jstring _roomid=env2->NewStringUTF(roomid.c_str());
        jboolean r= env2->CallBooleanMethod(activity,m_conectar,_tipo_room,_mapa,_roomid);
        if(g_jvm->DetachCurrentThread() != JNI_OK){
            LOGI("%s: DetachCurrentThread() failed", __FUNCTION__);
        }
        return r;
    }
    inline void desconectar(){
         env->CallVoidMethod(activity,m_desconectar);
    }
    inline bool hay_mensaje(){
        return env->CallBooleanMethod(activity,m_hay_mensaje);
    }
    inline void borrar_mensaje(){
        env->CallVoidMethod(activity,m_borrar_mensaje);
    }
    inline string mensaje_get_tipo(){
        jstring re=(jstring)env->CallObjectMethod(activity,m_mensaje_get_tipo);
        return jstring2string(re);
    }
    inline string mensaje_get_string(int index){
        jstring re=(jstring)env->CallObjectMethod(activity,m_mensaje_get_string,index);
        return jstring2string(re);
    }
    inline float mensaje_get_float(int index){
        return env->CallFloatMethod(activity,m_mensaje_get_float,index);
    }
    inline int mensaje_get_int(int index){
        return env->CallIntMethod(activity,m_mensaje_get_int,index);
    }
    inline bool mensaje_get_bool(int index){
        return env->CallBooleanMethod(activity,m_mensaje_get_bool,index);
    }
    inline void mensaje_enviar(){
        env->CallVoidMethod(activity,m_mensaje_enviar);
    }
    inline void mensaje_create(string tipo){
        jstring _tipo=env->NewStringUTF(tipo.c_str());
        env->CallVoidMethod(activity,m_mensaje_create,_tipo);
    }
    inline void mensaje_add_string(string value){
        jstring _value=env->NewStringUTF(value.c_str());
        env->CallVoidMethod(activity,m_mensaje_add_string,_value);
    }
    inline void mensaje_add_int(int value){
        env->CallVoidMethod(activity,m_mensaje_add_int,value);
    }
    inline void mensaje_add_float(float value){
        env->CallVoidMethod(activity,m_mensaje_add_float,value);
    }
    inline void mensaje_add_bool(bool value){
        env->CallVoidMethod(activity,m_mensaje_add_bool,value);
    }
    inline string get_value(string key){
        jstring _key=env->NewStringUTF(key.c_str());
        jstring re=(jstring)env->CallObjectMethod(activity,m_get_value,_key);
        return jstring2string(re);
    }
    inline void set_value(string key,string value){
        jstring _key=env->NewStringUTF(key.c_str());
        jstring _value=env->NewStringUTF(value.c_str());
        env->CallVoidMethod(activity,m_set_value,_key,_value);
    }
    inline int get_mensaje_queue_size(){
        return env->CallIntMethod(activity,m_mensaje_queue_size);
    }
    void reiniciar(){
        exit(1);
    }

    inline void carga(){

        env = al_android_get_jni_env();
        env->GetJavaVM(&g_jvm);
        activity = al_android_get_activity();
        cls =     env->GetObjectClass(activity);
        localcls = reinterpret_cast<jclass>(env->NewGlobalRef(cls));
        m_registrar             =env->GetMethodID(localcls,"registrar"             ,    "(Ljava/lang/String;Ljava/lang/String;)Z");
        m_set_development_server=env->GetMethodID(localcls,"set_development_server",    "()V");
        m_iniciar               =env->GetMethodID(localcls,"iniciar"               ,    "(Ljava/lang/String;Ljava/lang/String;)Z");
        m_set_game_id           =env->GetMethodID(localcls,"set_game_id"           ,    "(Ljava/lang/String;)V");
        m_conectar              =env->GetMethodID(localcls,"conectar"              ,    "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)Z");
        m_desconectar           =env->GetMethodID(localcls,"desconectar"           ,    "()V");
        m_is_conected           =env->GetMethodID(localcls,"is_conected"           ,    "()Z");
        m_hay_mensaje           =env->GetMethodID(localcls,"hay_mensaje"           ,    "()Z");
        m_borrar_mensaje        =env->GetMethodID(localcls,"borrar_mensaje"        ,    "()V");
        m_mensaje_get_tipo      =env->GetMethodID(localcls,"mensaje_get_tipo"      ,    "()Ljava/lang/String;");
        m_mensaje_get_string    =env->GetMethodID(localcls,"mensaje_get_string"    ,    "(I)Ljava/lang/String;");
        m_mensaje_get_float     =env->GetMethodID(localcls,"mensaje_get_float"     ,    "(I)F");
        m_mensaje_get_int       =env->GetMethodID(localcls,"mensaje_get_int"       ,    "(I)I");
        m_mensaje_get_bool      =env->GetMethodID(localcls,"mensaje_get_bool"      ,    "(I)Z");
        m_mensaje_enviar        =env->GetMethodID(localcls,"mensaje_enviar"        ,    "()V");
        m_mensaje_create        =env->GetMethodID(localcls,"mensaje_create"        ,    "(Ljava/lang/String;)V");
        m_mensaje_add_string    =env->GetMethodID(localcls,"mensaje_add_string"    ,    "(Ljava/lang/String;)V");
        m_mensaje_add_int       =env->GetMethodID(localcls,"mensaje_add_int"       ,    "(I)V");
        m_mensaje_add_float     =env->GetMethodID(localcls,"mensaje_add_float"     ,    "(F)V");
        m_mensaje_add_bool      =env->GetMethodID(localcls,"mensaje_add_bool"      ,    "(Z)V");

        m_set_value             =env->GetMethodID(localcls,"set_value"             ,    "(Ljava/lang/String;Ljava/lang/String;)V");
        m_get_value             =env->GetMethodID(localcls,"get_value"             ,    "(Ljava/lang/String;)Ljava/lang/String;");


        m_usuario_vio_anuncio=env->GetMethodID(localcls,"usuario_vio_anuncio"           ,    "()Z");
        m_esconder_teclado=env->GetMethodID(localcls,"esconder_teclado","()V");
        m_mostrar_teclado=env->GetMethodID(localcls,"ver_teclado","()V");
        m_ver_anuncio=env->GetMethodID(localcls,"anuncio","()V");

        m_mensaje_queue_size=env->GetMethodID(localcls,"messege_queue_size"       ,    "()I");

        m_open_link=env->GetMethodID(localcls,"open_link"    ,    "(Ljava/lang/String;)V");

        m_load_rooms=env->GetMethodID(localcls,"load_rooms"      ,    "()Ljava/lang/String;");
        m_get_error=env->GetMethodID(localcls,"get_error"      ,    "()Ljava/lang/String;");



        env->CallVoidMethod(activity,env->GetMethodID(localcls,"set_app_data","(Ljava/lang/String;)V"),env->NewStringUTF(app_data_path.c_str()));


        env->CallVoidMethod(activity,env->GetMethodID(localcls,"cargar_anuncios","()V"));


    }

}pio;
#endif

inline void salir(){
    guardar_ultime_niebla();
    al_destroy_display(display);
    exit(0);
}




