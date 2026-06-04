#ifndef TUTORIAL_H_INCLUDED
#define TUTORIAL_H_INCLUDED

RECT_BUTTON*boton_abrir_chat;
RECT_BUTTON*boton_config;
RECT_BUTTON*boton_abrir_inventario;
RECT_BUTTON*boton_tab;
RECT_BUTTON*boton_curar;
RECT_BUTTON*boton_mapa;
RECT_BUTTON*boton_montura;
RECT_BUTTON*boton_team;
RECT_BUTTON*boton_dialogo_personaje;

bool mostrar_botones_de_dialogo=true;
bool modo_herrero_de_piedras=false;

/*tuto vars*/
int espada_tuto=-1;
int arco_tuto=-1;
bool tuto_golpeo_con_espada=false;
bool tuto_golpeo_con_arco=false;
/*tuto vars*/
class Instruccion{
    bool ya_se_dio_el_dialogo=false;
public:
    bool(*func)(void)=nullptr;
    string tipo="";
    VECTOR pos;
    string dialogo;
    IMG dialog_icon;
    bool*ptr=nullptr;
    RECT_BUTTON**boton=nullptr;
    bool run(string&nombre){

        if(tipo=="var"){
            if(!ptr){
                cout<<"puntero de variable nulo"<<endl;
                return false;
            }
            return *ptr;
        }
        if(tipo=="func"){
            if(!func){
                cout<<"puntero de funcion nulo"<<endl;
                return false;
            }
            return func();

        }
        if(tipo=="jugador_cerca"){
            return (players[nombre].pos-players[name].pos).get_magnitude()<96&&bool_ray_cast(players[nombre].pos,players[name].pos,false,4);
        }
        if(tipo=="dialog"){
            if(!ya_se_dio_el_dialogo){
                if(boton&&*boton){
                    (*boton)->visible=true;
                    (*boton)->pintar_marcador=0;
                }
                ya_se_dio_el_dialogo=true;
                console_dialogo.dialogar(get_str(dialogo));
                boton_dialogo_personaje->icon=dialog_icon;
                boton_dialogo_personaje->cambia_dia_noche=false;
                mostrar_botones_de_dialogo=false;
                boton_dialogo_personaje->icon_rel=0.99;
                return false;
            }
            return console_dialogo.cont_dialogo==0&&console_dialogo.sobro_lineas_dialogo.empty();
        }
        if(tipo=="goto"){
            return players[nombre].go_to(pos);
        }
        cout<<"no se conoce el tipo "<<tipo<<endl;
        return true;
    }
};
class Coreografia{
public:
    string nombre;
    Coreografia(string name_,VECTOR pos,int skin,int skin_arma,bool mele){
        nombre=name_;
        players[nombre].nombre=nombre;
        players[nombre].pos=pos;
        players[nombre].pos_pintar=pos;
        players[nombre].vida=1;
        players[nombre].vida_max=1;
        players[nombre].skin=skin;
        players[nombre].skin_arco=skin_arma;
        players[nombre].skin_espada=skin_arma;
        players[nombre].mele=mele;
        players[nombre].xp=1;
        players[nombre].level=1;
    }
    vector<Instruccion>instrucciones;
    void run(){
        if(!instrucciones.empty()){
            if(instrucciones[0].run(nombre)){
                instrucciones.erase(instrucciones.begin());
            }
        }
    }
    void funcion(bool(*func)(void)){
        Instruccion c;
        c.tipo="func";
        c.func=func;
        instrucciones.push_back(c);
    }
    void esperar_al_jugador(){
        Instruccion c;
        c.tipo="jugador_cerca";
        instrucciones.push_back(c);
    }
    void esperar_variable(bool*ptr){
        Instruccion c;
        c.tipo="var";
        c.ptr=ptr;
        instrucciones.push_back(c);
    }
    void go_to(VECTOR pos){
        Instruccion c;
        c.pos=pos;
        c.tipo="goto";
        instrucciones.push_back(c);
    }
    void dialogo(string key,IMG ico,RECT_BUTTON**boton=nullptr){
        Instruccion c;
        c.dialogo=key;
        c.dialog_icon=ico;
        c.tipo="dialog";
        c.boton=boton;
        instrucciones.push_back(c);
    }

};



