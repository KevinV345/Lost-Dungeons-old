#ifndef NPC_H_INCLUDED
#define NPC_H_INCLUDED


class NPC;
NPC*npc_seleccionado=nullptr;
class NPC{
public:
    inline entidad_a_pintar get_entity(){
        entidad_a_pintar r;
        r.n=this;
        return r;
    }
    vector<ITEM_TIENDA>tienda_npc;
    VECTOR pos;
    int id=0;
    string nombre="";
    vector<string>misiones;
    string nombre_mostrar="";

    int cont_animacion;
    int animacion=0;
    bool flip=false;
    inline void pintar(){
        cont_animacion+=anim_inc;
        if(cont_animacion>10){
            cont_animacion=0;
            animacion++;
            if(animacion>1){
                animacion=0;
            }
        }
        bool montura=es_montura(id);
        if(npc_seleccionado==this){
            camera.pintar_esprite(get_img_borde(player_sprites[id][animacion+(montura?7:0)]),pos,0,0,flip,true,4);
            npc_seleccionado=nullptr;
        }
        else
            camera.pintar_esprite(player_sprites[id][animacion+(montura?7:0)],pos,0,0,flip,true,4);

        if(wiew=="main"&&!nombre_mostrar.empty()&&!montura)camera.text(VECTOR(pos.x,pos.y-64),COLOR(255,255,255),16,get_str(nombre_mostrar));
    }
};
vector<NPC>npcs;
#endif // NPC_H_INCLUDED
