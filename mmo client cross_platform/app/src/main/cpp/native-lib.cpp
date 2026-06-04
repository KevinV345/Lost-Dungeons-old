#include <utility>


#include "includes.h"
#include "items.h"
#include "misc_data.h"
#include "entity.h"
#include "adornos.h"
#include "punto_de_tp.h"
#include "npc.h"
#include "img_piso.h"
#include "mapa.h"
#include "letra_flotante.h"
#include "puntos_minimapa.h"
#include "particula.h"
#include "flecha.h"
#include "efectos.h"
#include "habilidades.h"
#include "player.h"
#include "raycast.h"
#include "notificacion.h"
#include "carga_imagenes.h"
#include "tutorial.h"

inline void mensaje_loop(){

    pio.mensaje_create("pos");

    pio.mensaje_add_float(players[name].pos.x);
    pio.mensaje_add_float(players[name].pos.y);
    pio.mensaje_add_bool(notificar_ataque&&!en_tutorial);
    pio.mensaje_add_string(a_quien);
    pio.mensaje_add_float(players[name].angulo_ataque);
    pio.mensaje_add_float(players[name].pos_destino_flecha.x);
    pio.mensaje_add_float(players[name].pos_destino_flecha.y);
    pio.mensaje_add_bool(players[name].mele);
    pio.mensaje_add_bool(tomar_item);
    pio.mensaje_enviar();

    tomar_item=false;
    notificar_ataque=false;
    a_quien="";
}
long ping=0;
long a_ping=0;
ALLEGRO_TIMER*pt;
int fps=0;
int frame_count=0;
void fps_function(){
    fps=frame_count;
    frame_count=0;
}
bool esperando_ping=false;
void ping_function(){
    if(!esperando_ping){
        esperando_ping=true;
        pio.mensaje_create("ping");
        pio.mensaje_enviar();
        a_ping=al_get_timer_count(pt);
    }
}



bool esperando_inventario=false;
string razon_de_desconeccion;
bool permitir_usar_teletransportador=false;
bool primera_vez=true;
inline void repocisionar_al_inicio(){
    permitir_usar_teletransportador=false;
    if(primera_vez){
        primera_vez=false;
        string posible_pos=pio.get_value("up");
        if(!posible_pos.empty()){
            string px,py;
            bool pxe=false;
            for(char c:posible_pos){
                if(c==' '){
                    pxe=true;
                    continue;
                }
                if(pxe)
                    py.push_back(c);
                else
                    px.push_back(c);
            }
            players[name].pos.x=strtof(px);
            players[name].pos.y=strtof(py);
            if(players[name].pos==VECTOR(0,0)){
                players[name].pos=mapa.reespawn;
                players[name].pos.multiply(64);
            }
            camera.pos=players[name].pos;
            players[name].pos_pintar=players[name].pos;
            return;
        }
    }


    if(a_name_mapa.empty()){
        players[name].pos=mapa.reespawn;
        players[name].pos.multiply(64);
        players[name].pos_pintar=players[name].pos;
    }else{
        for(PUNTO_DE_TELETRANPRTACION&p:puntos){
            if(p.mapa==a_name_mapa){
                players[name].pos=p.pos;
                players[name].pos.multiply(64);
                a_name_mapa.clear();
                camera.pos=players[name].pos;
                players[name].pos_pintar=players[name].pos;
                return;
            }
        }
        players[name].pos=mapa.reespawn;
        players[name].pos.multiply(64);
        players[name].pos_pintar=players[name].pos;
    }
    camera.pos=players[name].pos;
    players[name].pos_pintar=players[name].pos;
}
bool primer_mensaje_recivido=false;
vector<VECTOR>all_pos;
VECTOR boss_pos;

struct FRIEND{
    string name="player";
    bool online=false;
    FRIEND()= default;
    FRIEND(string n,bool o){
        name=std::move(n);
        online=o;
    }
};

#define fpp 8
vector<FRIEND>get_friends(int page){
    vector<FRIEND>r;
    int ini=page*fpp;
    int fin=(page*fpp)+fpp;

    for(int i=ini;i<fin;i++){
        if(i>=0&&i<(int)amigos.size())
            r.emplace_back(amigos[i],amigos_online[i]);
    }
    return r;
}


int friend_page=0;
RECT_BUTTON*botones_amigo[fpp];

inline void acomodar_botones_friends(){
    for(auto & i : botones_amigo){
        i->letras="";
        i->visible=false;
    }
    int i=0;
    for(const FRIEND& s:get_friends(friend_page)){
        botones_amigo[i]->letras=s.name;
        botones_amigo[i]->visible=true;
        botones_amigo[i]->color_texto=s.online?COLOR(34,177,76):COLOR(200, 200, 200);
        botones_amigo[i]->tam.x=al_get_text_width(font[botones_amigo[i]->t_font],botones_amigo[i]->letras.c_str())+24;
        if(botones_amigo[i]->tam.x<150)botones_amigo[i]->tam.x=150;
        i++;
    }
}
struct{
    int advertencia=0;
    int activo=1;
    int inactivo=2;
}estados_zonas;
class ZONA_EFECTO{
public:
    VECTOR pos;
    int r;
    int estado=estados_zonas.advertencia;
    int efecto_id=-1;
};

vector<ZONA_EFECTO>zonas;

string get_code_to_validate(string code){
    string new_code;
    for(int i=0;i<(int)code.size();i+=2){
        new_code+=itostr(code[i]);
    }
    for(int i=1;i<(int)code.size();i+=2){
        new_code+=itostr(code[i]);
    }
    return new_code;
}
string invite_team;
vector<float>prices;
bool mostrar_armadura=true;
struct{
    int arco=0;
    int espada=0;
    int escudo=0;
    int armadura=0;
    int casco=0;
    int montura=0;
    string xp_siguiente_nivel;
}detail;
string contra;
IMG posible_lienzo_a_pintar=nullptr;
ADORNO*lienzo_mas_cercano=nullptr;
RECT_BUTTON*boton_habilidad1;
RECT_BUTTON*boton_habilidad2;
RECT_BUTTON*boton_habilidad3;
RECT_BUTTON*boton_habilidad4;
bool esperando_respuesta_npc=false;
void console_log(string s){
    console.log(s);
}
string replace_strings(string str){
    string r;
    string key;
    bool en_corcho=false;
    for(char&c:str){
        if(c==']'){
            en_corcho=false;
            if(key[0]=='-'){
                key.erase(key.begin());
                r+=get_str(mision_to_npc[key]);
            }
            else r+=get_str(key);
            key="";
        }
        else if(c=='[')
            en_corcho=true;
        else{
            if(en_corcho){
                key.push_back(c);
            }else{
                r.push_back(c);
            }
        }
    }

    return r;
}
inline void receive_loop(){
    bool procesar_todos_los_mensajes=pio.get_mensaje_queue_size()>=10;
    bool procesar=true;
    #ifdef debug
    if(procesar_todos_los_mensajes){
        notificacion.notificar("debug tlmp");
    }
    #endif // debug
    while(procesar&&pio.hay_mensaje()){
        if(!procesar_todos_los_mensajes){
            procesar=false;
        }

        string m_tipo=pio.mensaje_get_tipo();
        //cout<<m_tipo<<endl;
        if(m_tipo=="mision_completa"){
            console_dialogo.dialogar(get_str(pio.mensaje_get_string(0)+"_solved"));
            mostrar_botones_de_dialogo=false;
            esperando_respuesta_npc=false;
        }
        else if(m_tipo=="ver_misiones"){
            console_mision.clear();
            console_mision.log_especial(replace_strings(pio.mensaje_get_string(0)));
            wiew="misiones";
        }
        else if(m_tipo=="tiene_montura"){
            tiene_montura=pio.mensaje_get_bool(0);
        }
        else if(m_tipo=="notificar_nuevo_item"){
            notificacion.notificar(items_sprites[pio.mensaje_get_int(0)]);
        }
        else if(m_tipo=="imbuir exito"){
            notificacion.notificar(get_str("imbuir exito"));
        }
        else if(m_tipo=="imbuir fail"){
            notificacion.notificar(get_str("imbuir fail"));
        }
        else if(m_tipo=="mision_activa"){
            console_dialogo.dialogar(get_str(obtener_variaciones_de_dialogo(pio.mensaje_get_string(0)+"_active")));
            mostrar_botones_de_dialogo=false;
            esperando_respuesta_npc=false;
        }
        else if(m_tipo=="misiones_activas"){
            int index=0;
            misiones_activas.resize(pio.mensaje_get_int(index++));
            for(string&s:misiones_activas){
                s=pio.mensaje_get_string(index++);
            }
        }
        else if(m_tipo=="data_lienzo"){
            int xl,yl;
            xl=pio.mensaje_get_int(0);
            yl=pio.mensaje_get_int(1);

            IMG lienzo=bmp_lienzos[xl][yl];
            string data=pio.mensaje_get_string(2);
            if(!lienzo){
                lienzo=al_create_bitmap(8,8);
                bmp_lienzos[xl][yl]=lienzo;
            }
            al_set_target_bitmap(lienzo);
            int index=0;
            for(int x=0;x<8;x++){
                for(int y=0;y<8;y++){
                    string c="#";
                    for(int i=0;i<6;i++){
                        if((int)data.size()<=index){
                            c.push_back('f');
                        }else
                            c.push_back(data[index++]);
                    }
                    al_put_pixel(x,y,al_color_html(c.c_str()));
                }
            }

            al_set_target_backbuffer(display);

        }

        else if(m_tipo=="mr"){
            VECTOR pa;
            int index=0;
            pa.x=pio.mensaje_get_float(index++);
            pa.y=pio.mensaje_get_float(index++);
            int cont=pio.mensaje_get_int(index++);
            for(int i=0;i<cont;i++){
                string str=pio.mensaje_get_string(index++);
                if(players.find(str)!=players.end()){
                    players[str].anim_ser_golpeado=4;
                    players[str].retroceso=VECTOR(1,0).rotate((players[str].pos-pa).get_angle());
                    players[str].vel_retroceso=false;
                }
            }
        }
        else if(m_tipo=="puede_usar_lienzo"){
            wiew="lienzo";
        }
        else if(m_tipo=="mucho_tiempo_lienzo"){
            wiew="main";
            notificacion.notificar(m_tipo);
        }
        else if(m_tipo=="lienzo_ocupado"){
            notificacion.notificar(m_tipo);
        }
        else if(m_tipo=="valid"){
            pio.mensaje_create("response");
            pio.mensaje_add_string(get_code_to_validate(pio.mensaje_get_string(0)));
            pio.mensaje_enviar();
        }
        else if(m_tipo=="vendido"){
            notificacion.notificar(get_str("item_vendido"));
        }
        else if(m_tipo=="comprado"){
            notificacion.notificar(get_str("item_comprado"));
        }
        else if(m_tipo=="no gold"){
            notificacion.notificar(get_str("no gold"));
        }
        else if(m_tipo=="inventario lleno"){
            notificacion.notificar(get_str("inventario lleno"));
        }





        else if(m_tipo=="detail"){
            int index=0;
            detail.arco=pio.mensaje_get_int(index++);
            detail.espada=pio.mensaje_get_int(index++);
            detail.escudo=pio.mensaje_get_int(index++);
            detail.armadura=pio.mensaje_get_int(index++);
            detail.casco=pio.mensaje_get_int(index++);
            detail.montura=pio.mensaje_get_int(index++);
            detail.xp_siguiente_nivel=pio.mensaje_get_string(index++);
            wiew="detail";
        }
        else if(m_tipo=="invite_team_es_lider"){
            notificacion.notificar(get_str("invite_team_es_lider"));
        }

        else if(m_tipo=="mostrar_armadura"){
            mostrar_armadura=pio.mensaje_get_bool(0);
        }
        else if(m_tipo=="invite_team_muchos"){
            wiew="main";
            notificacion.notificar(get_str("invite_team_muchos"));
        }
        else if(m_tipo=="invite_team"){
            invite_team=pio.mensaje_get_string(0);
        }
        else if(m_tipo=="colisiones"){
            pio.mensaje_create("colisiones");
            pio.mensaje_add_int(colisiones.size());
            for(VECTOR v:colisiones){
                pio.mensaje_add_float(v.x);
                pio.mensaje_add_float(v.y);
            }
            pio.mensaje_add_int(colisiones_mapa.size());
            for(Colision&v:colisiones_mapa){
                pio.mensaje_add_int(v.arriba);
                pio.mensaje_add_int(v.abajo);
                pio.mensaje_add_int(v.derecha);
                pio.mensaje_add_int(v.izquierda);
            }


            pio.mensaje_enviar();
        }
        else if(m_tipo=="zonas"){
            int index=0;
            zonas.resize(pio.mensaje_get_int(index++));
            for(auto & zona : zonas){
                zona.pos.x=pio.mensaje_get_float(index++);
                zona.pos.y=pio.mensaje_get_float(index++);
                zona.r=pio.mensaje_get_int(index++);
                zona.estado=pio.mensaje_get_int(index++);
                zona.efecto_id=pio.mensaje_get_int(index++);
            }

        }
        else if(m_tipo=="prices"){
            int index=0;
            prices.resize(pio.mensaje_get_int(index++));
            for(float & price : prices){
                price=pio.mensaje_get_float(index++);
            }

        }
        else if(m_tipo=="friend"){
            amigos.push_back(pio.mensaje_get_string(0));
            amigos_online.push_back(pio.mensaje_get_bool(1));
            acomodar_botones_friends();
        }
        else if(m_tipo=="clear_friends"){
            amigos.resize(0);
            amigos_online.resize(0);
        }
        else if(m_tipo=="all_pos"){
            int index=0;
            all_pos.resize(pio.mensaje_get_int(index++));
            for(auto & all_po : all_pos){
                all_po.x=pio.mensaje_get_float(index++);
                all_po.y=pio.mensaje_get_float(index++);
            }
            if(pio.mensaje_get_bool(index++)){
                boss_pos.x=pio.mensaje_get_float(index++);
                boss_pos.y=pio.mensaje_get_float(index++);
            }else boss_pos=VECTOR(-999,-999);

        }
        else if(m_tipo=="log"){
            string str=pio.mensaje_get_string(0);
            console.log(str+"\n",COLOR(255,255,255));
            console_prev.log(str+"\n",COLOR(255,255,255),500);
        }
        else if(m_tipo=="disconect_reason"){
            razon_de_desconeccion=pio.mensaje_get_string(0);
            pio.desconectar();
        }
        else if(m_tipo=="link"){
            open_url(pio.mensaje_get_string(0));
            salir();
        }
        else if(m_tipo=="habilidades"){
            mis_habilidades[0]=pio.mensaje_get_int(0);
            mis_habilidades[1]=pio.mensaje_get_int(1);
            mis_habilidades[2]=pio.mensaje_get_int(2);
            mis_habilidades[3]=pio.mensaje_get_int(3);
        }
        else if(m_tipo=="set_name"){
            string a_name=name;
            name=pio.mensaje_get_string(0);
            if(name!=a_name){
                players[name]=players[a_name];
                players[name].nombre=name;
                players.erase(a_name);
            }
        }

        else if(m_tipo=="name"){
            pio.mensaje_create("name");
            pio.mensaje_add_string(name);
            pio.mensaje_add_string(contra);
            pio.mensaje_enviar();
        }
        else if(m_tipo=="skines"){
            int index=0;
            mis_skines.resize(pio.mensaje_get_int(index++));
            for(int i=0;i<(int)mis_skines.size();i++){
                mis_skines[i]=pio.mensaje_get_int(index++);
            }
        }





        else if(m_tipo=="inventario"){
            if(esperando_inventario){
                wiew="inventario";
                console_dialogo.cont_dialogo=0;
                console_dialogo.sobro_lineas_dialogo="";
            }
            esperando_inventario=false;
            int index=0;

            int count=pio.mensaje_get_int(index++);
            mi_inventario.clear();
            for(int i =0;i<count;i++){
                int id=pio.mensaje_get_int(index++);
                int cantidad=pio.mensaje_get_int(index++);
                int modificador=pio.mensaje_get_int(index++);
                mi_inventario.emplace_back(id,cantidad,modificador);
            }
        }
        if (m_tipo == "mapa_url") {
            LOGI("llego mapa\n");

#ifdef PC
            mapa.carga("dat.dat",true);
            remove("dat.dat" );
#else
            mapa.carga(app_data_path + "dat.dat", true);
            remove((app_data_path + "dat.dat").c_str());
#endif
            repocisionar_al_inicio();
        }
        else if(m_tipo=="day"){
            day=pio.mensaje_get_bool(0);
            bool cambiar_suave=pio.mensaje_get_bool(1);
            if(!cambiar_suave){
                luz_natural=day?luz_natural_dia:luz_natural_noche;
            }
            revisar_luz_de_mapa();
        }
        else if(m_tipo=="error"){
            console.log(pio.mensaje_get_string(0)+"\n",COLOR(200,100,100));
        }
        else if(m_tipo=="message"){
            string de_quien=pio.mensaje_get_string(0);
            string a_quien=pio.mensaje_get_string(1);
            string mensaje=pio.mensaje_get_string(2);
            if(players.find(de_quien)!=players.end()){
                players[de_quien].mensaje(mensaje);
                players[de_quien].t_mensaje=30*10;
            }
            if(a_quien.empty()){
                a_quien="todos en el mapa";
            }
            if(a_quien==name)a_quien="ti";
            console.log(de_quien+" a "+a_quien+": ",COLOR(100,100,200));
            console.log(mensaje+"\n",COLOR(200,200,200));
            console_prev.log(de_quien+" a "+a_quien+": ",COLOR(100,100,200),500);
            console_prev.log(mensaje+"\n",COLOR(200,200,200),500);


        }
        else if(m_tipo=="repos"){
            string str=pio.mensaje_get_string(0);
            bool particula=players[str].vida!=-9999&&!players[str].animacion_reespawn;
            if(particula){
                add_particula(players[str].pos_pintar,5,false,0,true);
                play_sound("tp1.ogg",players[str].pos_pintar);
            }
            players[str].pos=VECTOR(pio.mensaje_get_float(1),pio.mensaje_get_float(2));
            players[str].pos_pintar=players[str].pos;
            if(particula){
                add_particula(players[str].pos_pintar,5,false,0,true);
                play_sound("tp2.ogg",players[str].pos_pintar);
            }
            if(str==name){
                if(wiew=="mapa")wiew="main";
                permitir_usar_teletransportador=false;
                ruta_del_jugador.clear();
            }
            cout<<players[str].pos_pintar<<endl;
        }
        else if(m_tipo=="ping"){
            esperando_ping=false;
            ping=al_get_timer_count(pt)-a_ping;
        }
        else if(m_tipo=="delete_player"){
            string str=pio.mensaje_get_string(0);
            if(str!=name)
                players.erase(str);
            LOGI("%s%s\n",pio.mensaje_get_string(0).c_str()," se fue\n");
        }

        else if(m_tipo=="my_player"){
            int index=0;
            Player*my_player=&players[name];

            string log_de_mision=pio.mensaje_get_string(index++);
            add_letra_flotante(LETRA_FLOTANTE(my_player->pos_pintar-VECTOR(0,120),COLOR(0,162,232),log_de_mision));


            boton_habilidad1->porcentaje=pio.mensaje_get_int(index++);
            boton_habilidad2->porcentaje=pio.mensaje_get_int(index++);
            boton_habilidad3->porcentaje=pio.mensaje_get_int(index++);
            boton_habilidad4->porcentaje=pio.mensaje_get_int(index++);



            team.resize(pio.mensaje_get_int(index++));
            for(string&str:team){
                str=pio.mensaje_get_string(index++);
            }
            my_player->team=pio.mensaje_get_string(index++);
            my_player->a_quienes_pego_la_ulti=pio.mensaje_get_string(index++);
            jugadores_conectados=pio.mensaje_get_int(index++);
            mi_mana=pio.mensaje_get_int(index++);
            mi_mana_max=pio.mensaje_get_int(index++);
            my_player->vel=pio.mensaje_get_int(index++);
            pvp=pio.mensaje_get_bool(index++);
            max_items=pio.mensaje_get_int(index++);
            my_player->skin=pio.mensaje_get_int(index++);
            my_player->skin_armadura=pio.mensaje_get_int(index++);
            my_player->skin_casco=pio.mensaje_get_int(index++);
            my_player->skin_escudo=pio.mensaje_get_int(index++);
            my_player->skin_espada=pio.mensaje_get_int(index++);

            my_player->skin_arco=pio.mensaje_get_int(index++);
            if(es_laser(my_player->skin_arco)){
                my_player->cont_uso_laser2=pio.mensaje_get_float(index++);
            }
            my_player->modificador_arco=pio.mensaje_get_int(index++);
            my_player->modificador_espada=pio.mensaje_get_int(index++);




            if(en_tutorial){
                my_player->skin_espada=espada_tuto;
                my_player->skin_arco=arco_tuto;
            }

            int a_vida=my_player->vida;
            my_player->vida=pio.mensaje_get_int(index++);
            if(a_vida==-9999&&my_player->vida>0){
                my_player->animacion_reespawn=128;
                my_player->retroceso=VECTOR(-9999,-9999);
                my_player->anim_ser_golpeado=0;
            }

            my_player->vida_max=pio.mensaje_get_int(index++);
            if(my_player->vida!=-9999&&my_player->vida!=a_vida&&my_player->skin!=14&&my_player->skin!=15){
                if(primer_mensaje_recivido){
                    add_letra_flotante(LETRA_FLOTANTE(my_player->pos-VECTOR(0,100),COLOR(255,55,55),((my_player->vida-a_vida)>0?"+":"")+itostr(my_player->vida-a_vida)));
                }
            }

            unsigned long a_xp=my_player->xp;
            string strxp=pio.mensaje_get_string(index++);
            if(!strxp.empty())
                my_player->xp=strtoul(strxp);
            my_player->level=pio.mensaje_get_int(index++);
            if(my_player->xp!=a_xp){
                if(primer_mensaje_recivido)
                    add_letra_flotante(LETRA_FLOTANTE(my_player->pos-VECTOR(0,100),COLOR(255,255,255),((my_player->xp-a_xp)>0?"+":"")+itostr(my_player->xp-a_xp)));
            }
            my_player->efectos.resize(pio.mensaje_get_int(index++));
            for(int i=0;i<(int)my_player->efectos.size();i++){
                my_player->efectos[i]=pio.mensaje_get_int(index++);
            }
        }
        else if(m_tipo=="players"){
            int index=0;
            players[name].skin_montura=pio.mensaje_get_int(index++);



            int cont=pio.mensaje_get_int(index++);
            for(int i=0;i<cont;i++){
                string nombre_player=pio.mensaje_get_string(index++);
                Player*this_player=&players[nombre_player];
                bool primera_vista=this_player->vida==INT_MIN+1;

                this_player->nombre=nombre_player;
                bool is_mob=!nombre_player.empty()&&nombre_player[0]=='_';
                this_player->is_mob=is_mob;


                if(!is_mob)
                    this_player->team=pio.mensaje_get_string(index++);
                this_player->pos.x=pio.mensaje_get_float(index++);
                this_player->pos.y=pio.mensaje_get_float(index++);
                if(primera_vista){
                    this_player->pos_pintar=this_player->pos;
                    add_particula(this_player->pos,5,false,0,true);
                }

                bool ataque=pio.mensaje_get_bool(index++);

                this_player->a_quienes_pego_la_ulti=pio.mensaje_get_string(index++);
                string a_quien_p=pio.mensaje_get_string(index++);
                float angulo=pio.mensaje_get_float(index++);
                if(ataque){
                    if(a_quien_p.empty()||players.find(a_quien_p)==players.end()){
                        this_player->atacar(angulo);
                        if(this_player->mele)
                            play_sound("espada.ogg",this_player->pos_pintar);
                    }else{
                        this_player->atacar((players[a_quien_p].pos-this_player->pos).get_angle());
                        if(this_player->mele){
                            players[a_quien_p].anim_ser_golpeado=4;
                            players[a_quien_p].retroceso=VECTOR(1,0).rotate((players[a_quien_p].pos-this_player->pos).get_angle());
                            players[a_quien_p].vel_retroceso=false;
                            play_sound("golpea.ogg",this_player->pos_pintar);
                        }else{
                            this_player->a_quien_retrocede_la_proxima_flecha=a_quien_p;
                        }
                    }
                }
                this_player->pos_destino_flecha.x=pio.mensaje_get_float(index++);
                this_player->pos_destino_flecha.y=pio.mensaje_get_float(index++);
                if(!a_quien_p.empty()&&players.find(a_quien_p)!=players.end()){
                    this_player->pos_destino_flecha=players[a_quien_p].pos_pintar;
                }
                this_player->acerto=!a_quien_p.empty();

                this_player->mele=pio.mensaje_get_bool(index++);
                this_player->vel=pio.mensaje_get_int(index++);
                this_player->skin=pio.mensaje_get_int(index++);

                if(!is_mob){
                    this_player->skin_arco=pio.mensaje_get_int(index++);
                    if(es_laser(this_player->skin_arco)){
                        this_player->cont_uso_laser2=pio.mensaje_get_float(index++);
                    }
                    this_player->modificador_arco=pio.mensaje_get_int(index++);
                    this_player->modificador_espada=pio.mensaje_get_int(index++);


                    this_player->skin_montura=pio.mensaje_get_int(index++);


                    this_player->skin_espada=pio.mensaje_get_int(index++);

                    if(es_martillo(this_player->skin_espada)){
                        VECTOR pa;
                        pa.x=pio.mensaje_get_float(index++);
                        pa.y=pio.mensaje_get_float(index++);
                        int cont=pio.mensaje_get_int(index++);
                        for(int i=0;i<cont;i++){
                            string str=pio.mensaje_get_string(index++);
                            if(players.find(str)!=players.end()){
                                players[str].anim_ser_golpeado=4;
                                players[str].retroceso=VECTOR(1,0).rotate((players[str].pos-pa).get_angle());
                                players[str].vel_retroceso=false;
                            }
                        }
                    }


                    this_player->skin_casco=pio.mensaje_get_int(index++);
                    this_player->skin_escudo=pio.mensaje_get_int(index++);
                    this_player->skin_armadura=pio.mensaje_get_int(index++);
                }

                int a_vida=this_player->vida;
                unsigned int a_xp=this_player->xp;
                this_player->vida=pio.mensaje_get_int(index++);
                if(this_player->vida<=0&&a_vida==INT_MIN){
                    this_player->vida=a_vida;
                }

                this_player->vida_max=pio.mensaje_get_int(index++);
                if(!is_mob){
                    string strxp=pio.mensaje_get_string(index++);
                    if(!strxp.empty())
                        this_player->xp=strtoul(strxp);
                }

                this_player->level=pio.mensaje_get_int(index++);
                this_player->efectos.resize(pio.mensaje_get_int(index++));
                for(int i=0;i<(int)this_player->efectos.size();i++){
                    this_player->efectos[i]=pio.mensaje_get_int(index++);
                }



                if(!primera_vista){
                    if(this_player->xp!=a_xp&&!this_player->is_subdit){
                        if(primer_mensaje_recivido)
                            add_letra_flotante(LETRA_FLOTANTE(this_player->pos-VECTOR(0,100),COLOR(255,255,255),((this_player->xp-a_xp)>0?"+":"")+itostr(this_player->xp-a_xp)));
                    }
                    if(this_player->vida!=-9999&&this_player->vida!=a_vida&&(players[name].pos-this_player->pos).get_magnitude()<=960){
                        if(primer_mensaje_recivido){
                            add_letra_flotante(LETRA_FLOTANTE(this_player->pos-VECTOR(0,100),COLOR(255,55,55),((this_player->vida-a_vida)>0?"+":"")+itostr(this_player->vida-a_vida)));
                        }
                    }
                }
                this_player->tiempo_ultima_actualizacion=al_get_timer_count(clockt);



            }
            primer_mensaje_recivido=true;
        }
        else if(m_tipo=="items_piso"){
            items_piso.clear();
            int index=0;
            int cont=pio.mensaje_get_int(index++);
            for(int i=0;i<cont;i++){
                ITEM_PISO ite;
                ite.pos.x=pio.mensaje_get_float(index++);
                ite.pos.y=pio.mensaje_get_float(index++);
                ite.id_item=pio.mensaje_get_int(index++);
                if(ite.id_item!=66){
                    ite.se_puede_recoger=pio.mensaje_get_bool(index++);
                }
                items_piso.push_back(ite);
            }
        }
        pio.borrar_mensaje();
    }
}
bool lienzo_cambio=false;
void actualiza_lienzo(){
    if(wiew=="lienzo"&&posible_lienzo_a_pintar&&lienzo_cambio){
        lienzo_cambio=false;
        string colors;
        for(int x=0;x<8;x++){
            for(int y=0;y<8;y++){
                float r,g,b;
                al_unmap_rgb_f(al_get_pixel(posible_lienzo_a_pintar,x,y),&r,&g,&b);
                char str[8];
                memset(str,0,8);
                al_color_rgb_to_html(r,g,b,str);
                colors+=&str[1];
            }
        }
        pio.mensaje_create("act_lienzo");
        pio.mensaje_add_int(lienzo_mas_cercano->pos.x);
        pio.mensaje_add_int(lienzo_mas_cercano->pos.y);
        pio.mensaje_add_string(colors);
        pio.mensaje_enviar();
    }
}
inline bool comprobar_si_mapa_esta_descargado(string name){

    fstream file((app_data_path+name+".dat").c_str(),ios::in);
    bool r=file.is_open();
    file.close();
    if(r)LOGI("el mapa ya esta descargado\n");else LOGI("el mapa no esta descargado\n");
    return r;
}