Coreografia coreografia_tutorial("_kevin_123",VECTOR(11008,6144),9,-1,-1);
void carga_tutorial(){
    coreografia_tutorial.esperar_al_jugador();
    coreografia_tutorial.dialogo("tut1",personaje_guia);
    coreografia_tutorial.dialogo("tut2",personaje_guia);
    coreografia_tutorial.dialogo("tut3",personaje_guia);
    coreografia_tutorial.go_to(VECTOR(10944,6208));
    coreografia_tutorial.go_to(VECTOR(10944,6592));
    coreografia_tutorial.go_to(VECTOR(10872,6592));
    coreografia_tutorial.go_to(VECTOR(10880,6592));
    coreografia_tutorial.esperar_al_jugador();
    coreografia_tutorial.dialogo("tut4",personaje_guia);
    coreografia_tutorial.funcion([]()->bool{
        static int time_cont=0;
        if(time_cont++==10){
            add_particula(VECTOR(10944,6656),5,false,0,true);
            players["_slime_123"].nombre="_slime_123";
            players["_slime_123"].skin=12;
            players["_slime_123"].is_mob=true;
            players["_slime_123"].vida=1;
            players["_slime_123"].vida_max=1;
            players["_slime_123"].pos=VECTOR(10944,6656);
            players["_slime_123"].pos_pintar=VECTOR(10944,6656);
        }
        return time_cont>=40;
    });
    coreografia_tutorial.dialogo("tut5",personaje_guia);
    coreografia_tutorial.dialogo("tut6",personaje_guia);
    coreografia_tutorial.dialogo("tut7",personaje_guia);
    coreografia_tutorial.dialogo("tut8",personaje_guia);


    coreografia_tutorial.go_to(VECTOR(10944,6592));
    coreografia_tutorial.go_to(VECTOR(10944,6336));
    coreografia_tutorial.go_to(VECTOR(10936,6336));
    coreografia_tutorial.funcion([]()->bool{
        static int cont=0;
        if(cont++==15){
            players[coreografia_tutorial.nombre].skin_espada=0;
            players[coreografia_tutorial.nombre].mele=true;
        }
        return cont>20;
    });
    coreografia_tutorial.go_to(VECTOR(10944,6336));
    coreografia_tutorial.go_to(VECTOR(10944,6592));
    coreografia_tutorial.go_to(VECTOR(10872,6592));
    coreografia_tutorial.go_to(VECTOR(10880,6592));
    coreografia_tutorial.esperar_al_jugador();
    coreografia_tutorial.dialogo("tut9",personaje_guia);
    coreografia_tutorial.funcion([]()->bool{
        static int cont=0;
        if(cont++==15){
            players[coreografia_tutorial.nombre].skin_espada=-1;
            espada_tuto=0;
        }
        return cont>20;
    });
    coreografia_tutorial.esperar_variable(&tuto_golpeo_con_espada);
    coreografia_tutorial.dialogo("tut10",personaje_guia);

    coreografia_tutorial.go_to(VECTOR(10944,6592));
    coreografia_tutorial.go_to(VECTOR(10944,6336));
    coreografia_tutorial.go_to(VECTOR(10952,6336));
        coreografia_tutorial.funcion([]()->bool{
        static int cont=0;
        if(cont++==15){
            players[coreografia_tutorial.nombre].skin_arco=0;
            players[coreografia_tutorial.nombre].mele=false;
        }
        return cont>20;
    });
    coreografia_tutorial.go_to(VECTOR(10944,6336));
    coreografia_tutorial.go_to(VECTOR(10944,6592));
    coreografia_tutorial.go_to(VECTOR(10872,6592));
    coreografia_tutorial.go_to(VECTOR(10880,6592));









    coreografia_tutorial.esperar_al_jugador();
    coreografia_tutorial.dialogo("tut11",personaje_guia,&boton_abrir_inventario);
    coreografia_tutorial.funcion([]()->bool{
        static int cont=0;
        if(cont==10){
            players[name].mele=false;
        }
        if(cont++==15){
            players[coreografia_tutorial.nombre].skin_arco=-1;
            arco_tuto=0;

        }
        return cont>20;
    });
    coreografia_tutorial.esperar_variable(&tuto_golpeo_con_arco);



    coreografia_tutorial.dialogo("tut12",personaje_guia,&boton_tab);
    coreografia_tutorial.dialogo("tut13",personaje_guia,&boton_config);
    coreografia_tutorial.dialogo("tut14",personaje_guia,&boton_curar);
    coreografia_tutorial.dialogo("tut15",personaje_guia,&boton_mapa);
    coreografia_tutorial.dialogo("tut16",personaje_guia);
    coreografia_tutorial.funcion([]()->bool{
        add_particula(players["_slime_123"].pos,5,false,0,true);
        players.erase("_slime_123");
        return true;
    });

    coreografia_tutorial.go_to(VECTOR(10944,6592));
    coreografia_tutorial.go_to(VECTOR(10944,6400));
    coreografia_tutorial.go_to(VECTOR(11392,6400));
    coreografia_tutorial.go_to(VECTOR(11392,6656));
    coreografia_tutorial.go_to(VECTOR(11904,6656));
    coreografia_tutorial.go_to(VECTOR(11912,6592));
    coreografia_tutorial.go_to(VECTOR(11904,6592));
    coreografia_tutorial.esperar_al_jugador();

    coreografia_tutorial.dialogo("tut17",personaje_guia);
    coreografia_tutorial.dialogo("tut18",personaje_guia);
    coreografia_tutorial.dialogo("tut19",personaje_guia);


    coreografia_tutorial.funcion([]()->bool{
        add_particula(players[coreografia_tutorial.nombre].pos,5,false,0,true);
        players.erase(coreografia_tutorial.nombre);
        return true;
    });



}
void run_tutorial(){
    coreografia_tutorial.run();
}








#endif // TUTORIAL_H_INCLUDED
