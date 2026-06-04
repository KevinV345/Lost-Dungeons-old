#ifndef MAPA_H_INCLUDED
#define MAPA_H_INCLUDED


void revisar_musica();
void revisar_luz_de_mapa(){
    if(name_mapa=="tumba"){
        luz_natural=COLOR(0,0,0);
        day=false;
    }
    else if(name_mapa=="boss3"||name_mapa=="boss2"||name_mapa=="mapa3"||name_mapa=="tutorial"){
        luz_natural=luz_natural_noche;
        day=false;
    }
}
bool bool_ray_cast(VECTOR posi,VECTOR posf,bool camina_sobre_el_agua,float precision);

string comprimir_niebla(string str){
    string r;
    if(str.empty())return "";
    r.push_back(str[0]);
    char c=str[0];
    int cont=0;
    for(int i=0;i<(int)str.size();i++){
        if(str[i]==c){
            cont++;
        }else{
            r+=itostr(cont)+" ";
            cont=1;
            c=str[i];
        }
    }
    r+=itostr(cont)+" ";
    return r;
}
string encriptar(string frase, string clave);
map<string,string>mision_to_npc;
void load_mision_to_npc(){
    string f=encriptar((load_file(app_data_path+"misions.dat")),"1a2b3c4d");
    vector<string>v=split(f,'\n');
    for(int i=0;i<v.size();i+=2){
        mision_to_npc[v[i]]=v[i+1];
    }
}
void save_mision_to_npc(){
    string f;
    for(auto&p:mision_to_npc){
        f+=p.first+"\n";
        f+=p.second+"\n";
    }
    save_file(app_data_path+"misions.dat",encriptar(f,"1a2b3c4d"));
}
string descomprimir_niebla(string str){
    string r;
    if(str.empty())return "";
    char c=str[0];
    string buf;
    for(int i=1;i<(int)str.size();i++){
        if(str[i]==' '){
            int num=strtoi(buf);
            buf.clear();
            for(int j=0;j<num;j++)
                r.push_back(c);
            c=(c=='1'?'0':'1');
        }else{
            buf.push_back(str[i]);
        }
    }
    if(!buf.empty()){
        int num=strtoi(buf);
        buf.clear();
        for(int j=0;j<num;j++)
            r.push_back(c);
    }
    return r;
}
VECTOR wall_seleccionada=VECTOR(-9999,-9999);
class MAPA{
public:
    VECTOR minimap_pos;
    bool direccion_de_viento;
    bool minimapa_a_color=true;
    vector<vector<short>>tile;
    vector<vector<short>>wall;

    vector<vector<bool>>niebla;
    inline short get_tile(int x, int y){
        if(x<0)return 6;
        if(x>(int)tile.size())return 6;
        if(y<0)return 6;
        if(y>(int)tile[x].size())return 6;
        return tile[x][y];
    }
    inline short get_wall(int x, int y){
        if(x<0)return 0;
        if(x>(int)wall.size())return 0;
        if(y<0)return 0;
        if(y>(int)wall[x].size())return 0;
        return wall[x][y];
    }

    VECTOR reespawn;
    int tx=1;
    int ty=1;
    int animacion=0;
    int cont_animacion=0;
    inline VECTOR get_tile_pos(VECTOR pos){
        return VECTOR((int)((pos.x+(pos.x>0?32:-32))/64),(int)((pos.y+(pos.y>0?32:-32))/64));
    }
    inline VECTOR get_tile_pos(int x,int y){
        return VECTOR((int)((x+(x>0?32:-32))/64),(int)((y+(y>0?32:-32))/64));
    }
    IMG minimapa=NULL;
    IMG minimapa_niebla=NULL;