bool esperando_pos_para_habilidad=false;
int habilidad_que_espera_pos=0;
RECT_BUTTON*boton_habilidad_que_espera_pos;




inline void usar_habilidad(int index,RECT_BUTTON*b){
    boton_habilidad1->activo=false;
    boton_habilidad2->activo=false;
    boton_habilidad3->activo=false;
    boton_habilidad4->activo=false;

    if(habilidad_necesita_pos(mis_habilidades[index])){



        if(b==boton_habilidad_que_espera_pos||boton_habilidad_que_espera_pos==nullptr)
            esperando_pos_para_habilidad=!esperando_pos_para_habilidad;


        boton_habilidad_que_espera_pos=b;
        b->activo=esperando_pos_para_habilidad;
        if(!b->activo)boton_habilidad_que_espera_pos=nullptr;
        habilidad_que_espera_pos=mis_habilidades[index];



    }else{
        b->activo=false;
        if(mi_mana>=mana_de_habilidad(mis_habilidades[index])){
            pio.mensaje_create("use_hability");
            pio.mensaje_add_int(index);
            pio.mensaje_enviar();
        }
    }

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


inline string encriptar(string frase, string clave){
    string res;
    int a,b,c;
    int i,j;
    res = frase;
    //Recorro la cadena para obtener la frase encriptada
    for(i = 0; i < (int)frase.length() ; i++){
        a = int (frase[i]);
        //Calculo el indice de la clave
        j = i % clave.length();
        b = int (clave[j]);
        //Operación xor
        c = a ^ b;
        //Guardo el caracter encriptado
        res[i] = char( c );
    }
    return res;
}

string clave_encripta_archivos="contra153";
bool tiene_internet(){
    return
        test_dns("www.example.com")||
        test_dns("www.google.com")||
        test_dns("www.facebook.com");
}
string ver_firewall(){
    if(tiene_internet()){
        if(!test_dns("api.playerio.com")){
            string a_wiew=wiew;
            wiew="w";
            Interface inter("w");
            RECT_BUTTON*close=inter.add_button(VECTOR(),VECTOR(300,50),"close",0,0);
            camera.pos=VECTOR();
            while(true){
                camera.limpiar(0,0,0);
                camera.text(VECTOR(0,-15),COLOR(255,255,255),30,"the firewall has blocked  \"api.playerio.com\"");
                if(close->dejo_de_ser_presionado())break;
                close->pos=VECTOR((camera.ancho_p/2)-150,(camera.alto_p/2)+50);
                inter.pintar();
                camera.actualizar();
            }
            wiew=a_wiew;
            return "dns error";
        }else{
            return "could not connect to server";
        }

    }else{
        return "there is no internet connection";
    }
    return "error" +itostr(tiene_internet())+" "+itostr(test_dns("api.playerio.com"));
}
inline void menu(){

    wiew="inter";
    Interface inter("inter");
    RECT_BUTTON*boton_inicio=inter.add_button(VECTOR(),VECTOR(150,50),"log in",0,false);
    RECT_BUTTON*boton_registro=inter.add_button(VECTOR(),VECTOR(150,50),"sign in",0,false);
    TEXT_INPUT*t_contra=inter.add_input(VECTOR(),VECTOR(150,50),"password");
    TEXT_INPUT*t_name=inter.add_input(VECTOR(),VECTOR(150,50),"user name");
    t_name->caracteres_prohibidos+=' ';
    t_contra->ocultar=true;
    boton_inicio->color_texto=    COLOR(255,255,255);
    boton_registro->color_texto=  COLOR(255,255,255);
    t_contra->text_color_activo=  COLOR(255,255,255);
    t_name->text_color_activo=    COLOR(255,255,255);
    t_contra->text_color_inactivo=COLOR(180,180,180);
    t_name->text_color_inactivo=  COLOR(180,180,180);
    string error="";





    string data_login=encriptar(load_file(app_data_path+"data.dat"),clave_encripta_archivos);
    if(!data_login.empty()){
        bool char_encontrado=false;
        for(int i=0;i<(int)data_login.size();i++){
            if(data_login[i]=='\n'){
                char_encontrado=true;
                continue;
            }
            if(char_encontrado)
                contra.push_back(data_login[i]);
            else
                name.push_back(data_login[i]);
        }
        if(pio.iniciar(name,contra)){
            return;
        }else{
            error="Could not log in with saved user";
            t_contra->letras=contra;
            t_name->letras=name;
        }
    }

    bool a_tab=false;
    bool a_enter=false;
    while(true){
        bool iniciar=false;
#ifdef PC
        if(al_key_down(&teclado,ALLEGRO_KEY_TAB)){
            if(!a_tab){a_tab=true;
                if(t_name->activo){
                    t_name->activo=false;
                    t_contra->activo=true;
                }else{
                    t_name->activo=true;
                    t_contra->activo=false;
                }
            }
        }else a_tab=false;
        if(al_key_down(&teclado,ALLEGRO_KEY_ENTER)){
            if(!a_enter){a_enter=true;
                if(t_name->activo){
                    t_name->activo=false;
                    t_contra->activo=true;
                }else{
                    iniciar=true;
                }
            }
        }else a_enter=false;
#endif // PC


        boton_inicio->pos=VECTOR(camera.ancho_p/2,camera.alto_p/2)-VECTOR(75,25);
        boton_registro->pos=VECTOR(camera.ancho_p/2,camera.alto_p/2)-VECTOR(75,25);
        t_contra->pos=VECTOR(camera.ancho_p/2,camera.alto_p/2)-VECTOR(75,25);
        t_name->  pos=VECTOR(camera.ancho_p/2,camera.alto_p/2)-VECTOR(75,25);

        t_name->pos.y-=60;
        boton_inicio->   pos.y+=60;
        boton_registro->   pos.y+=120;



        camera.limpiar(122,39,47);
        float s=(float)camera.alto_p/(float)al_get_bitmap_height(portada);
        al_draw_scaled_rotated_bitmap(portada,al_get_bitmap_width(portada) /2,al_get_bitmap_height(portada) /2,camera.ancho_p/2,camera.alto_p/2,s,s,0,0);
        s=(float)(t_name->pos.y-16)/(float)al_get_bitmap_height(bmp_titulo);
        al_draw_scaled_rotated_bitmap(bmp_titulo,al_get_bitmap_width(bmp_titulo) /2,0,camera.ancho_p/2,8,s,s,0,0);


        string ver="1."+(string)version+".0";
        #ifdef debug
        ver="debug "+(string)ver;
        #endif // debug

        al_draw_textf(font[20],al_map_rgb(255, 255, 255),camera.ancho_p-8,camera.alto_p-28,ALLEGRO_ALIGN_RIGHT,"%s",ver.c_str() );




        inter.pintar();
        al_draw_textf(font[30], al_map_rgb(255, 255, 255), camera.ancho_p/2,(camera.alto_p/2)+180 , ALLEGRO_ALIGN_CENTRE,"%s",error.c_str());
        camera.actualizar();
        contra=t_contra->letras;
        name=t_name->letras;
        if(iniciar||boton_inicio->dejo_de_ser_presionado()){
            if(name.empty()){
                error="the name field is empty";
                continue;
            }
            if(contra.empty()){
                error="the password field is empty";
                continue;
            }
            if(pio.iniciar(name,contra)){
                break;
            }else{
                if(pio.get_error()=="InvalidPassword")
                    error="name or password is wrong";
                else if(pio.get_error()=="UnknownUser")
                    error="unknown user name";
                else if(pio.get_error()=="NetworkIssue"||pio.get_error()=="GeneralError")
                    error=ver_firewall();
                else error=pio.get_error();
            }
        }
        if(boton_registro->dejo_de_ser_presionado()){
            if(name.empty()){
                error="the name field is empty";
                continue;
            }
            if(contra.empty()){
                error="the password field is empty";
                continue;
            }
            if(pio.registrar(name,contra)){
                break;
                break;
            }else{
                if(pio.get_error()=="InvalidRegistrationData")
                    error="'"+name+"' is not available";
                else if(pio.get_error()=="NetworkIssue"||pio.get_error()=="GeneralError")
                    error=ver_firewall();
                else error=pio.get_error();

            }
        }
    }
    save_file(app_data_path+"data.dat",encriptar(name+"\n"+contra,clave_encripta_archivos));




}
bool conexion_exitosa=false;
mutex mutex_conexion_exitosa;
string id_server;
int numero_server=-1;

void hilo_conectar(){
    while(!pio.conectar("game",name_mapa,name_mapa+"#"+id_server+"#"+version)){}
    mutex_conexion_exitosa.lock();
    conexion_exitosa=true;
    mutex_conexion_exitosa.unlock();
}

inline void poner_en_pantalla(string msg,int time,int font=30){
    camera.pos=VECTOR();
    camera.limpiar(0,0,0);
    camera.text(VECTOR(0,-15),COLOR(255,255,255),font,msg);
    camera.actualizar();
    al_rest(time);
}
void elegir_servidor(){

    wiew="in";
    Interface in("in");
    RECT_BUTTON*b1=in.add_button(VECTOR(),VECTOR(200,50),"1",0,false);
    RECT_BUTTON*b2=in.add_button(VECTOR(),VECTOR(200,50),"2",0,false);
    RECT_BUTTON*b3=in.add_button(VECTOR(),VECTOR(200,50),"3",0,false);
    RECT_BUTTON*b4=in.add_button(VECTOR(),VECTOR(200,50),"4",0,false);
    RECT_BUTTON*b5=in.add_button(VECTOR(),VECTOR(200,50),"5",0,false);
    RECT_BUTTON*b6=in.add_button(VECTOR(),VECTOR(200,50),"6",0,false);
    RECT_BUTTON*b7=in.add_button(VECTOR(),VECTOR(200,50),"7",0,false);
    RECT_BUTTON*b8=in.add_button(VECTOR(),VECTOR(200,50),"8",0,false);
    RECT_BUTTON*b9=in.add_button(VECTOR(),VECTOR(200,50),"9",0,false);
    RECT_BUTTON*b10=in.add_button(VECTOR(),VECTOR(200,50),"10",0,false);
    map<string,int>online_mapas;
    for(RoomData&d:parseRoomData(pio.load_rooms())){
        string buf;
        bool es_mapa=false;
        for(char&c:d.mapa){
            buf.push_back(c);
            if(buf=="mapa"){
                es_mapa=true;
                break;
            }
        }
        if(es_mapa){
            online_mapas[d.id]+=d.online;
        }
    }
    b1->letras+=" online:"+itostr(online_mapas["1"]);
    b2->letras+=" online:"+itostr(online_mapas["2"]);
    b3->letras+=" online:"+itostr(online_mapas["3"]);
    b4->letras+=" online:"+itostr(online_mapas["4"]);
    b5->letras+=" online:"+itostr(online_mapas["5"]);
    b6->letras+=" online:"+itostr(online_mapas["6"]);
    b7->letras+=" online:"+itostr(online_mapas["7"]);
    b8->letras+=" online:"+itostr(online_mapas["8"]);
    b9->letras+=" online:"+itostr(online_mapas["9"]);
    b10->letras+=" online:"+itostr(online_mapas["10"]);



    while(true){
        VECTOR mid=VECTOR(camera.ancho_p/2,camera.alto_p/2);
        camera.limpiar(0,0,0);
        al_draw_textf(font[20],al_map_rgb(255,255,255),mid.x,4,ALLEGRO_ALIGN_CENTER,"%s",get_str("elegir_servidor").c_str());
        b1->pos=VECTOR(mid.x-204,mid.y+(58*0)-141);
        b3->pos=VECTOR(mid.x-204,mid.y+(58*1)-141);
        b5->pos=VECTOR(mid.x-204,mid.y+(58*2)-141);
        b7->pos=VECTOR(mid.x-204,mid.y+(58*3)-141);
        b9->pos=VECTOR(mid.x-204,mid.y+(58*4)-141);


        b2->pos=VECTOR(mid.x+  4,mid.y+(58*0)-141);
        b4->pos=VECTOR(mid.x+  4,mid.y+(58*1)-141);
        b6->pos=VECTOR(mid.x+  4,mid.y+(58*2)-141);
        b8->pos=VECTOR(mid.x+  4,mid.y+(58*3)-141);
        b10->pos=VECTOR(mid.x+ 4,mid.y+(58*4)-141);


        if(b1->dejo_de_ser_presionado()){numero_server=1;break;}
        if(b2->dejo_de_ser_presionado()){numero_server=2;break;}
        if(b3->dejo_de_ser_presionado()){numero_server=3;break;}
        if(b4->dejo_de_ser_presionado()){numero_server=4;break;}
        if(b5->dejo_de_ser_presionado()){numero_server=5;break;}
        if(b6->dejo_de_ser_presionado()){numero_server=6;break;}
        if(b7->dejo_de_ser_presionado()){numero_server=7;break;}
        if(b8->dejo_de_ser_presionado()){numero_server=8;break;}
        if(b9->dejo_de_ser_presionado()){numero_server=9;break;}
        if(b10->dejo_de_ser_presionado()){numero_server=10;break;}

        in.pintar();
        camera.actualizar();
    }
    wiew="main";
}

inline void menu_conectar(){

    if(load_file(app_data_path+"server.txt").empty()){
        elegir_servidor();
        save_file(app_data_path+"server.txt",itostr(numero_server));
    }else{
        numero_server=strtoi(load_file(app_data_path+"server.txt"));
    }
    conexion_exitosa=false;



    string buff;
    bool mapa_normal=false;
    for(char&c:name_mapa){
        buff.push_back(c);
        if(buff=="mapa"){
            mapa_normal=true;
            break;
        }
    }
    if(!en_tutorial){
        if(mapa_normal){
            id_server=itostr(numero_server);
        }else{
            if(my_team.empty()){
                my_team=pio.get_value("uteam");
            }else{
                pio.set_value("uteam",my_team);
            }
            id_server=my_team;

        }
    }







    thread t(hilo_conectar);
    int puntos=0;
    int cont_puntos=0;
    while(true){

        mutex_conexion_exitosa.lock();
        if(conexion_exitosa){
            t.join();
            mutex_conexion_exitosa.unlock();
            break;
        }
        mutex_conexion_exitosa.unlock();
        camera.pos=VECTOR();
        camera.limpiar(0,0,0);
        cont_puntos++;
        if(cont_puntos>=10){
            cont_puntos=0;
            puntos++;
            if(puntos>=4)puntos=0;
        }


        string strpuntos;
        switch(puntos){
            case 0:strpuntos="";break;
            case 1:strpuntos=".";break;
            case 2:strpuntos="..";break;
            case 3:strpuntos="...";break;
        }


        camera.text(VECTOR(0,-25),COLOR(255,255,255),50,(get_str("conectando"))+strpuntos);
        camera.actualizar();
    }



    if(comprobar_si_mapa_esta_descargado(name_mapa)){
        mapa.carga(app_data_path+name_mapa+".dat",false);
        repocisionar_al_inicio();
    }else{
        pio.mensaje_create("get_mapa");
        pio.mensaje_enviar();
    }

    while(!al_is_event_queue_empty(queue_timer)){
        ALLEGRO_EVENT eventa;
        al_wait_for_event(queue_timer, &eventa);
        dispatch_event(eventa);
    }
    camera.pos=players[name].pos;

}










vector<string>split(string str,bool por_punto=false){
    vector<string> r;
    string buf;
    for(char&c:str){
        if( por_punto?c=='.':(c=='/'||c=='\\') ){
            if(!buf.empty()){
                r.push_back(buf);
                buf.clear();
            }
        }else{
            buf.push_back(c);
        }
    }
    if(!buf.empty())
        r.push_back(buf);
    return r;
}
int file_count=0;
int callback_file_count(ALLEGRO_FS_ENTRY *dir, void *extra){
    (void) extra;
    file_count++;
    return  ALLEGRO_FOR_EACH_FS_ENTRY_SKIP;
}
int cont_file_cargado=0;
vector<string>music_names;
vector<string>music_names_sin_punto;
int callback_music_file(ALLEGRO_FS_ENTRY *dir, void *extra){
    (void) extra;
    vector<string>strs=split(al_get_fs_entry_name(dir));
    music_names.push_back(strs[strs.size()-1]);
    return  ALLEGRO_FOR_EACH_FS_ENTRY_SKIP;
}
int callback_sound_file(ALLEGRO_FS_ENTRY *dir, void *extra){
    (void) extra;
    vector<string>strs=split(al_get_fs_entry_name(dir));
    get_sample(strs[strs.size()-1]);
    return  ALLEGRO_FOR_EACH_FS_ENTRY_SKIP;
}
void cargar_musica(){
    ALLEGRO_FS_ENTRY*d=al_create_fs_entry("res/music");
    al_for_each_fs_entry(d,callback_file_count,(void*) al_get_fs_entry_name(d));
    al_for_each_fs_entry(d,callback_music_file,(void*) al_get_fs_entry_name(d));
    al_destroy_fs_entry(d);
    d=al_create_fs_entry("res/sounds");
    file_count=0;
    cont_file_cargado=0;
    al_for_each_fs_entry(d,callback_file_count,(void*) al_get_fs_entry_name(d));
    al_for_each_fs_entry(d,callback_sound_file,(void*) al_get_fs_entry_name(d));
    al_destroy_fs_entry(d);
    vector<ALLEGRO_THREAD*>ts;
    for(string&m:music_names){
        music_names_sin_punto.push_back(trim(split(m,true)[0]));
        ALLEGRO_THREAD*t=al_create_thread(
        [](ALLEGRO_THREAD *thread, void *arg)->void*{
            get_music((char*)arg);
            return nullptr;
        }, (void*)m.c_str());
        al_start_thread(t);
        ts.push_back(t);
    }
    for(ALLEGRO_THREAD*t:ts){
        al_join_thread(t,nullptr);
    }


}

#define tbi 90
int tba=100;
string player_elegido="";





void revisar_musica(){
    if     (name_mapa=="boss1")music_name=boss_encontrado?"xDeviruchi - Prepare for Battle! .ogg":"xDeviruchi - Mysterious Dungeon.ogg";
    else if(name_mapa=="boss2")music_name=boss_encontrado?"PerituneMaterial_8bitRPG_Battle_loop.ogg":"xDeviruchi - Mysterious Dungeon.ogg";
    else if(name_mapa=="boss3")music_name=boss_encontrado?"xDeviruchi - Decisive Battle.ogg":"xDeviruchi - Mysterious Dungeon.ogg";

    else if(name_mapa=="mapa2")music_name="8-bit Desert Tune.ogg";
    else if(name_mapa=="mapa3")music_name="RedStone128 - The Final Battle (8-bit Epic).ogg";
    else if(name_mapa=="mapa4")music_name="xDeviruchi - The Icy Cave .ogg";
    else                       music_name="xDeviruchi - Title Theme .ogg";
}
void reconectar(string nmapa){
    permitir_usar_teletransportador=false;
    mapa.cargado=false;
    primer_mensaje_recivido=false;
    a_name_mapa=name_mapa;
    name_mapa=nmapa;
    pio.set_value("um",name_mapa);
    boss_encontrado=false;

    primer_mensaje_recivido=false;
    pio.desconectar();
    players.clear();
    puntos.clear();
    lienzo_mas_cercano=nullptr;
    adorno_seleccionado=nullptr;

    menu_conectar();
    players[name].nombre=name;
}


void animacion_inicio(){
    IMG agujero=load_img("res/animations/1.png",4);
    float angulo_agujero=0;


    camera.pos=VECTOR(-100,30);
    VECTOR pos=VECTOR(200,0);
    float angulo_rot_player=0;
    float angulo_player=15;
    float vel_rot_player=1;

    int cantidad_puntos=100;
    int distancia_rotacion_puntos=70;
    vector<VECTOR>puntos_agujero(cantidad_puntos);
    vector<float>ang_puntos_agujero(cantidad_puntos);
    vector<unsigned char >color_puntos_agujero(cantidad_puntos);
    int i=0;
    for(VECTOR&p:puntos_agujero){
        p=VECTOR(1,0);
        p.rotate(random(0,360));
        p.multiply(random(10,distancia_rotacion_puntos));
        ang_puntos_agujero[i]=p.get_angle();
        color_puntos_agujero[i]=0;
        i++;
    }

    clear_events();


    al_set_timer_speed(timer,1.0/30);
    camera.limpiar(0,0,0);
    camera.actualizar();








    for(int f=0;f<181;f++){
        camera.limpiar(0,0,0);


        i=0;
        for(VECTOR&p:puntos_agujero){
            if(p.get_magnitude()<1){
                p=VECTOR(1,0);
                p.rotate(random(0,360));
                p.multiply(random(distancia_rotacion_puntos-10,distancia_rotacion_puntos));
                ang_puntos_agujero[i]=p.get_angle();
                color_puntos_agujero[i]=0;
            }
            VECTOR pp=p;
            float vel_rot=((distancia_rotacion_puntos+1)-p.get_magnitude())/distancia_rotacion_puntos;
            pp.rotate(ang_puntos_agujero[i]+=vel_rot*15);
            camera.frect(pp-VECTOR(1,1),pp+VECTOR(2,2),COLOR(color_puntos_agujero[i],color_puntos_agujero[i],color_puntos_agujero[i]));
            //camera.fcircle(pp,4,COLOR(color_puntos_agujero[i],color_puntos_agujero[i],color_puntos_agujero[i]));
            for(int j=0;j<10;j++){
                if(color_puntos_agujero[i]==255)break;
                color_puntos_agujero[i]++;
            }

            VECTOR dir=p;
            dir.normalize();
            dir.multiply(1+(vel_rot*2));
            p-=dir;
            i++;
        }


        camera.pintar_esprite(agujero,VECTOR(0,0),angulo_agujero+=15,0,0,0,1);



        if(pos.get_magnitude()>=5){

            camera.pintar_esprite(player_sprites[65][0],pos,angulo_player-=15 ,0,0,0,4*(1-vel_rot_player) );
            vel_rot_player=((201)-pos.get_magnitude())/200;
            pos.rotate(angulo_rot_player+=vel_rot_player*0.6);
            VECTOR dir=pos;
            dir.normalize();
            dir.multiply(1+(vel_rot_player*0.8));
            pos-=dir;
            camera.set_alto(camera.alto_p-1);
            if(camera.pos.get_magnitude()>1){
                VECTOR cam_dir=camera.pos;
                cam_dir.normalize();
                cam_dir.multiply(0.5);
                camera.pos-=cam_dir;
            }

        }else{
            camera.set_alto(camera.alto_p-10);
            //if(camera.alto_p<-10)break;
            VECTOR cam_dir=camera.pos;
            cam_dir.normalize();
            cam_dir.multiply(0.1);
            for(int i=0;i<9;i++){
                if(camera.pos.get_magnitude()>1){
                    camera.pos-=cam_dir;
                }
            }
        }



        camera.actualizar();







    }
    camera.limpiar(0,0,0);
    camera.actualizar();
    al_destroy_bitmap(agujero);
    camera.angle=0;
    camera.set_alto(alto_camera);
}
vector<ALLEGRO_COLOR>colores_lienzo;
VECTOR color_pos;

#define cant_insectos 12
#define cant_plantas 3
#define cant_copos 32

class COPO_DE_NIEVE{
public:
    VECTOR pos;
    VECTOR destino;
    char animacion;
    int tiempo_de_choque=-1;

    void pintar(){
        if(name_mapa!="mapa4")return;
        if(tiempo_de_choque==-1){
            camera.pintar_esprite(particulas_sprites[4][animacion],pos,0,0,0,1,4);
            pos+=(destino-pos).normalize().multiply(6);
            if((destino-pos).get_magnitude()<8)tiempo_de_choque=64;
        }else{
            if(tiempo_de_choque>0)
                tiempo_de_choque--;
        }
    }
};
vector<COPO_DE_NIEVE>copos;
void create_copo(){
    COPO_DE_NIEVE r;
    r.pos=VECTOR(random(-(camera.ancho_p)-300,(camera.ancho_p)+200),-(camera.alto_p/2)-20-random(0,camera.alto_p*2))+camera.pos;
    for(COPO_DE_NIEVE&i:copos){
        if((i.pos-r.pos).get_magnitude()<16){
            return;
        }
    }
    r.animacion=random(0,2);
    r.destino=VECTOR(0,(camera.alto_p*2)+random(0,256)).rotate(random(-20,20));
    r.destino+=r.pos;
    VECTOR rd=mapa.get_tile_pos(r.destino);
    if(tile_es_agua(mapa.get_tile((int)rd.x,(int)rd.y)))
        return;
    copos.push_back(r);
}
class PLANTA{
public:
    VECTOR pos;
    VECTOR upos;
    float angulo=0;
    entidad_a_pintar get_entity(){
        entidad_a_pintar r;
        r.pl=this;
        return r;
    }
    void pintar(){
        float velocidad=4.0/fps_mod;
        if(mapa.direccion_de_viento){
            pos.x+=velocidad;
            angulo+=(360.0/(64.0*M_PI))*velocidad;
        }else{
            pos.x-=velocidad;
            angulo-=(360.0/(64.0*M_PI))*velocidad;
        }
        VECTOR altura;
        altura.y=abs(cos(pos.x/32)*32);
        upos=pos-altura;
        camera.pintar_esprite(particulas_sprites[13][0],upos,angulo,false,false,true,4);
        #ifdef debug
        if(in_debug)
            camera.line(pos,camera.pos,COLOR(),1);
        #endif // debug
    }
};
vector<PLANTA>plantas;
void create_planta(){
    PLANTA r;
    if(random(0,1)){
        if(random(0,1)){r.pos.x=players[name].pos.x-(camera.ancho_p/2)-128-random(0,camera.ancho_p);}
        else{r.pos.x=players[name].pos.x+(camera.ancho_p/2)+128+random(0,camera.ancho_p);}
        r.pos.y=random(players[name].pos.y-(camera.alto_p/2),players[name].pos.y+(camera.alto_p/2));
    }else{
        if(random(0,1)){
            r.pos.y=players[name].pos.y-(camera.alto_p/2)-128-random(0,camera.alto_p);
        }
        else{
            r.pos.y=players[name].pos.y+(camera.alto_p/2)+128+random(0,camera.alto_p);
        }
        r.pos.x=random(players[name].pos.x-(camera.ancho_p/2),players[name].pos.x+(camera.ancho_p/2));
    }


    for(PLANTA&i:plantas){
        if((i.pos-r.pos).get_magnitude()<256)return;
    }
    plantas.push_back(r);
}
inline int entidad_a_pintar::get_y(){
    if(a!=nullptr){
        if(a->id==16)return -9999;
        return a->pos.y+(al_get_bitmap_height(adornos_sprites[a->id][0])*2);
    }else if(p!=nullptr){
        return p->pos.y+obtener_altura_de_sprite(player_sprites[p->skin][0]);
    }else if(n!=nullptr){
        return n->pos.y+obtener_altura_de_sprite(player_sprites[n->id][0]);
    }else if(pl!=nullptr){
        return pl->pos.y+32;
    }
    return 0;
}
inline void entidad_a_pintar::pintar(){
    if(a!=nullptr)
        a->pintar(mapa.animacion);
    if(p!=nullptr)
        p->pintar();
    if(n!=nullptr)
        n->pintar();
    if(pl!=nullptr)
        pl->pintar();
}

class INSECTO{
public:
    VECTOR pos;
    bool animacion=false;
    bool vel=true;
    void pintar(){
        if(name_mapa!="mapa1")return;
        if(vel){
            pos.x+=1.0/fps_mod;
        }else{
            pos.x-=1.0/fps_mod;
        }
        if(anim_inc)
            animacion=!animacion;
        camera.pintar_esprite(luciernaga[animacion],pos+VECTOR(0,sin(pos.x/10)*10),0,false,vel,false,4);
    }
};
vector<INSECTO> insectos;
void create_insecto(){
    INSECTO r;

    r.vel=random(0,1)==0;
    if(random(0,1)){
        if(random(0,1)){r.pos.x=players[name].pos.x-(camera.ancho_p/2)-128-random(0,camera.ancho_p);}
        else{r.pos.x=players[name].pos.x+(camera.ancho_p/2)+128+random(0,camera.ancho_p);}
        r.pos.y=random(players[name].pos.y-(camera.alto_p/2),players[name].pos.y+(camera.alto_p/2));
    }else{
        if(random(0,1)){
            r.pos.y=players[name].pos.y-(camera.alto_p/2)-128-random(0,camera.alto_p);
        }
        else{
            r.pos.y=players[name].pos.y+(camera.alto_p/2)+128+random(0,camera.alto_p);
        }
        r.pos.x=random(players[name].pos.x-(camera.ancho_p/2),players[name].pos.x+(camera.ancho_p/2));
    }


    for(INSECTO&i:insectos){
        if((i.pos-r.pos).get_magnitude()<256)return;
    }
    insectos.push_back(r);
}
void engranajes(){
    int angulo=0;
    camera.set_alto(1024);
    camera.pos=VECTOR(169,-102);
    for(int f=0;f<100;f++){
        camera.limpiar(0,0,0);
        angulo+=5;
        camera.fcircle(VECTOR(),80,COLOR(255,255,255));
        for(int i=0;i<8;i++){
            VECTOR v={1,0};
            v.multiply(100);
            v.rotate(i*45+angulo);
            camera.line(VECTOR(),v,COLOR(255,255,255),34);
            v.normalize();
            v.multiply(96);
            camera.line(VECTOR(),v,COLOR(0,0,0),28);
        }
        camera.fcircle(VECTOR(),76,COLOR(0,0,0));
        camera.circle(VECTOR(),40,COLOR(255,255,255),4);
        VECTOR ep=VECTOR(58,0);
        ep.rotate(angulo);
        camera.circle(ep,8,COLOR(255,255,255),4);
        VECTOR pos=VECTOR(184,0);
        pos.rotate(-10);
        camera.fcircle(pos,80,COLOR(255,255,255));
        for(int i=0;i<8;i++){
            VECTOR v={1,0};
            v.multiply(100);
            v.rotate((i*45-angulo)+3);
            camera.line(pos,v+pos,COLOR(255,255,255),34);
            v.normalize();
            v.multiply(96);
            camera.line(pos,pos+v,COLOR(0,0,0),28);
        }
        camera.fcircle(pos,76,COLOR(0,0,0));
        camera.circle(pos,40,COLOR(255,255,255),4);
        ep=VECTOR(58,0);
        ep.rotate(-angulo+3+45);
        camera.circle(ep+pos,8,COLOR(255,255,255),4);
        camera.actualizar();
    }
    camera.set_alto(alto_camera);
    camera.pos=VECTOR();
}





map<int,map<int,bool>>id_joysticks_usados;
vector<gamepad_button>botones_usados;


void remapear_gamepad_boton(const char *nombre, gamepad_button&id){
    while(true){
        camera.limpiar(0,0,0);
        camera.text(VECTOR(0,-15),COLOR(255,255,255),50,nombre);
        camera.actualizar();

        gamepad_button b=search_gamepad_button();
        if(b.type!=255){
            bool usado=false;
            for(gamepad_button&bb:botones_usados){
                cout<<"boton detectado"<<endl;
                if(
                   b.type==bb.type&&
                   b.v1==bb.v1&&
                   b.v2==bb.v2&&
                   b.v3==bb.v3
                   ){
                    cout<<(int)b.type<<" "<<b.v1<<" "<<b.v2<<" "<<(int)b.v3<<endl;
                    cout<<(int)bb.type<<" "<<bb.v1<<" "<<bb.v2<<" "<<(int)bb.v3<<endl;
                    usado=true;
                    break;
                   }
            }
            if(!usado){
                botones_usados.push_back(b);
                id=b;
                return;
            }

        }

    }
}
void remapear_gamepad_joy(string nombre,gamepad_joystick&id){
    while(true){

        camera.limpiar(0,0,0);
        camera.text(VECTOR(0,-15),COLOR(255,255,255),50,nombre);
        camera.actualizar();
        float me=0;
        for(int i=0;i<_AL_MAX_JOYSTICK_STICKS;i++){
            for(int j=0;j<_AL_MAX_JOYSTICK_AXES;j++){
                if(joy_state.stick[i].axis[j]){
                    if(!id_joysticks_usados[i][j]){

                        float tme=joy_state.stick[i].axis[j];
                        if(tme<0)tme*=-1;
                        if(tme<0.1)tme=0;
                        if(tme>me){
                            id.stick=i;
                            id.axis=j;
                            me=tme;
                        }
                    }
                }
            }
        }
        if(me){
            id_joysticks_usados[id.stick][id.axis]=true;
            gamepad_button b1,b2;
            b1.type=GAMEPAD_BUTTON_TYPES::axis;
            b1.v1=id.stick;
            b1.v2=id.axis;
            b1.v3=1;
            b2=b1;
            b2.v3=-1;
            botones_usados.push_back(b1);
            botones_usados.push_back(b2);



            LOGI("%s es %i %i",nombre.c_str(),id.stick,id.axis);
            return;
        }
    }
}

void calcular_ruta(VECTOR punto){
    VECTOR ipos=mapa.get_tile_pos(players[name].pos);
    VECTOR fpos=mapa.get_tile_pos(punto);
    vector<VECTOR>posiciones=pathFind(ipos.x,ipos.y,fpos.x,fpos.y,[&](int x,int y)->bool{
        if((VECTOR(x,y)-ipos).get_magnitude()>20)return true;
        return mapa.solid(x,y,false);
    });
    if(!posiciones.empty()){
        posiciones.insert(posiciones.begin(),ipos);
        for(int i=1;i<(int)posiciones.size();i++){
            ipos+=posiciones[i];
            posiciones[i]=ipos;
        }
    }

    vector<VECTOR>nposiciones;
    if(!posiciones.empty()){
        VECTOR punto_anterior=mapa.get_tile_pos(players[name].pos);
        VECTOR punto_correcto=mapa.get_tile_pos(players[name].pos);
        nposiciones.push_back(mapa.get_tile_pos(players[name].pos));
        for(VECTOR v2:posiciones){
            VECTOR v1=punto_correcto;
            v1.multiply(64);
            v2.multiply(64);
            VECTOR col=colisiones[players[name].skin];
            col.divide(2);
            if(
            (!bool_ray_cast(v1+VECTOR( col.x, col.y),v2,false,1))||
            (!bool_ray_cast(v1+VECTOR(-col.x,-col.y),v2,false,1))||
            (!bool_ray_cast(v1+VECTOR( col.x,-col.y),v2,false,1))||
            (!bool_ray_cast(v1+VECTOR(-col.x, col.y),v2,false,1)))
            {
                nposiciones.push_back(punto_anterior);
                punto_correcto=punto_anterior;
            }
            punto_anterior=v2;
            punto_anterior.divide(64);
        }
        nposiciones.push_back(fpos);
        nposiciones.erase(nposiciones.begin());
    }

    for(VECTOR&v:nposiciones){
        v.multiply(64);
    }
    ruta_del_jugador=nposiciones;
}



int main(int argc,char**argv){





    init();


    uint32_t vvv = al_get_allegro_version();
    int major = vvv >> 24;
    int minor = (vvv >> 16) & 255;
    int revision = (vvv >> 8) & 255;
    int release = vvv & 255;
    console.log(itostr(major)+"."+itostr(minor)+"."+itostr(revision)+"."+itostr(release)+"\n");

    carga_imagenes();
    load_mision_to_npc();
    boss_pos=VECTOR(-999,-999);
    pio.carga();

    console.log(itostr(fps_mod)+"\n");


    if(gamepad) {
        /*
        remapear_gamepad_joy("joystick derecho a la derecha", gamepad_buttons.joy_stick_derecho_x);
        remapear_gamepad_joy("joystick derecho arriba", gamepad_buttons.joy_stick_derecho_y);

        remapear_gamepad_joy("joystick izquierdo a la derecha", gamepad_buttons.joy_stick_izquierdo_x);
        remapear_gamepad_joy("joystick izquierdo arriba", gamepad_buttons.joy_stick_izquierdo_y);




        remapear_gamepad_boton("start", gamepad_buttons.start);
        remapear_gamepad_boton("select", gamepad_buttons.select);
        remapear_gamepad_boton("a", gamepad_buttons.a);
        remapear_gamepad_boton("b", gamepad_buttons.b);
        remapear_gamepad_boton("x", gamepad_buttons.x);
        remapear_gamepad_boton("y", gamepad_buttons.y);

        remapear_gamepad_boton("arriba", gamepad_buttons.arriba);
        remapear_gamepad_boton("abajo", gamepad_buttons.abajo);
        remapear_gamepad_boton("derecha", gamepad_buttons.derecha);
        remapear_gamepad_boton("izquierda", gamepad_buttons.izquierda);

        remapear_gamepad_boton("gatillo derecho", gamepad_buttons.gatillo_derecho);
        remapear_gamepad_boton("gatillo izquierdo", gamepad_buttons.gatillo_izquierdo);
        remapear_gamepad_boton("boton derecho", gamepad_buttons.boton_derecho);
        remapear_gamepad_boton("boton izquierdo", gamepad_buttons.boton_izquierdo);
*/
    }


    color_de_fondo=al_map_rgba(50, 50, 50,150);
    color_lineas=al_map_rgb(50, 50, 50);
    color_lineas_seleccionado=al_map_rgb(150, 150, 150);


    colores_lienzo=get_default_colors();

    IMG bmp_colores=al_create_bitmap(10,16);
    al_set_target_bitmap(bmp_colores);
    int index=0;
    for(int y=0;y<al_get_bitmap_height(bmp_colores);y++){
        for(int x=0;x<al_get_bitmap_width(bmp_colores);x++){
            if(index<(int)colores_lienzo.size()){
                al_put_pixel(x,y,colores_lienzo[index++]);
            }else{
                al_put_pixel(x,y,al_map_rgb(0,0,0));
            }
        }
    }
    al_set_target_backbuffer(display);


    if(encriptar(load_file(app_data_path+"mv.dat"),"contra123")!=version){
        if (DIR* dir = opendir(app_data_path.c_str())){
            while (dirent* ent = readdir(dir) ){
                string name=ent->d_name;
                if(name!="misions.dat")
                    remove((app_data_path+"/"+name).c_str());
            }
            closedir (dir);
        }
        comprobar_app_data();
        save_file(app_data_path+"mv.dat",encriptar(version,"contra123"));
    }




    //animacion_inicio();
    //engranajes();

    string strconfig=load_file(app_data_path+"config.txt");
    if(!strconfig.empty()){
        config.apuntar_con_joy=(strconfig[0]=='1');
        config.ataque_automatico=(strconfig[1]=='1');
        config.movimiento_suave_de_la_camara=(strconfig[2]=='1');
    }



    #ifndef debug
    pio.set_game_id("rel-dun-fzfqmmt0woxqmamv86fa");
    #else
    pio.set_game_id("lddebug-uyr9nlaiskkby9hhs3mdyg");
    #endif // debug
    menu();
    //pio.set_development_server();
    string posible_mapa=pio.get_value("um");
    if(posible_mapa.empty()){
        name_mapa="tutorial";
    }
    else
        name_mapa=posible_mapa;
    if(name_mapa=="tutorial"){
        en_tutorial=true;
        mostrar_barras_de_vida=false;
        id_server=name;
        carga_tutorial();
    }


    players[name].nombre=name;
    menu_conectar();



    //descomentar para un efecto raro
    //al_set_blender(ALLEGRO_ADD, ALLEGRO_INVERSE_SRC_COLOR, ALLEGRO_CONST_COLOR);


    pt=al_create_timer(0.001);al_start_timer(pt);
    timer_function fun(mensaje_loop,50);
    timer_function fun_ping(ping_function,5000);
    timer_function fun_fps(fps_function,1000);
    timer_function fun_act_lienzo(actualiza_lienzo,1000);

    bool a_mouse=false;
    wiew="main";
    Interface inter_main("main");
    Interface inter_chat("chat");
    Interface inter_inventario("inventario");
    Interface inter_tienda("tienda");
    Interface inter_item("item");
    Interface inter_buyitem("buyitem");
    Interface inter_config("config");
    Interface inter_config_skin("config_skin");
    Interface inter_mapa("mapa");
    Interface inter_player("player");
    Interface inter_friends("friends");
    Interface inter_team("team");
    Interface inter_detail("detail");
    Interface inter_detail_item("detail_item");
    Interface inter_rockola("rockola");
    Interface inter_lienzo("lienzo");
    Interface inter_edit_color("edit_color");
    Interface inter_telefono("telefono");
    Interface inter_dialogo("dialogo");
    Interface inter_herrero_de_piedras("herrero de piedras");
    Interface inter_herrero_de_piedras2("herrero de piedras2");
    Interface inter_misiones("misiones");

    inter_misiones.add_button(VECTOR(4,4),VECTOR(50,50),"",0,false,ico_close)->set_new_wiew("config")->cambia_dia_noche=true;

    inter_herrero_de_piedras.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,false,ico_close)->set_new_wiew("main")->cambia_dia_noche=true;

    RECT_BUTTON*boton_item_herrero_piedras=inter_herrero_de_piedras.add_button(VECTOR(4,4),VECTOR(100,100),"",0,false);
    RECT_BUTTON*boton_avanzar_item_herrero_piedras=inter_herrero_de_piedras.add_button(VECTOR(4,4),VECTOR(50,50),">",0,false);
    RECT_BUTTON*boton_retroceder_item_herrero_piedras=inter_herrero_de_piedras.add_button(VECTOR(4,4),VECTOR(50,50),"<",0,false);

    RECT_BUTTON*boton_info_herrero_piedras=inter_herrero_de_piedras.add_button(VECTOR(4,4),VECTOR(200,50),"<",0,false);



    inter_herrero_de_piedras2.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,false,ico_close)->set_new_wiew("main")->cambia_dia_noche=true;

    RECT_BUTTON*boton_item_herrero_piedras2=inter_herrero_de_piedras2.add_button(VECTOR(4,4),VECTOR(100,100),"",0,false);
    RECT_BUTTON*boton_avanzar_item_herrero_piedras2=inter_herrero_de_piedras2.add_button(VECTOR(4,4),VECTOR(50,50),">",0,false);
    RECT_BUTTON*boton_retroceder_item_herrero_piedras2=inter_herrero_de_piedras2.add_button(VECTOR(4,4),VECTOR(50,50),"<",0,false);
    RECT_BUTTON*boton_info_herrero_piedras2=inter_herrero_de_piedras2.add_button(VECTOR(4,4),VECTOR(200,50),"<",0,false);



    inter_telefono.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,0,ico_close)->set_new_wiew("main")->cambia_dia_noche=true;

    TEXT_INPUT*input_telefono=inter_telefono.add_input(VECTOR(),VECTOR(234,70),"");
    input_telefono->filtrar_numeros=true;
    input_telefono->max_length=10;
    RECT_BUTTON*boton_telefono_1     =inter_telefono.add_button(VECTOR(0,0),VECTOR(70,70),"1",0,0,0);
    RECT_BUTTON*boton_telefono_2     =inter_telefono.add_button(VECTOR(0,0),VECTOR(70,70),"2",0,0,0);
    RECT_BUTTON*boton_telefono_3     =inter_telefono.add_button(VECTOR(0,0),VECTOR(70,70),"3",0,0,0);
    RECT_BUTTON*boton_telefono_4     =inter_telefono.add_button(VECTOR(0,0),VECTOR(70,70),"4",0,0,0);
    RECT_BUTTON*boton_telefono_5     =inter_telefono.add_button(VECTOR(0,0),VECTOR(70,70),"5",0,0,0);
    RECT_BUTTON*boton_telefono_6     =inter_telefono.add_button(VECTOR(0,0),VECTOR(70,70),"6",0,0,0);
    RECT_BUTTON*boton_telefono_7     =inter_telefono.add_button(VECTOR(0,0),VECTOR(70,70),"7",0,0,0);
    RECT_BUTTON*boton_telefono_8     =inter_telefono.add_button(VECTOR(0,0),VECTOR(70,70),"8",0,0,0);
    RECT_BUTTON*boton_telefono_9     =inter_telefono.add_button(VECTOR(0,0),VECTOR(70,70),"9",0,0,0);
    RECT_BUTTON*boton_telefono_0     =inter_telefono.add_button(VECTOR(0,0),VECTOR(70,70),"0",0,0,0);
    RECT_BUTTON*boton_telefono_llamar=inter_telefono.add_button(VECTOR(0,0),VECTOR(70,70),"",0,0,ico_telefono);
    RECT_BUTTON*boton_telefono_borrar=inter_telefono.add_button(VECTOR(0,0),VECTOR(70,70),"",0,0,ico_retroceder);
    boton_telefono_borrar->color_tinte=COLOR(200,200,200);
    boton_telefono_llamar->color_tinte=COLOR(200,200,200);

    boton_telefono_0->t_font=40;
    boton_telefono_1->t_font=40;
    boton_telefono_2->t_font=40;
    boton_telefono_3->t_font=40;
    boton_telefono_4->t_font=40;
    boton_telefono_5->t_font=40;
    boton_telefono_6->t_font=40;
    boton_telefono_7->t_font=40;
    boton_telefono_8->t_font=40;
    boton_telefono_9->t_font=40;

    boton_telefono_0->alto_letras=-20;
    boton_telefono_1->alto_letras=-20;
    boton_telefono_2->alto_letras=-20;
    boton_telefono_3->alto_letras=-20;
    boton_telefono_4->alto_letras=-20;
    boton_telefono_5->alto_letras=-20;
    boton_telefono_6->alto_letras=-20;
    boton_telefono_7->alto_letras=-20;
    boton_telefono_8->alto_letras=-20;
    boton_telefono_9->alto_letras=-20;


    RECT_BUTTON*boton_cierra_lienzo=inter_lienzo.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,0,ico_close);
    RECT_BUTTON*boton_editar_color=inter_lienzo.add_button (VECTOR(62,4),VECTOR(50,50),"e",0,0);
    RECT_BUTTON*boton_cierra_color=inter_edit_color.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,0,ico_close);

    DESLIZADOR*des_r=inter_edit_color.add_deslizador(VECTOR((camera.ancho_p/2)+6  ,(camera.alto_p/2)-120),VECTOR(300,50),255);
    TEXT_INPUT*inp_r=inter_edit_color.add_input     (VECTOR((camera.ancho_p/2)-306,(camera.alto_p/2)-120),VECTOR(300,50),"red");
    DESLIZADOR*des_g=inter_edit_color.add_deslizador(VECTOR((camera.ancho_p/2)+6  ,(camera.alto_p/2)-58 ),VECTOR(300,50),255);
    TEXT_INPUT*inp_g=inter_edit_color.add_input     (VECTOR((camera.ancho_p/2)-306,(camera.alto_p/2)-58 ),VECTOR(300,50),"green");
    DESLIZADOR*des_b=inter_edit_color.add_deslizador(VECTOR((camera.ancho_p/2)+6  ,(camera.alto_p/2)+4  ),VECTOR(300,50),255);
    TEXT_INPUT*inp_b=inter_edit_color.add_input     (VECTOR((camera.ancho_p/2)-306,(camera.alto_p/2)+4  ),VECTOR(300,50),"blue");
    inp_r->filtrar_numeros=true;
    inp_r->max_length=3;
    inp_g->filtrar_numeros=true;
    inp_g->max_length=3;
    inp_b->filtrar_numeros=true;
    inp_b->max_length=3;
    int a_des_r=0;
    string a_inp_r;
    int a_des_g=0;
    string a_inp_g;
    int a_des_b=0;
    string a_inp_b;





    boton_cierra_color->set_new_wiew("lienzo");

    boton_cierra_lienzo->cambia_dia_noche=true;
    boton_cierra_color->cambia_dia_noche=true;
    boton_editar_color->cambia_dia_noche=true;




    Interface inter_credits_sections("credits_sections");

    Interface inter_credits_sections_code("credits_sections_code");
    Interface inter_credits_sections_art("credits_sections_art");
    Interface inter_credits_sections_music("credits_sections_music");

    Interface inter_Giovani_R("Giovani R");
    Interface inter_kevin("kevin");

    RECT_BUTTON*credits_section_code  =inter_credits_sections.add_button(VECTOR(4,4),VECTOR(350,50),"code",0,0)->set_new_wiew("credits_sections_code");
    RECT_BUTTON*credits_section_art   =inter_credits_sections.add_button(VECTOR(4,4+58),VECTOR(350,50),"art",0,0)->set_new_wiew("credits_sections_art");
    RECT_BUTTON*credits_section_music =inter_credits_sections.add_button(VECTOR(4,4+(58*2)),VECTOR(350,50),"music",0,0)->set_new_wiew("credits_sections_music");
    inter_credits_sections.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,false,ico_close)->set_new_wiew("config")->cambia_dia_noche=true;
    inter_credits_sections_code.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,false,ico_close)->set_new_wiew("credits_sections")->cambia_dia_noche=true;
    inter_credits_sections_art.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,false,ico_close)->set_new_wiew("credits_sections")->cambia_dia_noche=true;
    inter_credits_sections_music.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,false,ico_close)->set_new_wiew("credits_sections")->cambia_dia_noche=true;
    /**//*creditos*//**/
    RECT_BUTTON*music_credit_1=inter_credits_sections_music.add_button(VECTOR(0,4),VECTOR(350,50),"xDeviruchi",0,0)        ->set_url("https://xdeviruchi.itch.io");
    RECT_BUTTON*music_credit_2=inter_credits_sections_music.add_button(VECTOR(0,4+58),VECTOR(350,50),"RedStone128",0,0)    ->set_url("https://www.youtube.com/@InfraredScale");
    RECT_BUTTON*music_credit_3=inter_credits_sections_music.add_button(VECTOR(0,4+(58*2)),VECTOR(350,50),"OkamiDeluxe",0,0)->set_url("https://www.youtube.com/@OkamiDeluxe");
    RECT_BUTTON*music_credit_4=inter_credits_sections_music.add_button(VECTOR(0,4+(58*3)),VECTOR(350,50),"PeriTune",0,0)   ->set_url("https://soundcloud.com/sei_peridot");




    RECT_BUTTON*giovani_credit=inter_credits_sections_art.add_button(VECTOR(0,4),VECTOR(350,50),"Giovani R",0,0)->set_new_wiew("Giovani R");
    RECT_BUTTON*kevin_credit=inter_credits_sections_code.add_button(VECTOR(0,4),VECTOR(350,50),"Kevin",0,0)->set_new_wiew("kevin");


    inter_Giovani_R.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,0,ico_close)->set_new_wiew("credits_sections_art")->cambia_dia_noche=true;
    inter_kevin.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,0,ico_close)->set_new_wiew("credits_sections_code")->cambia_dia_noche=true;

    RECT_BUTTON*giovani_instagram=inter_Giovani_R.add_button(VECTOR(100,(camera.alto_p/2)-50),VECTOR(100,100),"",0,0,ico_instagram)->set_url("https://t.co/aVF7Xjcx6S");
    RECT_BUTTON*giovani_twiter   =inter_Giovani_R.add_button(VECTOR(220,(camera.alto_p/2)-50),VECTOR(100,100),"",0,0,ico_twiter)->set_url("https://twitter.com/giovani_r_");


    RECT_BUTTON*kevin_twiter=inter_kevin.add_button(VECTOR(100,(camera.alto_p/2)-50),VECTOR(100,100),"",0,0,ico_twiter)->set_url("https://twitter.com/kevinvargas345");
    //RECT_BUTTON*kevin_linkedin=inter_kevin.add_button(VECTOR(220,(camera.alto_p/2)-50),VECTOR(100,100),"",0,0,ico_linkedin)->set_url("https://www.linkedin.com/in/kevin-alexis-vargas-parra-4a3b9a206/");



    /**//*creditos*//**/

    RECT_BUTTON*boton_music_name=inter_rockola.add_button(VECTOR(),VECTOR(50,50),"...",0,0);
    RECT_BUTTON*boton_music_cerrar=inter_rockola.add_button(VECTOR(4,4),VECTOR(50,50),"",0,0,ico_close)->set_new_wiew("main");

    RECT_BUTTON*boton_music_name_r=inter_rockola.add_button(VECTOR(),VECTOR(50,50),"",0,0,ico_avanzar);
    RECT_BUTTON*boton_music_name_l=inter_rockola.add_button(VECTOR(),VECTOR(50,50),"",0,0,ico_retroceder);


    RECT_BUTTON*boton_detail_arco=inter_detail.add_button(VECTOR(),VECTOR(90,90),"",0,false);
    RECT_BUTTON*boton_detail_espada=inter_detail.add_button(VECTOR(),VECTOR(90,90),"",0,false);
    RECT_BUTTON*boton_detail_escudo=inter_detail.add_button(VECTOR(),VECTOR(90,90),"",0,false);
    RECT_BUTTON*boton_detail_casco=inter_detail.add_button(VECTOR(),VECTOR(90,90),"",0,false);
    RECT_BUTTON*boton_detail_armadura=inter_detail.add_button(VECTOR(),VECTOR(90,90),"",0,false);
    RECT_BUTTON*boton_detail_montura=inter_detail.add_button(VECTOR(),VECTOR(90,90),"",0,false);



    RECT_BUTTON*boton_cerrar_detail=inter_detail.add_button   (VECTOR(4,4),VECTOR(50,50),"x",0,false);
    RECT_BUTTON*boton_cerrar_detail_item=inter_detail_item.add_button   (VECTOR(4,4),VECTOR(50,50),"x",0,false);


    RECT_BUTTON*boton_cerrar_team=inter_team.add_button   (VECTOR(4,4),VECTOR(50,50),"x",0,false);
    RECT_BUTTON*boton_nombre_team=inter_team.add_button   (VECTOR(4,4),VECTOR(150,50),"nombre",0,false);
    RECT_BUTTON*boton_aceptar_team =inter_team.add_button (VECTOR(4,4+58),    VECTOR(150,50),"aceptar",0,false);
    RECT_BUTTON*boton_rechazar_team=inter_team.add_button (VECTOR(4,4+(58*2)),VECTOR(150,50),"rechazar",0,false);


    RECT_BUTTON*boton_cerrar_friends=inter_friends.add_button (VECTOR(4,4),VECTOR(50,50),"x",0,false);
    RECT_BUTTON*boton_actualizar_friends=inter_friends.add_button (VECTOR(4+58,4),VECTOR(50,50),"->",0,false);


    RECT_BUTTON*boton_avanzar_friends=   inter_friends.add_button (VECTOR(4,4+(((float)fpp/2)*58) ),VECTOR(50,50),"->",0,false);
    RECT_BUTTON*boton_retroceder_friends=inter_friends.add_button (VECTOR(4,4+(((float)fpp/2)*58) ),VECTOR(50,50),"<-",0,false);

    boton_avanzar_friends->visible=false;
    boton_retroceder_friends->visible=false;

    for(int i=0;i<fpp;i++){
        botones_amigo[i]=inter_friends.add_button(VECTOR(4,4+(i*58) ),VECTOR(150,50),"hola",0,false);
        botones_amigo[i]->visible=false;
    }


    RECT_BUTTON*boton_config_detalle     =inter_inventario.add_button(VECTOR(4,62),VECTOR(50,50),"detalle",0,false,ico_mele);
    boton_config_detalle->cambia_dia_noche=true;
    inter_detail.add_button(VECTOR(4,62),VECTOR(50,50),"detalle",0,false,ico_inventario)->set_new_wiew("inventario")->cambia_dia_noche=true;


    RECT_BUTTON*boton_config_apuntar_joy= inter_config.add_button    (VECTOR(62,4),VECTOR(350,50),"",0,false);
    RECT_BUTTON*boton_config_apuntar_auto=inter_config.add_button    (VECTOR(62,4+58),VECTOR(350,50),"",0,false);
    RECT_BUTTON*boton_config_camara      =inter_config.add_button    (VECTOR(62,4+(58*2)),VECTOR(350,50),"cam",0,false);
    RECT_BUTTON*boton_config_skin=        inter_config.add_button    (VECTOR(62,4+(58*3)),VECTOR(350,50),"skin",0,false);
    RECT_BUTTON*boton_config_cerrar=      inter_config.add_button    (VECTOR(62,4+(58*4)),VECTOR(350,50),"cerrar sesion",0,false);
    RECT_BUTTON*boton_config_idioma=      inter_config.add_button    (VECTOR(62,4+(58*5)),VECTOR(350,50),"english",0,false);
    RECT_BUTTON*boton_config_ver_armadura=inter_config.add_button    (VECTOR(62,4+(58*6)),VECTOR(350,50),"mostrar armadura",0,false);

                                              inter_config.add_button(VECTOR(62,4+(58*7)),VECTOR(350,50),"creditos",0,0)->set_new_wiew("credits_sections");

    RECT_BUTTON*boton_config_sonidos     =inter_config.add_button    (VECTOR(420,4),VECTOR(50,50),"<)",0,false);
    DESLIZADOR* des_volumen_sonidos      =inter_config.add_deslizador(VECTOR(478,4),VECTOR(292,50),100);
    RECT_BUTTON*boton_config_musica      =inter_config.add_button    (VECTOR(420,4+58),VECTOR(50,50),"<)",0,false);
    DESLIZADOR* des_volumen_musica       =inter_config.add_deslizador(VECTOR(478,4+58),VECTOR(292,50),100);
    RECT_BUTTON*boton_cambia_server   =   inter_config.add_button    (VECTOR(420,4+(58*2)),VECTOR(350,50),"",0,0);
    RECT_BUTTON*boton_ver_misiones=       inter_config.add_button    (VECTOR(420,4+(58*3)),VECTOR(350,50),"misiones",0,0);
    RECT_BUTTON*boton_dejar_team=         inter_config.add_button    (VECTOR(420,4+(58*4)),VECTOR(350,50),"",0,0);




    des_volumen_musica->value=(float)(true_music_volume*100.0f);
    des_volumen_sonidos->value=(float)(volumen*100.0f);


    int skin_a_elegir=0;

    RECT_BUTTON*boton_cerrar_player=inter_player.add_button (VECTOR(4,4),VECTOR(50,50),"x",0,false);
    RECT_BUTTON*boton_chat_player=inter_player.add_button (VECTOR(),VECTOR(350,50),"chat",0,false);
    RECT_BUTTON*boton_team_player=inter_player.add_button (VECTOR(),VECTOR(350,50),"add team",0,false);
    RECT_BUTTON*boton_friend_player=inter_player.add_button (VECTOR(),VECTOR(350,50),"add friend",0,false);

    RECT_BUTTON*boton_cerrar_mapa=inter_mapa.add_button (VECTOR(4,4),VECTOR(50,50),"x",0,false);
    RECT_BUTTON*boton_cambiar_mapa=inter_mapa.add_button(VECTOR(62,4),VECTOR(50,50),"x",0,false);



    RECT_BUTTON*boton_cerrar_skin=inter_config_skin.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,false);
    RECT_BUTTON*boton_skin=inter_config_skin.add_button(VECTOR(4,4),VECTOR(100,100),"",0,false);
    RECT_BUTTON*boton_avanzar_skin=inter_config_skin.add_button(VECTOR(4,4),VECTOR(50,50),">",0,false);
    RECT_BUTTON*boton_retroceder_skin=inter_config_skin.add_button(VECTOR(4,4),VECTOR(50,50),"<",0,false);





    IMG n_minimapa=nullptr;


    RECT_BUTTON*botones_inventario[25][25];
    RECT_BUTTON*botones_tienda[25][25];
    for(int j=0;j<5;j++){
        for(int i=0;i<5;i++){
            botones_inventario[i][j]=inter_inventario.add_button(VECTOR(),VECTOR(tbi,tbi),"",0,false);
            botones_inventario[i][j]->pintar_icono_y_letras=true;
            botones_inventario[i][j]->alto_letras=20;
            botones_inventario[i][j]->letras="10";
            botones_inventario[i][j]->color_texto=COLOR(255,255,255);
        }
    }
    for(int i=0;i<5;i++){
        for(int j=0;j<5;j++){
            botones_tienda[i][j]=inter_tienda.add_button(VECTOR(),VECTOR(tbi,tbi),"",0,false);
            botones_tienda[i][j]->pintar_icono_y_letras=true;
            botones_tienda[i][j]->alto_letras=20;
            botones_tienda[i][j]->letras="";
            botones_tienda[i][j]->color_texto=COLOR(255,255,255);
        }
    }
    RECT_BUTTON*boton_cerrar_config=inter_config.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,false);



    RECT_BUTTON*boton_cerrar_inventario=inter_inventario.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,false);
    RECT_BUTTON*boton_avanzar_pagina=inter_inventario.add_button(VECTOR(4,4),VECTOR(tbi,tbi),"->",0,false);
    RECT_BUTTON*boton_retroceder_pagina=inter_inventario.add_button(VECTOR(4,4),VECTOR(tbi,tbi),"<-",0,false);
    RECT_BUTTON*boton_cerrar_item=inter_item.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,false);
    RECT_BUTTON*boton_cerrar_buyitem=inter_buyitem.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,false);
    RECT_BUTTON*boton_cerrar_tienda=inter_tienda.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,false);


    RECT_BUTTON*boton_item=inter_item.add_button(VECTOR(),VECTOR(100,100),"",0,false);
    RECT_BUTTON*boton_item_detail=inter_detail_item.add_button(VECTOR(),VECTOR(100,100),"",0,false);

    RECT_BUTTON*boton_buyitem=inter_buyitem.add_button(VECTOR(),VECTOR(100,100),"",0,false);



    RECT_BUTTON*boton_drop_item=inter_item.add_button(VECTOR(),VECTOR(100,50),"drop",0,false);
    RECT_BUTTON*boton_item_name=inter_item.add_button(VECTOR(),VECTOR(100,50),"name",0,false);


    RECT_BUTTON*boton_precio=inter_buyitem.add_button(VECTOR(),VECTOR(100,50),"",0,false);
    RECT_BUTTON*boton_buyitem_name=inter_buyitem.add_button(VECTOR(),VECTOR(100,50),"name",0,false);
    RECT_BUTTON*boton_item_detail_name=inter_detail_item.add_button(VECTOR(),VECTOR(100,50),"name",0,false);
    RECT_BUTTON*boton_item_detail_unequip=inter_detail_item.add_button(VECTOR(),VECTOR(160,50),"name",0,false);



    TEXT_INPUT*cantidad_a_dropear=inter_item.add_input(VECTOR(),VECTOR(200,50),"cantidad");
    cantidad_a_dropear->filtrar_numeros=true;
    cantidad_a_dropear->max_length=5;

    boton_buyitem->pintar_icono_y_letras=true;
    boton_buyitem->alto_letras=25;
    boton_buyitem->color_texto=COLOR(255,255,255);

    boton_item->pintar_icono_y_letras=true;
    boton_item->alto_letras=25;
    boton_item->color_texto=COLOR(255,255,255);

    boton_item_detail->pintar_icono_y_letras=true;
    boton_item_detail->alto_letras=25;
    boton_item_detail->color_texto=COLOR(255,255,255);


    TEXT_INPUT*chat_input=inter_chat.add_input(VECTOR(62,4),VECTOR(350,50),"message");
    TEXT_INPUT*chat_input_a_quien=inter_chat.add_input(VECTOR(420,4),VECTOR(250,50),"quien");
    RECT_BUTTON*boton_send=inter_chat.add_button(VECTOR(678,4),VECTOR(50,50),"send",0,false);
    RECT_BUTTON*boton_cerrar_chat=inter_chat.add_button(VECTOR(4,4),VECTOR(50,50),"x",0,false);
    RECT_BUTTON*boton_amigos_chat=inter_chat.add_button(VECTOR(736,4),VECTOR(50,50),"x",0,false);


  /*(4  ,4)
    (62 ,4)
    (120,4)
    (178,4)
    (236,4)
    (294,4)
    (352,4)*/



    boton_dialogo_personaje=inter_dialogo.add_button(VECTOR(),VECTOR(166,166),"0<-<",0,0,personaje_guia);

    RECT_BUTTON*boton_dialogo_comprar=inter_dialogo.add_button(VECTOR(),VECTOR(150,50),"comprar",0,0);
    RECT_BUTTON*boton_dialogo_vender=inter_dialogo.add_button(VECTOR(), VECTOR(150,50),"vender",0,0);
    RECT_BUTTON*boton_dialogo_cancelar=inter_dialogo.add_button(VECTOR(),VECTOR(150,50),"cancelar",0,0);



    boton_abrir_chat      =inter_main.add_button(VECTOR(4  ,4),VECTOR(50 ,50 ),"chat",0,false);
    boton_config          =inter_main.add_button(VECTOR(62 ,4),VECTOR(50 ,50 ),"->",0,false);
    boton_abrir_inventario=inter_main.add_button(VECTOR(120,4),VECTOR(50 ,50 ),"inv",0,false);
    boton_tab             =inter_main.add_button(VECTOR(178 ,4),VECTOR(50 ,50 ),"tab",ALLEGRO_KEY_TAB,false);
    boton_mapa            =inter_main.add_button(VECTOR(236,4),VECTOR(50 ,50 ),"map",0,false);
    boton_montura         =inter_main.add_button(VECTOR(294,4),VECTOR(50 ,50 ),"|-|D",0,false);
    boton_team            =inter_main.add_button(VECTOR(352,4),VECTOR(50 ,50 ),"!",0,false);

    boton_curar           =inter_main.add_button(VECTOR(4,62),VECTOR(108 ,108 ),"cur",0,false);


    if(en_tutorial){
        boton_abrir_inventario->visible=false;
        boton_tab->visible=false;
        boton_curar->visible=false;
        boton_mapa->visible=false;
        boton_team->visible=false;
        boton_montura->visible=false;
    }

    //DESLIZADOR*dr=inter_main.add_deslizador(VECTOR(4,4+(58  )),VECTOR(300,50),255);
    //DESLIZADOR*dg=inter_main.add_deslizador(VECTOR(4,4+(58*2)),VECTOR(300,50),255);
    //DESLIZADOR*db=inter_main.add_deslizador(VECTOR(4,4+(58*3)),VECTOR(300,50),255);



    RECT_BUTTON*boton_tomar_item      =inter_main.add_button(VECTOR(     ),VECTOR(tba,tba),"tomar",0,false);


    boton_habilidad1=inter_main.add_button(VECTOR(camera.ancho_p-((tba*2)+12) ,4),VECTOR(tba ,tba ),"4",0,false);
    boton_habilidad2=inter_main.add_button(VECTOR(camera.ancho_p-( tba+4 )    ,4),VECTOR(tba ,tba ),"3",0,false);
    boton_habilidad3=inter_main.add_button(VECTOR(camera.ancho_p-((tba*2)+12) ,tba+12),VECTOR(tba ,tba ),"2",0,false);
    boton_habilidad4=inter_main.add_button(VECTOR(camera.ancho_p-( tba+4 )    ,tba+12),VECTOR(tba ,tba ),"1",0,false);







    boton_music_cerrar->cambia_dia_noche=true;
    boton_music_name_l->cambia_dia_noche=true;
    boton_music_name_r->cambia_dia_noche=true;
    giovani_instagram->cambia_dia_noche=true;
    giovani_twiter->cambia_dia_noche=true;
