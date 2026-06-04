#ifndef PLAYER_H_INCLUDED
#define PLAYER_H_INCLUDED
VECTOR ray_cast_flechas(VECTOR posi,VECTOR posf,vector<string>&mob_que_pego);
VECTOR ray_cast(VECTOR posi,VECTOR posf,bool camina_sobre_el_agua,float precision);
string my_team="";
int mi_mana=0;
int mi_mana_max=0;
vector<VECTOR> colisiones;
bool tiene_montura=false;
bool boss_encontrado=false;
bool is_boss(int sk) {
    switch(sk) {
        case 20:
        case 21:
        case 22:
        case 23:
        case 28:
            return true;
    }
    return false;
}
bool mostrar_barras_de_vida=true;

string objetivo;
string objetivo_ataque;



class Player;
Player*search_player(string n);
class Player{
    Contenedor_audio laser_audio;
public:
    float animacion_reespawn=0;
    int anim_ser_golpeado=0;
    float cont_uso_laser=0;
    float cont_uso_laser2=0;
    unsigned char animacion_espada=0,cont_animacion_espada=0;
    string a_quienes_pego_la_ulti;
    long tiempo_ultima_actualizacion=0;
    vector<FLECHA>flechas;
    string a_quien_retrocede_la_proxima_flecha="";
    vector<char>efectos;
    //cpmpartir
    string nombre;
    Player(){
        derecha=random(0,1);
    }
    ~Player(){

        laser_audio.set_file("",false,VECTOR());
    }
    string team;
    float t_mensaje=0;
    string _mensaje;
    string mensaje_buf;
    void mensaje(string str){_mensaje=str;mensaje_buf.clear();}
    VECTOR pos=VECTOR(-999,-999);
    int vel=6;
    int angulo_ataque=0;
    VECTOR pos_destino_flecha;
    int skin=0;
    int skin_espada=-1;
    int skin_arco=-1;
    int skin_casco=-1;
    int skin_armadura=-1;
    int skin_escudo=-1;
    int skin_montura=-1;
    int a_montura=-1;
    int modificador_arco=-1;
    int modificador_espada=-1;


    bool ataque=false;
    bool mele=1;
    int vida=INT_MIN+1;
    int vida_max=10;
    unsigned long xp=0;
    int level=0;



    //local
    int cont_efecto=0;
    bool acerto=false;
    bool is_mob=false;
    bool is_subdit=true;
    float angulo_pintar_ataque=0;
    bool derecha=true,caminando=false;
    int cont_dejar_de_caminar=-1;
    int animacion=0;
    float cont_animacion=0;
    bool parpadeando=false;
    int cont_parpadeando=0;
    int max_cont_parpadeo=5;
    VECTOR pos_pintar=VECTOR(-999,-999);
    inline entidad_a_pintar get_entity(){
        entidad_a_pintar r;
        r.p=this;
        return r;
    }
    bool is_slime=false;
    inline void atacar(float angulo){
        angulo_ataque=angulo;

        if(mele&&es_martillo(skin_espada))
            angulo_pintar_ataque=-150;
        else
            angulo_pintar_ataque=-45;

        ataque=true;
        if(skin==31)return;

        if(is_slime){
            animacion=0;
            cont_animacion=0;
        }
    }