    void carga_niebla(string name){
        string str=pio.get_value(name+"_niebla.dat");
        if(!str.empty()){
            int index=0;
            str=descomprimir_niebla(str);
            for(int i=0;i<tx;i++){
                for(int j=0;j<ty;j++){
                    niebla[i][j]=str[index++]=='1';
                }
            }
        }else{
            for(int i=0;i<tx;i++){
                for(int j=0;j<ty;j++){
                    niebla[i][j]=1;
                }
            }
        }
    }
    void guarda_niebla(string name){
        string str;
        for(int i=0;i<tx;i++){
            for(int j=0;j<ty;j++){
                str+=itostr(niebla[i][j]);
            }
        }
        pio.set_value(name+"_niebla.dat",comprimir_niebla(str));
    }


    bool cargado=false;

    vector<int>descomprimir_mapa(string str){
        int numero;
        string buf;
        vector<int> r;
        bool modo=true;
        for(char&c:str){
            if(c=='|'){
                if(!buf.empty()){
                    if(modo)
                        numero=strtoi(buf);
                    else{
                        int can=strtoi(buf);
                        for(int j=0;j<can;j++)
                            r.push_back(numero);
                    }
                    modo=!modo;
                    buf.clear();
                }
            }else buf.push_back(c);
        }
        if(!buf.empty()){
            if(modo)
                numero=strtoi(buf);
            else{
                int can=strtoi(buf);
                for(int j=0;j<can;j++)
                    r.push_back(numero);
            }
        }

        return r;
    }