//    kevin_linkedin);
    kevin_twiter->cambia_dia_noche=true;
    boton_tab->cambia_dia_noche=true;
    boton_abrir_chat->cambia_dia_noche=true;
    boton_config->cambia_dia_noche=true;
    boton_amigos_chat->cambia_dia_noche=true;
    boton_cerrar_chat->cambia_dia_noche=true;
    boton_cerrar_team->cambia_dia_noche=true;
    boton_cerrar_detail->cambia_dia_noche=true;
    boton_cerrar_detail_item->cambia_dia_noche=true;
    boton_actualizar_friends->cambia_dia_noche=true;
    boton_cerrar_friends->cambia_dia_noche=true;
    boton_cerrar_player->cambia_dia_noche=true;
    boton_cerrar_mapa->cambia_dia_noche=true;
    boton_cambiar_mapa->cambia_dia_noche=true;
    boton_cerrar_inventario->cambia_dia_noche=true;
    boton_cerrar_item->cambia_dia_noche=true;
    boton_cerrar_config->cambia_dia_noche=true;
    boton_cerrar_buyitem->cambia_dia_noche=true;
    boton_cerrar_tienda->cambia_dia_noche=true;
    boton_cerrar_skin->cambia_dia_noche=true;
    boton_send->cambia_dia_noche=true;
    boton_abrir_inventario->cambia_dia_noche=true;
    boton_tomar_item->cambia_dia_noche=true;
    boton_curar->cambia_dia_noche=true;
    boton_mapa->cambia_dia_noche=true;
    boton_montura->cambia_dia_noche=true;
    boton_avanzar_pagina->cambia_dia_noche=true;
    boton_retroceder_pagina->cambia_dia_noche=true;
    boton_avanzar_skin->cambia_dia_noche=true;

    boton_avanzar_item_herrero_piedras->cambia_dia_noche=true;
    boton_avanzar_item_herrero_piedras2->cambia_dia_noche=true;
    boton_retroceder_item_herrero_piedras->cambia_dia_noche=true;
    boton_retroceder_item_herrero_piedras2->cambia_dia_noche=true;


    boton_retroceder_friends->cambia_dia_noche=true;
    boton_avanzar_friends->cambia_dia_noche=true;
    boton_retroceder_skin->cambia_dia_noche=true;
    boton_config_musica->cambia_dia_noche=true;
    boton_config_sonidos->cambia_dia_noche=true;





    boton_config_musica->icon=ico_musica;
    boton_config_sonidos->icon=ico_sonidos;

    boton_abrir_chat->icon=ico_chat;
    boton_config->icon=ico_settings;
    boton_amigos_chat->icon=ico_estrella;
    boton_cerrar_chat->icon=ico_close;
    boton_cerrar_team->icon=ico_close;
    boton_cerrar_detail->icon=ico_close;
    boton_cerrar_detail_item->icon=ico_close;
    boton_actualizar_friends->icon=ico_refresh;
    boton_cerrar_friends->icon=ico_close;
    boton_cerrar_player->icon=ico_close;
    boton_cerrar_mapa->icon=ico_close;
    boton_cambiar_mapa->icon=ico_pincel;
    boton_cerrar_inventario->icon=ico_close;
    boton_cerrar_item->icon=ico_close;
    boton_cerrar_config->icon=ico_close;
    boton_cerrar_buyitem->icon=ico_close;
    boton_cerrar_tienda->icon=ico_close;
    boton_cerrar_skin->icon=ico_close;
    boton_send->icon=ico_send;
    boton_abrir_inventario->icon=ico_inventario;
    boton_tomar_item->icon=ico_tomar_item;
    boton_curar->icon=ico_curar;
    boton_montura->icon=ico_alicornio;
    boton_mapa->icon=ico_mapa;
    boton_avanzar_pagina->icon=ico_avanzar;
    boton_retroceder_pagina->icon=ico_retroceder;
    boton_avanzar_skin->icon=ico_avanzar;
    boton_avanzar_item_herrero_piedras->icon=ico_avanzar;
    boton_retroceder_item_herrero_piedras->icon=ico_retroceder;

    boton_avanzar_item_herrero_piedras2->icon=ico_avanzar;
    boton_retroceder_item_herrero_piedras2->icon=ico_retroceder;

    boton_retroceder_friends->icon=ico_retroceder;
    boton_avanzar_friends->icon=ico_avanzar;
    boton_retroceder_skin->icon=ico_retroceder;





    joy_stick*joy =inter_main.add_joy(VECTOR(               150,camera.alto_p-150),60,30,false);
    joy_stick*joy2=inter_main.add_joy(VECTOR(camera.ancho_p-150,camera.alto_p-150),60,30,true);



    float posible_angulo_joy_2=0;
    int item_selecionado=0;
    int npc_selecionado=0;
    int pagina_inventario=0;
    bool item_cerca=false;
    long tiempo_ultima_curacion=0;