    inline void mover(){
        if(vida<=0)return;
        if(is_boss(skin)){
            if(RectRect(camera.pos.x,camera.pos.y,camera.ancho_p,camera.alto_p,pos_pintar.x,pos_pintar.y,colisiones[skin].x,colisiones[skin].y))
                boss_encontrado=true;
        }
        VECTOR apos2=pos_pintar;
        if(skin!=28||!ataque){

            float dist=(pos-pos_pintar).get_magnitude();
            float ve=dist/256;
            VECTOR dir=(pos-pos_pintar).normalize();
            VECTOR dir2=dir;
            dir2.multiply(ve);
            dir+=dir2;



            for(int v=0;v<vel;v++){
                if((pos_pintar-pos).get_magnitude()<2)
                    break;
                pos_pintar.x+=dir.x/fps_mod;
                pos_pintar.y+=dir.y/fps_mod;
            }
        }
        if((int)apos2.x>(int)pos_pintar.x)derecha=true;
        if((int)apos2.x<(int)pos_pintar.x)derecha=false;

        if(apos2!=pos_pintar){
            caminando=true;
            cont_dejar_de_caminar=0;
        }else{
            if(cont_dejar_de_caminar>=5||cont_dejar_de_caminar==-1){
                caminando=false;
            }else{
                cont_dejar_de_caminar+=anim_inc;
            }
        }
        if(ataque){
            derecha=!(angulo_ataque<90&&angulo_ataque>-90);
        }
    }
    inline void pintar_mensaje(bool usar_animacion){
        if(!usar_animacion)return;
        t_mensaje-=1.0/fps_mod;
        if(t_mensaje<=0){
            _mensaje.clear();
            mensaje_buf.clear();
            return;
        }else{
            if(!_mensaje.empty()){
                mensaje_buf.push_back(_mensaje[0]);
                _mensaje.erase(_mensaje.begin());
            }
        }
        int tam=(al_get_text_width(font[20], mensaje_buf.c_str())+10)/2;
        int altura=(al_get_font_line_height(font[20])+8)/2;
        int altura_extra=20;
        if(nombre==name)altura_extra+=4;
        al_draw_filled_rounded_rectangle(((pos_pintar.x-tam)               +(camera.ancho_p/2))-(camera.pos.x),
                                         ((pos_pintar.y-100-altura-altura_extra)         +(camera.alto_p/2))-(camera.pos.y),
                                         ((pos_pintar.x+tam)               +(camera.ancho_p/2))-(camera.pos.x),
                                         ((pos_pintar.y-100+altura-altura_extra)         +(camera.alto_p/2))-(camera.pos.y)
                ,8,8,color_de_fondo);
        al_draw_rounded_rectangle(((pos_pintar.x-tam)               +(camera.ancho_p/2))-(camera.pos.x),
                                  ((pos_pintar.y-100-altura-altura_extra)         +(camera.alto_p/2))-(camera.pos.y),
                                  ((pos_pintar.x+tam)               +(camera.ancho_p/2))-(camera.pos.x),
                                  ((pos_pintar.y-100+altura-altura_extra)         +(camera.alto_p/2))-(camera.pos.y)
                ,8,8,color_lineas,4);
        al_draw_textf(font[20],
                      al_map_rgb(200, 200, 200),
                      ((pos_pintar.x           )          +(camera.ancho_p/2))-(camera.pos.x),
                      ((pos_pintar.y-100-(altura)+2-altura_extra)          +(camera.alto_p/2))-(camera.pos.y),
                      ALLEGRO_ALIGN_CENTRE,
                      "%s",
                      mensaje_buf.c_str()
        );
    }
    inline void pintar_efectos2(){
        for(char c:efectos){
            switch(c){
                case efecto_invencibilidad:
                    camera.alfa_pintar_siguiente=192;
                    camera.pintar_esprite(campo_de_fuerza[1],pos_pintar,0,0,0,true,4);
                    camera.alfa_pintar_siguiente=255;

                    break;
                case efecto_inversion_de_danio:
                    camera.alfa_pintar_siguiente=192;
                    camera.pintar_esprite(campo_de_fuerza[2],pos_pintar,0,0,0,true,4);
                    camera.alfa_pintar_siguiente=255;
                    break;
                case efecto_reflexion_de_danio:
                    camera.alfa_pintar_siguiente=192;
                    camera.pintar_esprite(campo_de_fuerza[0],pos_pintar,0,0,0,true,4);
                    camera.alfa_pintar_siguiente=255;

                    break;
            }
        }

    }
    bool go_to(VECTOR p){
        for(int v=0;v<vel;v++){
            if((p-pos).get_magnitude()<2)return true;
            VECTOR d=(pos-p).normalize();
            d.divide(fps_mod);
            pos-=d;
        }
        return false;
    }
    inline void pintar_efectos1(bool usar_animacion,bool es_montura){
        if(usar_animacion)cont_efecto+=anim_inc;
        if(skin==27){
            if(cont_efecto%4==0){
                add_particula(VECTOR(pos_pintar.x+(random(-5,5)*4),pos_pintar.y+(random(-5,5)*4)),2,random(0,1),0,random(0,1));
            }
        }
        for(char c:efectos){
            switch(c){
                case efecto_espadas:
                    if(!es_montura){
                        camera.pintar_esprite(espadas_giratorias,pos_pintar,(cont_efecto*10),false,false,true,4);
                        camera.pintar_esprite(espadas_giratorias,pos_pintar,(cont_efecto*10)+90,false,false,true,4);
                    }
                    break;


                case efecto_fuego:
                    if(cont_efecto%4==0){
                        add_particula(VECTOR(pos_pintar.x+(random(-5,5)*4),pos_pintar.y+(random(-5,5)*4)),2,random(0,1),0,random(0,1));
                    }
                    break;
                case efecto_veneno:
                    if(cont_efecto%8==0){
                        add_particula(VECTOR(pos_pintar.x+(random(-5,5)*4),pos_pintar.y+(random(-5,5)*4)-10),3,random(0,1),0,random(0,1));
                    }
                    break;
                case efecto_hielo:
                    if(cont_efecto%8==0){
                        add_particula(VECTOR(pos_pintar.x+(random(-5,5)*4),pos_pintar.y+(random(-5,5)*4)-10),4,random(0,1),0,random(0,1));
                    }
                    break;
                case efecto_curacion:
                    if(cont_efecto%8==0){
                        add_particula(VECTOR(pos_pintar.x+(random(-5,5)*4),pos_pintar.y+(random(-5,5)*4)-10),7,random(0,1),0,random(0,1));
                    }
                    break;



            }
        }
    }
    inline void pintar_torreta(bool usar_animacion){
        camera.pintar_esprite(player_sprites[skin][0],pos_pintar,0,false,false,true,4);
        if(ataque){
            camera.pintar_esprite(player_sprites[skin][   1+(angulo_pintar_ataque<-43)  ],pos_pintar-VECTOR(1.5,-1.5),angulo_ataque,false,false,true,4,15.5,16.5);
            if(angulo_pintar_ataque==-43){
                flechas.push_back(FLECHA(pos_pintar-VECTOR(1.5,-1.5),pos_destino_flecha,0,128,6,-1,8, false,1,0,1,1,0,a_quien_retrocede_la_proxima_flecha));
            }
            if(usar_animacion)angulo_pintar_ataque+=1.0/fps_mod;
            if(angulo_pintar_ataque>=-30)
                ataque=false;
        }
        else {
            camera.pintar_esprite(player_sprites[skin][1],pos_pintar-VECTOR(1.5,-1.5),derecha?180:0,false,false,true,4,15.5,16.5);
        }
        pintar_cosas_basicas(usar_animacion);
    }
    inline void pintar_mina(bool usar_animacion){
        if(usar_animacion)cont_animacion+=anim_inc;
        if(cont_animacion>10){
            cont_animacion=0;
            animacion++;
            if(animacion>=3){
                animacion=0;
            }
        }
        camera.pintar_esprite(player_sprites[skin][animacion],pos_pintar,0,false,false,true,4);
        pintar_cosas_basicas(usar_animacion);
    }
    inline void pintar_golem(bool usar_animacion=true){
        if((pos_pintar-pos).get_magnitude()>64)
            pos_pintar=pos;

        if(ataque){
            cont_animacion+=anim_inc;
            if(cont_animacion>2){
                cont_animacion=0;
                animacion++;
                if(animacion==2){
                    add_img_piso(roto_piso,pos_pintar+VECTOR(8*(derecha?-1:1),112),60,255,4);
                }
            }
            if(animacion>2){
                animacion=2;
                ataque=false;
            }
            camera.pintar_esprite(player_sprites[28][animacion+8],pos_pintar,0,false,derecha,true,4);

        }else{

            cont_animacion+=anim_inc;
            if(cont_animacion>(caminando?2:10)){
                cont_animacion=0;
                animacion++;
            }
            if(animacion>(caminando?5:1))animacion=0;
            camera.pintar_esprite(player_sprites[28][animacion+(caminando?2:0)],pos_pintar,0,false,derecha,true,4);
        }
        pintar_cosas_basicas(usar_animacion);
    }
    void pintar_ovni(bool usar_animacion=true){
        mele=false;
        if((pos_pintar-pos).get_magnitude()>64)
            pos_pintar=pos;

        cont_animacion+=anim_inc;
        if(cont_animacion>2){
            cont_animacion=0;
            animacion++;
            parpadeando=false;
            if(animacion>3){
                animacion=0;
            }
            if(animacion==0){
                cont_parpadeando+=anim_inc;
                if(cont_parpadeando>max_cont_parpadeo){
                    cont_parpadeando=0;
                    parpadeando=true;
                    max_cont_parpadeo=random(5,10);
                }
            }
        }
        int angulo=0;
        if(caminando){
            int vel=ochodir((pos-pos_pintar)).get_angle();
            if(vel!=90&&vel!=-90){
                if(vel==0||vel==45||vel==-45){
                    angulo=10;
                }
                else{
                    angulo=-10;
                }
            }
        }

        camera.pintar_esprite(player_sprites[31][animacion+(parpadeando?4:0)],pos_pintar,angulo,false,derecha,true,4);
        VECTOR pos_laser=VECTOR(derecha?2:-2,14).rotate(angulo)+pos_pintar;
        if(ataque){
            if(angulo_pintar_ataque==-45){
                play_sound("laser.ogg",pos_laser);
            }
            angulo_pintar_ataque+=5.0/fps_mod;
            if(angulo_pintar_ataque<-23)
                camera.line(pos_laser,pos_destino_flecha,COLOR(84,135,255),random(3,6));
                //camera.rayo(pos_laser,pos_destino_flecha);
            if(angulo_pintar_ataque>=45)
            ataque=false;

            camera.pintar_esprite(laser_bmp,pos_laser,(pos_destino_flecha-pos_laser).get_angle()+(derecha?180:0),false,derecha,true,4);

        }else{
            camera.pintar_esprite(laser_bmp,pos_laser,angulo,false,derecha,true,4);
        }
        pintar_cosas_basicas(usar_animacion);
    }

