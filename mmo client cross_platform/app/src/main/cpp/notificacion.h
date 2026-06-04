#ifndef NOTIFICACION_H_INCLUDED
#define NOTIFICACION_H_INCLUDED


struct{
private:
    float y=-60;
    float vel_y=1;
    int cont_y_negativo=0;
    float vel=10;
    vector<string>mensajes;
    IMG icon=nullptr;
public:
    void notificar(IMG bmp){
        y=-100;
        icon=bmp;
    }
    void notificar(string str){
        y=-60;
        mensajes.push_back(str);
    }
    void pintar_icono(){
        for(int vv=0;vv<vel;vv++){
            y+=vel_y/fps_mod;
            if(y>=4){
                vel_y=0;
            }
            if(vel_y==-1&&y<=-100){
                icon=nullptr;
                y=-100;
                vel_y=1;
                cont_y_negativo=0;
                return;
            }
        }
        if(vel_y==0){
            cont_y_negativo+=anim_inc;
            if(cont_y_negativo>=50){
                vel_y=-1;
            }
        }



        VECTOR tam(90,90);
        VECTOR pos((camera.ancho_p/2)-45,y);
        float icon_rel=0.75;

        inter_frect(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,color_de_fondo);
        float scale;
        if(al_get_bitmap_width(icon)>al_get_bitmap_height(icon))
            scale=(tam.y*icon_rel)/al_get_bitmap_width(icon);
        else
            scale=(tam.y*icon_rel)/al_get_bitmap_height(icon);

        int x=((tam.x/2)-(  (al_get_bitmap_width (icon)*scale)  /2))+pos.x;
        int y=((tam.y/2)-(  (al_get_bitmap_height(icon)*scale)  /2))+pos.y;
        al_draw_tinted_scaled_rotated_bitmap(icon,al_map_rgb(255,255,255),0, 0, x, y, scale, scale,0, 0);
        inter_rect(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,color_lineas);


    }
    void pintar(){
        if(icon){
            pintar_icono();
            return;
        }
        if(mensajes.empty())return;
        for(int vv=0;vv<vel;vv++){
            y+=vel_y/fps_mod;
            if(y>=4){
                vel_y=0;
            }
            if(vel_y==-1&&y<=-60){
                mensajes.erase(mensajes.begin());
                y=-60;
                vel_y=1;
                cont_y_negativo=0;
                return;
            }
        }
        if(vel_y==0){
            cont_y_negativo+=anim_inc;
            if(cont_y_negativo>=50){
                vel_y=-1;
            }
        }



        int medio=camera.ancho_p/2;
        int ancho=(al_get_text_width(font[20],mensajes[0].c_str())+24)/2;
        al_draw_filled_rounded_rectangle(medio-ancho,y,medio+ancho,y+50,8,8,color_de_fondo);
        al_draw_rounded_rectangle       (medio-ancho,y,medio+ancho,y+50,8,8,color_lineas,4);
        al_draw_textf(font[20], al_map_rgb(255, 255, 255), medio, y+25-4, ALLEGRO_ALIGN_CENTRE,"%s",mensajes[0].c_str());
    }
}notificacion;
#endif // NOTIFICACION_H_INCLUDED
