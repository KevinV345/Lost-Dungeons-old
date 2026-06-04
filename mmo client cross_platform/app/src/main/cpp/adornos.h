#ifndef ADORNOS_H_INCLUDED
#define ADORNOS_H_INCLUDED


map<int,map<int,IMG>>bmp_lienzos;
vector<string>misiones_activas;

class ADORNO;
ADORNO*adorno_seleccionado=NULL;

class datos_ta{
public:
    int id_a_que_se_transforma;
    string mision_que_debe_estar_resuelte;
    int item_que_no_debe_tener;
    datos_ta(){}
    datos_ta(int id_a_que_se_transforma_,string mision_que_debe_estar_resuelte_,int item_que_no_debe_tener_){
        id_a_que_se_transforma=id_a_que_se_transforma_;
        mision_que_debe_estar_resuelte=mision_que_debe_estar_resuelte_;
        item_que_no_debe_tener =item_que_no_debe_tener_;
    }
};
map<int,datos_ta>datos_adornos={
    {53,datos_ta(51,"_misionArq1",57)},
    {46,datos_ta(47,"_misionArq2",58)}
};


class ADORNO{
public:
    VECTOR pos;
    int id;
    inline entidad_a_pintar get_entity(){
        entidad_a_pintar r;
        r.a=this;
        return r;
    }
    void transfoirmacion_de_adornos(){
        if(datos_adornos.find(id)!=datos_adornos.end()){
            for(string&s:misiones_activas){
                if(s==datos_adornos[id].mision_que_debe_estar_resuelte){
                    id=datos_adornos[id].id_a_que_se_transforma;
                    break;
                }
            }
            for(ITEM&i:mi_inventario){
                if(i.id==datos_adornos[id].item_que_no_debe_tener){
                    id=datos_adornos[id].id_a_que_se_transforma;
                    break;
                }
            }
        }
    }


    inline void pintar(int animacion){
        transfoirmacion_de_adornos();
        if(adorno_seleccionado==this){
            camera.pintar_esprite(get_img_borde(adornos_sprites[id][animacion]),pos,0,false,false,true,4);
            adorno_seleccionado=nullptr;
        }else
            camera.pintar_esprite(adornos_sprites[id][animacion],pos,0,false,false,true,4);

        if(id==14){
            IMG bmp=bmp_lienzos[(int)pos.x][(int)pos.y];
            if(!bmp){
                bmp=al_create_bitmap(8,8);
                bmp_lienzos[(int)pos.x][(int)pos.y]=bmp;
                al_set_target_bitmap(bmp);
                al_clear_to_color(al_map_rgb(255,255,255));
                al_set_target_backbuffer(display);
            }
            camera.pintar_esprite(bmp,pos+VECTOR(0,28),0,0,0,true,4);
        }

        #ifdef debug
        if(in_debug){
            camera.text(pos-VECTOR(0,30),COLOR(0,0,0),20,itostr(id));
        }
        #endif // debug
    }
};
vector<ADORNO>adornos;

#endif // ADORNOS_H_INCLUDED