    bool parpadeo_electricidad=false;

    bool puede_caminar_sobre_el_agua(){
        int sk=skin_montura;
        if(sk==-1)sk=a_montura;
        if(sk==91)return true;
        return skin_vuela(skin);
    }
    VECTOR get_altura_por_montura_para_animacion(){
        int sk=skin_montura;
        if(sk==-1)sk=a_montura;
        if(sk==82)return VECTOR(derecha?8:-8,-28);
        if(sk==91)return VECTOR(derecha?4:-4,-36);
        return VECTOR(derecha?8:-8,animacion?-24:-28);
    }
    VECTOR get_altura_por_montura_para_flechas(){
        return VECTOR(derecha?8:-8,-26);
    }
    int animacion_efectos=0;
    int cont_animacion_efectos=0;
    void pintar_equipamiento(bool usar_animacion,bool es_una_montura,bool pintar_detras=false){
        if(!is_slime&&!es_una_montura){
            if(usar_animacion){
                cont_animacion_efectos+=anim_inc;
                if(cont_animacion_efectos>=4){
                    cont_animacion_efectos=0;
                    animacion_efectos+=anim_inc;
                    if(animacion_efectos>=3){
                        animacion_efectos=0;
                    }
                }
            }

            bool falsear_camara_anim_golpeado=false;
            if(anim_ser_golpeado){
                if(!camera.anim_golpeado){
                    falsear_camara_anim_golpeado=true;
                    camera.anim_golpeado=true;
                }
            }
            if(mele){
                bool lanza=es_lanza(skin_espada);
                bool magual=es_magual(skin_espada);

                cont_animacion_espada+=anim_inc;
                if(cont_animacion_espada>8){
                    cont_animacion_espada=0;
                    animacion_espada++;
                    if(animacion_espada>=(lanza?2: (magual?3:4) ))
                        animacion_espada=0;
                }
                if(lanza&&animacion_espada>=2)animacion_espada=0;
                if(magual&&animacion_espada>=3)animacion_espada=0;



                bool martillo=es_martillo(skin_espada);
                if(ataque&&angulo_pintar_ataque<=(martillo?90:(lanza?40:45))){

                    if(martillo){
                        //angulo_ataque=derecha?180:0;
                        if(usar_animacion)angulo_pintar_ataque+=25.0/fps_mod;
                        if(skin_espada!=-1){
                            int angulo_pintar_ataque2=angulo_pintar_ataque;
                            if(angulo_pintar_ataque2>=0){
                                if(angulo_pintar_ataque==0){
                                    //add_particula(pos+VECTOR(derecha?-64:64,20),1,0,0,1);
                                    VECTOR p=VECTOR(64,0);
                                    p.rotate(angulo_ataque);
                                    add_particula(pos+p,10,0,0,1);
                                    play_sound("martillo.ogg",pos+p);
                                }
                                angulo_pintar_ataque2=0;
                            }
                            else
                                camera.pintar_esprite(espadas_efecto_sprites[(int)(((float)(angulo_pintar_ataque2+150)/(float)150)*3)],pos_pintar,angulo_ataque+(derecha?( (-angulo_pintar_ataque2)+180):(angulo_pintar_ataque2)),false,derecha,true,4);


                            IMG bmp=espadas_sprites[skin_espada][animacion_espada];
                            float ang=angulo_ataque+(derecha?((-angulo_pintar_ataque2)+180)-90:angulo_pintar_ataque2+90);
                            if(skin_espada==15)
                                camera.pintar_esprite(bmp,pos_pintar,ang,false,derecha,true,4,derecha?8:0,16+18);
                            else
                                camera.pintar_esprite(bmp,pos_pintar,ang,false,derecha,true,4,derecha?8:0,16+6);

                        }

                    }else{
                        if(usar_animacion)angulo_pintar_ataque+=15.0/fps_mod;
                        if(usar_animacion&&lanza)angulo_pintar_ataque+=5.0/fps_mod;
                        if(skin_espada!=-1){
                            if(lanza){
                                float ang=angulo_ataque+(derecha?(180)-90:90);
                                VECTOR p(1,0);
                                p.rotate(angulo_ataque);
                                p.multiply((angulo_pintar_ataque+45)*1.2 );





                                camera.pintar_esprite(lanza_efecto_sprites[(int)(((float)(angulo_pintar_ataque+25)/80.0)*4)],pos_pintar+p,ang,false,derecha,true,4
                                                      ,derecha?5:2);

                                camera.pintar_esprite(espadas_sprites[skin_espada][animacion_espada],pos_pintar+p,ang,false,derecha,true,4,derecha?8:0);
                            }else{


                                if(magual){

                                    int anim=(animacion_espada*3)+1;

                                    bool pintar_efecto=true;
                                    if(angulo_pintar_ataque==-30||angulo_pintar_ataque==60){
                                        anim++;
                                        pintar_efecto=false;
                                    }


                                    IMG bmp=espadas_sprites[skin_espada][anim];
                                    float ang=angulo_ataque+(derecha?((-(angulo_pintar_ataque*1.5))+180)-90:(angulo_pintar_ataque*1.5)+90);


                                    if(pintar_efecto){
                                        camera.pintar_esprite(magual_efecto_sprites[(int)(4*(((float)angulo_pintar_ataque+15)/60))],pos_pintar,ang,true,!derecha,true,4,derecha?1:31,35);
                                    }


                                    camera.pintar_esprite(bmp,pos_pintar,ang,true,!derecha,true,4,-99999,6+al_get_bitmap_height(bmp));


                                }else{
                                    camera.pintar_esprite(espadas_efecto_sprites[(int)(((float)(angulo_pintar_ataque+45)/(float)90)*3)],pos_pintar,angulo_ataque+(derecha?( (-angulo_pintar_ataque)+180):(angulo_pintar_ataque)),false,derecha,true,4);
                                    IMG bmp=espadas_sprites[skin_espada][animacion_espada];
                                    float ang=angulo_ataque+(derecha?((-angulo_pintar_ataque)+180)-90:angulo_pintar_ataque+90);
                                    camera.pintar_esprite(bmp,pos_pintar,ang,false,derecha,true,4,derecha?8:0,16+6);
                                }

                            }
                        }
                    }


                }else{
                    bool ataque_acaba_de_cambiar=false;
                    if(ataque){
                        if(usar_animacion)angulo_pintar_ataque+=1.0/fps_mod;
                        int tiempo_terminar_ataque=65;
                        if(martillo)tiempo_terminar_ataque=130;
                        if(lanza&&nombre!=name)tiempo_terminar_ataque=70;

                        if(angulo_pintar_ataque>=tiempo_terminar_ataque){
                            angulo_pintar_ataque=45;
                            ataque=false;
                            ataque_acaba_de_cambiar=true;
                        }
                    }
                    if(skin_espada!=-1){

                        if(lanza){
                            if(ataque||ataque_acaba_de_cambiar){
                                float ang=angulo_ataque+(derecha?(180)-90:90);
                                VECTOR p(1,0);
                                p.rotate(angulo_ataque);
                                p.multiply(25);

                                camera.pintar_esprite(espadas_sprites[skin_espada][animacion_espada],pos_pintar+p,ang,false,derecha,true,4,derecha?8:0);

                            }else{
                                if(modificador_espada!=-1)
                                    camera.pintar_esprite(efectos_lanza[animacion_efectos],pos_pintar+VECTOR(derecha?-28:24,-56-(caminando?4:0)),0,false,derecha,true,4);
                                IMG bmp=espadas_sprites[skin_espada][animacion_espada];
                                camera.pintar_esprite(bmp,pos_pintar+VECTOR(derecha?-36:36,-36-(caminando?4:0)),0,false,derecha,true,4);
                            }
                        }else{
                            int anim=animacion_espada;


                            if(magual){
                                anim*=3;
                                IMG bmp=espadas_sprites[skin_espada][anim];
                                camera.pintar_esprite(bmp,pos_pintar+VECTOR(derecha?-36:32,12),0,false,derecha,true,4);
                            }else{
                                IMG bmp=espadas_sprites[skin_espada][anim];
                                if(modificador_espada!=-1){
                                    if(martillo)
                                        camera.pintar_esprite(efectos_martillo[animacion_efectos],pos_pintar+VECTOR(derecha?-32:28,-28),0,false,derecha,true,4);
                                    else
                                        camera.pintar_esprite(efectos_espada[animacion_efectos],pos_pintar+VECTOR(derecha?-28:24,-12),0,false,derecha,true,4);
                                }

                                if(skin_espada==15)
                                    camera.pintar_esprite(bmp,pos_pintar+VECTOR(derecha?-40:40,caminando?-16:-12),0,false,derecha,true,4);
                                else
                                    camera.pintar_esprite(bmp,pos_pintar+VECTOR(derecha?-36:36,-16),0,false,derecha,true,4);
                            }
                        }

                    }
                }

            }else{

                cont_uso_laser+=((cont_uso_laser2-cont_uso_laser)/4);


                bool laser=es_laser(skin_arco);
                bool ballesta=es_ballesta(skin_arco);
                bool repetidora=es_repetidora(skin_arco);
                if(!ataque){
                    acerto=false;
                }
                if(ataque){
                    if(laser){
                        laser_audio.update_pos(pos_pintar);
                        if(laser_audio.file_name.empty()||laser_audio.file_name=="laser_fin.ogg"){
                            laser_audio.set_file("laser_inicio.ogg",false,pos_pintar);
                        }else if(!laser_audio.reproduciendo()){
                            laser_audio.set_file("laser_loop.ogg",true,pos_pintar);
                        }


                        if(angulo_pintar_ataque<=(nombre==name?-35:0)){
                            if(acerto){
                                VECTOR p=VECTOR(50,0);
                                angulo_ataque=(pos_destino_flecha-pos_pintar).get_angle();
                                p.rotate(angulo_ataque);
                                camera.line4(pos_pintar+p,pos_destino_flecha,COLOR(84,135,255),random(0,2));
                            }else{
                                VECTOR p=VECTOR(40,0);
                                p.rotate(angulo_ataque);
                                if(!mapa.testear(pos_pintar+p,true)){
                                    VECTOR pos_f=VECTOR(1024,0);
                                    pos_f.rotate(angulo_ataque);
                                    pos_f+=pos_pintar;
                                    pos_destino_flecha=ray_cast(pos_pintar,pos_f,true,1.5);
                                    camera.line4(pos_pintar+p,pos_destino_flecha,COLOR(84,135,255),random(0,2));
                                }
                            }
                        }
                    }else if(skin!=101&&angulo_pintar_ataque== (ballesta?-45:-43) ){
                        int particula_vuelo=6;
                        int particula_choque=-1;
                        int skin_flecha=0;
                        int intermitancia=8;
                        int vel_flecha=128;

                        int cantidad_particulas_vuelo=1;
                        int random_particula_vuelo=0;
                        bool usar_angulo_particula_vuelo=true;
                        int cantidad_particulas_choque=1;
                        int random_particula_choque=0;

                        if(skin==22||skin==23){
                            skin_flecha=7;
                            vel_flecha=96;
                        }
                        if(skin==33){
                            skin_flecha=9;
                            vel_flecha=96;
                        }
                        if(skin==32){
                            particula_vuelo=4;
                            particula_choque=4;
                            skin_flecha=8;
                            intermitancia=32;
                            cantidad_particulas_vuelo=2;
                            random_particula_vuelo=1;
                            usar_angulo_particula_vuelo=false;
                            cantidad_particulas_choque=12;
                            random_particula_choque=4;
                        }
                        if(skin==13||skin==27){
                            particula_vuelo=1;
                            particula_choque=0;
                            skin_flecha=2;
                            intermitancia=32;
                        }

                        bool desaparecer=true;

                        if(acerto){

                            desaparecer=false;
                            acerto=false;
                        }

                        flechas.push_back(FLECHA(pos_pintar,pos_destino_flecha,skin_flecha,vel_flecha,particula_vuelo,particula_choque,intermitancia, desaparecer,cantidad_particulas_vuelo,random_particula_vuelo,usar_angulo_particula_vuelo,cantidad_particulas_choque,random_particula_choque,a_quien_retrocede_la_proxima_flecha));
                    }
                    if(skin_arco!=-1){
                        VECTOR p;
                        if(laser){

                            float r=84,g=135,b=255;
                            float rel=cont_uso_laser/200;
                            r*=rel;
                            g*=rel;
                            b*=rel;
                            if(r>255)r=255;
                            if(g>255)g=255;
                            if(b>255)b=255;
                            camera.pintar_siguiente=COLOR(r,g,b);
                            if(cont_uso_laser2>=200)p=VECTOR(random(-1,2),random(-1,2));

                            camera.pintar_esprite(arcos_sprites[skin_arco][1],pos_pintar+p,angulo_ataque+(derecha?180:0),false,derecha,true,4);


                            camera.pintar_siguiente=COLOR(255,255,255);

                        }

                        int anim=angulo_pintar_ataque<-43;
                        if(laser)anim=0;
                        if(ballesta||repetidora){
                            if(angulo_pintar_ataque>-44)anim=1;
                            else anim=0;
                        }

                        camera.pintar_esprite(arcos_sprites[skin_arco][anim],pos_pintar+p,angulo_ataque+(derecha?180:0),false,derecha,true,4);

                    }

                    if(usar_animacion){
                        if(laser)
                            angulo_pintar_ataque+=5.0/fps_mod;
                        else
                            angulo_pintar_ataque+=1.0/fps_mod;
                    }
                    int tiempo_terminar_ataque=-30;
                    if(repetidora){
                        if(nombre!=name)
                            tiempo_terminar_ataque=-20;
                        else
                            tiempo_terminar_ataque=-40;
                    }
                    if(laser&&nombre!=name)tiempo_terminar_ataque=10;
                    if(ballesta){
                        if(nombre!=name)
                            tiempo_terminar_ataque=10;
                        else
                            tiempo_terminar_ataque=0;
                    }

                    if(angulo_pintar_ataque>=tiempo_terminar_ataque){
                        ataque=false;
                    }
                }
                else if(skin_arco!=-1){


                    if(!laser_audio.file_name.empty()&&laser_audio.file_name!="laser_fin.ogg"){
                        laser_audio.set_file("laser_fin.ogg",false,pos_pintar);
                    }else if(!laser_audio.reproduciendo()){
                        laser_audio.set_file("",false,pos_pintar);
                    }


                    if(pintar_detras){
                        int angulo=0;
                        VECTOR p;
                        bool flip=!derecha;

                        if(repetidora||ballesta){
                            p.y+=36;
                            p.x+=derecha?28:-28;
                            angulo=derecha?-90:90;
                        }

                        if(laser){
                            p.y-=36;
                            p.x+=derecha?28:-28;
                            angulo=derecha?-90:90;
                            flip=derecha;
                            float r=84,g=135,b=255;
                            float rel=cont_uso_laser/200;
                            r*=rel;
                            g*=rel;
                            b*=rel;
                            if(r>255)r=255;
                            if(g>255)g=255;
                            if(b>255)b=255;
                            camera.pintar_siguiente=COLOR(r,g,b);
                            camera.pintar_esprite(arcos_sprites[skin_arco][1],pos_pintar+p,angulo,false,flip,true,4);
                            camera.pintar_siguiente=COLOR(255,255,255);

                        }
                        camera.pintar_esprite(arcos_sprites[skin_arco][0],pos_pintar+p,angulo,false,flip,true,4);














                    }else{
                        int angulo=0;
                        VECTOR p;
                        if(repetidora)p=VECTOR(derecha?16:-16,8);
                        if(ballesta)p=VECTOR(derecha?12:-12,12);

                        if(laser){
                            angulo=derecha?-45:45;
                            float r=84,g=135,b=255;
                            float rel=cont_uso_laser/200;
                            r*=rel;
                            g*=rel;
                            b*=rel;
                            if(r>255)r=255;
                            if(g>255)g=255;
                            if(b>255)b=255;
                            camera.pintar_siguiente=COLOR(r,g,b);
                            camera.pintar_esprite(arcos_sprites[skin_arco][1],pos_pintar,angulo,false,derecha,true,4);
                            camera.pintar_siguiente=COLOR(255,255,255);
                        }
                        camera.pintar_esprite(arcos_sprites[skin_arco][0],pos_pintar+p,angulo,false,derecha,true,4);
                    }
                }
            }
            if(falsear_camara_anim_golpeado)
                camera.anim_golpeado=false;
        }
    }
    VECTOR retroceso=VECTOR(-9999,-9999);
    bool vel_retroceso=false;
    bool teletransportar_si_esta_lejos=true;
    float vel_animacion_reespawn=0;
    int animacion_portal=0;
    int cont_animacion_portal=0;
    bool comprobar_si_montura_esta_en_el_agua=true;
    bool en_el_agua=false;
    bool usar_descuadre=true;
    inline void pintar(bool usar_animacion=true,bool es_el_player_de_la_montura=false,bool es_una_montura=false){

        if(vida<=0)return;
        int descuadre=skines_que_tienen_descuadre_en_y[skin];
        if(descuadre&&usar_descuadre){
            usar_descuadre=false;
            VECTOR a_pos=pos_pintar;
            pos_pintar.y-=descuadre;

            pintar(usar_animacion,es_el_player_de_la_montura,es_una_montura);

            pos_pintar=a_pos;
            if((pos_pintar-pos).get_magnitude()>64)
                pos_pintar=pos;

            usar_descuadre=true;
            return;
        }

        if(animacion_reespawn>0){
            VECTOR a_pintar=pos_pintar;
            animacion_reespawn-=vel_animacion_reespawn+=(0.5/fps_mod);
            if(animacion_reespawn<=0){
                animacion_reespawn=-1;
                vel_animacion_reespawn=0;
                add_particula(pos_pintar+VECTOR(0,obtener_altura_de_sprite(player_sprites[skin][0])-64),12,false,0,false);
            }
            cont_animacion_portal+=anim_inc;
            if(cont_animacion_portal>=2){
                cont_animacion_portal=0;
                animacion_portal++;
            }
            if(animacion_portal<frames_animacion_portal.size()){
                camera.pintar_esprite(img_portal[frames_animacion_portal[animacion_portal]],pos_pintar-VECTOR(0,64),0,0,false,false,4);
            }
            camera.set_clipping(pos_pintar-VECTOR(64,64),VECTOR(128,1024));

            pos_pintar.y-=animacion_reespawn;
            float a_animacion=animacion_reespawn;
            animacion_reespawn=0;
            teletransportar_si_esta_lejos=false;
            pintar(usar_animacion,es_el_player_de_la_montura,es_una_montura);
            teletransportar_si_esta_lejos=true;
            al_reset_clipping_rectangle();


            pos_pintar=a_pintar;
            if((pos_pintar-pos).get_magnitude()>64)
                pos_pintar=pos;
            animacion_reespawn=a_animacion;
            return;
        }else if(animacion_reespawn==-1){
            cont_animacion_portal+=anim_inc;
            if(cont_animacion_portal>=2){
                cont_animacion_portal=0;
                animacion_portal++;
            }
            if(animacion_portal<frames_animacion_portal.size()){
                camera.pintar_esprite(img_portal[frames_animacion_portal[animacion_portal]],pos_pintar-VECTOR(0,64),0,0,false,false,4);
            }else{

                cont_animacion_portal=0;
                animacion_portal=0;
                animacion_reespawn=0;
            }
        }

        if(retroceso.x!=-9999&&retroceso.y!=-9999){
            float d=retroceso.get_magnitude();
            if(vel_retroceso){
                d-=2.0/fps_mod;
            }else{
                d+=4.0/fps_mod;
                if(d>=12)vel_retroceso=true;
            }
            if(d<=0){
                vel_retroceso=false;
                retroceso=VECTOR(-9999,-9999);
            }else{
                retroceso.normalize();
                retroceso.multiply(d);


                pos_pintar+=retroceso;
                VECTOR a_retroceso=retroceso;
                retroceso=VECTOR(-9999,-9999);
                pintar(usar_animacion,es_el_player_de_la_montura,es_una_montura);
                retroceso=a_retroceso;
                pos_pintar-=retroceso;
                if((pos_pintar-pos).get_magnitude()>64)
                    pos_pintar=pos;
                return;
            }
        }
        if(skin_montura!=-1){
            if(comprobar_si_montura_esta_en_el_agua&&skin_montura==91){
                comprobar_si_montura_esta_en_el_agua=false;
                VECTOR pos_comprobar_agua1=pos_pintar;
                VECTOR pos_comprobar_agua2=pos_pintar;
                VECTOR pos_comprobar_agua3=pos_pintar;
                pos_comprobar_agua1+=VECTOR(colisiones[skin_montura].x/2,colisiones[skin_montura].y/2);
                pos_comprobar_agua2+=VECTOR(-colisiones[skin_montura].x/2,colisiones[skin_montura].y/2);
                pos_comprobar_agua3+=VECTOR(0,colisiones[skin_montura].y/2);


                pos_comprobar_agua1=mapa.get_tile_pos(pos_comprobar_agua1);
                pos_comprobar_agua2=mapa.get_tile_pos(pos_comprobar_agua2);
                pos_comprobar_agua3=mapa.get_tile_pos(pos_comprobar_agua3);

                VECTOR a_pos=pos_pintar;
                en_el_agua=tile_es_agua_per_no_puente(mapa.get_tile(pos_comprobar_agua1.x,pos_comprobar_agua1.y))&&tile_es_agua_per_no_puente(mapa.get_tile(pos_comprobar_agua2.x,pos_comprobar_agua2.y))&&tile_es_agua_per_no_puente(mapa.get_tile(pos_comprobar_agua3.x,pos_comprobar_agua3.y));

                if(en_el_agua){
                    pos_pintar.y+=14;
                }
                pintar(usar_animacion,es_el_player_de_la_montura,es_una_montura);
                if(en_el_agua)
                    camera.pintar_esprite(particulas_sprites[14][mapa.animacion],pos_pintar,0,false,derecha,true,4);

                pos_pintar=a_pos;
                if((pos_pintar-pos).get_magnitude()>64)
                    pos_pintar=pos;
                comprobar_si_montura_esta_en_el_agua=true;
                return;
            }

            mele=false;
            int a_skin=skin;
            a_montura=skin_montura;
            VECTOR a_pos_pintar=pos_pintar;
            skin_montura=-1;


            if(!ataque){
                pos_pintar+=get_altura_por_montura_para_animacion();
                pintar_equipamiento(usar_animacion,false,true);
                pos_pintar=a_pos_pintar;
            }
            pintar(usar_animacion,true);
            pos_pintar=a_pos_pintar;
            skin=a_montura;
            if(en_el_agua){
                camera.set_clipping((pos_pintar-VECTOR(0,14))-VECTOR(300,564),VECTOR(600,564+(colisiones[a_montura].y/2)));
            }
            pintar(false,false,true);
            al_reset_clipping_rectangle();
            skin=a_skin;
            skin_montura=a_montura;
            a_montura=-1;



            if(ataque){
                pos_pintar+=get_altura_por_montura_para_animacion();
                pintar_equipamiento(usar_animacion,false,true);
                pos_pintar=a_pos_pintar;
            }
            pintar_efectos2();

            return;
        }

        if(is_mob){
            if(skin==10){
                skin_espada=0;
                skin_arco=0;
            }
            if(skin==85){
                skin_espada=1;
                skin_arco=1;
            }
            if(skin==86)skin_espada=13;
            if(skin==103)skin_espada=4;
            if(skin==102)skin_espada=15;
        }



#ifdef debug
        if(in_debug){
            VECTOR p1=pos_pintar,p2=pos_pintar,col=colisiones[skin];
            if(descuadre){
                p1.y+=descuadre;
                p2.y+=descuadre;
            }
            col.x=col.x/2;
            col.y=col.y/2;
            p1-=col;
            p2+=col;

            camera.rect(p1,p2,COLOR(),1);



            p1=pos;p2=pos;
            if(descuadre){
                p1.y+=descuadre;
                p2.y+=descuadre;
            }
            p1-=col;
            p2+=col;

            camera.rect(p1,p2,COLOR(),1);

            camera.line(pos,pos_pintar,COLOR(0,0,0),1);
        }
#endif // debug

        if(controles_sencillos&&nombre!=name&&objetivo.empty()&&(is_mob||(pvp&&!is_team(nombre)))){
            VECTOR col=colisiones[skin];
            if(col.x<64)col.x=64;
            if(col.y<64)col.y=64;
            col+=VECTOR(12,12);
            if(
               mouse_pos.x>pos_pintar.x-(col.x/2)&&
               mouse_pos.x<pos_pintar.x+(col.x/2)&&
               mouse_pos.y>pos_pintar.y-(col.y/2)&&
               mouse_pos.y<pos_pintar.y+(col.y/2)
               ){
                objetivo=nombre;
               }
        }


        if(animacion>=(int)player_sprites[skin].size()){
            animacion=0;
        }


        if(skin==13||skin==32)mele=false;
        if(skin==31){
            pintar_ovni(usar_animacion);
            return;
        }
        if(skin==28){
            pintar_golem(usar_animacion);
            return;
        }
        if(skin==14){
            pintar_torreta(usar_animacion);
            return;
        }
        if(skin==15){
            pintar_mina(usar_animacion);
            return;
        }
        if(anim_ser_golpeado){
            if(!es_una_montura)
                anim_ser_golpeado-=anim_inc;
            camera.anim_golpeado=true;
        }


        if(skin==20||
           skin==21||
           skin==12||
           skin==16||
           skin==19||
           skin==25||
           skin==26||
           skin==36||
           skin==83||
           skin==84||
           skin==87||
           skin==99||
           skin==114||
           skin==115||


           skin==37)is_slime=true;
        else if(skin==24){if(!ataque)is_slime=random(0,1);}
        else is_slime=false;

        if(teletransportar_si_esta_lejos&&(pos_pintar-pos).get_magnitude()>64)
            pos_pintar=pos;


        if(usar_animacion&&anim_inc)cont_animacion+=caminando?2:1;
        if(cont_animacion>10){
            cont_animacion=0;
            animacion++;
            parpadeando=false;
            if(animacion>1){
                animacion=0;
            }
            if(animacion==0){
                cont_parpadeando+=anim_inc;
                if(cont_parpadeando>max_cont_parpadeo){
                    cont_parpadeando=0;
                    parpadeando=true;
                    max_cont_parpadeo=random(5,10);
                }
            }
        }
        if(es_el_player_de_la_montura)pos_pintar+=get_altura_por_montura_para_animacion();

        int animacion_pintar=animacion;


        if(!is_slime||!ataque){
            if(caminando&&!es_el_player_de_la_montura)
                animacion_pintar+=2;
            if(parpadeando&&animacion==0&&skin!=24/*escorpion no parpadea*/){
                if(caminando&&!es_el_player_de_la_montura)
                    animacion_pintar+=3;
                else
                    animacion_pintar+=4;
            }
            if(skin==24&&angulo_pintar_ataque<0&&ataque/*escorpion usa las imagenes de parpadeo para las de ataque*/){
                animacion_pintar=4;
                animacion=0;
                cont_animacion=0;
            }
        }else{

            if(angulo_pintar_ataque<0)angulo_pintar_ataque=0;
            cont_animacion+=anim_inc;
            if(cont_animacion>5){
                cont_animacion=0;
                angulo_pintar_ataque++;
                if(angulo_pintar_ataque==1){
                    if(is_slime&&!mele){
                        int particula_vuelo=6;
                        int particula_choque=-1;
                        int skin_flecha=0;
                        int intermitancia=8;
                        int vel_flecha=128;

                        int cantidad_particulas_vuelo=1;
                        int random_particula_vuelo=0;
                        bool usar_angulo_particula_vuelo=true;
                        int cantidad_particulas_choque=1;
                        int random_particula_choque=0;

                        if(skin==20||skin==12||skin==83||skin==84){
                            particula_vuelo=9;
                            skin_flecha=6;
                        }
                        if(skin==19||skin==21){
                            particula_vuelo=8;
                            skin_flecha=5;
                        }

                        bool desaparecer=true;
                        if(acerto){
                            desaparecer=false;
                            acerto=false;
                        }
                        flechas.push_back(FLECHA(pos_pintar,pos_destino_flecha,skin_flecha,vel_flecha,particula_vuelo,particula_choque,intermitancia, desaparecer,cantidad_particulas_vuelo,random_particula_vuelo,usar_angulo_particula_vuelo,cantidad_particulas_choque,random_particula_choque,a_quien_retrocede_la_proxima_flecha));
                    }
                }
                if(angulo_pintar_ataque==3){
                    ataque=false;
                    angulo_pintar_ataque=2;
                }
            }
            animacion_pintar=angulo_pintar_ataque+7;
        }


        pintar_efectos1(usar_animacion,es_una_montura);
        for(char e:efectos){
            switch(e){
                case efecto_hielo:
                    camera.pintar_siguiente=COLOR(0,162,232);
                    break;
                case efecto_fuego:
                    camera.pintar_siguiente=COLOR(255,87,34);
                    break;
                case efecto_veneno:
                    camera.pintar_siguiente=COLOR(34,177,76);
                    break;
                case efecto_electricidad:
                    if(!es_una_montura)
                        parpadeo_electricidad=!parpadeo_electricidad;
                    if(parpadeo_electricidad){
                        animacion_pintar=6;
                    }
                    break;
            }
        }



        static VECTOR posicion_aleatoria;
        if(!es_una_montura&&animacion_pintar==6){
            posicion_aleatoria=VECTOR(random(-1,1)*4,random(-1,1)*4);
        }
        camera.pintar_esprite(player_sprites[skin][animacion_pintar],
                              animacion_pintar==6?pos_pintar+posicion_aleatoria:pos_pintar
                ,0,false,derecha,true,4);


        if(animacion_pintar!=6){
            if(skin_armadura!=-1&&!es_una_montura)
                camera.pintar_esprite(armaduras_sprites[skin_armadura][animacion],pos_pintar,0,false,derecha,true,4);
            if(skin_casco!=-1&&!es_una_montura)
                camera.pintar_esprite(cascos_sprites   [skin_casco][animacion],pos_pintar,0,false,derecha,true,4);
            if(skin_escudo!=-1&&mele&&!es_una_montura)
                camera.pintar_esprite(escudos_sprites  [skin_escudo]                  ,pos_pintar,0,false,derecha,true,4);
        }


        if(!es_el_player_de_la_montura)
            pintar_equipamiento(usar_animacion,es_una_montura);


        camera.pintar_siguiente=COLOR(255,255,255);
        camera.anim_golpeado=false;
        if(!es_el_player_de_la_montura&&!es_una_montura)
            pintar_efectos2();

        pintar_cosas_basicas(usar_animacion);
    }
    inline void pintar_cosas_basicas(bool usar_animacion){
        int i=0;
        while(i<(int)flechas.size()){


            flechas[i].pintar();
            if(flechas[i].vel==0&& (!flechas[i].desaparecer_al_chocar||(flechas[i].tiempo_desaparecer-=anim_inc)<=0) ){
                Player*p=search_player(flechas[i].a_quien_retroceder_al_final);
                if(p){
                    p->anim_ser_golpeado=4;
                }
                flechas.erase(flechas.begin()+i);
            }else i++;
        }

        string nombre_p=nombre;
        if(nombre[0]=='_'){
            if(!en_tutorial)
                is_mob=true;
            int ii=1;
            if(nombre[1]=='_'){
                is_subdit=true;
                ii++;
            }else{
                is_subdit=false;
            }
            nombre_p.clear();
            for(int i=ii;i<(int)nombre.size();i++){
                if(nombre[i]=='_')break;
                nombre_p.push_back(nombre[i]=='-'?' ':nombre[i]);
            }

        }else{
            if(!en_tutorial)
                is_mob=false;
            is_subdit=false;
        }
#ifdef debug
        if(in_debug){
            nombre_p=nombre;
            nombre_p+=" (skin "+itostr(skin)+")";
        }
#endif // debug


        COLOR text_color=COLOR(255,255,255);
        if(is_mob&&!is_subdit)text_color=COLOR(255,242,0);
        else{
            if(team!=nombre)text_color=COLOR(0,162,232);
            if(nombre!=name&&nombre==my_team)text_color=COLOR(63,72,204);
        }
        if(nombre==objetivo)text_color=COLOR(255,127,39);
        if(nombre==objetivo_ataque)text_color=COLOR(237,28,36);
        int altura_extra=20;
        int ancho_barra=100;
        if(skin==28){ancho_barra=200;altura_extra+=80;}


        if(wiew=="main"&&usar_animacion)camera.text(VECTOR(pos_pintar.x,pos_pintar.y-64-altura_extra),text_color,16,nombre_p+" lv-"+itostr(level));



        if(!is_subdit&&usar_animacion&&mostrar_barras_de_vida){
            float life=(float)vida/vida_max;
            COLOR color_barra(53,137,3);

            if(life<0.75)color_barra=COLOR(255,201,14);
            if(life<0.5)color_barra=COLOR(255,127,39);
            if(life<0.25)color_barra=COLOR(237,28,36);
            if(nombre==name){
                camera.frect(VECTOR(pos_pintar.x-((ancho_barra/2)+2),pos_pintar.y-62-altura_extra),
                             VECTOR(pos_pintar.x+((ancho_barra/2)+2),pos_pintar.y-78-4-altura_extra),COLOR(0,0,0));
                camera.frect(VECTOR(pos_pintar.x-(ancho_barra/2),pos_pintar.y-64-4-altura_extra),
                             VECTOR(pos_pintar.x-(ancho_barra/2)+( ((float)vida/vida_max )*ancho_barra ),pos_pintar.y-76-4-altura_extra),color_barra);
                camera.frect(VECTOR(pos_pintar.x-(ancho_barra/2),pos_pintar.y-64-altura_extra),
                             VECTOR(pos_pintar.x-(ancho_barra/2)+( ((float)mi_mana/mi_mana_max)*ancho_barra ),pos_pintar.y-64-4-altura_extra),COLOR(0,92,198));

            }else{
                camera.frect(VECTOR(pos_pintar.x-((ancho_barra/2)+2),pos_pintar.y-62-altura_extra),
                             VECTOR(pos_pintar.x+((ancho_barra/2)+2),pos_pintar.y-78-altura_extra),COLOR(0,0,0));
                camera.frect(VECTOR(pos_pintar.x-(ancho_barra/2),pos_pintar.y-64-altura_extra),
                             VECTOR(pos_pintar.x-(ancho_barra/2)+( ((float)vida/vida_max )*ancho_barra ),pos_pintar.y-76-altura_extra),color_barra);

            }

        }

        pintar_mensaje(usar_animacion);
    }
};


map<string,Player>players;

Player*search_player(string n){
    if(n.empty()||players.find(n)==players.end())return nullptr;
    return &players[n];
}
vector<VECTOR>ruta_del_jugador;


#endif // PLAYER_H_INCLUDED