    inline void carga(string path,bool guardar){
        direccion_de_viento=random(0,1)==1;

        revisar_luz_de_mapa();
        if(cargado){
            LOGI("el mapa %s pidio cargarse pero ya estaba cargado",path.c_str());
            return;
        }
        cargado=true;

        if(guardar)
            save_file(app_data_path+name_mapa+".dat",load_file(path));

        if(!a_name_mapa.empty()){
            guarda_niebla(a_name_mapa);
        }

        fstream file(path.c_str(),ios::in);




        if(!file.is_open()){
            LOGI("no se pudo cargar el mapa %s \n",path.c_str());
            return;
        }else{
            LOGI("se cargo el mapa %s\n",path.c_str());
        }
        file>>tx;
        file>>ty;
        minimap_pos=VECTOR(tx/2,ty/2);

        tile.resize(tx);
        for(int i=0;i<tx;i++)
            tile[i].resize(ty);

        wall.resize(tx);
        for(int i=0;i<tx;i++)
            wall[i].resize(ty);
        for(int i=0;i<tx;i++){
            for(int j=0;j<ty;j++){
                wall[i][j]=-1;
            }
        }
        niebla.resize(tx);
        for(int i=0;i<tx;i++)
            niebla[i].resize(ty);
        for(int i=0;i<tx;i++){
            for(int j=0;j<ty;j++){
                niebla[i][j]=1;
            }
        }
        carga_niebla(name_mapa);



        file>>reespawn.x;
        file>>reespawn.y;

        string str_tile_data;
        file>>str_tile_data;
        vector<int>tile_data=descomprimir_mapa(str_tile_data);
        int index_tile_data=0;

        for(int i=0;i<tx;i++){
            for(int j=0;j<ty;j++){
                tile[i][j]=tile_data[index_tile_data++];
            }
        }

        for(int i=0;i<tx;i++){
            for(int j=0;j<ty;j++){
                wall[i][j]=tile_data[index_tile_data++];
            }
        }

        int s=0;
        file>>s;

        adornos.resize(s);

        for(int i=0;i<(int)adornos.size();i++){
            file>>adornos[i].pos.x;
            file>>adornos[i].pos.y;
            file>>adornos[i].id;
        }
        s=0;
        file>>s;
        puntos.resize(s);
        for(int i=0;i<(int)puntos.size();i++){
            file>>puntos[i].pos.x;
            file>>puntos[i].pos.y;
            file>>puntos[i].mapa;
            string buf;
            puntos[i].es_boss=false;
            for(char&c:puntos[i].mapa){
                buf.push_back(c);
                if(buf=="boss"){
                    puntos[i].es_boss=true;
                    break;
                }
            }

        }






        s=0;
        file>>s;
        npcs.resize(s);
        for(int i=0;i<(int)npcs.size();i++){
            file>>npcs[i].pos.x;
            file>>npcs[i].pos.y;
            file>>npcs[i].id;
            if(npcs[i].id>=0){
                npcs[i].flip=false;
            }else{
                npcs[i].flip=true;
                npcs[i].id*=-1;
            }

            file>>npcs[i].nombre;
            npcs[i].nombre_mostrar="";
            npcs[i].misiones.clear();
            bool menos=false;

            string mision;
            for(char&c:npcs[i].nombre){
                if(c=='-'){
                    menos=true;
                }else{
                    if(menos){
                        mision.push_back(c);
                    }else{
                        npcs[i].nombre_mostrar.push_back(c);
                    }
                }
            }
            npcs[i].misiones=split(mision,',');





            s=0;
            file>>s;
            npcs[i].tienda_npc.resize(s);
            for(int j=0;j<(int)npcs[i].tienda_npc.size();j++){
                file>>npcs[i].tienda_npc[j].precio;
                file>>npcs[i].tienda_npc[j].item.cantidad;
                file>>npcs[i].tienda_npc[j].item.id;
            }
        }






        file.close();


        cargar_minimapa();

        revisar_musica();
        get_music(music_name);

        for(NPC&n:npcs){
            for(string&m:n.misiones){
                mision_to_npc[m]=n.nombre_mostrar;
            }
        }
        save_mision_to_npc();

    }
    inline void cargar_minimapa(){

        if(minimapa!=NULL){
            al_destroy_bitmap(minimapa);
        }
        if(minimapa_niebla!=NULL){
            al_destroy_bitmap(minimapa_niebla);
        }

        minimapa=al_create_bitmap(tx,ty);

        minimapa_niebla=al_create_bitmap(tx,ty);


        vector<COLOR>colores_tiles;
        vector<COLOR>colores_walls;

        for(int i=0;i<(int)tiles_sprites.size();i++)colores_tiles.push_back(get_color_of_bitmap(tiles_sprites[i][0]));
        for(int i=0;i<(int)walls_sprites.size();i++){
            if(i>=21&&i<=34){
                colores_walls.push_back(COLOR(76,76,76));
            }else
                colores_walls.push_back(get_color_of_bitmap(walls_sprites[i][0]));
        }

        al_lock_bitmap(minimapa,ALLEGRO_LOCK_WRITEONLY,0);
        al_set_target_bitmap(minimapa);
        #define distancia_opacidad 20
        if(minimapa_a_color){
            for(int i=0;i<tx;i++){
                for(int j=0;j<ty;j++){
                    COLOR c=colores_tiles[tile[i][j]];
                    if(wall[i][j]>=0){
                        c=colores_walls[wall[i][j]];
                    }
                    al_put_pixel(i,j,al_map_rgb(c.r,c.g,c.b));
                }
            }

            for(int i=0;i<tx;i++){
                for(int j=0;j<ty;j++){
                    if(niebla[i][j]){
                        bool medio=false;
                        float d=999;

                        for(int x=i-2;x<=i+2;x++){
                            for(int y=j-2;y<=j+2;y++){
                                bool es_niebla;
                                if(x>=0&&x<tx&&y>=0&&y<ty){
                                    es_niebla=niebla[x][y];
                                }else es_niebla=false;
                                if(!es_niebla){
                                    medio=true;
                                    float d1=distance(VECTOR(x,y),VECTOR(i,j));
                                    if(d1<d)d=d1;
                                }

                            }
                        }



                        if(medio){
                            d=floor(d + 0.5);
                            al_put_pixel(i,j,al_map_rgb(175+(20*d),175+(20*d),175+(20*d)));
                        }
                        else
                            al_put_pixel(i,j,al_map_rgb(255,255,255));

                    }
                }
            }

        }else{
            for(int i=0;i<tx;i++){
                for(int j=0;j<ty;j++){
                    if(!solid(i,j,false))
                        al_put_pixel(i,j,al_map_rgb(0,0,0));
                    else{
                        if(
                        !solid(i+1,j,false)||
                        !solid(i,j+1,false)||
                        !solid(i-1,j,false)||
                        !solid(i,j-1,false)||
                        !solid(i+1,j+1,false)||
                        !solid(i+1,j-1,false)||
                        !solid(i-1,j+1,false)||
                        !solid(i-1,j-1,false)
                        )
                            al_put_pixel(i,j,al_map_rgb(255,255,255));
                        else
                            al_put_pixel(i,j,al_map_rgb(50,50,50));
                    }
                }
            }
        }


        al_unlock_bitmap(minimapa);
        al_set_target_backbuffer(display);
        #ifdef debug
        #ifdef PC
        if(!is_dir("mapas"))mkdir("mapas");
        al_save_bitmap(((string)"mapas//"+name_mapa+".png").c_str(),minimapa);
        #endif // PC
        #endif // PC
    }
    Colision get_colision(int x,int y){
        if(x<0||x>=tx||y<0||y>=ty)return Colision();
        if(wall[x][y]>=0){
            return colisiones_mapa[wall[x][y]];
        }

        return Colision();
    }
    bool get_niebla(int x,int y){
        if(x<0||x>=tx||y<0||y>=ty)return false;
        return niebla[x][y];
    }

