#ifndef INCLUDES_H_INCLUDED
#define INCLUDES_H_INCLUDED

#define ALLEGRO_UNSTABLE
#define FPS 30
int fps_mod=1;
bool anim_inc=false;

bool low_mode=false;
struct{
    bool apuntar_con_joy=false;
    bool ataque_automatico=true;
    bool movimiento_suave_de_la_camara=false;
}config;
#include <string>
std::string app_data_path;
#include "base.h"
#include "gamepad.h"
#include "interface_android.h"

#include<bitset>
#include <iomanip>

#ifdef PC
#include"color.h"
#endif
#include "item_names.h"
string name;
bool notificar_ataque=false;
string a_quien;
bool pvp=true;
int jugadores_conectados=0;
bool day=true;
bool tomar_item=false;
string a_name_mapa="";
string name_mapa;
bool en_tutorial=false;


vector<string>amigos;
vector<string>team;
vector<bool>amigos_online;
bool is_team(string nombre){
    for(string&str:team)if(str==nombre)return true;
    return false;
}
vector<vector<IMG>>punteros_minimapa;
vector<vector<IMG>>player_sprites;
vector<vector<IMG>>arcos_sprites;
vector<vector<IMG>>espadas_sprites;
vector<vector<IMG>>tiles_sprites;
vector<vector<IMG>>walls_sprites;
vector<vector<IMG>>particulas_sprites;

vector<IMG>efectos_espada;
vector<IMG>efectos_martillo;
vector<IMG>efectos_lanza;

vector<vector<IMG>>cascos_sprites;
vector<vector<IMG>>armaduras_sprites;
vector<IMG>        escudos_sprites;
vector<IMG>        items_sprites;
vector<IMG>        luciernaga;

vector<IMG>        espadas_efecto_sprites;
vector<IMG>        lanza_efecto_sprites;
vector<IMG>        magual_efecto_sprites;
vector<IMG>        flechas_sprites;
vector<IMG>        prev_skines;
vector<vector<IMG>>adornos_sprites;
vector<IMG>sombras;
vector<IMG>sombras_adornos;
IMG sombra_planta;
vector<IMG>marcadores;
vector<IMG>img_portal;
IMG espadas_giratorias;
IMG roto_piso;
IMG laser_bmp;
IMG bmp_zona;
IMG portada;
IMG bmp_titulo;
int arma_a_imbuir=-1;

vector<IMG> campo_de_fuerza;
#ifdef debug
bool in_debug=false;
#endif // debug


#endif // INCLUDES_H_INCLUDED
