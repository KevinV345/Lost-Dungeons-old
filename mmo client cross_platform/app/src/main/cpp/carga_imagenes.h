#ifndef CARGA_IMAGENES_H_INCLUDED
#define CARGA_IMAGENES_H_INCLUDED


IMG personaje_guia;
IMG personaje_herrero;
IMG personaje_granjero;
IMG personaje_maestro;
IMG personaje_alquimista;
IMG personaje_marroquinero;
IMG personaje_jose;
IMG personaje_esquimal;
IMG personaje_herrero_piedras;
IMG personaje_explorador;
IMG personaje_arqueologo;
IMG personaje_pescador;
IMG personaje_criador;
IMG personaje_joven;
IMG personaje_egipcio_1;
IMG personaje_egipcio_2;
IMG personaje_egipcio_3;
IMG personaje_egipcio_4;
IMG personaje_egipcio_5;
IMG personaje_egipcio_6;



IMG ico_telefono;
IMG ico_estrella;
IMG ico_pregunta;
IMG ico_chat;
IMG ico_mele;
IMG ico_distance;
IMG ico_settings;
IMG ico_close;
IMG ico_pincel;
IMG ico_send;
IMG ico_inventario;
IMG ico_tomar_item;
IMG ico_curar;
IMG ico_avanzar;
IMG ico_retroceder;
IMG ico_mapa;
IMG ico_refresh;
IMG ico_dinero;
IMG ico_sonidos;
IMG ico_musica;
IMG ico_facebook;
IMG ico_twiter;
IMG ico_instagram;
IMG ico_linkedin;
IMG ico_alicornio;
inline int bh(IMG img){
    return al_get_bitmap_height(img);
}
inline int bw(IMG img){
    return al_get_bitmap_width(img);
}
IMG create_shadow(float w){
    w=w/4;
    w+=1;
    IMG r1=al_create_bitmap(w-1,w-1);
    al_set_target_bitmap(r1);
    al_clear_to_color(al_map_rgba(0,0,0,0));
    al_draw_filled_circle(al_get_bitmap_width(r1)/2,al_get_bitmap_height(r1)/2,al_get_bitmap_width(r1)/2,al_map_rgba(0,0,0,125));
    IMG r2=al_create_bitmap(w*4,w*2);
    al_set_target_bitmap(r2);
    al_draw_scaled_bitmap(r1,0,0,al_get_bitmap_width(r1),al_get_bitmap_height(r1),0,0,al_get_bitmap_width(r2),al_get_bitmap_height(r2),0);


    al_destroy_bitmap(r1);
    al_set_target_backbuffer(display);
    return r2;
}
#define escala_punteros 2
inline void carga_imagenes(){
    personaje_guia=load_img("res/characters/0.png");
    personaje_herrero=load_img("res/characters/1.png");
    personaje_granjero=load_img("res/characters/2.png");
    personaje_maestro=load_img("res/characters/3.png");
    personaje_alquimista=load_img("res/characters/4.png");
    personaje_marroquinero=load_img("res/characters/5.png");
    personaje_jose=load_img("res/characters/6.png");
    personaje_esquimal=load_img("res/characters/7.png");
    personaje_herrero_piedras=load_img("res/characters/8.png");
    personaje_explorador=load_img("res/characters/9.png");
    personaje_arqueologo=load_img("res/characters/10.png");
    personaje_pescador=load_img("res/characters/11.png");
    personaje_criador=load_img("res/characters/12.png");
    personaje_joven=load_img("res/characters/13.png");

    personaje_egipcio_1=load_img("res/characters/14.png");
    personaje_egipcio_2=load_img("res/characters/15.png");
    personaje_egipcio_3=load_img("res/characters/16.png");
    personaje_egipcio_4=load_img("res/characters/17.png");
    personaje_egipcio_5=load_img("res/characters/18.png");
    personaje_egipcio_6=load_img("res/characters/19.png");


    IMG bmp_player_sprites1=load_img        ("res/0.png");
    IMG bmp_player_sprites2=load_img        ("res/20.png");
    IMG bmp_player_sprites3=load_img        ("res/25.png");


    IMG bmp_tiles_sprites=load_img         ("res/1.png");
    IMG bmp_flechas_sprites=load_img       ("res/2.png");
    IMG bmp_items_sprites=load_img         ("res/3.png");
    IMG bmp_escudos_sprites=load_img       ("res/4.png");
    IMG bmp_espadas_sprites=load_img       ("res/5.png");
    IMG bmp_arcos_sprites=load_img         ("res/6.png");
    IMG bmp_cascos_sprites=load_img        ("res/7.png");
    IMG bmp_armaduras_sprites=load_img     ("res/8.png");
    IMG bmp_walls_sprites=load_img         ("res/9.png");
    IMG bmp_adornos=load_img               ("res/10.png");
    espadas_giratorias=load_img            ("res/11.png");
    IMG bmp_campos_de_fuerza=load_img      ("res/12.png");
    IMG bmp_golem=load_img                 ("res/13.png");
    IMG bmp_particulas_sprites=load_img    ("res/14.png");
    roto_piso=load_img                     ("res/15.png");
    IMG bmp_espadas_efecto_sprites=load_img("res/16.png");
    bmp_zona                      =load_img("res/17.png");
    laser_bmp                     =load_img("res/18.png");
    //ghghjghgjhgjhgjhg
    IMG luciernag                 =load_img("res/21.png");
    IMG bmp_lanza_efecto          =load_img("res/22.png");
    IMG bmp_magual_efecto         =load_img("res/23.png");
    IMG bmp_marcadores            =load_img("res/24.png");
    IMG bmp_portal                =load_img("res/26.png");

    IMG bmp_efectos_espada        =load_img("res/27.png");
    IMG bmp_efectos_martillo      =load_img("res/28.png");
    IMG bmp_efectos_lanza         =load_img("res/29.png");
    IMG bmp_punteros              =load_img("res/35.png",escala_punteros);


    img_portal=new_img_h(bmp_portal,32,32,0,0,8);


    portada=load_img("res/portada.png");
    bmp_titulo=load_img("res/title.png");


    ico_chat=load_img      ("res/icons/1.png");
    ico_distance=load_img  ("res/icons/2.png");
    ico_mele=load_img      ("res/icons/3.png");
    ico_settings=load_img  ("res/icons/4.png");
    ico_close=load_img     ("res/icons/5.png");
    ico_send=load_img      ("res/icons/6.png");
    ico_inventario=load_img("res/icons/7.png");
    ico_tomar_item=load_img("res/icons/8.png");
    ico_curar     =load_img("res/icons/9.png");
    ico_retroceder=load_img("res/icons/10.png");
    ico_avanzar   =load_img("res/icons/11.png");
    ico_mapa      =load_img("res/icons/12.png");
    ico_pincel    =load_img("res/icons/13.png");
    ico_pregunta  =load_img("res/icons/14.png");
    ico_estrella  =load_img("res/icons/15.png");
    ico_refresh   =load_img("res/icons/16.png");
    ico_dinero    =load_img("res/icons/17.png");
    ico_musica    =load_img("res/icons/18.png");
    ico_sonidos   =load_img("res/icons/19.png");
    ico_instagram =load_img("res/icons/20.png");
    ico_facebook  =load_img("res/icons/21.png");
    ico_twiter    =load_img("res/icons/22.png");
    ico_linkedin  =load_img("res/icons/23.png");
    ico_telefono  =load_img("res/icons/24.png");
    ico_alicornio =load_img("res/icons/25.png");



    int c_player_sprites=    bh(bmp_player_sprites1)   /32;
    int c_adornos_sprites=   bh(bmp_adornos)           /32;
    int c_espadas_sprites=   bw(bmp_espadas_sprites)   /8;
    int c_arcos_sprites=     bw(bmp_arcos_sprites)     /32;
    int c_cascos_sprites=    bw(bmp_cascos_sprites)    /32;
    int c_armaduras_sprites= bw(bmp_armaduras_sprites) /32;
    int c_escudos_sprites=   bw(bmp_escudos_sprites)   /32;
    int c_tiles_sprites=     bw(bmp_tiles_sprites)     /16;
    int c_walls_sprites=     bw(bmp_walls_sprites)     /16;
    int c_particulas_sprites=bh(bmp_particulas_sprites)/32;
    int c_items_sprites =    bw(bmp_items_sprites)     /16;
    int c_flechas_sprites =  bw(bmp_flechas_sprites)   /32;
    int c_campos_sprites  =  bw(bmp_campos_de_fuerza)   /32;



    efectos_espada=new_img_h(bmp_efectos_espada,5,10,0,0,3);

    efectos_martillo=new_img_h(bmp_efectos_martillo,7,7,0,0,3);
    efectos_lanza=new_img_h(bmp_efectos_lanza,5,7,0,0,3);


    for(int i=0;i<c_player_sprites;i++){
        if(i==28){
            //golem
            player_sprites.push_back(new_img_h(bmp_golem,100,100,0,0,10));
            //golem
        }
        else player_sprites.push_back(new_img_h(bmp_player_sprites1,32,32,i,0,9));
    }
    c_player_sprites=    bh(bmp_player_sprites2)   /32;

    for(int i=0;i<c_player_sprites;i++){
        player_sprites.push_back(new_img_h(bmp_player_sprites2,32,32,i,0,6));
    }

    c_player_sprites=    bh(bmp_player_sprites3)   /32;

    for(int i=0;i<c_player_sprites;i++){
        player_sprites.push_back(new_img_h(bmp_player_sprites3,32,32,i,0,9));
    }


    vector<int>skines_que_son_para_el_jugador={
        2,5,9,18,29,30,38,39,40,
        41,42,43,44,45,46,47,48,49,50,
        51,52,53,54,55,56,57,58,59,60,
        61,62,63,64,65,66,67,68,69,70,
        71,72,73,74,75,76,77,78,79,80
    };
    /*
    IMG skines=al_create_bitmap(70*128,128);
    al_set_target_bitmap(skines);
    al_clear_to_color(al_map_rgb(255,0,255));
    al_set_target_backbuffer(display);
    int x=4;
    */
    for(int i=0;i<(int)player_sprites.size();i++){
        prev_skines.push_back(centrar_bitmap( al_clone_bitmap(player_sprites[i][0])));
        //al_save_bitmap(((string)"skines//"+itostr(i)+".png").c_str(),player_sprites[i][0]);
        /*if(i!=0&&find(skines_que_son_para_el_jugador.begin(),skines_que_son_para_el_jugador.end(),i)==skines_que_son_para_el_jugador.end())continue;

        al_set_target_bitmap(skines);
        al_draw_bitmap(prev_skines[prev_skines.size()-1],x,128-al_get_bitmap_height(prev_skines[prev_skines.size()-1]),0);
        x+=al_get_bitmap_width(prev_skines[prev_skines.size()-1])+4;
        al_set_target_backbuffer(display);
        */
    }
    //al_save_bitmap("skines.png",skines);


    al_set_target_backbuffer(display);


    for(int i=0;i<c_particulas_sprites;i++){
        particulas_sprites.push_back(new_img_h(bmp_particulas_sprites,32,32,i,0,5));
    }
    for(int i=0;i<c_espadas_sprites;i++){
        if(i==15){
            espadas_sprites.push_back(new_img_v(bmp_espadas_sprites,8,32,i,0,1));
            espadas_sprites[i].push_back(espadas_sprites[i][0]);
            espadas_sprites[i].push_back(espadas_sprites[i][0]);
        }
        else if(es_lanza(i))
            espadas_sprites.push_back(new_img_v(bmp_espadas_sprites,8,32,i,0,1));
        else{
            if(es_magual(i)){



                vector<IMG>magual_esprites;
                for(int j=0;j<3;j++){

                    magual_esprites.push_back(get_portion_of_img(bmp_espadas_sprites,i*8,(j*21)+0,5,12));



                    IMG bola=get_portion_of_img(bmp_espadas_sprites,i*8,(j*21)+7 ,5,5);
                    IMG cadena=get_portion_of_img(bmp_espadas_sprites,i*8,(j*21)+12,1,2);
                    IMG mango=get_portion_of_img(bmp_espadas_sprites,i*8,(j*21)+14,1,7);



                    IMG buf=al_create_bitmap(10,30);
                    al_set_target_bitmap(buf);
                    al_clear_to_color(al_map_rgba(0,0,0,0));
                    al_draw_bitmap(bola,5,25,0);
                    al_draw_bitmap(mango,0,0,0);
                    for(int y=0;y<9;y++){
                        int x=1;
                        switch(y){
                            case 0:x=1;break;
                            case 1:x=1;break;
                            case 2:x=2;break;
                            case 3:x=2;break;
                            case 4:x=3;break;
                            case 5:x=3;break;
                            case 6:x=4;break;
                            case 7:x=5;break;
                            case 8:x=6;break;
                        }


                        al_draw_bitmap(cadena,x,7+(y*2),0);
                    }
                    al_set_target_backbuffer(display);
                    magual_esprites.push_back(buf);
                    buf=al_create_bitmap(5,18);
                    al_set_target_bitmap(buf);
                    al_clear_to_color(al_map_rgba(0,0,0,0));
                    al_draw_bitmap(bola,0,13,0);
                    al_draw_bitmap(mango,2,0,0);
                    for(int y=0;y<3;y++){
                        al_draw_bitmap(cadena,2,7+(y*2),0);
                    }
                    al_set_target_backbuffer(display);
                    magual_esprites.push_back(buf);
                    al_destroy_bitmap(bola);
                    al_destroy_bitmap(mango);
                    al_destroy_bitmap(cadena);


                }
                espadas_sprites.push_back(magual_esprites);





            }else
                espadas_sprites.push_back(new_img_v(bmp_espadas_sprites,8,16,i,0,3));
        }
    }

    for(int i=0;i<c_arcos_sprites;i++){
        arcos_sprites.push_back(new_img_v(bmp_arcos_sprites,32,32,i,0,1));
    }

    for(int i=0;i<c_cascos_sprites;i++){
        cascos_sprites.push_back(new_img_v(bmp_cascos_sprites,32,32,i,0,1));
    }
    for(int i=0;i<c_armaduras_sprites;i++){
        armaduras_sprites.push_back(new_img_v(bmp_armaduras_sprites,32,32,i,0,1));
    }

    for(int i=0;i<c_tiles_sprites;i++){
        tiles_sprites.push_back(new_img_v(bmp_tiles_sprites,16,16,i,0,1));
    }
    for(int i=0;i<c_walls_sprites;i++){
        walls_sprites.push_back(new_img_v(bmp_walls_sprites,16,16,i,0,1));
    }

    int indice=0;
    while(indice<c_adornos_sprites){
        adornos_sprites.push_back(new_img_h(bmp_adornos,32,32,indice,0,1));
        indice++;
        if(indice==34){
            IMG costilla1=load_img("res/30.png");
            IMG costilla2=load_img("res/31.png");
            IMG cabeza=load_img("res/32.png");
            adornos_sprites.push_back({cabeza,cabeza});
            adornos_sprites.push_back({costilla1,costilla1});
            adornos_sprites.push_back({costilla2,costilla2});
            adornos_sprites.push_back({load_img("res/33.png"),load_img("res/34.png")});
        }
    }


    items_sprites=new_img_h(bmp_items_sprites,16,16,0,0,c_items_sprites);




    escudos_sprites=new_img_h(bmp_escudos_sprites,32,32,0,0,c_escudos_sprites);
    espadas_efecto_sprites=new_img_h(bmp_espadas_efecto_sprites,32,32,0,0,3);

    lanza_efecto_sprites=new_img_h(bmp_lanza_efecto,7,19,0,0,4);
    magual_efecto_sprites=new_img_h(bmp_magual_efecto,32,32,0,0,4);


    flechas_sprites=new_img_h(bmp_flechas_sprites,32,32,0,0,c_flechas_sprites);
    campo_de_fuerza=new_img_h(bmp_campos_de_fuerza,32,32,0,0,c_campos_sprites);
    for(int i=0;i<c_items_sprites;i++){
        items_sprites[i]=centrar_bitmap(items_sprites[i]);
    }
    for(int i=0;i<(int)particulas_sprites.size();i++){
        int j=0;
        while(j<(int)particulas_sprites[i].size()){
            if(bitmap_is_empty(particulas_sprites[i][j])){
                al_destroy_bitmap(particulas_sprites[i][j]);
                particulas_sprites[i].erase(particulas_sprites[i].begin()+j);
            }else{
                j++;
            }
        }
    }

    luciernaga=new_img_h(luciernag,2,2,0,0,1);

    marcadores=new_img_h(bmp_marcadores,16,16,0,0,3);


    punteros_minimapa.push_back(new_img_h(bmp_punteros,5*escala_punteros,7*escala_punteros,0,0,8));
    punteros_minimapa.push_back(new_img_h(bmp_punteros,5*escala_punteros,7*escala_punteros,1,0,8));


    al_destroy_bitmap(bmp_punteros);
    al_destroy_bitmap(luciernag);
    al_destroy_bitmap(bmp_player_sprites1);
    al_destroy_bitmap(bmp_player_sprites2);
    al_destroy_bitmap(bmp_player_sprites3);
    al_destroy_bitmap(bmp_espadas_sprites);
    al_destroy_bitmap(bmp_arcos_sprites);
    al_destroy_bitmap(bmp_espadas_efecto_sprites);
    al_destroy_bitmap(bmp_tiles_sprites);
    al_destroy_bitmap(bmp_walls_sprites);
    al_destroy_bitmap(bmp_flechas_sprites);
    al_destroy_bitmap(bmp_particulas_sprites);
    al_destroy_bitmap(bmp_cascos_sprites);
    al_destroy_bitmap(bmp_armaduras_sprites);
    al_destroy_bitmap(bmp_escudos_sprites);
    al_destroy_bitmap(bmp_items_sprites);
    al_destroy_bitmap(bmp_adornos);
    al_destroy_bitmap(bmp_golem);
    al_destroy_bitmap(bmp_marcadores);

    al_destroy_bitmap(bmp_efectos_espada);
    al_destroy_bitmap(bmp_efectos_lanza);
    al_destroy_bitmap(bmp_efectos_martillo);






    colisiones.resize(player_sprites.size());
    for(int i=0;i<(int)colisiones.size();i++){
        if(find(skines_que_son_para_el_jugador.begin(),skines_que_son_para_el_jugador.end(),i)==skines_que_son_para_el_jugador.end()){
            colisiones[i].x=calcular_colision_x(player_sprites[i][0])*4;
            colisiones[i].y=calcular_colision_y(player_sprites[i][0])*4;
            if(
               i!=28&&
               i!=20&&
               i!=21&&
               !es_montura(i)){
                if(colisiones[i].x>56)colisiones[i].x=56;
                if(colisiones[i].y>56){
                    skines_que_tienen_descuadre_en_y[i]=(colisiones[i].y-56)/2;
                    colisiones[i].y=56;
                }
            }
        }else{
            colisiones[i]=colisiones[0];
        }
    }

    /*sombras*/
    map<int,IMG>cache_sombras;
    for(int i=0;i<(int)player_sprites.size();i++){
        int indice=get_ancho_of_sprite(player_sprites[i][0])*4;

        IMG s=cache_sombras[indice];
        if(s==NULL){
            cache_sombras[indice]=create_shadow(indice);
            sombras.push_back(cache_sombras[indice]);
        }else{
            sombras.push_back(s);
        }
    }

    sombra_planta=create_shadow(64);

    sombras_adornos.push_back(nullptr);
    for(int i=1;i<(int)adornos_sprites.size();i++){
        int indice=get_ancho_of_sprite(adornos_sprites[i][0])*4;
        IMG s=cache_sombras[indice];
        if(s==NULL){
            cache_sombras[indice]=create_shadow(indice);
            sombras_adornos.push_back(cache_sombras[indice]);
        }else{
            sombras_adornos.push_back(s);
        }
    }


    /*sombras*/

    /*colisiones mapa*/
    for(vector<IMG>bmp:walls_sprites){
        colisiones_mapa.push_back(Colision(bmp[0]));
    }


    /*colisiones mapa*/



    string mv=load_file(app_data_path+"music_v.txt");
    string sv=load_file(app_data_path+"sound_v.txt");
    if(!mv.empty())true_music_volume=strtof(mv);
    if(!sv.empty())volumen=strtof(sv);







}
#endif // CARGA_IMAGENES_H_INCLUDED