    inline bool solid(int x,int y,bool camina_sobre_agua){
        if(x<0||x>=tx||y<0||y>=ty)return !camina_sobre_agua;
        if(!camina_sobre_agua)
            return wall[x][y]>=0||tile_es_agua(tile[x][y]);
        else{
            return wall[x][y]>=0;
        }
    }
    bool tp_issolid(VECTOR p,bool camina_sobre_agua){
        VECTOR tp=get_tile_pos(p);
        return solid(tp.x,tp.y,camina_sobre_agua);
    }
    bool testear(VECTOR p,bool camina_sobre_agua){
        VECTOR tp=get_tile_pos(p);
        if(!solid(tp.x,tp.y,camina_sobre_agua))return false;
        Colision col=get_colision(tp.x,tp.y);
        tp.multiply(64);
        return (p.x>tp.x-col.izquierda&&
        p.y>tp.y-col.arriba&&
        p.x<tp.x+col.derecha&&
        p.y<tp.y+col.abajo);

    }
    inline void pintar1(){
        cont_animacion+=anim_inc;
        if(cont_animacion>=10){
            cont_animacion=0;
            animacion++;
            if(animacion>1){
                animacion=0;
            }
        }

        int cont_tiles=0;
        int cont_tiles_oscuras=0;
        float rel=0;
        if(day){
            for(int i=(camera.pos.x/64)-(camera.ancho_p/128)-1;i<(camera.pos.x/64)+(camera.ancho_p/128)+1;i++){
                for(int j=(camera.pos.y/64)-(camera.alto_p/128)-1;j<(camera.pos.y/64)+(camera.alto_p/128)+1;j++){
                    if(i>=0&&j>=0&&i<tx&&j<ty){
                        if(day&&!solid(i,j,false)&&bool_ray_cast(camera.pos,VECTOR(i*64,j*64),true,16)){
                            cont_tiles++;
                            if(tile[i][j]==8)cont_tiles_oscuras++;
                        }
                    }
                }
            }
            static float a_rel=0;
            rel=cont_tiles?(float)cont_tiles_oscuras/cont_tiles:0;
            if(!cont_tiles){
                rel=a_rel;
            }
            if(a_rel==-0&&rel==1){
                luz_natural=luz_natural_noche;
            }else if(a_rel==1&&rel==0){
                luz_natural=luz_natural_dia;
            }

            a_rel=rel;
        }
        for(int i=(camera.pos.x/64)-(camera.ancho_p/128)-1;i<(camera.pos.x/64)+(camera.ancho_p/128)+1;i++){
            for(int j=(camera.pos.y/64)-(camera.alto_p/128)-1;j<(camera.pos.y/64)+(camera.alto_p/128)+1;j++){
                if(i>=0&&j>=0&&i<tx&&j<ty){
                    camera.pintar_esprite(tiles_sprites[tile[i][j]][animacion],VECTOR(i*64,j*64),0,0,0,!tile_no_usa_luz(tile[i][j]),4);
                    niebla[i][j]=0;
                }else
                    camera.pintar_esprite(tiles_sprites[6][animacion],VECTOR(i*64,j*64),0,0,0,true,4);
            }
        }
        if(day){
            if(cont_tiles_oscuras){
                int dr=luz_natural_dia.r-luz_natural_noche.r;
                int dg=luz_natural_dia.g-luz_natural_noche.g;
                int db=luz_natural_dia.b-luz_natural_noche.b;

                int r=((float)luz_natural_dia.r-((float)dr*rel));
                int g=((float)luz_natural_dia.g-((float)dg*rel));
                int b=((float)luz_natural_dia.b-((float)db*rel));
                for(int i=0;i<3;i++){
                    if(luz_natural.r>r)luz_natural.r--;
                    if(luz_natural.r<r)luz_natural.r++;
                    if(luz_natural.g>g)luz_natural.g--;
                    if(luz_natural.g<g)luz_natural.g++;
                    if(luz_natural.b>b)luz_natural.b--;
                    if(luz_natural.b<b)luz_natural.b++;
                }
            }else{
                if(luz_natural.r<luz_natural_dia.r)
                    luz_natural.r++;
                if(luz_natural.g<luz_natural_dia.g)
                    luz_natural.g++;
                if(luz_natural.b<luz_natural_dia.b)
                    luz_natural.b++;
            }
        }


    }
    inline void pintar2(){
        for(IMG_PISO&p:imgs_piso)p.pintar();
        for(int i=(camera.pos.x/64)-(camera.ancho_p/128)-1;i<(camera.pos.x/64)+(camera.ancho_p/128)+1;i++){
            for(int j=(camera.pos.y/64)-(camera.alto_p/128)-1;j<(camera.pos.y/64)+(camera.alto_p/128)+1;j++){
                if(i>=0&&j>=0&&i<tx&&j<ty){
                    if(wall[i][j]>=0

                        #ifndef debug
                       &&wall[i][j]!=148
                       #else
                       &&(in_debug||wall[i][j]!=148)
                        #endif // debug
                       ){
                        IMG bmp=walls_sprites[wall[i][j]][animacion];
                        if(i==wall_seleccionada.x&&j==wall_seleccionada.y)
                            bmp=get_img_borde(bmp);
                        camera.pintar_esprite(bmp,VECTOR(i*64,j*64),0,0,0,true,4);
                    }
#ifdef debug
                    if(in_debug){
                        if(solid(i,j,true)){
                            Colision col=get_colision(i,j);
                            camera.rect(VECTOR((i*64)-col.izquierda,(j*64)-col.arriba),VECTOR((i*64)+col.derecha,(j*64)+col.abajo),COLOR(),1);
                        }

                        camera.text(VECTOR((i*64)-30,(j*64)-30),COLOR(),20,itostr(tile[i][j]),ALLEGRO_ALIGN_LEFT);
                        camera.text(VECTOR((i*64)-30,(j*64)-10),COLOR(),20,itostr(wall[i][j]),ALLEGRO_ALIGN_LEFT);
                    }
#endif // debug
                }
            }
        }
    }
};
MAPA mapa;
void guardar_ultime_niebla(){
    mapa.guarda_niebla(name_mapa);
}

#endif // MAPA_H_INCLUDED