#ifndef PC
    string a_wiew;
#endif
    int id_musica_a_elegir=-1;
    player_elegido=name;
    int cont_puntos=0;
    int puntos_=0;
    bool modo_venta=false;
    int g_var_item_unequip=-1;
    int a_value_musica=100;
    int a_value_sonido=100;

    bool a_calcular_ruta=false;
    bool a_atacar=false;


    bool esperando_bajar_del_caballo=false;
    double tiempo_de_espera_para_bajar_el_caballo;


    while(true){
        frame_count++;


#ifndef PC
        if(wiew!=a_wiew){
            for(int i=0;i<ALLEGRO_TOUCH_INPUT_MAX_TOUCH_COUNT;i++){
                ids_usados[i]=false;
            }
        }
        a_wiew=wiew;
#endif



        if(!en_tutorial){
            boton_abrir_inventario->visible=true;
            boton_tab->visible=true;
            boton_curar->visible=true;
            boton_mapa->visible=true;
            boton_team->visible=true;
            boton_montura->visible=tiene_montura;
        }


        if(boton_dialogo_comprar->dejo_de_ser_presionado()){
            if(modo_herrero_de_piedras){
                console_dialogo.cont_dialogo=0;
                console_dialogo.sobro_lineas_dialogo="";
                wiew="herrero de piedras";
                pio.mensaje_create("inventario");
                pio.mensaje_enviar();
            }else{
                console_dialogo.cont_dialogo=0;
                console_dialogo.sobro_lineas_dialogo="";
                wiew="tienda";
            }
        }


        if(boton_dialogo_vender->dejo_de_ser_presionado()){
            modo_venta=true;
            esperando_inventario=true;
            pio.mensaje_create("inventario");
            pio.mensaje_enviar();
        }
        if(boton_dialogo_cancelar->dejo_de_ser_presionado()){
            console_dialogo.cont_dialogo=0;
            console_dialogo.sobro_lineas_dialogo="";
        }

        if(wiew=="herrero de piedras"){
            boton_item_herrero_piedras->pos=VECTOR((camera.ancho_p/2)-(boton_item_herrero_piedras->tam.x/2),(camera.alto_p/2)-(boton_item_herrero_piedras->tam.y/2));
            boton_avanzar_item_herrero_piedras   ->pos=VECTOR((camera.ancho_p/2)+(boton_item_herrero_piedras->tam.x/2)+8     ,                             (camera.alto_p/2)-(boton_avanzar_skin->tam.y/2));
            boton_retroceder_item_herrero_piedras->pos=VECTOR(((camera.ancho_p/2)-(boton_item_herrero_piedras->tam.x/2))-boton_retroceder_skin->tam.x-8   ,(camera.alto_p/2)-(boton_retroceder_skin->tam.y/2));
            boton_info_herrero_piedras->letras=get_str("info_herrero_piedras");
            boton_info_herrero_piedras->tam.x=24+al_get_text_width(font[boton_info_herrero_piedras->t_font],boton_info_herrero_piedras->letras.c_str());
            boton_info_herrero_piedras->pos.x=(camera.ancho_p/2)-(boton_info_herrero_piedras->tam.x/2);
            vector<int>armas_disponibles;

            for(int i=0;i<mi_inventario.size();i++){
                if(es_arma(mi_inventario[i].id)&&mi_inventario[i].modificador==-1){
                    bool ya_esta=false;
                    for(int&arma_d:armas_disponibles){
                        if(mi_inventario[i].id==arma_d){
                            ya_esta=true;
                            break;
                        }
                    }
                    if(!ya_esta){
                        armas_disponibles.push_back(mi_inventario[i].id);
                    }
                }
            }
            static int index_item_elegido=0;

            if(boton_avanzar_item_herrero_piedras->dejo_de_ser_presionado()){
                index_item_elegido++;
                if(index_item_elegido>=armas_disponibles.size())index_item_elegido=0;
            }
            if(boton_retroceder_item_herrero_piedras->dejo_de_ser_presionado()){
                index_item_elegido--;
                if(index_item_elegido<0)index_item_elegido=armas_disponibles.size()-1;
            }


            if(armas_disponibles.empty()){
                boton_item_herrero_piedras->icon=nullptr;
            }else{
                boton_item_herrero_piedras->icon=items_sprites[armas_disponibles[index_item_elegido]];
                if(boton_item_herrero_piedras->dejo_de_ser_presionado()){
                    wiew="herrero de piedras2";
                    arma_a_imbuir=armas_disponibles[index_item_elegido];
                }
            }
        }

        if(wiew=="herrero de piedras2"){
            boton_item_herrero_piedras2->pos=VECTOR((camera.ancho_p/2)-(boton_item_herrero_piedras2->tam.x/2),(camera.alto_p/2)-(boton_item_herrero_piedras2->tam.y/2));
            boton_avanzar_item_herrero_piedras2   ->pos=VECTOR((camera.ancho_p/2)+(boton_item_herrero_piedras2->tam.x/2)+8     ,                             (camera.alto_p/2)-(boton_avanzar_skin->tam.y/2));
            boton_retroceder_item_herrero_piedras2->pos=VECTOR(((camera.ancho_p/2)-(boton_item_herrero_piedras2->tam.x/2))-boton_retroceder_skin->tam.x-8   ,(camera.alto_p/2)-(boton_retroceder_skin->tam.y/2));


            boton_info_herrero_piedras2->letras=get_str("info_herrero_piedras2");
            boton_info_herrero_piedras2->tam.x=24+al_get_text_width(font[boton_info_herrero_piedras2->t_font],boton_info_herrero_piedras2->letras.c_str());
            boton_info_herrero_piedras2->pos.x=(camera.ancho_p/2)-(boton_info_herrero_piedras2->tam.x/2);


            vector<int>piedras_disponibles;

            for(int i=0;i<mi_inventario.size();i++){
                if(es_piedra(mi_inventario[i].id)){
                    bool ya_esta=false;
                    for(int&arma_d:piedras_disponibles){
                        if(mi_inventario[i].id==arma_d){
                            ya_esta=true;
                            break;
                        }
                    }
                    if(!ya_esta){
                        piedras_disponibles.push_back(mi_inventario[i].id);
                    }
                }
            }
            static int index_item_elegido=0;

            if(boton_avanzar_item_herrero_piedras2->dejo_de_ser_presionado()){
                index_item_elegido++;
                if(index_item_elegido>=piedras_disponibles.size())index_item_elegido=0;
            }
            if(boton_retroceder_item_herrero_piedras2->dejo_de_ser_presionado()){
                index_item_elegido--;
                if(index_item_elegido<0)index_item_elegido=piedras_disponibles.size()-1;
            }


            if(piedras_disponibles.empty()){
                boton_item_herrero_piedras2->icon=nullptr;
            }else{
                boton_item_herrero_piedras2->icon=items_sprites[piedras_disponibles[index_item_elegido]];
                if(boton_item_herrero_piedras2->dejo_de_ser_presionado()){
                    wiew="main";
                    pio.mensaje_create("imbuir");
                    pio.mensaje_add_int(arma_a_imbuir);
                    pio.mensaje_add_int(piedras_disponibles[index_item_elegido]);
                    pio.mensaje_enviar();
                }
            }
        }











        if(mostrar_botones_de_dialogo){
            console_dialogo.tam=VECTOR(camera.ancho_p-(boton_dialogo_personaje->tam.x*2)-16,boton_dialogo_personaje->tam.y);
            console_dialogo.pos=VECTOR(boton_dialogo_personaje->pos.x+boton_dialogo_personaje->tam.x+8,(camera.alto_p)-console_dialogo.tam.y-4);
            boton_dialogo_personaje->pos=VECTOR(4,(camera.alto_p)-console_dialogo.tam.y-4);


            if(modo_herrero_de_piedras){
                boton_dialogo_comprar->pos=VECTOR(console_dialogo.tam.x+console_dialogo.pos.x+8,((camera.alto_p)-console_dialogo.tam.y-4));
                boton_dialogo_cancelar->pos=VECTOR(console_dialogo.tam.x+console_dialogo.pos.x+8,(boton_dialogo_comprar->tam.y+8)+((camera.alto_p)-console_dialogo.tam.y-4));


                boton_dialogo_cancelar->visible=true;
                boton_dialogo_comprar->visible=true;
                boton_dialogo_vender->visible=false;

                boton_dialogo_comprar->letras=get_str("imbuir");
                boton_dialogo_cancelar->letras=get_str("cancelar");
            }else{
                boton_dialogo_comprar->pos=VECTOR(console_dialogo.tam.x+console_dialogo.pos.x+8,((camera.alto_p)-console_dialogo.tam.y-4));
                boton_dialogo_vender->pos=VECTOR(console_dialogo.tam.x+console_dialogo.pos.x+8,(boton_dialogo_comprar->tam.y+8)+((camera.alto_p)-console_dialogo.tam.y-4));
                boton_dialogo_cancelar->pos=VECTOR(console_dialogo.tam.x+console_dialogo.pos.x+8,((boton_dialogo_comprar->tam.y*2)+16 )+((camera.alto_p)-console_dialogo.tam.y-4));
                boton_dialogo_cancelar->visible=true;
                boton_dialogo_comprar->visible=true;
                boton_dialogo_vender->visible=true;

                boton_dialogo_comprar->letras=get_str("comprar");
                boton_dialogo_vender->letras=get_str("vender");
                boton_dialogo_cancelar->letras=get_str("cancelar");
            }
        }else{
            modo_herrero_de_piedras=false;
            console_dialogo.tam=VECTOR(camera.ancho_p-boton_dialogo_personaje->tam.x-16,boton_dialogo_personaje->tam.y);
            console_dialogo.pos=VECTOR(boton_dialogo_personaje->pos.x+boton_dialogo_personaje->tam.x+8,(camera.alto_p)-console_dialogo.tam.y-4);
            boton_dialogo_personaje->pos=VECTOR(4,(camera.alto_p)-console_dialogo.tam.y-4);
            boton_dialogo_cancelar->visible=false;
            boton_dialogo_comprar->visible=false;
            boton_dialogo_vender->visible=false;
        }


        if(wiew!="main"&&wiew!="dialogo"){
            console_dialogo.dialogo_disponible=false;
            console_dialogo.cont_dialogo=0;
            console_dialogo.sobro_lineas_dialogo="";
        }
        run_tutorial();
        static int cont_cambiar_a_main_dialogo=0;
        if(console_dialogo.dialogo_disponible){
            if(mostrar_botones_de_dialogo&&console_dialogo.cont_dialogo!=0){
                console_dialogo.cont_dialogo=10;
            }
            if(boton_dialogo_personaje->dejo_de_ser_presionado()){
                if(console_dialogo.max_dialog_str_size<INT_MAX)
                    console_dialogo.max_dialog_str_size=INT_MAX;
                else{
                    console_dialogo.cont_dialogo=0;
                    cont_cambiar_a_main_dialogo=2;
                }
            }
            wiew="dialogo";
        }else{
            if(wiew=="dialogo"){
                if(cont_cambiar_a_main_dialogo<=0){
                    wiew="main";
                }else cont_cambiar_a_main_dialogo--;
            }
        }



        puntos_minimapa.clear();
        if(boton_config_sonidos->dejo_de_ser_presionado()){
            if(des_volumen_sonidos->value==0)
                des_volumen_sonidos->value=100;
            else
                des_volumen_sonidos->value=0;
        }
        if(boton_config_musica->dejo_de_ser_presionado()){
            if(des_volumen_musica->value==0)
                des_volumen_musica->value=100;
            else
                des_volumen_musica->value=0;
        }

        if(a_value_musica!=des_volumen_musica->value){
            a_value_musica=des_volumen_musica->value;
            true_music_volume=(float)(des_volumen_musica->value/100.0f);
            save_file(app_data_path+"music_v.txt",ftostr(true_music_volume));
        }
        if(a_value_sonido!=des_volumen_sonidos->value){
            a_value_sonido=des_volumen_sonidos->value;
            volumen=(float)(des_volumen_sonidos->value/100.0f);
            save_file(app_data_path+"sound_v.txt",ftostr(volumen));
        }


        if(low_mode){
            day=true;
            luz_natural=luz_natural_dia;
        }
        if(day){/*
            if(luz_natural.r<luz_natural_dia.r)
                luz_natural.r++;
            if(luz_natural.g<luz_natural_dia.g)
                luz_natural.g++;
            if(luz_natural.b<luz_natural_dia.b)
                luz_natural.b++;*/
        }else{
            if(luz_natural.r>luz_natural_noche.r)
                luz_natural.r--;
            if(luz_natural.g>luz_natural_noche.g)
                luz_natural.g--;
            if(luz_natural.b>luz_natural_noche.b)
                luz_natural.b--;
        }
        joy2->pos_calcular=players[name].pos_pintar;
        if(players[name].skin_montura!=-1){
            joy2->pos_calcular+=players[name].get_altura_por_montura_para_flechas();
        }
        my_team=players[name].team;

#ifdef debug
#ifdef PC
        if(in_debug){
            if(al_key_down(&teclado,ALLEGRO_KEY_LCTRL))
                camera.set_alto(camera.alto_p+(mouse.z*10));
            al_set_mouse_z(0);
        }
#endif // debug
#endif // debug
        receive_loop();
        if(!pio.is_conected()){
            if(razon_de_desconeccion.empty())razon_de_desconeccion="disconnected";
            if(razon_de_desconeccion=="please update"){
                wiew="w";
                Interface inter("w");
                RECT_BUTTON*update=inter.add_button(VECTOR(),VECTOR(300,50),"update",0,0);
                RECT_BUTTON*close=inter.add_button(VECTOR(),VECTOR(300,50),"close",0,0);
                camera.pos=VECTOR();
                while(true){
                    camera.limpiar(0,0,0);
                    camera.text(VECTOR(0,-15),COLOR(255,255,255),30,razon_de_desconeccion);
                    if(close->dejo_de_ser_presionado())break;
                    if(update->dejo_de_ser_presionado()){
                        open_url("https://www.fryosstudios.com/");
                        break;
                    }
                    close->pos=VECTOR((camera.ancho_p/2)+4,(camera.alto_p/2)+50);
                    update->pos=VECTOR((camera.ancho_p/2)-4-update->tam.x,(camera.alto_p/2)+50);
                    inter.pintar();
                    camera.actualizar();
                }
            }
            else poner_en_pantalla(razon_de_desconeccion,3);
            salir();
        }



        if(!mapa.cargado||!primer_mensaje_recivido){
            VECTOR apos=camera.pos;
            camera.pos=VECTOR();

            camera.limpiar(0,0,0);
            cont_puntos++;
            if(cont_puntos>=10){
                cont_puntos=0;
                puntos_++;
                if(puntos_>=4)puntos_=0;
            }


            string strpuntos;
            switch(puntos_){
                case 0:strpuntos="";break;
                case 1:strpuntos=".";break;
                case 2:strpuntos="..";break;
                case 3:strpuntos="...";break;
            }
            camera.text(VECTOR(0,-25),COLOR(255,255,255),50,get_str("cargando")+strpuntos);
            camera.actualizar();
            camera.pos=apos;
            continue;
        }

        revisar_musica();

        boton_retroceder_friends->pos.x=((camera.ancho_p/2)-(boton_retroceder_friends->tam.x))-(botones_amigo[4]->tam.x/2)-8;
        boton_avanzar_friends->   pos.x=((camera.ancho_p/2)                                  )+(botones_amigo[4]->tam.x/2)+8;
        console_mision.tam=VECTOR(camera.ancho_p-96,camera.alto_p-12);
        if(wiew=="friends"){
            boton_avanzar_friends   ->visible=get_friends(friend_page+1).size()!=0;
            boton_retroceder_friends->visible=get_friends(friend_page-1).size()!=0;

            if(boton_avanzar_friends->dejo_de_ser_presionado()){
                friend_page++;
                acomodar_botones_friends();
            }
            if(boton_retroceder_friends->dejo_de_ser_presionado()){
                friend_page--;
                acomodar_botones_friends();
            }
        }

        input_telefono->pos=VECTOR((camera.ancho_p/2)-(input_telefono->tam.x/2),4);

        boton_telefono_1->pos     =VECTOR((camera.ancho_p/2)-(boton_telefono_1->tam.x/2)-(boton_telefono_1->tam.x)-12,86);
        boton_telefono_4->pos     =VECTOR((camera.ancho_p/2)-(boton_telefono_1->tam.x/2)-(boton_telefono_1->tam.x)-12,86+boton_telefono_1->tam.y+12);
        boton_telefono_7->pos     =VECTOR((camera.ancho_p/2)-(boton_telefono_1->tam.x/2)-(boton_telefono_1->tam.x)-12,86+((boton_telefono_1->tam.y+12)*2));
        boton_telefono_borrar->pos=VECTOR((camera.ancho_p/2)-(boton_telefono_1->tam.x/2)-(boton_telefono_1->tam.x)-12,86+((boton_telefono_1->tam.y+12)*3));

        boton_telefono_2->pos=VECTOR((camera.ancho_p/2)-(boton_telefono_1->tam.x/2),86);
        boton_telefono_5->pos=VECTOR((camera.ancho_p/2)-(boton_telefono_1->tam.x/2),86+boton_telefono_1->tam.y+12);
        boton_telefono_8->pos=VECTOR((camera.ancho_p/2)-(boton_telefono_1->tam.x/2),86+((boton_telefono_1->tam.y+12)*2));
        boton_telefono_0->pos=VECTOR((camera.ancho_p/2)-(boton_telefono_1->tam.x/2),86+((boton_telefono_1->tam.y+12)*3));

        boton_telefono_3->pos     =VECTOR((camera.ancho_p/2)+(boton_telefono_1->tam.x/2)+12,86);
        boton_telefono_6->pos     =VECTOR((camera.ancho_p/2)+(boton_telefono_1->tam.x/2)+12,86+boton_telefono_1->tam.y+12);
        boton_telefono_9->pos     =VECTOR((camera.ancho_p/2)+(boton_telefono_1->tam.x/2)+12,86+((boton_telefono_1->tam.y+12)*2));
        boton_telefono_llamar->pos=VECTOR((camera.ancho_p/2)+(boton_telefono_1->tam.x/2)+12,86+((boton_telefono_1->tam.y+12)*3));
        if(boton_telefono_1->dejo_de_ser_presionado())input_telefono->letras+="1";
        if(boton_telefono_2->dejo_de_ser_presionado())input_telefono->letras+="2";
        if(boton_telefono_3->dejo_de_ser_presionado())input_telefono->letras+="3";
        if(boton_telefono_4->dejo_de_ser_presionado())input_telefono->letras+="4";
        if(boton_telefono_5->dejo_de_ser_presionado())input_telefono->letras+="5";
        if(boton_telefono_6->dejo_de_ser_presionado())input_telefono->letras+="6";
        if(boton_telefono_7->dejo_de_ser_presionado())input_telefono->letras+="7";
        if(boton_telefono_8->dejo_de_ser_presionado())input_telefono->letras+="8";
        if(boton_telefono_9->dejo_de_ser_presionado())input_telefono->letras+="9";
        if(boton_telefono_0->dejo_de_ser_presionado())input_telefono->letras+="0";
        if(boton_telefono_borrar->dejo_de_ser_presionado()&&!input_telefono->letras.empty())input_telefono->letras.pop_back();

        if(boton_telefono_llamar->dejo_de_ser_presionado()&&!input_telefono->letras.empty()){
            string str=get_str("conver_telefono_"+input_telefono->letras);
            if(str=="conver_telefono_"+input_telefono->letras){
                str=get_str("telefono_no_disponible");
            }
            input_telefono->letras.clear();
            console_dialogo.dialogar(str);
            boton_dialogo_personaje->icon=ico_telefono;
            boton_dialogo_personaje->cambia_dia_noche=true;
            boton_dialogo_personaje->icon_rel=0.75;



            mostrar_botones_de_dialogo=false;
        }


        boton_music_name->tam.x=24+al_get_text_width(font[boton_music_name->t_font],boton_music_name->letras.c_str());
        boton_music_name->pos.x=(camera.ancho_p/2)-(boton_music_name->tam.x/2);
        boton_music_name->pos.y=(camera.alto_p/2)-(boton_music_name->tam.y/2);
        boton_music_name_r->pos.x=(camera.ancho_p/2)+(boton_music_name->tam.x/2)+8;
        boton_music_name_r->pos.y=(camera.alto_p/2)-(boton_music_name_r->tam.y/2);
        boton_music_name_l->pos.x=(camera.ancho_p/2)-(boton_music_name_l->tam.x)-(boton_music_name->tam.x/2)-8;
        boton_music_name_l->pos.y=(camera.alto_p/2)-(boton_music_name_l->tam.y/2);
        if(boton_music_name->dejo_de_ser_presionado()){
            music_to_force=id_musica_a_elegir!=-1?music_names[id_musica_a_elegir]:"";
        }
        if(boton_music_name_l->dejo_de_ser_presionado()){
            id_musica_a_elegir--;
            if(id_musica_a_elegir<-1){
                id_musica_a_elegir=music_names_sin_punto.size()-1;
            }
            if(id_musica_a_elegir!=-1){
                boton_music_name->letras=music_names_sin_punto[id_musica_a_elegir];
            }else boton_music_name->letras="...";
        }
        if(boton_music_name_r->dejo_de_ser_presionado()){
            id_musica_a_elegir++;
            if(id_musica_a_elegir>=(int)music_names_sin_punto.size()){
                id_musica_a_elegir=-1;
            }
            if(id_musica_a_elegir!=-1){
                boton_music_name->letras=music_names_sin_punto[id_musica_a_elegir];
            }else boton_music_name->letras="...";
        }



        for(int i=0;i<8;i++){
            botones_amigo[i]->pos.x=(camera.ancho_p/2)-(botones_amigo[i]->tam.x/2);
            if(botones_amigo[i]->dejo_de_ser_presionado()){
                wiew="chat";
                chat_input_a_quien->letras=amigos[i];
            }
        }


        boton_avanzar_skin   ->pos=VECTOR((camera.ancho_p/2)+(boton_skin->tam.x/2)+8     ,                             (camera.alto_p/2)-(boton_avanzar_skin->tam.y/2));
        boton_retroceder_skin->pos=VECTOR(((camera.ancho_p/2)-(boton_skin->tam.x/2))-boton_retroceder_skin->tam.x-8   ,(camera.alto_p/2)-(boton_retroceder_skin->tam.y/2));

        if(boton_skin->dejo_de_ser_presionado()){
            wiew="config";
            pio.mensaje_create("set_skin");
            pio.mensaje_add_int(skin_a_elegir);
            pio.mensaje_enviar();
        }
        if(boton_avanzar_skin->is_just_pressed())
            skin_a_elegir++;
        if(boton_retroceder_skin->is_just_pressed())
            skin_a_elegir--;
        if(skin_a_elegir<0)skin_a_elegir=mis_skines.size()-1;
        if(skin_a_elegir>=(int)mis_skines.size())skin_a_elegir=0;
        boton_skin->pos=VECTOR((camera.ancho_p/2)-(boton_skin->tam.x/2),(camera.alto_p/2)-(boton_skin->tam.y/2));
        boton_skin->icon=prev_skines[mis_skines[skin_a_elegir]];


        boton_detail_espada  ->pos=VECTOR(62,4+(98*0));
        boton_detail_arco    ->pos=VECTOR(62,4+(98*1));
        boton_detail_casco   ->pos=VECTOR(62,4+(98*2));
        boton_detail_armadura->pos=VECTOR(62,4+(98*3));
        boton_detail_escudo  ->pos=VECTOR(62,4+(98*4));

        boton_detail_montura ->pos=VECTOR(160,4+(98*0));

        boton_detail_casco   ->icon= detail.casco   >=0?items_sprites[detail.casco]:ico_close;
        boton_detail_armadura->icon= detail.armadura>=0?items_sprites[detail.armadura]:ico_close;
        boton_detail_arco    ->icon= detail.arco    >=0?items_sprites[detail.arco]:ico_close;
        boton_detail_espada  ->icon= detail.espada  >=0?items_sprites[detail.espada]:ico_close;
        boton_detail_escudo  ->icon= detail.escudo  >=0?items_sprites[detail.escudo]:ico_close;
        boton_detail_montura ->icon= detail.montura >=0?items_sprites[detail.montura]:ico_close;

        int*item_a_desequipar=nullptr;
        if(boton_detail_arco->dejo_de_ser_presionado()){
            item_a_desequipar=&detail.arco;
            boton_item_detail_unequip->visible=false;
        }
        if(boton_detail_espada->dejo_de_ser_presionado()){
            item_a_desequipar=&detail.espada;
            boton_item_detail_unequip->visible=false;
        }
        if(boton_detail_escudo->dejo_de_ser_presionado()){
            item_a_desequipar=&detail.escudo;
            boton_item_detail_unequip->visible=true;
        }
        if(boton_detail_casco->dejo_de_ser_presionado()){
            item_a_desequipar=&detail.casco;
            boton_item_detail_unequip->visible=true;
        }
        if(boton_detail_armadura->dejo_de_ser_presionado()){
            item_a_desequipar=&detail.armadura;
            boton_item_detail_unequip->visible=true;
        }
        if(boton_detail_montura->dejo_de_ser_presionado()){
            item_a_desequipar=&detail.montura;
            boton_item_detail_unequip->visible=true;
        }



        if(item_a_desequipar!=nullptr&&*item_a_desequipar>=0){
            console_item.pos=VECTOR((camera.ancho_p/2)-(console_item.tam.x/2),228);
            console_item.tam=VECTOR(600,250);
            wiew="detail_item";
            boton_item_detail->icon=items_sprites[*item_a_desequipar];
            boton_item_detail_name->letras=get_item_name(*item_a_desequipar);
            boton_item_detail_name->tam.x=al_get_text_width(font[boton_item_detail_name->t_font],boton_item_detail_name->letras.c_str())+8;
            console_item.clear();
            console_item.log(get_item_decription(*item_a_desequipar),COLOR(255,255,255));
            g_var_item_unequip=*item_a_desequipar;
        }
        if(boton_item_detail_unequip->dejo_de_ser_presionado()){
            pio.mensaje_create("desequipar_item");
            pio.mensaje_add_int(g_var_item_unequip);
            pio.mensaje_enviar();
        }

        boton_item_detail_name->pos=VECTOR((camera.ancho_p/2)-(boton_item_detail_name->tam.x/2),112);
        boton_item_detail_unequip->pos=VECTOR((camera.ancho_p/2)-(boton_item_detail_unequip->tam.x/2),170);





        music_credit_1->pos.x=(camera.ancho_p/2)-(music_credit_1->tam.x/2);
        music_credit_2->pos.x=(camera.ancho_p/2)-(music_credit_2->tam.x/2);
        music_credit_3->pos.x=(camera.ancho_p/2)-(music_credit_3->tam.x/2);
        music_credit_4->pos.x=(camera.ancho_p/2)-(music_credit_4->tam.x/2);
        giovani_credit->pos.x=(camera.ancho_p/2)-(giovani_credit->tam.x/2);
        kevin_credit->pos.x=(camera.ancho_p/2)-(kevin_credit->tam.x/2);
        giovani_instagram->pos.x=(camera.ancho_p/2)-giovani_instagram->tam.x-6;
        giovani_twiter->pos.x=(camera.ancho_p/2)+6;

//        kevin_linkedin->pos.x=(camera.ancho_p/2)-kevin_linkedin->tam.x-6;
        kevin_twiter->pos.x=(camera.ancho_p/2)-(kevin_twiter->tam.x/2);



        credits_section_code-> pos.x=(camera.ancho_p/2)-(credits_section_code->tam.x/2);
        credits_section_art->  pos.x=(camera.ancho_p/2)-(credits_section_art->tam.x/2);
        credits_section_music->pos.x=(camera.ancho_p/2)-(credits_section_music->tam.x/2);

        boton_chat_player->pos=VECTOR((camera.ancho_p/2)-(boton_chat_player->tam.x/2)  ,(camera.alto_p/2));
        boton_team_player->pos=VECTOR((camera.ancho_p/2)-(boton_chat_player->tam.x/2)  ,(camera.alto_p/2)+58);
        boton_friend_player->pos=VECTOR((camera.ancho_p/2)-(boton_chat_player->tam.x/2),(camera.alto_p/2)+(58*2));
        if(boton_friend_player->dejo_de_ser_presionado()){
            pio.mensaje_create("add_friend");
            pio.mensaje_add_string(player_elegido);
            pio.mensaje_enviar();
        }
        if(boton_team_player->dejo_de_ser_presionado()){
            wiew="main";
            pio.mensaje_create("invite_team");
            pio.mensaje_add_string(player_elegido);
            pio.mensaje_enviar();
        }
        if(boton_chat_player->dejo_de_ser_presionado()){
            wiew="chat";
            chat_input_a_quien->letras=player_elegido;
        }
        if(boton_montura->dejo_de_ser_presionado()){
            pio.mensaje_create("usar_montura");
            pio.mensaje_enviar();
        }





        if(boton_config_idioma->dejo_de_ser_presionado()||configurar_idioma){
            if(!configurar_idioma){
                index_idioma++;
                if(index_idioma>=(int)idiomas.size())
                    index_idioma=0;
                cargar_idiomas();
            }
            boton_config_idioma->letras=idiomas[index_idioma];

            save_file(app_data_path+"lang.txt",itostr(index_idioma) );
            configurar_idioma=false;


            boton_config_skin->letras  =get_str("boton_config_skin");
            boton_config_cerrar->letras=get_str("boton_config_cerrar");
            boton_chat_player->letras  =get_str("boton_chat_player");
            boton_team_player->letras  =get_str("boton_team_player");
            boton_friend_player->letras=get_str("boton_friend_player");
            cantidad_a_dropear->nombre =get_str("cantidad_a_dropear");
            chat_input->nombre         =get_str("chat_input");
            chat_input_a_quien->nombre =get_str("chat_input_a_quien");
            boton_aceptar_team->letras=get_str("boton_aceptar_team");
            boton_rechazar_team->letras=get_str("boton_rechazar_team");
            boton_dejar_team->letras=get_str("boton_dejar_team");
            boton_ver_misiones->letras=get_str("boton_ver_misiones");
            boton_cambia_server->letras=get_str("boton_cambia_server")+" "+itostr(numero_server);
            boton_item_detail_unequip->letras=get_str("boton_item_detail_unequip");
        }
        if(boton_cambia_server->dejo_de_ser_presionado()){
            pio.desconectar();
            save_file(app_data_path+"server.txt","");
            reconectar(name_mapa);
            boton_cambia_server->letras=get_str("boton_cambia_server")+" "+itostr(numero_server);
            continue;
        }

        if(boton_ver_misiones->dejo_de_ser_presionado()){
            pio.mensaje_create("ver_misiones");
            pio.mensaje_enviar();
        }
        boton_dejar_team->visible=my_team!=name&&!my_team.empty();
        if(boton_dejar_team->visible){
            vector<string>letras=split_space(boton_dejar_team->letras);
            boton_dejar_team->letras="";
            for(string&str:letras){
                if(str=="[player]"){
                    str=my_team;
                }
                boton_dejar_team->letras+=str+" ";
            }
            boton_dejar_team->letras=trim(boton_dejar_team->letras);
        }

        if(boton_dejar_team->dejo_de_ser_presionado()){
            pio.mensaje_create("leave_team");
            pio.mensaje_enviar();
        }

        boton_config_ver_armadura->letras=get_str("mostrar armadura")+" "+get_str(mostrar_armadura?"si":"no");


        boton_habilidad1->icon=mis_habilidades[0]!=-1?items_sprites[mis_habilidades[0]]:nullptr;
        boton_habilidad2->icon=mis_habilidades[1]!=-1?items_sprites[mis_habilidades[1]]:nullptr;
        boton_habilidad3->icon=mis_habilidades[2]!=-1?items_sprites[mis_habilidades[2]]:nullptr;
        boton_habilidad4->icon=mis_habilidades[3]!=-1?items_sprites[mis_habilidades[3]]:nullptr;

        boton_habilidad1->visible=mis_habilidades[0]!=-1;
        boton_habilidad2->visible=mis_habilidades[1]!=-1;
        boton_habilidad3->visible=mis_habilidades[2]!=-1;
        boton_habilidad4->visible=mis_habilidades[3]!=-1;
        bool habilidad_1=false;
        bool habilidad_2=false;
        bool habilidad_3=false;
        bool habilidad_4=false;
        if(gamepad&&wiew=="main"){

            if(gamepad_buttons.abajo.dejo_de_ser_presionado()){
                habilidad_1=true;
            }
            if(gamepad_buttons.izquierda.dejo_de_ser_presionado()){
                habilidad_2=true;
            }
            if(gamepad_buttons.derecha.dejo_de_ser_presionado()){
                habilidad_3=true;
            }
            if(gamepad_buttons.arriba.dejo_de_ser_presionado()){
                habilidad_4=true;

            }
        }



        if(boton_habilidad1->is_just_pressed()||habilidad_1){
            usar_habilidad(0,boton_habilidad1);
        }
        if(boton_habilidad2->is_just_pressed()||habilidad_2){
            usar_habilidad(1,boton_habilidad2);
        }
        if(boton_habilidad3->is_just_pressed()||habilidad_3){
            usar_habilidad(2,boton_habilidad3);
        }
        if(boton_habilidad4->is_just_pressed()||habilidad_4){
            usar_habilidad(3,boton_habilidad4);
        }


        boton_config_apuntar_auto->letras=get_str("boton_config_apuntar_auto")+": "+get_str(config.ataque_automatico?"si":"no");
        boton_config_apuntar_joy->letras=get_str("boton_config_apuntar_joy")+": "+get_str(config.apuntar_con_joy?"si":"no");
        boton_config_camara->letras=get_str("boton_config_camara")+": "+get_str(config.movimiento_suave_de_la_camara?"si":"no");



        des_r->pos.x=(camera.ancho_p/2)+6  ;
        inp_r->pos.x=(camera.ancho_p/2)-306;
        des_g->pos.x=(camera.ancho_p/2)+6  ;
        inp_g->pos.x=(camera.ancho_p/2)-306;
        des_b->pos.x=(camera.ancho_p/2)+6  ;
        inp_b->pos.x=(camera.ancho_p/2)-306;



        if(boton_editar_color->dejo_de_ser_presionado()){
            wiew="edit_color";
            unsigned char r,g,b;
            al_unmap_rgb(al_get_pixel(bmp_colores,color_pos.x,color_pos.y),&r,&g,&b);
            des_r->value=r;
            des_g->value=g;
            des_b->value=b;
            inp_r->letras="";
            inp_g->letras="";
            inp_b->letras="";
            a_des_r=r;
            a_des_g=g;
            a_des_b=b;
            a_inp_r="";
            a_inp_g="";
            a_inp_b="";
        }
        if(a_des_r!=des_r->value){
            a_des_r=des_r->value;
            inp_r->letras=itostr(des_r->value);
            a_inp_r=itostr(des_r->value);
        }else if(a_inp_r!=inp_r->letras){
            a_inp_r=inp_r->letras;
            if(!inp_r->letras.empty()){
                if(strtoi(inp_r->letras)>255){
                    inp_r->letras="255";
                }
                des_r->value=strtoi(inp_r->letras);
                a_des_r=strtoi(inp_r->letras);
            }else{
                des_r->value=0;
                a_des_r=0;
            }
        }
        if(a_des_g!=des_g->value){
            a_des_g=des_g->value;
            inp_g->letras=itostr(des_g->value);
            a_inp_g=itostr(des_g->value);
        }else if(a_inp_g!=inp_g->letras){
            a_inp_g=inp_g->letras;
            if(!inp_g->letras.empty()){
                if(strtoi(inp_g->letras)>255){
                    inp_g->letras="255";
                }
                des_g->value=strtoi(inp_g->letras);
                a_des_g=strtoi(inp_g->letras);
            }else{
                des_g->value=0;
                a_des_g=0;
            }
        }
        if(a_des_b!=des_b->value){
            a_des_b=des_b->value;
            inp_b->letras=itostr(des_b->value);
            a_inp_b=itostr(des_b->value);
        }else if(a_inp_b!=inp_b->letras){
            a_inp_b=inp_b->letras;
            if(!inp_b->letras.empty()){
                if(strtoi(inp_b->letras)>255){
                    inp_b->letras="255";
                }
                des_b->value=strtoi(inp_b->letras);
                a_des_b=strtoi(inp_b->letras);
            }else{
                des_b->value=0;
                a_des_b=0;
            }
        }









        boton_nombre_team->letras=invite_team+" "+get_str("boton_nombre_team");
        boton_nombre_team->tam.x=20+al_get_text_width(font[boton_nombre_team->t_font],boton_nombre_team->letras.c_str());

        boton_nombre_team->pos.x=(camera.ancho_p/2)-(boton_nombre_team->tam.x/2);
        boton_aceptar_team->pos.x=(camera.ancho_p/2)-(boton_aceptar_team->tam.x/2);
        boton_rechazar_team->pos.x=(camera.ancho_p/2)-(boton_rechazar_team->tam.x/2);
        if(boton_config_ver_armadura->dejo_de_ser_presionado()){
            pio.mensaje_create("mostrar_armadura");
            mostrar_armadura=!mostrar_armadura;
            pio.mensaje_add_bool(mostrar_armadura);
            pio.mensaje_enviar();
        }
        if(boton_config_detalle->dejo_de_ser_presionado()){
            pio.mensaje_create("detail");
            pio.mensaje_enviar();
        }



        if(boton_aceptar_team->dejo_de_ser_presionado()){
            pio.mensaje_create("accept_team");
            pio.mensaje_add_string(invite_team);
            pio.mensaje_enviar();
            invite_team="";
            wiew="main";
        }
        if(boton_rechazar_team->dejo_de_ser_presionado()){
            invite_team="";
            wiew="main";
        }
        boton_team->visible=!invite_team.empty();


        boton_item->pos=VECTOR((camera.ancho_p/2)-(boton_item->tam.x/2),4);
        boton_item_detail->pos=VECTOR((camera.ancho_p/2)-(boton_item_detail->tam.x/2),4);
        boton_buyitem->pos=VECTOR((camera.ancho_p/2)-(boton_buyitem->tam.x/2),4);





        if(wiew=="detail"){
            console_item.pos=VECTOR((camera.ancho_p/2)+4,4);
            console_item.tam=VECTOR((camera.ancho_p/2)-8,(camera.alto_p)-8);
            console_item.clear();
            console_item.log(get_str("nivel")+": ",COLOR(100,100,200));
            console_item.log(itostr(players[name].level)+"\n");
            console_item.log(get_str("xp total")+": ",COLOR(100,100,200));
            console_item.log(ultostr(players[name].xp)+"\n");
            console_item.log(get_str("xp para subir de nivel")+": ",COLOR(100,100,200));
            console_item.log(detail.xp_siguiente_nivel+"\n");
            console_item.log(get_str("vida maxima")+": ",COLOR(100,100,200));
            console_item.log(itostr(players[name].vida_max)+"\n");
            console_item.log(get_str("mana maximo")+": ",COLOR(100,100,200));
            console_item.log(itostr(mi_mana_max)+"\n");
        }else{
            console_item.pos=VECTOR((camera.ancho_p/2)-(console_item.tam.x/2),228);
            console_item.tam=VECTOR(600,250);
        }
        boton_buyitem_name->pos=VECTOR((camera.ancho_p/2)-(boton_buyitem_name->tam.x/2),112);
        boton_precio->pos      =VECTOR((camera.ancho_p/2)-(boton_precio->tam.x/2),112+58);


        if(boton_curar->is_just_pressed()&&al_get_timer_count(pt)>tiempo_ultima_curacion+1000){
            for(int i=0;i<(int)mi_inventario.size();i++){
                if(mi_inventario[i].id==51){
                    tiempo_ultima_curacion=al_get_timer_count(pt);
                    pio.mensaje_create("use_item");
                    pio.mensaje_add_int(i);
                    pio.mensaje_enviar();
                    break;
                }
            }
        }
        if(!modo_venta&&(boton_item->dejo_de_ser_presionado()||boton_item_name->dejo_de_ser_presionado())&&!esperando_inventario){
            esperando_inventario=true;
            pio.mensaje_create("use_item");
            pio.mensaje_add_int(item_selecionado);
            pio.mensaje_enviar();
        }



        boton_avanzar_pagina->  pos=VECTOR((5 *(tbi+8))+(camera.ancho_p/2)-(((tbi+8)*5)/2),(2*(tbi+8))+(camera.alto_p /2)-(((tbi+8)*5)/2));
        boton_retroceder_pagina->pos=VECTOR((-1*(tbi+8))+(camera.ancho_p/2)-(((tbi+8)*5)/2),(2*(tbi+8))+(camera.alto_p /2)-(((tbi+8)*5)/2));




        boton_tomar_item->pos=VECTOR(camera.ancho_p-((tba*3)+20) ,4);
        boton_habilidad1->pos=VECTOR(camera.ancho_p-( tba+4 )    ,tba+12);
        boton_habilidad2->pos=VECTOR(camera.ancho_p-((tba*2)+12) ,tba+12);
        boton_habilidad3->pos=VECTOR(camera.ancho_p-( tba+4 )    ,4);
        boton_habilidad4->pos=VECTOR(camera.ancho_p-((tba*2)+12) ,4);
        boton_habilidad1->tam=VECTOR(tba,tba);
        boton_habilidad2->tam=VECTOR(tba,tba);
        boton_habilidad3->tam=VECTOR(tba,tba);
        boton_habilidad4->tam=VECTOR(tba,tba);
        boton_tomar_item->tam=VECTOR(tba,tba);





        boton_tomar_item->visible=false;
        item_cerca=false;
        for(int i=0;i<(int)items_piso.size();i++){
            if(items_piso[i].se_puede_recoger&&items_piso[i].id_item!=66&&
               (items_piso[i].pos-players[name].pos).get_magnitude()<128&&
               (bool_ray_cast(players[name].pos,items_piso[i].pos,true,4)||mapa.tp_issolid(items_piso[i].pos,true))
                ){
                boton_tomar_item->visible=true;
                item_cerca=true;
                if(wiew=="main")item_piso_selecionado=&items_piso[i];
                break;
            }
        }
        if(!item_cerca){
            for(int i=0;i<(int)npcs.size();i++){
                if((npcs[i].pos-players[name].pos).get_magnitude()<128&&bool_ray_cast(players[name].pos,npcs[i].pos,true,4)){
                    if(npcs[i].tienda_npc.empty()&&npcs[i].misiones.empty())continue;
                    boton_tomar_item->visible=true;

                    if(wiew=="main")npc_seleccionado=&npcs[i];
                    if(boton_tomar_item->dejo_de_ser_presionado()||(gamepad&&wiew=="main"&&gamepad_buttons.a.dejo_de_ser_presionado())){
                        tienda=npcs[i].tienda_npc;
                        npc_selecionado=i;
                        switch(npcs[i].id){
                            case 1:boton_dialogo_personaje->icon=personaje_esquimal;break;
                            case 4:boton_dialogo_personaje->icon=personaje_marroquinero;break;
                            case 6:boton_dialogo_personaje->icon=personaje_alquimista;break;
                            case 7:boton_dialogo_personaje->icon=personaje_maestro;break;
                            case 8:boton_dialogo_personaje->icon=personaje_herrero;break;
                            case 9:boton_dialogo_personaje->icon=personaje_guia;break;
                            case 11:boton_dialogo_personaje->icon=personaje_jose;break;
                            case 81:boton_dialogo_personaje->icon=personaje_granjero;break;
                            case 92:boton_dialogo_personaje->icon=personaje_herrero_piedras;break;
                            case 97:boton_dialogo_personaje->icon=personaje_explorador;break;
                            case 90:boton_dialogo_personaje->icon=personaje_arqueologo;break;
                            case 88:boton_dialogo_personaje->icon=personaje_pescador;break;
                            case 89:boton_dialogo_personaje->icon=personaje_criador;break;
                            case 95:boton_dialogo_personaje->icon=personaje_joven;break;

                            case 107:boton_dialogo_personaje->icon=personaje_egipcio_1;break;
                            case 108:boton_dialogo_personaje->icon=personaje_egipcio_2;break;
                            case 109:boton_dialogo_personaje->icon=personaje_egipcio_3;break;
                            case 110:boton_dialogo_personaje->icon=personaje_egipcio_4;break;
                            case 111:boton_dialogo_personaje->icon=personaje_egipcio_5;break;
                            case 112:boton_dialogo_personaje->icon=personaje_egipcio_6;break;


                            default:boton_dialogo_personaje->icon=nullptr;break;
                        }
                        boton_dialogo_personaje->cambia_dia_noche=false;
                        boton_dialogo_personaje->icon_rel=0.99;
                        boton_dialogo_personaje->color_tinte=COLOR(255,255,255);


                        if(npcs[i].misiones.empty()){
                            mostrar_botones_de_dialogo=true;
                            console_dialogo.dialogar(get_str("npc_store"));

                        }
                        else if(npcs[i].misiones[0]=="herreropiedras"){
                            modo_herrero_de_piedras=true;
                            mostrar_botones_de_dialogo=true;
                            console_dialogo.dialogar(get_str("herreropiedras"));
                        }else {


                            bool todas_las_misiones_hechas=true;
                            string mision_por_hacer;
                            for(string&mis:npcs[i].misiones){
                                bool esta_ya_esta_hecha=false;
                                for(string&s:misiones_activas){
                                    if(s=="_"+mis){
                                        esta_ya_esta_hecha=true;
                                    }
                                }
                                if(!esta_ya_esta_hecha){
                                    todas_las_misiones_hechas=false;
                                    mision_por_hacer=mis;
                                    break;
                                }
                            }
                            bool activa=false;
                            if(!todas_las_misiones_hechas){
                                for(string&s:misiones_activas){
                                    if(s==mision_por_hacer){
                                        activa=true;
                                        break;
                                    }
                                }
                            }









                            if(todas_las_misiones_hechas){
                                console_dialogo.dialogar(get_str(npcs[i].misiones[npcs[i].misiones.size()-1]+"_end"));
                                mostrar_botones_de_dialogo=false;
                            }else if(!esperando_respuesta_npc){
                                if(activa){
                                    esperando_respuesta_npc=true;
                                    pio.mensaje_create("comprobar_mision");
                                    pio.mensaje_add_string(mision_por_hacer);
                                    pio.mensaje_enviar();
                                }else{
                                    pio.mensaje_create("activar_mision");
                                    pio.mensaje_add_string(mision_por_hacer);
                                    pio.mensaje_enviar();
                                    console_dialogo.dialogar(get_str(mision_por_hacer));
                                    mostrar_botones_de_dialogo=false;
                                }
                            }
                        }
                    }
                    break;
                }
            }
        }

        boton_tomar_item->icon=item_cerca?ico_tomar_item:ico_inventario;

        Player*player_mas_cercano=nullptr;
        if(!en_tutorial){
            for(auto&p:players){
                if(p.second.is_mob||p.second.is_subdit)continue;
                if(p.second.nombre==players[name].nombre)continue;
                if(player_mas_cercano==nullptr){
                    player_mas_cercano=&p.second;
                    continue;
                }
                if((p.second.pos-players[name].pos).get_magnitude()<
                   (player_mas_cercano->pos-players[name].pos).get_magnitude()
                        ){
                    player_mas_cercano=&p.second;
                }
            }
        }


        if(!boton_tomar_item->visible)
        for(ADORNO&a:adornos){





            for(pair<int,string>p:datos_adornos_que_dan_items){
                if(a.id==p.first){
                    float d=(a.pos-players[name].pos).get_magnitude();
                    if(d<128){
                        bool mision_activa=false;
                        for(string&str:misiones_activas){
                            if(str==p.second){
                                mision_activa=true;
                                break;
                            }
                        }
                        if(mision_activa){
                            boton_tomar_item->visible=true;
                            boton_tomar_item->icon=ico_pregunta;
                            if(wiew=="main")adorno_seleccionado=&a;
                            if(boton_tomar_item->dejo_de_ser_presionado()||(gamepad&&wiew=="main"&&gamepad_buttons.a.dejo_de_ser_presionado())){
                                pio.mensaje_create("pedir_item");
                                pio.mensaje_add_string(p.second);
                                pio.mensaje_enviar();
                            }
                            break;
                        }
                    }
                }
            }







            if(a.id==24){
                float d=(a.pos-players[name].pos).get_magnitude();
                if(d<128&&(bool_ray_cast(players[name].pos,a.pos,true,4)||mapa.tp_issolid(a.pos,true))){
                    boton_tomar_item->visible=true;
                    boton_tomar_item->icon=ico_pregunta;
                    if(wiew=="main")adorno_seleccionado=&a;
                    if(boton_tomar_item->dejo_de_ser_presionado()||(gamepad&&wiew=="main"&&gamepad_buttons.a.dejo_de_ser_presionado())){
                        console_dialogo.dialogar(get_str("letrero_"+name_mapa+"_"+itostr(a.pos.x)+"_"+itostr(a.pos.y)));
                        mostrar_botones_de_dialogo=false;
                        boton_dialogo_personaje->icon=ico_pregunta;
                        boton_dialogo_personaje->cambia_dia_noche=true;
                        boton_dialogo_personaje->icon_rel=0.75;
                    }
                    break;
                }
            }
            if(a.id==16){
                float d=(a.pos-players[name].pos).get_magnitude();
                if(d<128){
                    boton_tomar_item->visible=true;
                    boton_tomar_item->icon=ico_telefono;
                    if(wiew=="main")adorno_seleccionado=&a;
                    if(boton_tomar_item->dejo_de_ser_presionado()||(gamepad&&wiew=="main"&&gamepad_buttons.a.dejo_de_ser_presionado())){
                        wiew="telefono";
                    }
                    break;
                }
            }
            if(a.id==15){
                float d=(a.pos-players[name].pos).get_magnitude();
                if(d<128){
                    boton_tomar_item->visible=true;
                    boton_tomar_item->icon=ico_musica;
                    if(wiew=="main")adorno_seleccionado=&a;
                    if(boton_tomar_item->dejo_de_ser_presionado()||(gamepad&&wiew=="main"&&gamepad_buttons.a.dejo_de_ser_presionado())){
                        wiew="rockola";
                    }
                    break;
                }
            }
            if(a.id==14){
                float d=(a.pos-players[name].pos).get_magnitude();
                if(d<128){
                    if(lienzo_mas_cercano==nullptr||d<(lienzo_mas_cercano->pos-players[name].pos).get_magnitude()){
                        lienzo_mas_cercano=&a;
                    }
                }
            }
        }

        wall_seleccionada=VECTOR(-9999,-9999);
        if(!boton_tomar_item->visible){
            VECTOR tp=mapa.get_tile_pos(players[name].pos);
            for(int x=tp.x-2;x<=tp.x+2;x++){
                for(int y=tp.y-2;y<=tp.y+2;y++){
                    if(!boton_tomar_item->visible){
                        if(mapa.get_wall(x,y)==13&&(players[name].pos-VECTOR(x*64,y*64)).get_magnitude()<128){
                            wall_seleccionada=VECTOR(x,y);
                            boton_tomar_item->visible=true;
                            boton_tomar_item->icon=ico_pregunta;
                            if(boton_tomar_item->dejo_de_ser_presionado()){
                                console_dialogo.dialogar(get_str("cofre_vacio"+itostr(random(1,2))));
                                boton_dialogo_personaje->icon=ico_pregunta;
                                boton_dialogo_personaje->cambia_dia_noche=true;
                                boton_dialogo_personaje->icon_rel=0.75;
                                mostrar_botones_de_dialogo=false;
                            }
                        }
                    }
                }
            }
        }
        if(!boton_tomar_item->visible&&lienzo_mas_cercano!=nullptr&&(lienzo_mas_cercano->pos-players[name].pos).get_magnitude()<128){
            boton_tomar_item->visible=true;
            boton_tomar_item->icon=ico_pincel;
            if(wiew=="main")adorno_seleccionado=lienzo_mas_cercano;
            if(boton_tomar_item->dejo_de_ser_presionado()||(gamepad&&wiew=="main"&&gamepad_buttons.a.dejo_de_ser_presionado())){
                posible_lienzo_a_pintar=bmp_lienzos[(int)lienzo_mas_cercano->pos.x][(int)lienzo_mas_cercano->pos.y];
                pio.mensaje_create("use_lienzo");
                pio.mensaje_add_int(lienzo_mas_cercano->pos.x);
                pio.mensaje_add_int(lienzo_mas_cercano->pos.y);
                pio.mensaje_enviar();
            }
        }
        if(!boton_tomar_item->visible&&player_mas_cercano!=nullptr&&(player_mas_cercano->pos-players[name].pos).get_magnitude()<256&&bool_ray_cast(players[name].pos,player_mas_cercano->pos,true,4)){
            boton_tomar_item->visible=true;
            boton_tomar_item->icon=ico_pregunta;
            if(boton_tomar_item->dejo_de_ser_presionado()||(gamepad&&wiew=="main"&&gamepad_buttons.a.dejo_de_ser_presionado())){
                wiew="player";
                player_elegido=player_mas_cercano->nombre;
            }
        }


        if((boton_tomar_item->dejo_de_ser_presionado()||(gamepad&&wiew=="main"&&gamepad_buttons.a.dejo_de_ser_presionado())) &&item_cerca){
            tomar_item=true;
        }
        if(boton_config_cerrar->dejo_de_ser_presionado()){
            save_file(app_data_path+"data.dat","");
            salir();
        }
        bool guardar=false;
        if(boton_config_apuntar_auto->dejo_de_ser_presionado()){
            guardar=true;
            config.ataque_automatico=!config.ataque_automatico;
        }
        if(boton_config_apuntar_joy->dejo_de_ser_presionado()){
            guardar=true;
            config.apuntar_con_joy=!config.apuntar_con_joy;
        }
        if(boton_config_camara->dejo_de_ser_presionado()){
            guardar=true;
            config.movimiento_suave_de_la_camara=!config.movimiento_suave_de_la_camara;
        }
        if(guardar){
            string strconfig;
            strconfig.push_back(config.apuntar_con_joy?'1':'0');
            strconfig.push_back(config.ataque_automatico?'1':'0');
            strconfig.push_back(config.movimiento_suave_de_la_camara?'1':'0');
            save_file(app_data_path+"config.txt",strconfig);
        }






        if(boton_avanzar_pagina->dejo_de_ser_presionado()){
            pagina_inventario++;
        }
        if(boton_retroceder_pagina->dejo_de_ser_presionado()){
            if(pagina_inventario>0){
                pagina_inventario--;
            }
        }

        while(pagina_inventario*25>(int)mi_inventario.size()-1){
            pagina_inventario--;
        }
        if(mi_inventario.empty())pagina_inventario=0;

        boton_retroceder_pagina->visible=(pagina_inventario!=0);
        boton_avanzar_pagina->visible=!((pagina_inventario+1)*25>(int)mi_inventario.size()-1);


        int cont=pagina_inventario*25;

        for(int j=0;j<5;j++){
            for(int i=0;i<5;i++){
                botones_inventario[i][j]->pos=VECTOR((i*(tbi+8))+(camera.ancho_p/2)-(((tbi+8)*5)/2),
                                                     (j*(tbi+8))+(camera.alto_p /2)-(((tbi+8)*5)/2));
                botones_inventario[i][j]->icon=nullptr;
                botones_inventario[i][j]->letras="";
                botones_inventario[i][j]->visible=cont<max_items;
                if(cont<(int)mi_inventario.size()){
                    botones_inventario[i][j]->icon=items_sprites[mi_inventario[cont].id];
                    if(mi_inventario[cont].cantidad>1)
                        botones_inventario[i][j]->letras=itostr(mi_inventario[cont].cantidad);
                }
                if(botones_inventario[i][j]->dejo_de_ser_presionado()&&botones_inventario[i][j]->icon!=nullptr){
                    item_selecionado=cont;
                    if(mi_inventario[item_selecionado].cantidad>1 )
                        boton_item->letras=itostr(mi_inventario[item_selecionado].cantidad);
                    else boton_item->letras="";
                    boton_item->icon=items_sprites[mi_inventario[item_selecionado].id];
                    #ifdef debug
                    if(in_debug)
                        boton_item_name->letras=get_item_name(mi_inventario[item_selecionado].id)+" "+itostr(mi_inventario[item_selecionado].id)+" "+itostr(mi_inventario[item_selecionado].modificador);
                    else
                    #endif // debug
                    boton_item_name->letras=get_item_name(mi_inventario[item_selecionado].id);



                    boton_item_name->tam.x= al_get_text_width(font[boton_item_name->t_font],boton_item_name->letras.c_str())+32;
                    boton_item_name->pos=   VECTOR((camera.ancho_p/2)-(boton_item_name->tam.x/2) ,112);
                    wiew="item";
                    console_item.clear();
                    console_item.log(get_item_decription(mi_inventario[item_selecionado].id),COLOR(255,255,255));
                }
                cont++;
            }
        }
        cont=0;
        for(int j=0;j<5;j++){
            for(int i=0;i<5;i++){
                botones_tienda[i][j]->pos=VECTOR((i*(tbi+8))+(camera.ancho_p/2)-(((tbi+8)*5)/2),
                                                 (j*(tbi+8))+(camera.alto_p /2)-(((tbi+8)*5)/2));
                botones_tienda[i][j]->icon=nullptr;
                botones_tienda[i][j]->letras="";
                if(cont<(int)tienda.size()){
                    botones_tienda[i][j]->icon=items_sprites[tienda[cont].item.id];
                    if(tienda[cont].item.cantidad>1)
                        botones_tienda[i][j]->letras=itostr(tienda[cont].item.cantidad);
                }
                if(botones_tienda[i][j]->dejo_de_ser_presionado()&&botones_tienda[i][j]->icon!=nullptr){
                    item_selecionado=cont;
                    if(tienda[item_selecionado].item.cantidad>1 )
                        boton_buyitem->letras=itostr(tienda[item_selecionado].item.cantidad);
                    else boton_buyitem->letras="";
                    boton_buyitem->icon=items_sprites[tienda[item_selecionado].item.id];
                    boton_precio->letras= get_str("comprar")+" x "+itostr(tienda[item_selecionado].precio)+" "+get_str("monedas");
                    boton_precio->tam.x=al_get_text_width(font[boton_precio->t_font],boton_precio->letras.c_str())+8;
                    boton_precio->pos=VECTOR((camera.ancho_p/2)-(boton_precio->tam.x/2),112+58);
                    wiew="buyitem";
                    console_item.clear();
                    console_item.log(get_item_decription(tienda[item_selecionado].item.id),COLOR(255,255,255));
                    boton_buyitem_name->letras=get_item_name(tienda[item_selecionado].item.id);
                    boton_buyitem_name->tam.x=al_get_text_width(font[boton_buyitem_name->t_font],boton_buyitem_name->letras.c_str())+8;
                    boton_buyitem_name->pos=VECTOR((camera.ancho_p/2)-(boton_buyitem_name->tam.x/2),112);
                }
                cont++;
            }
        }



        boton_drop_item->letras=get_str(modo_venta?"vender":"tirar");
        int cant=0;
        if(!mi_inventario.empty()){
            if(cantidad_a_dropear->letras.empty()){
                cant=mi_inventario[item_selecionado].cantidad;
            }else{
                cant=strtoi(cantidad_a_dropear->letras);
                if(cant>mi_inventario[item_selecionado].cantidad)cant=mi_inventario[item_selecionado].cantidad;
            }
            if(modo_venta){
                boton_drop_item->letras+=" x "+itostr(cant*prices[mi_inventario[item_selecionado].id])+" "+get_str("monedas");
            }
        }
        boton_drop_item->tam.x=al_get_text_width(font[boton_drop_item->t_font],boton_drop_item->letras.c_str())+24;
        boton_drop_item->pos=   VECTOR((camera.ancho_p/2)-((boton_drop_item->tam.x/2   )-(cantidad_a_dropear->tam.x/2))+4   ,170);
        cantidad_a_dropear->pos=VECTOR((camera.ancho_p/2)-((cantidad_a_dropear->tam.x/2)+(boton_drop_item->tam.x/2   ))-4   ,170);
        if(boton_drop_item->dejo_de_ser_presionado()&&!esperando_inventario){
            esperando_inventario=true;
            pio.mensaje_create(modo_venta?"sell_item":"drop_item");
            pio.mensaje_add_int(item_selecionado);
            pio.mensaje_add_int(cant);
            pio.mensaje_enviar();
            cantidad_a_dropear->letras="";
            cantidad_a_dropear->activo=false;
        }

        if(!modo_venta&&(boton_buyitem_name->dejo_de_ser_presionado()||boton_buyitem->dejo_de_ser_presionado()||boton_precio->dejo_de_ser_presionado())){
            pio.mensaje_create("buy_item");
            pio.mensaje_add_int(npc_selecionado);
            pio.mensaje_add_int(item_selecionado);
            pio.mensaje_enviar();
            wiew="tienda";
        }


        //color de iconos dia noche
        unsigned char color_icons=(((float)(luz_natural_dia.r-luz_natural.r)/(float)(luz_natural_dia.r-luz_natural_noche.r))*100)+50;
        color_lineas=al_map_rgb(color_icons,color_icons,color_icons);
        //color_lineas_seleccionado=al_map_rgb((150-color_icons)+50,(150-color_icons)+50,(150-color_icons)+50);
        color_lineas_seleccionado=al_map_rgb(color_icons+100,color_icons+100,color_icons+100);
        color_tinte_botones_cambian_dia_noche=COLOR(color_icons,color_icons,color_icons);
        //color de iconos dia noche




        boton_tab->icon=players[name].mele?ico_distance:ico_mele;
        if(boton_cambiar_mapa->dejo_de_ser_presionado()){
            mapa.minimapa_a_color=!mapa.minimapa_a_color;
            mapa.cargar_minimapa();
        }


        if(boton_actualizar_friends->dejo_de_ser_presionado()){
            friend_page=0;
            amigos.clear();
            amigos_online.clear();
            pio.mensaje_create("get_friends");
            pio.mensaje_enviar();
            friend_page=0;
        }
        if(boton_amigos_chat->dejo_de_ser_presionado())wiew="friends";
        if(boton_cerrar_team->dejo_de_ser_presionado())wiew="main";
        if(boton_cerrar_detail->dejo_de_ser_presionado())wiew="main";

        if(boton_cerrar_detail_item->dejo_de_ser_presionado())wiew="detail";
        if(boton_cerrar_chat->dejo_de_ser_presionado())wiew="main";
        if(boton_cerrar_friends->dejo_de_ser_presionado())wiew="chat";
        if(boton_cerrar_player->dejo_de_ser_presionado())wiew="main";
        if(boton_cerrar_mapa->dejo_de_ser_presionado())wiew="main";
        if(boton_cerrar_skin->dejo_de_ser_presionado())wiew="config";
        if(boton_cerrar_inventario->dejo_de_ser_presionado())wiew="main";
        if(boton_cerrar_tienda->dejo_de_ser_presionado())wiew="main";
        if(boton_cerrar_config->dejo_de_ser_presionado())wiew="main";
        if(boton_abrir_chat->dejo_de_ser_presionado())wiew="chat";
        if(boton_mapa->dejo_de_ser_presionado()){
            wiew="mapa";
            mapa.cargar_minimapa();
            #ifdef PC
            al_set_mouse_z(0);
            #endif
        }

        if(boton_team->dejo_de_ser_presionado())wiew="team";
        if(boton_config->dejo_de_ser_presionado())wiew="config";
        if(boton_config_skin->dejo_de_ser_presionado())wiew="config_skin";
        if(boton_cierra_lienzo->dejo_de_ser_presionado()){
            string colors;
            for(int x=0;x<8;x++){
                for(int y=0;y<8;y++){
                    float r,g,b;
                    al_unmap_rgb_f(al_get_pixel(posible_lienzo_a_pintar,x,y),&r,&g,&b);
                    char str[8];
                    memset(str,0,8);
                    al_color_rgb_to_html(r,g,b,str);
                    colors+=&str[1];
                }
            }

            pio.mensaje_create("deja_lienzo");
            pio.mensaje_add_int(lienzo_mas_cercano->pos.x);
            pio.mensaje_add_int(lienzo_mas_cercano->pos.y);
            pio.mensaje_add_string(colors);
            pio.mensaje_enviar();
            wiew="main";
        }
        if(wiew=="inventario"){
            boton_habilidad1->activo=false;
            boton_habilidad2->activo=false;
            boton_habilidad3->activo=false;
            boton_habilidad4->activo=false;
            esperando_pos_para_habilidad=false;
            boton_habilidad_que_espera_pos=nullptr;
        }



        if(boton_abrir_inventario->dejo_de_ser_presionado()){
            modo_venta=false;
            esperando_inventario=true;
            pio.mensaje_create("inventario");
            pio.mensaje_enviar();
        }

        if(boton_cerrar_item->dejo_de_ser_presionado()&&!esperando_inventario)wiew="inventario";
        if(boton_cerrar_buyitem->dejo_de_ser_presionado())wiew="tienda";

        if(boton_send->is_just_pressed()||chat_input->is_enter_presed()){
            if(!chat_input->letras.empty()){
                if(chat_input_a_quien->letras==name){
                    chat_input->activo=false;
                    console.log("jajaja que gracioso, un mensaje para ti mismo\n",COLOR(50,200,50));
                }else{
                    chat_input->activo=false;
                    bool enviar_mensaje=true;
                    if(!chat_input->letras.empty()){
                        if(chat_input->letras[0]=='/'){
                            /*buscando parametros de comando*/
                            vector<string>params;
                            string buf;
                            for(char&c:chat_input->letras){
                                if(c==' '){
                                    params.push_back(buf);
                                    buf.clear();
                                }else{
                                    buf.push_back(c);
                                }
                            }
                            params.push_back(buf);
                            params.resize(10);
                            /*buscando parametros de comando*/

#ifndef PC
                            if(params[0]=="/joy1") {
                                if (joy->tipo == tipo_joy_dinamico) {
                                    joy->tipo = tipo_joy_statico;
                                    joy->r1=90;
                                } else {
                                    joy->tipo = tipo_joy_dinamico;
                                    joy->r1=60;
                                }
                                console.log("ok\n");
                            }
                            if(params[0]=="/joy2") {
                                if (joy2->tipo == tipo_joy_dinamico) {
                                    joy2->tipo = tipo_joy_statico;
                                    joy2->r1=90;
                                } else {
                                    joy2->tipo = tipo_joy_dinamico;
                                    joy2->r1=60;
                                }
                                console.log("ok\n");
                            }



                            if(params[0]=="/add") {
                                enviar_mensaje=false;
                                enviar_mensaje = false;
                                ver_anuncio();
                                console.log("ok\n");
                            }

#endif
                            if(params[0]=="/version"){
                                console.log(version);
                                console.log("\n");
                                enviar_mensaje=false;
                            }
                            if(params[0]=="/control"){
                                enviar_mensaje=false;
                                controles_sencillos=!controles_sencillos;
                                console.log("ok\n");
                            }

                            if(params[0]=="/delete"){
                                if (DIR* dir = opendir(app_data_path.c_str())){
                                    while (dirent* ent = readdir(dir) ){
                                        string name=ent->d_name;
                                        remove((app_data_path+"/"+name).c_str());
                                    }
                                    closedir (dir);
                                }
                                comprobar_app_data();
                                console.log("ok\n");
                            }
                            if(params[0]=="/sfps"){
                                ver_fps=!ver_fps;
                            }
                            if(params[0]=="/fps"){
                                fps_mod=(fps_mod==1?2:1);
                                save_file(app_data_path+"fps.txt",itostr(fps_mod));
                                salir();
                            }

                            if(params[0]=="/clear"){
                                enviar_mensaje=false;
                                console.clear();
                                #ifdef PC
                                system("cls");
                                #endif // PC
                            }
                            if(params[0]=="/lowmode"){
                                enviar_mensaje=false;
                                low_mode=!low_mode;
                                console.log("ok\n");
                            }
#ifdef debug
                            if(params[0]=="/img"){
                                string image_data="[";
                                for(int i=0;i<player_sprites.size();i++){
                                    al_set_new_display_flags(ALLEGRO_MEMORY_BITMAP);
                                    IMG bmp=al_clone_bitmap(player_sprites[i][0]);
                                    al_set_new_display_flags(ALLEGRO_CONVERT_BITMAP);

                                    string str="[";
                                    for(int x=0;x<32;x++){
                                        str+="[";
                                        for(int y=0;y<32;y++){
                                            float r,g,b,a;
                                            char html[8];
                                            al_unmap_rgba_f(al_get_pixel(bmp,x,y),&r,&g,&b,&a);
                                            al_color_rgb_to_html(r,g,b,html);
                                            string color=&html[1];
                                            if(!a)color="ff00ff";
                                            str+="\""+color+"\",";
                                        }
                                        str.pop_back();
                                        str+="],";
                                    }
                                    str.pop_back();

                                    str+="],";

                                    image_data+=str;
                                    cout<<i<<"/"<<player_sprites.size()<<endl;

                                    al_destroy_bitmap(bmp);

                                }
                                image_data.pop_back();
                                image_data+="]";
                                save_file("image_data.json",image_data);





                                console.log("imagenes guardadas\n");
                            }
                            if(params[0]=="/wind"){
                                enviar_mensaje=false;
                                mapa.direccion_de_viento=!mapa.direccion_de_viento;
                                console.log("ok\n");
                            }
                            if(params[0]=="/clearmap"){
                                for(int i=0;i<mapa.tx;i++){
                                    for(int j=0;j<mapa.ty;j++){
                                        mapa.niebla[i][j]=0;
                                    }
                                }
                                console.log("ok\n");
                            }


                            if(params[0]=="/map"){
                                enviar_mensaje=false;
                                reconectar(params[1]);
                                console.log("ok\n");
                                chat_input->letras="";
                                continue;
                            }
                            if(params[0]=="/view"){
                                enviar_mensaje=false;
                                bool valida=false;
                                for(int i=0;i<(int)interfaces.size();i++){
                                    if(interfaces[i]->my_wiew==params[1]){
                                        valida=true;
                                        break;
                                    }
                                }
                                if(valida){
                                    wiew=params[1];
                                }
                            }
                            if(params[0]=="/debug"){
                                enviar_mensaje=false;
                                in_debug=!in_debug;
                                console.log("ok\n");
                            }
#endif // debug

                        }
                    }
                    if(enviar_mensaje){
                        pio.mensaje_create("message");
                        pio.mensaje_add_string(chat_input_a_quien->letras);
                        pio.mensaje_add_string(chat_input->letras);
                        pio.mensaje_enviar();
                    }

                    chat_input->letras.clear();
                }
            }
        }
#ifndef PC
        if(usuario_vio_anuncio()){
            notificacion.notificar("ganaste un iphone");
        }
#endif // PC



        VECTOR dir=joy->get_vel();
        if(gamepad&&wiew=="main"&&dir.get_magnitude()==0){
            dir=VECTOR(get_gamepad_axis(gamepad_buttons.joy_stick_izquierdo_x),get_gamepad_axis(gamepad_buttons.joy_stick_izquierdo_y));
            dir.normalize();
        }
        if(controles_sencillos){
            dir=VECTOR();
        }




        VECTOR dir_c=dir;
        VECTOR vel_joy_2=joy2->get_vel();
        if(gamepad&&gamepad_buttons.gatillo_derecho.pressed()){
            vel_joy_2=VECTOR(get_gamepad_axis(gamepad_buttons.joy_stick_derecho_x),get_gamepad_axis(gamepad_buttons.joy_stick_derecho_y));
            vel_joy_2.normalize();
        }

        if(vel_joy_2.get_magnitude()!=0){
            posible_angulo_joy_2=vel_joy_2.get_angle();
        }
        if(en_tutorial&&((players[name].mele&&players[name].skin_espada==-1)||(!players[name].mele&&players[name].skin_arco==-1))){
            vel_joy_2=VECTOR();
        }

        if(wiew=="item")console_item.my_wiew="item";
        if(wiew=="buyitem")console_item.my_wiew="buyitem";
        if(wiew=="detail_item")console_item.my_wiew="detail_item";
        if(wiew=="detail")console_item.my_wiew="detail";




        /**//**//**//**//**//**//**//**//**//**//**//**/
        /**//**//**//**//**//**//**//**//**//**//**//**/
        /**//**//**//**//**//**//**//**//**//**//**//**/
        bool permitiravanzar=true;
        int vel=players[name].vel;
        if(esperando_bajar_del_caballo||(players[name].skin==28&&players[name].ataque))vel=0;
        if(esperando_bajar_del_caballo){
            if(players[name].skin_montura==-1||al_get_time()>tiempo_de_espera_para_bajar_el_caballo+5)esperando_bajar_del_caballo=false;
        }







        if(players[name].vida>0){
            for(int k=0;k<vel;k++){

                if(controles_sencillos&&!ruta_del_jugador.empty()){
                    if((players[name].pos-ruta_del_jugador[0]).get_magnitude()<=2){
                        ruta_del_jugador.erase(ruta_del_jugador.begin());
                    }
                    if(!ruta_del_jugador.empty()){
                        dir=ruta_del_jugador[0]-players[name].pos;
                        dir.normalize();
                    }else dir=VECTOR();
                }

                bool dentro_de_teletransportador=false;
                for(PUNTO_DE_TELETRANPRTACION&p:puntos){
                    if((int)p.pos.x==(int)mapa.get_tile_pos(players[name].pos).x&&(int)p.pos.y==(int)mapa.get_tile_pos(players[name].pos).y){
                        dentro_de_teletransportador=true;
                        if(!permitir_usar_teletransportador)break;
                        id_server=itostr(numero_server);
                        mapa.cargado=false;
                        permitiravanzar=false;
                        primer_mensaje_recivido=false;
                        a_name_mapa=name_mapa;
                        name_mapa=p.mapa;
                        pio.set_value("um",name_mapa);
                        boss_encontrado=false;

                        primer_mensaje_recivido=false;
                        pio.desconectar();
                        players.clear();
                        puntos.clear();
                        menu_conectar();
                        players[name].nombre=name;
                        en_tutorial=false;
                        mostrar_barras_de_vida=true;
                        objetivo_ataque="";
                        ruta_del_jugador.clear();
                        lienzo_mas_cercano=nullptr;
                        adorno_seleccionado=nullptr;

                        break;
                    }
                }
                if(!dentro_de_teletransportador){
                    permitir_usar_teletransportador=true;
                }

                VECTOR pos_t=VECTOR((players[name].pos.x+32)/64,(players[name].pos.y+32)/64);
                for(int i=pos_t.x-2;i<=pos_t.x+4;i++){
                    for(int j=pos_t.y-2;j<=pos_t.y+4;j++){
                        bool flag=false;
                        if(i>=0&&j>=0&&i<mapa.tx&&j<mapa.ty){
                            if(mapa.solid(i,j,players[name].puede_caminar_sobre_el_agua()))
                                flag=true;
                            else if(mapa.get_tile(i,j)==11||mapa.get_tile(i,j)==12)
                                flag=true;
                        }else
                            flag=true;
                        if(flag){


                            Colision col=mapa.get_colision(i,j);
                            int xs=i*64;
                            int ys=j*64;
                            if(((int)((players[name].pos.x+dir.x)+(colisiones[players[name].skin].x/2))>xs-col.izquierda)&&
                               ( (int)((players[name].pos.x+dir.x)-(colisiones[players[name].skin].x/2))<xs+col.derecha-2)&&
                               ( (int)((players[name].pos.y      )+(colisiones[players[name].skin].y/2))>ys-col.arriba)&&
                               ( (int)((players[name].pos.y      ))<ys+col.abajo)   ){
                                players[name].pos.x-=dir.x;dir.x=0;
                            }
                            if(((int)((players[name].pos.x      )+(colisiones[players[name].skin].x/2))>xs-col.izquierda)&&
                               ( (int)((players[name].pos.x      )-(colisiones[players[name].skin].x/2))<xs+col.derecha-2)&&
                               ( (int)((players[name].pos.y+dir.y)+(colisiones[players[name].skin].y/2))>ys-col.arriba)&&
                               ( (int)((players[name].pos.y+dir.y))<ys+col.abajo)    ){
                                players[name].pos.y-=dir.y;dir.y=0;
                            }




                        }
                    }
                }
                dir.normalize();
                players[name].pos.x+=dir.x/fps_mod;
                players[name].pos.y+=dir.y/fps_mod;
            }
        }
        if(!permitiravanzar){
            continue;
        }
        /**//**//**//**//**//**//**//**//**//**//**//**/
        /**//**//**//**//**//**//**//**//**//**//**//**/
        /**//**//**//**//**//**//**//**//**//**//**//**/
        /**//**//**//**//**//**//**//**//**//**//**//**/




#ifdef debug
        if(al_key_down(&teclado,ALLEGRO_KEY_SPACE)){
            VECTOR vel;
            if(al_key_down(&teclado,ALLEGRO_KEY_RIGHT))vel.x++;
            if(al_key_down(&teclado,ALLEGRO_KEY_LEFT) )vel.x--;
            if(al_key_down(&teclado,ALLEGRO_KEY_UP)   )vel.y--;
            if(al_key_down(&teclado,ALLEGRO_KEY_DOWN) )vel.y++;
            vel.normalize();
            vel.multiply(8);
            camera.pos+=vel;

        }else
#endif // debug
        if(config.movimiento_suave_de_la_camara){
            if(players[name].vida>0){
                VECTOR pab=players[name].pos;
                pab+=dir_c.multiply(64);
                float dist=(camera.pos-pab).get_magnitude();
                float vel=dist/8;
                VECTOR dir2=(pab-camera.pos).normalize();
                dir2.multiply(vel);
                camera.pos+=dir2;
            }
        }else{
            camera.pos=players[name].pos;
        }



        bool atacar=false;
        if(config.ataque_automatico){
            if(vel_joy_2.get_magnitude()!=0&&(!players[name].ataque||(!players[name].mele&&es_laser(players[name].skin_arco)))){
                atacar=true;
            }
        }else{

            if(!esperando_pos_para_habilidad&&vel_joy_2.get_magnitude()!=0)a_mouse=true;
            else if(a_mouse&&!players[name].ataque){
                atacar=true;
            }
        }



        if(
           wiew=="main"&&!objetivo.empty()&&controles_sencillos&&
        #ifndef PC
        toque_libre
        #else
        al_mouse_button_down(&mouse, 1)&&mouse_libre
        #endif
        )a_atacar=true;else if(a_atacar){a_atacar=false;
            if(objetivo_ataque==objetivo)
                objetivo_ataque="";
            else
                objetivo_ataque=objetivo;
        }



        if(
           wiew=="main"&&objetivo.empty()&&controles_sencillos&&!esperando_pos_para_habilidad&&
        #ifndef PC
        toque_libre
        #else
        al_mouse_button_down(&mouse, 1)&&mouse_libre
        #endif
        )a_calcular_ruta=true;else if(a_calcular_ruta){a_calcular_ruta=false;
            calcular_ruta(mouse_pos);
            if(players[name].mele)objetivo_ataque="";
        }




        if(
#ifndef PC
toque_libre
#else
al_mouse_button_down(&mouse, 1)&&mouse_libre
#endif
&&esperando_pos_para_habilidad){
            a_button_teleport=true;
            atacar=false;
            joy2->ignorar_siguiente_entrada=5;
        }else if(a_button_teleport){
            a_button_teleport=false;
            for(int i=0;i<4;i++){
                if(mis_habilidades[i]==habilidad_que_espera_pos){
                    switch(i){
                        case 0: boton_habilidad1->activo=false; break;
                        case 1: boton_habilidad2->activo=false; break;
                        case 2: boton_habilidad3->activo=false; break;
                        case 3: boton_habilidad4->activo=false; break;
                    }
                    if(mi_mana>=mana_de_habilidad(mis_habilidades[i])){
                        if(wiew=="main"){
                            VECTOR t_pos=mapa.get_tile_pos(mouse_pos);
                            if(mapa.solid(t_pos.x,t_pos.y,false))break;
                            pio.mensaje_create("use_hability");
                            pio.mensaje_add_int(i);
                            pio.mensaje_add_int(mouse_pos.x);
                            pio.mensaje_add_int(mouse_pos.y);
                            pio.mensaje_enviar();
                        }else if(wiew=="mapa"){
                            float relacion=(camera.alto_p-50)/al_get_bitmap_height(mapa.minimapa);


                            VECTOR v = mouse_pos;
                            v-=camera.pos;
                            VECTOR ce=mapa.minimap_pos;
                            ce.x-=mapa.tx/2;
                            ce.y-=mapa.ty/2;
                            v+=VECTOR(((mapa.tx/2)+ce.x)*relacion*minimap_scale,((mapa.ty/2)+ce.y)*relacion*minimap_scale);
                            v.divide(relacion*minimap_scale);


                            v.multiply(64);
                            VECTOR t_pos=mapa.get_tile_pos(v);
                            if(mapa.solid(t_pos.x,t_pos.y,false)||mapa.get_niebla(t_pos.x,t_pos.y))break;
                            pio.mensaje_create("use_hability");
                            pio.mensaje_add_int(i);
                            pio.mensaje_add_int(v.x);
                            pio.mensaje_add_int(v.y);
                            pio.mensaje_enviar();
                        }
                    }
                    esperando_pos_para_habilidad=false;
                    boton_habilidad_que_espera_pos=nullptr;
                    break;
                }
            }
        }



        if(controles_sencillos){
            atacar=!objetivo_ataque.empty();
        }
        for(char&c:players[name].efectos){
            if(c==efecto_electricidad){
                atacar=false;
                break;
            }
        }
        if(controles_sencillos&&((!objetivo_ataque.empty()&&players.find(objetivo_ataque)==players.end())||players[objetivo_ataque].vida<=0)){
            objetivo_ataque="";
            atacar=false;
        }

        if(controles_sencillos&&atacar){
            if(!players[name].mele){
                if(!players[name].ataque&&(players[name].pos-players[objetivo_ataque].pos_pintar).get_magnitude()<=1024){
                    if(bool_ray_cast(players[name].pos,players[objetivo_ataque].pos_pintar,true,2)){
                        if(es_laser(players[name].skin_arco)||en_tutorial||tiene_y_quitar_item(50)){
                            VECTOR pos_player=players[name].pos_pintar;
                            players[name].atacar((players[name].pos-players[objetivo_ataque].pos_pintar).get_angle());
                            players[name].a_quien_retrocede_la_proxima_flecha=objetivo_ataque;
                            notificar_ataque=true;
                            players[name].pos_destino_flecha=players[objetivo_ataque].pos_pintar;
                            players[name].acerto=true;
                            a_quien=objetivo_ataque;
                            players[name].angulo_ataque=(players[a_quien].pos_pintar-pos_player).get_angle();
                            tuto_golpeo_con_arco=true;
                        }
                    }
                }

            }else{
            /*jijijijijija soy un espadachin*/


                int distancia=74;
                if(es_martillo(players[name].skin_espada))distancia=64;
                else if(es_lanza(players[name].skin_espada))distancia=100;
                else if(es_magual(players[name].skin_espada))distancia=100;

                if((players[name].pos-players[objetivo_ataque].pos).get_magnitude()<distancia){
                    if((!players[objetivo_ataque].is_mob||players[objetivo_ataque].mele) ||(players[name].pos-players[objetivo_ataque].pos).get_magnitude()<distancia/2)
                        ruta_del_jugador.clear();
                    if(!players[name].ataque){
                        if(bool_ray_cast(players[name].pos,players[objetivo_ataque].pos,true,2)){
                            if(!es_martillo(players[name].skin_espada))
                                play_sound("golpea.ogg",players[name].pos_pintar);

                            VECTOR pos_player=players[name].pos;
                            players[name].atacar((players[name].pos-players[objetivo_ataque].pos).get_angle());
                            players[objetivo_ataque].anim_ser_golpeado=4;
                            players[objetivo_ataque].retroceso=VECTOR(1,0).rotate((players[objetivo_ataque].pos-players[name].pos).get_angle());
                            players[objetivo_ataque].vel_retroceso=false;
                            notificar_ataque=true;
                            a_quien=objetivo_ataque;
                            players[name].angulo_ataque=(players[a_quien].pos-pos_player).get_angle();
                            tuto_golpeo_con_espada=true;
                        }
                    }

                }else{
                    calcular_ruta(players[objetivo_ataque].pos);
                    if(!ruta_del_jugador.empty()){
                        ruta_del_jugador.pop_back();
                        ruta_del_jugador.push_back(players[objetivo_ataque].pos);
                    }
                }



            }



        }else if(atacar){
            a_mouse=false;
            if(!players[name].mele){
                VECTOR pos_player=players[name].pos_pintar;
                if(players[name].skin_montura!=-1)
                    pos_player+=players[name].get_altura_por_montura_para_flechas();
                if(es_laser(players[name].skin_arco)||en_tutorial||tiene_y_quitar_item(50)){


                    players[name].atacar(posible_angulo_joy_2);
                    notificar_ataque=true;
                    VECTOR pos_2(1,0);
                    pos_2.rotate(players[name].angulo_ataque);
                    pos_2.multiply(1024);
                    pos_2+=pos_player;
                    vector<string>golpes;
                    players[name].pos_destino_flecha=ray_cast_flechas(pos_player,pos_2,golpes);
                    if(!golpes.empty()){
                        players[name].acerto=true;
                        a_quien=golpes[0];
                        if(players.find(a_quien)!=players.end()){
                            players[name].a_quien_retrocede_la_proxima_flecha=a_quien;
                            players[name].pos_destino_flecha=players[a_quien].pos_pintar;
                            players[name].angulo_ataque=(players[a_quien].pos_pintar-pos_player).get_angle();
                            tuto_golpeo_con_arco=true;
                        }
                    }
                }
            }else{
                players[name].atacar(posible_angulo_joy_2);
                notificar_ataque=true;
                if(es_lanza(players[name].skin_espada)){
                    VECTOR pa = VECTOR(138, 0);
                    pa.rotate(players[name].angulo_ataque);
                    pa.x += players[name].pos_pintar.x;
                    pa.y += players[name].pos_pintar.y;
                    vector<string>mqp;
                    ray_cast_flechas(players[name].pos_pintar,pa,mqp);
                    if(!mqp.empty())
                        a_quien=mqp[0];
                    for(string&str:mqp){
                        players[str].anim_ser_golpeado=4;
                        players[str].retroceso=VECTOR(1,0).rotate((players[str].pos-players[name].pos).get_angle());
                        players[str].vel_retroceso=false;
                    }
                    if(a_quien.empty())
                        play_sound("espada.ogg",players[name].pos_pintar);
                    else{
                        play_sound("golpea.ogg",players[name].pos_pintar);
                        tuto_golpeo_con_espada=true;

                    }
                }
                else if(!es_martillo(players[name].skin_espada)){
                    for(auto&p:players){
                        if(p.first!=name){
                            if(p.second.vida>0&&!p.second.is_subdit&&(p.second.is_mob||(pvp&&!is_team(p.first)))){
                                if( RectBall(p.second.pos_pintar.x,p.second.pos_pintar.y,colisiones[p.second.skin].x,colisiones[p.second.skin].y,players[name].pos.x,players[name].pos.y,74)){
                                    float angulo_ataque=players[name].angulo_ataque;
                                    float angulo_otro=(p.second.pos_pintar-players[name].pos).get_angle();
                                    if(compare_angle(angulo_ataque,angulo_otro,50)){
                                        a_quien=p.first;
                                        break;
                                    }
                                }
                            }
                        }
                    }

                    if(a_quien.empty())
                        play_sound("espada.ogg",players[name].pos_pintar);
                    else{
                        play_sound("golpea.ogg",players[name].pos_pintar);
                        tuto_golpeo_con_espada=true;
                        players[a_quien].anim_ser_golpeado=4;
                        players[a_quien].retroceso=VECTOR(1,0).rotate((players[a_quien].pos-players[name].pos).get_angle());
                        players[a_quien].vel_retroceso=false;
                    }
                }
            }
        }
        if(boton_tab->is_just_pressed()){
            players[name].mele=!players[name].mele;
        }

        fun.execute();
        fun_ping.execute();
        fun_fps.execute();
        fun_act_lienzo.execute();

        camera.limpiar(-1,-1,-1);
        //camera.limpiar(0,0,0);
        //a�adir luz
        if(luz_natural!=luz_natural_dia&&!low_mode){
            for(int i=(camera.pos.x/64)-(camera.ancho_p/128)-5;i<(camera.pos.x/64)+(camera.ancho_p/128)+5;i++){
                for(int j=(camera.pos.y/64)-(camera.alto_p/128)-5;j<(camera.pos.y/64)+(camera.alto_p/128)+5;j++){
                    if(i>0&&j>0&&i<mapa.tx&&j<mapa.ty){
                        if(tile_brilla(mapa.get_tile(i,j))){
                            if(
                                    mapa.get_tile(i+1,j)!=mapa.get_tile(i,j)||
                                    mapa.get_tile(i-1,j)!=mapa.get_tile(i,j)||
                                    mapa.get_tile(i,j+1)!=mapa.get_tile(i,j)||
                                    mapa.get_tile(i,j-1)!=mapa.get_tile(i,j)||
                                    mapa.get_tile(i+1,j+1)!=mapa.get_tile(i,j)||
                                    mapa.get_tile(i-1,j-1)!=mapa.get_tile(i,j)||
                                    mapa.get_tile(i-1,j+1)!=mapa.get_tile(i,j)||
                                    mapa.get_tile(i+1,j-1)!=mapa.get_tile(i,j)
                                    ){
                                camera.add_luz(LUZ(VECTOR(i*64,j*64),get_tile_light_color(mapa.get_tile(i,j)),256));
                            }
                        }
                        if(mapa.get_wall(i,j)>=0){
                            if(wall_brilla(mapa.get_wall(i,j))){
                                camera.add_luz(LUZ(VECTOR(i*64,j*64),get_wall_light_color(mapa.get_wall(i,j)),256));
                            }
                        }
                    }
                }
            }
            if(!low_mode){
                bool en_tumba=name_mapa=="tumba";
                for(auto&p:players){
                    if(p.second.vida<=0)continue;
                    if((players[name].pos-p.second.pos).get_magnitude()>960)continue;
                    camera.add_luz(LUZ(p.second.pos_pintar,COLOR(200,200,200),en_tumba?192:256));
                    //camera.add_luz(LUZ(p.second.pos_pintar,COLOR(dr->value,dg->value,db->value),256));


                    for(FLECHA&f:p.second.flechas){
                        camera.add_luz(LUZ(f.pos1,COLOR(200,200,200),en_tumba?192:256));
                    }
                }
                for(NPC&npc:npcs){
                    camera.add_luz(LUZ(npc.pos,COLOR(200,200,200),256));
                }
            }

            while(camera.luz.size()>200){
                int dist=-1;
                int id=-1;
                for(int i=0;i<(int)camera.luz.size();i++){
                    int dist2=(camera.pos-camera.luz[i].pos).get_magnitude();
                    if(dist2>dist){
                        id=i;
                        dist=dist2;
                    }
                }
                if(id!=-1){
                    camera.luz.erase(camera.luz.begin()+id);
                }
            }
            if(name_mapa=="mapa1")
                for(INSECTO&i:insectos)camera.add_luz(LUZ(i.pos,COLOR(150,150,150),128));
            for(ZONA_EFECTO&z:zonas){
                if(z.efecto_id==efecto_fuego&&z.estado==estados_zonas.activo){
                    camera.add_luz(LUZ(z.pos,COLOR(200,200,200),512));
                }
            }
        }


        //a�adir luz

        mapa.pintar1();

        if(esperando_pos_para_habilidad){
            if(habilidad_que_espera_pos==id_hability_zona_de_fuego
               #ifndef PC
               &&toque_libre
#endif
                    ){
                camera.pintar_siguiente=COLOR(50,50,50);
                camera.alfa_pintar_siguiente=100;
                camera.pintar_esprite(bmp_zona,mouse_pos,0,false,false,false,4);
                camera.alfa_pintar_siguiente=255;
                camera.pintar_siguiente=COLOR(255,255,255);
            }
        }
        static int angulo_zonas=0;
        angulo_zonas+=5.0/fps_mod;
        for(ZONA_EFECTO&z:zonas){
            if(z.efecto_id==efecto_fuego)
                camera.pintar_siguiente=COLOR(241,64,0);
            camera.pintar_esprite(bmp_zona,z.pos,angulo_zonas,false,false,false,4);
            camera.pintar_siguiente=COLOR(255,255,255);
            if(!low_mode){
                if(z.estado==estados_zonas.activo){
                    for(int i=0;i<3;i++){
                        VECTOR v=VECTOR(1,0);
                        v.rotate(random(0,360));
                        v.multiply(random(0,z.r));
                        add_particula(z.pos+v,2,random(0,1),0,random(0,1));
                    }
                }
            }
        }
        for(ITEM_PISO&i:items_piso)
            i.pintar();


        for(COPO_DE_NIEVE&c:copos){
            if(c.tiempo_de_choque!=-1)
                camera.pintar_esprite(particulas_sprites[4][c.animacion],c.pos,0,0,0,1,4);
        }

        pintaparticulas1();
        vector<string>players_a_eliminar;
        for(auto&p:players){
            p.second.mover();
            /**//*ulti*//**/
            /**//*ulti*//**/



            if(!p.second.a_quienes_pego_la_ulti.empty()){
                vector<string> a_quienes;
                string buf_a_quienes;
                string t_ataque="fuego";
                for(char c:p.second.a_quienes_pego_la_ulti){
                    if(c=='>'||c=='<'){
                        if(c=='>')
                            t_ataque="flechas";
                        if(c=='<')
                            t_ataque="dardos";

                        a_quienes.push_back(buf_a_quienes);
                        buf_a_quienes="";
                    }else{
                        buf_a_quienes.push_back(c);
                    }
                }
                if(!buf_a_quienes.empty())
                    a_quienes.push_back(buf_a_quienes);
                for(string str:a_quienes){
                    if(players.find(str)!=players.end()){
                        if(t_ataque=="flechas")p.second.flechas.push_back(FLECHA(p.second.pos_pintar,players[str].pos_pintar,4,128,6,-1,8,true,1,0,true,1,0,str));
                        if(t_ataque=="dardos") p.second.flechas.push_back(FLECHA(p.second.pos_pintar,players[str].pos_pintar,3,128,9,-1,8,true,1,0,true,1,0,str));
                        if(t_ataque=="fuego")  p.second.flechas.push_back(FLECHA(p.second.pos_pintar,players[str].pos_pintar,2,128,1,0,32,true,1,0,true,1,0,str));
                    }
                }
                p.second.a_quienes_pego_la_ulti="";
            }




            /**//*ulti*//**/
            /**//*ulti*//**/




            if(p.first==name)continue;
            if(!en_tutorial&&(players[name].pos-p.second.pos).get_magnitude()>960)
                p.second.vida=-9999;
            if(al_get_timer_count(clockt)-p.second.tiempo_ultima_actualizacion>5||
               p.second.nombre.empty()||
               p.first.empty()){

                if(p.second.skin==15){
                    add_particula(p.second.pos,0,false,0,true);
                }
                players_a_eliminar.push_back(p.first);

            }
        }
        if(!en_tutorial){
            for(string&s:players_a_eliminar){
                if(s!=name){
                    if(is_boss(players[s].skin))boss_encontrado=false;
                    players.erase(s);
                }
            }
        }
        vector<entidad_a_pintar>entidades;
        vector<entidad_a_pintar>entidades_no_ordenadas;
        for(auto&p:players){
            if(p.second.vida<=0){
                if(p.second.is_mob&&p.second.vida!=INT_MIN&&p.second.vida!=-9999){
                    p.second.vida=INT_MIN;
                    play_sound("mob vencido.ogg",p.second.pos_pintar);
                    add_particula(p.second.pos_pintar,11,false,0,false);
                }
                continue;
            }
            if(!low_mode&&(p.second.pos-camera.pos).get_magnitude()<(hypot(camera.alto_p,camera.ancho_p)/2)+95)
                entidades.push_back(p.second.get_entity());
            else{
                entidades_no_ordenadas.push_back(p.second.get_entity());
            }
        }
        for(NPC&npc:npcs){
            if(!low_mode&&(npc.pos-camera.pos).get_magnitude()<(hypot(camera.alto_p,camera.ancho_p)/2)+95)
                entidades.push_back(npc.get_entity());
            /*else{
                entidades_no_ordenadas.push_back(npc.get_entity());
            }*/
        }
        for(int i=0;i<(int)adornos.size()&&!low_mode;i++){
            if(!low_mode&&(adornos[i].pos-camera.pos).get_magnitude()<(hypot(camera.alto_p,camera.ancho_p)/2)+(hypot(al_get_bitmap_width(adornos_sprites[adornos[i].id][0]),al_get_bitmap_height(adornos_sprites[adornos[i].id][0]))*2)  )
                entidades.push_back(adornos[i].get_entity());
            /*else
                entidades_no_ordenadas.push_back(adornos[i].get_entity());*/
        }
        if(name_mapa=="mapa2"){
            int i=0;
            while(i<(int)plantas.size()){

                VECTOR tp=mapa.get_tile_pos(plantas[i].pos+VECTOR(mapa.direccion_de_viento?32:-32,0));
                if(mapa.solid(tp.x,tp.y,false)){

                    PARTICULA p;
                    p.angulo=plantas[i].angulo;
                    p.animacion=1;
                    p.flip=false;
                    p.imagen=13;
                    p.pos=plantas[i].upos;
                    particulas2.push_back(p);


                    plantas.erase(plantas.begin()+i);
                }else if((camera.pos-plantas[i].pos).get_magnitude()>hypot(camera.ancho_p,camera.alto_p)+64){
                    plantas.erase(plantas.begin()+i);
                }else{
                    i++;
                }
            }
            if(cant_plantas>plantas.size()){
                create_planta();
            }
            for(int i=0;i<(int)plantas.size()&&!low_mode;i++){
                if(!low_mode&&(plantas[i].pos-camera.pos).get_magnitude()<(hypot(camera.alto_p,camera.ancho_p)/2)+95)
                    entidades.push_back(plantas[i].get_entity());
                else
                    entidades_no_ordenadas.push_back(plantas[i].get_entity());
            }
        }

        if(!low_mode)
            sort(entidades.begin(),entidades.end());


        if(!low_mode){
            unsigned char alfa=((float)(luz_natural.r-luz_natural_noche.r)/(float)(luz_natural_dia.r-luz_natural_noche.r))*255;
            for(int i=0;i<(int)entidades.size()&&alfa;i++){

                if(entidades[i].p!=nullptr)
                    add_img_piso(sombras[entidades[i].p->skin_montura==-1?entidades[i].p->skin:entidades[i].p->skin_montura],entidades[i].p->pos_pintar+VECTOR(0,(skin_vuela(entidades[i].p->skin)?16:0)+(colisiones[entidades[i].p->skin].y/2)),0,alfa,1);
                if(entidades[i].n!=nullptr)
                    add_img_piso(sombras[entidades[i].n->id],entidades[i].n->pos+         VECTOR(0,(skin_vuela(entidades[i].n->id  )?16:0)+(colisiones[entidades[i].n->id].y/2)),0,alfa,1);
                if(entidades[i].a!=nullptr&&
                   entidades[i].a->id!=0&&
                   entidades[i].a->id!=34&&
                   entidades[i].a->id!=35&&
                   entidades[i].a->id!=36&&
                   entidades[i].a->id!=37&&
                   entidades[i].a->id!=15&&

                   entidades[i].a->id!=41&&
                   entidades[i].a->id!=42&&
                   entidades[i].a->id!=43&&

                   entidades[i].a->id!=48&&
                   entidades[i].a->id!=49&&
                   entidades[i].a->id!=50&&
                   entidades[i].a->id!=51&&
                   entidades[i].a->id!=52&&
                   entidades[i].a->id!=53&&

                   entidades[i].a->id!=16
                   )
                    add_img_piso(sombras_adornos[entidades[i].a->id],entidades[i].a->pos+ VECTOR(get_center_of_img(adornos_sprites[entidades[i].a->id][0]),64),0,alfa,1);
                if(entidades[i].pl!=nullptr)
                    add_img_piso(sombra_planta,entidades[i].pl->pos+VECTOR(0,32),0,alfa/2,1);

            }
        }
        mapa.pintar2();
        if(objetivo.empty()&&controles_sencillos&&!esperando_pos_para_habilidad
        #ifndef PC
        &&toque_libre
        #endif
        ){
            VECTOR p=mapa.get_tile_pos(mouse_pos);
            bool s=mapa.solid(p.x,p.y,false);
            p.multiply(64);
            camera.pintar_esprite(marcadores[s],p,0,0,0,0,4);
        }

        if(!ruta_del_jugador.empty()&&(!players[name].mele||objetivo_ataque.empty())){
            camera.pintar_esprite(marcadores[3],ruta_del_jugador[ruta_del_jugador.size()-1],0,0,0,0,4);
        }

        if(objetivo.empty()&&esperando_pos_para_habilidad
           #ifndef PC
           &&toque_libre
            #endif
                ){
            if(habilidad_que_espera_pos==id_hability_teletransportacion){
                VECTOR pos=mapa.get_tile_pos(mouse_pos);
                bool s=mapa.solid(pos.x,pos.y,false)&&!mapa.get_niebla(pos.x,pos.y);
                pos.multiply(64);
                camera.pintar_esprite(marcadores[s?1:2],pos,0,0,0,0,4);
                if(wiew=="mapa"){
                    float relacion=(camera.alto_p-50)/al_get_bitmap_height(mapa.minimapa);
                    VECTOR v = mouse_pos;
                    v-=camera.pos;
                    VECTOR ce=mapa.minimap_pos;
                    ce.x-=mapa.tx/2;
                    ce.y-=mapa.ty/2;
                    v+=VECTOR(((mapa.tx/2)+ce.x)*relacion*minimap_scale,((mapa.ty/2)+ce.y)*relacion*minimap_scale);
                    v.divide(relacion*minimap_scale);



                    v.multiply(64);

                    pos=mapa.get_tile_pos(v);
                    int c=0;
                    if(!mapa.solid(pos.x,pos.y,false)&&!mapa.get_niebla(pos.x,pos.y)){
                        c=3;
                    }
                    puntos_minimapa.push_back(PUNTOS_MINIMAPA(v,c));
                }
            }
        }

        objetivo="";
        for(int i=0;i<(int)entidades.size();i++){
            entidades[i].pintar();
        }
        for(int i=0;i<(int)entidades_no_ordenadas.size();i++){
            entidades_no_ordenadas[i].pintar();
        }

        if(name_mapa=="mapa1"){
            int i=0;
            while(i<(int)insectos.size()){
                if((camera.pos-insectos[i].pos).get_magnitude()>hypot(camera.ancho_p,camera.alto_p)+64){
                    insectos.erase(insectos.begin()+i);
                }else{
                    insectos[i].pintar();
                    i++;
                }
            }
            if(cant_insectos>insectos.size()){
                create_insecto();
            }
        }
        if(name_mapa=="mapa4"){
            int i=0;
            while(i<(int)copos.size()){
                if(copos[i].tiempo_de_choque==0||copos[i].pos.y-camera.pos.y>(camera.alto_p/2)){
                    copos.erase(copos.begin()+i);
                }else{
                    copos[i].pintar();
                    i++;
                }
            }
            if(cant_copos>copos.size()){
                create_copo();
            }
        }




        pintaparticulas2();
        pintar_letras_flotantes();



        if(wiew=="player"){
            if(players.find(player_elegido)!=players.end()){

                int alto=(camera.alto_p/2)-128;
                inter_frect((camera.ancho_p/2)-120,alto-120,(camera.ancho_p/2)+120,alto+120,color_de_fondo);
                inter_rect       ((camera.ancho_p/2)-120,alto-120,(camera.ancho_p/2)+120,alto+120,color_lineas);

                alto=((camera.alto_p/2)*-1)+128;

                VECTOR apos=players[player_elegido].pos;
                VECTOR aposp=players[player_elegido].pos_pintar;
                players[player_elegido].pos=camera.pos+VECTOR(0,alto);
                players[player_elegido].pos_pintar=players[player_elegido].pos;
                camera.add_luz(LUZ(players[player_elegido].pos,COLOR(255,255,255),999));
                players[player_elegido].pintar(false);
                players[player_elegido].pos=apos;
                players[player_elegido].pos_pintar=aposp;
            }else wiew="main";
        }
        camera.luz.clear();

        if(wiew=="mapa"){
            float relacion=(camera.alto_p-50)/al_get_bitmap_height(mapa.minimapa);


            for(PUNTO_DE_TELETRANPRTACION&p:puntos){
                puntos_minimapa.push_back(PUNTOS_MINIMAPA(VECTOR(p.pos).multiply(64),!p.es_boss));
            }
            if(boss_pos!=VECTOR(-999,-999)){
                puntos_minimapa.push_back(PUNTOS_MINIMAPA(boss_pos,0));
            }

            for(VECTOR v:all_pos){
                puntos_minimapa.push_back(PUNTOS_MINIMAPA(v,4));
            }
            for(NPC&n:npcs){
                if(n.tienda_npc.empty()&&n.misiones.empty())continue;
                puntos_minimapa.push_back(PUNTOS_MINIMAPA(n.pos,2));
            }
            puntos_minimapa.push_back(PUNTOS_MINIMAPA(players[name].pos,4));
            for(string&s:misiones_activas){
                if(s.empty()||s[0]=='_')continue;
                VECTOR p(-999,-999);
                if(name_mapa=="mapa1"){
                         if(s=="misionpescador")  {p=VECTOR(2752,8512);}
                    else if(s=="misionAventurero"){p=VECTOR(4224,1792);}
                    else if(s=="misionCaballo")   {p=VECTOR(20032,6144);}
                    else if(s=="misionExplorador"){p=VECTOR(1152,3200);}
                    else if(s=="misionGranjero")  {p=VECTOR(7616,7872);}
                }else if(name_mapa=="mapa2"){
                         if(s=="misionTela")  {p=VECTOR(14848,4288);}
                    else if(s=="misionVeneno"){p=VECTOR(12416,4608);}
                    else if(s=="misionArq1")  {p=VECTOR(2048,5312);}
                    else if(s=="misionArq2")  {p=VECTOR(17792,2816);}
                }





                if(p.x!=-999){
                    puntos_minimapa.push_back(PUNTOS_MINIMAPA(p,3));
                }
            }





            if(esperando_pos_para_habilidad){
                minimap_scale=1;
                mapa.minimap_pos=VECTOR(mapa.tx/2,mapa.ty/2);
            }else{
                #ifdef PC
                if(mouse.z){
                    minimap_scale+=((float)mouse.z/10);
                    al_set_mouse_z(0);
                }
                #else
                vector<VECTOR>toques;
                for(auto & touche : ret_state.touches){
                    if(touche.id>=0){
                        toques.push_back(VECTOR( (((float)touche.x)-(al_get_display_width (display)/2))/camera.rel,(((float)touche.y)-(al_get_display_height(display)/2))/camera.rel)+camera.pos);
                    }
                }



                static bool doble_toque=false;
                static float distancia=0;
                static float distancia_inicial=0;
                static float escala_inicial=0;
                if(toques.size()==2){
                    if(doble_toque){
                        minimap_scale=(toques[0]-toques[1]).get_magnitude()/distancia_inicial;
                        minimap_scale*=escala_inicial;
                    }else{
                        distancia_inicial=(toques[0]-toques[1]).get_magnitude();
                        escala_inicial=minimap_scale;
                    }
                    doble_toque=true;
                }else doble_toque=false;



                #endif // PC

                if(minimap_scale>3)minimap_scale=3;
                if(minimap_scale<0.5)minimap_scale=0.5;

                static VECTOR a_mouse_pos;
                static bool _a_mouse=false;


                if(
                    #ifndef PC
                    toque_libre&&toques.size()==1
                    #else
                    al_mouse_button_down(&mouse, 1)&&mouse_libre
                    #endif
                   ){
                    if(_a_mouse){
                        VECTOR dif=mouse_pos-a_mouse_pos;
                        dif.divide(relacion*minimap_scale);
                        mapa.minimap_pos-=dif;
                    }
                    a_mouse_pos=mouse_pos;
                    _a_mouse=true;
                }else _a_mouse=false;

                if(mapa.minimap_pos.x<0)mapa.minimap_pos.x=0;
                if(mapa.minimap_pos.y<0)mapa.minimap_pos.y=0;
                if(mapa.minimap_pos.x>=mapa.tx)mapa.minimap_pos.x=mapa.tx-1;
                if(mapa.minimap_pos.y>=mapa.ty)mapa.minimap_pos.y=mapa.ty-1;


            }









            if(n_minimapa==nullptr)
                n_minimapa=al_create_bitmap(al_get_bitmap_width(mapa.minimapa)*relacion,al_get_bitmap_height(mapa.minimapa)*relacion);
            al_set_target_bitmap(n_minimapa);
            al_clear_to_color(al_map_rgba(0,0,0,0));
            al_draw_scaled_bitmap(mapa.minimapa,
                                  0, 0, al_get_bitmap_width(mapa.minimapa), al_get_bitmap_height(mapa.minimapa),
                                  0, 0, al_get_bitmap_width(n_minimapa), al_get_bitmap_height(n_minimapa), 0);



            for(PUNTOS_MINIMAPA p:puntos_minimapa){
                VECTOR tpos=mapa.get_tile_pos(p.pos)+VECTOR(0.5,0.5);
                //al_draw_filled_circle(tpos.x*relacion, tpos.y*relacion, 4, al_map_rgb(p.color.r,p.color.g,p.color.b));
                al_draw_bitmap(punteros_minimapa[mapa.animacion][p.id],
                    (tpos.x*relacion)-(al_get_bitmap_width(punteros_minimapa[0][0])/2),
                    (tpos.y*relacion)-al_get_bitmap_height(punteros_minimapa[0][0]),0);
            }
            if(esperando_pos_para_habilidad&&habilidad_que_espera_pos==id_hability_teletransportacion){
                VECTOR tpos=mapa.get_tile_pos(players[name].pos);
                al_draw_circle(tpos.x*relacion, tpos.y*relacion,12*relacion,al_map_rgb(0,0,0),1);
            }
            al_set_target_backbuffer(display);




            VECTOR c=mapa.minimap_pos;

            camera.pintar_esprite(n_minimapa,
                                  (camera.pos+VECTOR((al_get_bitmap_width(n_minimapa)/2)*minimap_scale,(al_get_bitmap_height(n_minimapa)/2)*minimap_scale))-VECTOR((c.x*minimap_scale)*relacion,(c.y*minimap_scale)*relacion)
                            ,0,0,0,0,minimap_scale);

        }
        if(wiew=="chat")console_prev.str.clear();

        if(en_tutorial&&wiew=="dialogo"){
            boton_abrir_chat->my_wiew="dialogo";
            boton_config->my_wiew="dialogo";
            boton_abrir_inventario->my_wiew="dialogo";
            boton_tab->my_wiew="dialogo";
            boton_curar->my_wiew="dialogo";
            boton_abrir_chat->my_wiew="dialogo";
            boton_mapa->my_wiew="dialogo";

            boton_abrir_chat->pintar();
            boton_config->pintar();
            boton_abrir_inventario->pintar();
            boton_tab->pintar();
            boton_curar->pintar();
            boton_abrir_chat->pintar();
            boton_mapa->pintar();

            boton_abrir_chat->my_wiew="main";
            boton_config->my_wiew="main";
            boton_abrir_inventario->my_wiew="main";
            boton_tab->my_wiew="main";
            boton_curar->my_wiew="main";
            boton_abrir_chat->my_wiew="main";
            boton_mapa->my_wiew="main";

        }



        pintar_interfaces();


        if(wiew=="edit_color"){
            al_set_target_bitmap(bmp_colores);
            al_put_pixel(color_pos.x,color_pos.y,al_map_rgb(des_r->value,des_g->value,des_b->value));
            al_set_target_backbuffer(display);

            int alto=(camera.alto_p/2)-188;
            inter_frect((camera.ancho_p/2)-60,alto-60,(camera.ancho_p/2)+60,alto+60,al_map_rgb(des_r->value,des_g->value,des_b->value));
            inter_rect       ((camera.ancho_p/2)-60,alto-60,(camera.ancho_p/2)+60,alto+60,color_lineas);
        }
        if(wiew=="lienzo"){
            static IMG bmp;
            if(!bmp){
                bmp=al_create_bitmap(29*2,18*2);
            }
            al_set_target_bitmap(bmp);
            al_clear_to_color(color_de_fondo);
            al_draw_scaled_rotated_bitmap(posible_lienzo_a_pintar,0,0,2,2,4,4,0,0);
            al_draw_scaled_rotated_bitmap(bmp_colores,0,0,36,2,2,2,0,0);
            al_set_target_backbuffer(display);



            float relacion=(camera.alto_p-70)/al_get_bitmap_height(bmp);
            VECTOR cam_pos=camera.pos;
            VECTOR v = mouse_pos;
            v-=cam_pos;
            v+=VECTOR((al_get_bitmap_width(bmp)/2)*relacion,(al_get_bitmap_height(bmp)/2)*relacion);
            v.divide(relacion);

            al_set_target_bitmap(bmp);
            int x=color_pos.x+18;
            int y=color_pos.y+1;
            x*=2;
            y*=2;
            al_draw_rectangle(x,y,x+3,y+3,al_get_pixel(bmp_colores,color_pos.x,color_pos.y),1);
            al_set_target_backbuffer(display);


            if(v.x>2&&v.x<34&&v.y>2&&v.y<34){
                al_set_target_bitmap(bmp);
                int x=(v.x-2)/4;
                int y=(v.y-2)/4;
                x*=4;
                y*=4;
                //al_draw_rectangle(x+2,y+2,x+7,y+7,al_map_rgb(150,150,150),1);
                draw_inverse_rectangle(x+2,y+2,x+7,y+7);
                al_set_target_backbuffer(display);
                if(
                    #ifndef PC
                    toque_libre
                    #else
                    al_mouse_button_down(&mouse, 1)&&mouse_libre
                    #endif
                ){
                    v.x-=2;
                    v.y-=2;
                    v.divide(4);
                    al_set_target_bitmap(posible_lienzo_a_pintar);
                    al_put_pixel(v.x,v.y,al_get_pixel(bmp_colores,color_pos.x,color_pos.y));
                    al_set_target_backbuffer(display);
                    lienzo_cambio=true;
                }

            }else{
                v.x-=36;
                v.y-=2;
                v.divide(2);
                if(v.x>=0&&v.x<10&&v.y>=0&&v.y<16){
                    al_set_target_bitmap(bmp);
                    int x=v.x+18;
                    int y=v.y+1;
                    x*=2;
                    y*=2;

                    draw_inverse_rectangle(x,y,x+3,y+3);

                    al_set_target_backbuffer(display);
                    if(
                    #ifndef PC
                    toque_libre
                    #else
                    al_mouse_button_down(&mouse, 1)&&mouse_libre
                    #endif
                    ){
                        color_pos=v;
                    }

                }
            }




            camera.pintar_esprite(bmp,cam_pos,0,0,0,0,relacion);

        }

        if(a_mouse&&!controles_sencillos){
            if(players[name].mele)
                camera.line3(players[name].pos,ray_cast(players[name].pos,VECTOR(100,0).rotate(posible_angulo_joy_2)+players[name].pos,true,1.5),COLOR(0,0,0),4);
            else{
                VECTOR pos_player=players[name].pos_pintar;
                if(players[name].skin_montura!=-1)
                    pos_player+=players[name].get_altura_por_montura_para_flechas();
                camera.line3(pos_player,ray_cast(pos_player,VECTOR(1024,0).rotate(posible_angulo_joy_2)+pos_player,true,1.5),COLOR(0,0,0),4);
            }
        }



        if(ver_fps)
            al_draw_textf(font[20],al_map_rgb(250, 250, 250),camera.ancho_p,4+(25*0),ALLEGRO_ALIGN_RIGHT,"%s",((string)"fps: "+itostr(fps)).c_str());
        #ifdef debug
        if(wiew=="chat"){
            al_draw_textf(font[20],al_map_rgb(250, 250, 250),camera.ancho_p,4+(25*1),ALLEGRO_ALIGN_RIGHT,"%s",((string)"ping: "+itostr(ping)).c_str());
            al_draw_textf(font[20],al_map_rgb(250, 250, 250),camera.ancho_p,4+(25*2),ALLEGRO_ALIGN_RIGHT,"%s",((string)"x: "+itostr(mapa.get_tile_pos(players[name].pos).x)+" y: "+itostr(mapa.get_tile_pos(players[name].pos).y)  ).c_str());
            al_draw_textf(font[20],al_map_rgb(250, 250, 250),camera.ancho_p,4+(25*4),ALLEGRO_ALIGN_RIGHT,"%s",((string)"mana:"+itostr(mi_mana)+"/"+itostr(mi_mana_max)).c_str() );
            al_draw_textf(font[20],al_map_rgb(250, 250, 250),camera.ancho_p,4+(25*5),ALLEGRO_ALIGN_RIGHT,"%s",((string)"conectados:"+itostr(jugadores_conectados)).c_str() );
        }
        #endif // debug

        notificacion.pintar();

        camera.actualizar();

    }

    return 0;
}






