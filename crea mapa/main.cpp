//-Wl,--stack,268435456
#include<string>
std::string app_data_path;
#define FPS 30
#include"base.h"
#include<bitset>
#include <iomanip>
#include "interface_android.h"
#include<iostream>
#define todas_las_tiles -999
string name;
bool notificar_ataque=false;
string a_quien;
bool pvp=true;
string tipo_accion="tile";


vector<IMG>        items_sprites;
vector<vector<IMG>>tiles_sprites;
vector<vector<IMG>>walls_sprites;
vector<vector<IMG>>        adornos_sprites;
vector<vector<IMG>>player_sprites;
vector<COLOR>colores_tiles;
vector<COLOR>colores_walls;
int random(int a,int b){
return  a+rand()%(b+1-a);
}
vector<int> tiles_que_son_agua={
    6,9,11,12
};
bool tile_es_agua(int t){
    for(int i:tiles_que_son_agua){
        if(i==t)return true;
    }
    return false;
}
int c_tiles_sprites;
int c_walls_sprites;
int c_adornos_sprites;
int c_player_sprites;
int c_items_sprites;
class ADORNO{
public:
    VECTOR pos;
    int id;
    bool flip=false;
    void pintar(int animacion){
        camera.pintar_esprite(adornos_sprites[id][animacion],pos,0,flip,false,false,1,1);
    }
};
IMG minimapa;
vector<ADORNO>adornos;
class PUNTO_DE_TELETRANPRTACION{
public:
    VECTOR pos;
    string mapa;
};
vector<PUNTO_DE_TELETRANPRTACION>puntos;
class ITEM{
public:
    int id = 0;
    int cantidad = 1;
    ITEM() { }
    ITEM(int id_,int cantidad_) {
        id=id_;
        cantidad = cantidad_;
    }
};
class ITEM_TIENDA{
public:
    ITEM item;
    int precio=1;
    ITEM_TIENDA(){
        precio=1;
        item=ITEM(0,1);
    }
};
class NPC{
public:
    vector<ITEM_TIENDA>tienda;
    VECTOR pos;
    int id=0;
    string nombre="npc_sin_nombre";
    int cont_animacion;
    int animacion=0;
    bool selecionado=false;
    void pintar(){
        cont_animacion++;
        if(cont_animacion>10){
            cont_animacion=0;
            animacion++;
            if(animacion>1){
                animacion=0;
            }
        }

        if(id>0)
            camera.pintar_esprite(player_sprites[id][animacion],pos,0,0,0,selecionado,1,1);
        else
            camera.pintar_esprite(player_sprites[id*-1][animacion],pos,0,0,1,selecionado,1,1);

        camera.text(VECTOR(pos.x,pos.y-64),COLOR(255,255,255),16,nombre);

    }
};

vector<NPC>npcs;

class INFO_MOB_SPAWN{
    public:
    int x_min,y_min,x_max,y_max;
    vector<int> tiles_en_que_spawnea;
    int distancia_a_la_que_spawnea;
    vector<int>skin_mob;
    vector<int>prob_mob;
    INFO_MOB_SPAWN(){}
    INFO_MOB_SPAWN(int x_min_, int y_min_, int x_max_, int y_max_, vector<int> tiles_en_que_spawnea_,int distancia_a_la_que_spawnea_,vector<int> skin_mob_,vector<int> prob_mob_){
        x_min= x_min_;
        y_min= y_min_;
        x_max= x_max_;
        y_max= y_max_;
        tiles_en_que_spawnea= tiles_en_que_spawnea_;
        distancia_a_la_que_spawnea= distancia_a_la_que_spawnea_;
        skin_mob= skin_mob_;
        prob_mob= prob_mob_;
    }
};


string comprimir_mapa(vector<int>vec){
    string r;
    if(vec.empty())return "";
    int n=vec[0];
    int cont=0;
    for(int i=0;i<(int)vec.size();i++){
        if(vec[i]==n){
            cont++;
        }else{
            r+=itostr(n);
            r+="|"+itostr(cont)+"|";
            cont=1;
            n=vec[i];
        }
    }
    r+=itostr(n);
    r+="|"+itostr(cont)+"|";
    return r;
}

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



vector<INFO_MOB_SPAWN>zonas_de_spawn;
INFO_MOB_SPAWN zona_actual= INFO_MOB_SPAWN(-999,-999,-999,-999,{todas_las_tiles},0,{},{});
class MAPA{
public:
    VECTOR reespawn;
    int tx=350;
    int ty=200;
    int animacion=0;
    int cont_animacion=0;
    vector<vector<short>>tiles;
    vector<vector<short>>walls;
    VECTOR get_tile_pos(VECTOR pos){
        return VECTOR((pos.x+32)/64,(pos.y+32)/64);
    }
    MAPA(){
        init();
        tiles.resize(tx);
        for(int i=0;i<tx;i++)
            tiles[i].resize(ty);

        walls.resize(tx);
        for(int i=0;i<tx;i++)
            walls[i].resize(ty);

        for(int i=0;i<tx;i++){
            for(int j=0;j<ty;j++){
                walls[i][j]=-1;
            }
        }
        fstream file("datos.txt",ios::in);
        if(!file.is_open()){
            return;
        }
        file>>tx;
        file>>ty;

        file>>reespawn.x;
        file>>reespawn.y;


        string str_tile_data;
        file>>str_tile_data;
        vector<int>tile_data=descomprimir_mapa(str_tile_data);
        int index=0;
        for(int i=0;i<tx;i++){
            for(int j=0;j<ty;j++){
                tiles[i][j]=tile_data[index++];
            }
        }

        for(int i=0;i<tx;i++){
            for(int j=0;j<ty;j++){
                walls[i][j]=tile_data[index++];
            }
        }
        int s=0;
        file>>s;
        adornos.resize(s);
        for(int i=0;i<adornos.size();i++){
            file>>adornos[i].pos.x;
            file>>adornos[i].pos.y;
            file>>adornos[i].id;
        }
        s=0;
        file>>s;
        puntos.resize(s);
        for(int i=0;i<puntos.size();i++){
            file>>puntos[i].pos.x;
            file>>puntos[i].pos.y;
            file>>puntos[i].mapa;
        }
        s=0;
        file>>s;
        npcs.resize(s);
        for(int i=0;i<npcs.size();i++){
            file>>npcs[i].pos.x;
            file>>npcs[i].pos.y;
            file>>npcs[i].id;
            file>>npcs[i].nombre;
            s=0;
            file>>s;
            npcs[i].tienda.resize(s);
            for(int j=0;j<npcs[i].tienda.size();j++){
                file>>npcs[i].tienda[j].precio;
                file>>npcs[i].tienda[j].item.cantidad;
                file>>npcs[i].tienda[j].item.id;
            }
        }
        /*zonas*/
        s=0;
        file>>s;
        zonas_de_spawn.resize(s);
        for(int i=0;i<zonas_de_spawn.size();i++){

            file>>zonas_de_spawn[i].x_min;
            file>>zonas_de_spawn[i].y_min;
            file>>zonas_de_spawn[i].x_max;
            file>>zonas_de_spawn[i].y_max;
            s=0;
            file>>s;
            zonas_de_spawn[i].tiles_en_que_spawnea.resize(s);
            for(int j=0;j<zonas_de_spawn[i].tiles_en_que_spawnea.size();j++){
                file>>zonas_de_spawn[i].tiles_en_que_spawnea[j];
            }
            file>>zonas_de_spawn[i].distancia_a_la_que_spawnea;
            int sks=0;
            file>>sks;
            zonas_de_spawn[i].skin_mob.resize(sks);
            zonas_de_spawn[i].prob_mob.resize(sks);

            for(int k=0;k<zonas_de_spawn[i].skin_mob.size();k++){
                file>>zonas_de_spawn[i].skin_mob[k];
                file>>zonas_de_spawn[i].prob_mob[k];
            }
        }
        /*zonas*/
        #ifndef PC
        vector<vector<short>>tiles2=tiles;
        vector<vector<short>>walls2=walls;
        int max_x=0;
        int max_y=0;

        int min_x=999999999;
        int min_y=999999999;
        int tile_que_es_el_relleno=6;
        for(int x=0;x<tx;x++){
            for(int y=0;y<ty;y++){
                tiles2[x][y]=tile_que_es_el_relleno;
                walls2[x][y]=-1;
                if(tiles[x][y]!=tile_que_es_el_relleno||walls[x][y]!=-1){
                //if(walls[x][y]==-1){
                    if(x>max_x)max_x=x;
                    if(x<min_x)min_x=x;
                    if(y>max_y)max_y=y;
                    if(y<min_y)min_y=y;
                }
            }
        }
        int x_mover=(tx/2)-((max_x-min_x)/2)-min_x;
        int y_mover=(ty/2)-((max_y-min_y)/2)-min_y;

        for(int x=0;x<tx;x++){
            for(int y=0;y<ty;y++){
                if(x+x_mover>=tx)continue;
                if(y+y_mover>=ty)continue;

                if(x+x_mover<0)continue;
                if(y+y_mover<0)continue;

                tiles2[x+x_mover][y+y_mover]=tiles[x][y];
                walls2[x+x_mover][y+y_mover]=walls[x][y];

            }
        }
        tiles=tiles2;
        walls=walls2;
        reespawn.x+=x_mover;
        reespawn.y+=y_mover;
        for(PUNTO_DE_TELETRANPRTACION&p:puntos){
            p.pos.x+=x_mover;
            p.pos.y+=y_mover;
        }
        for(ADORNO&n:adornos){
            n.pos.x+=x_mover*64;
            n.pos.y+=y_mover*64;
        }
        for(NPC&n:npcs){
            n.pos.x+=x_mover*64;
            n.pos.y+=y_mover*64;
        }
        for(INFO_MOB_SPAWN&i:zonas_de_spawn){
            i.x_min+=x_mover;
            i.x_max+=x_mover;
            i.y_min+=y_mover;
            i.y_max+=y_mover;
        }
        #endif // PC

    }
    ~MAPA(){
        fstream file;
        file.open("datos.txt",ios::out);

        file<<tx<<" ";
        file<<ty<<" ";

        file<<reespawn.x<<" ";
        file<<reespawn.y<<" ";

        vector<int>tile_data;

        for(int i=0;i<tx;i++){
            for(int j=0;j<ty;j++){
                tile_data.push_back(tiles[i][j]);
            }
        }

        for(int i=0;i<tx;i++){
            for(int j=0;j<ty;j++){
                tile_data.push_back(walls[i][j]);
            }
        }
        file<<comprimir_mapa(tile_data)<<" ";

        file<<adornos.size()<<" ";
        for(int i=0;i<adornos.size();i++){
            file<<adornos[i].pos.x<<" ";
            file<<adornos[i].pos.y<<" ";
            file<<adornos[i].id<<" ";
        }
        file<<puntos.size()<<" ";
        for(int i=0;i<puntos.size();i++){
            file<<(int)puntos[i].pos.x<<" ";
            file<<(int)puntos[i].pos.y<<" ";
            file<<puntos[i].mapa<<" ";
        }

        file<<npcs.size()<<" ";
        for(int i=0;i<npcs.size();i++){
            file<<npcs[i].pos.x<<" ";
            file<<npcs[i].pos.y<<" ";
            file<<npcs[i].id<<" ";
            file<<npcs[i].nombre<<" ";
            file<<npcs[i].tienda.size()<<" ";
            for(int j=0;j<npcs[i].tienda.size();j++){
                file<<npcs[i].tienda[j].precio<<" ";
                file<<npcs[i].tienda[j].item.cantidad<<" ";
                file<<npcs[i].tienda[j].item.id<<" ";
            }

        }

        /*zonas*/
        file<<zonas_de_spawn.size()<<" ";
        for(int i=0;i<zonas_de_spawn.size();i++){

            file<<zonas_de_spawn[i].x_min<<" ";
            file<<zonas_de_spawn[i].y_min<<" ";
            file<<zonas_de_spawn[i].x_max<<" ";
            file<<zonas_de_spawn[i].y_max<<" ";
            file<<zonas_de_spawn[i].tiles_en_que_spawnea.size()<<" ";
            for(int j=0;j<zonas_de_spawn[i].tiles_en_que_spawnea.size();j++){
                file<<zonas_de_spawn[i].tiles_en_que_spawnea[j]<<" ";
            }
            file<<zonas_de_spawn[i].distancia_a_la_que_spawnea<<" ";
            file<<zonas_de_spawn[i].skin_mob.size()<<" ";
            for(int k=0;k<zonas_de_spawn[i].skin_mob.size();k++){
                file<<zonas_de_spawn[i].skin_mob[k]<<" ";
                file<<zonas_de_spawn[i].prob_mob[k]<<" ";
            }
        }
        /*zonas*/





        file.close();




    al_save_bitmap("minimapa.png",minimapa);


    }
    bool solid(int x,int y,bool camina_sobre_agua){
        if(x<0||x>tx||y<0||y>ty)return true;
        if(!camina_sobre_agua)
            return walls[x][y]>=0||tile_es_agua(tiles[x][y]);
        else{
            return walls[x][y]>=0;
        }
    }


    void pintar(){

            cont_animacion++;
            if(cont_animacion>=10){
                cont_animacion=0;
                animacion++;
                if(animacion>1){
                    animacion=0;
                }
            }

            for(int i=(camera.pos.x/64)-(camera.ancho_p/128)-1;i<(camera.pos.x/64)+(camera.ancho_p/128)+1;i++){
                for(int j=(camera.pos.y/64)-(camera.alto_p/128)-1;j<(camera.pos.y/64)+(camera.alto_p/128)+1;j++){
                    if(i>=0&&j>=0&&i<tx&&j<ty){
                        if(tiles[i][j]>=c_tiles_sprites)tiles[i][j]=0;
                        bool usar_luz=false;
                        if((int)reespawn.x==i&&(int)reespawn.y==j)
                            usar_luz=true;
                        if(wiew=="4")
                        if(i>=zona_actual.x_min&&i<zona_actual.x_max)
                        if(j>=zona_actual.y_min&&j<zona_actual.y_max)
                            usar_luz=true;
                        if(tipo_accion=="ver zonas"){
                            for(INFO_MOB_SPAWN zona:zonas_de_spawn){
                                if(i>=zona.x_min&&i<zona.x_max)
                                if(j>=zona.y_min&&j<zona.y_max)
                                    usar_luz=true;
                            }
                        }



                        for(PUNTO_DE_TELETRANPRTACION&p:puntos){
                            if((int)p.pos.x==i&&(int)p.pos.y==j)
                                usar_luz=true;
                        }

                        camera.pintar_esprite(tiles_sprites[tiles[i][j]][animacion],VECTOR(i*64,j*64),0,0,0,usar_luz,1,1);
                        if(walls[i][j]>=0){
                            camera.pintar_esprite(walls_sprites[walls[i][j]][animacion],VECTOR(i*64,j*64),0,0,0,usar_luz,1,1);
                        }
                        if(al_key_down(&teclado,ALLEGRO_KEY_F1))
                            camera.text(VECTOR(i*64,j*64),COLOR(0,0,0),15,itostr(tiles[i][j])+" "+itostr(walls[i][j]));
                    }
                }
            }
            camera.text(VECTOR(reespawn.x*64,reespawn.y*64),COLOR(100,150,200),20,"punto de reaparicion");
            for(int i=0;i<puntos.size();i++){
                camera.text(VECTOR(puntos[i].pos.x*64,puntos[i].pos.y*64),COLOR(100,150,200),20,"punto para ir a "+puntos[i].mapa);
            }
    }
};
MAPA mapa;



void add_punto(VECTOR pos,string mapa){
    pos.x=(int)pos.x;
    pos.y=(int)pos.y;
    for(PUNTO_DE_TELETRANPRTACION&p:puntos){
        if((int)p.pos.x==(int)pos.x&&(int)p.pos.y==(int)pos.y)return;
    }
    PUNTO_DE_TELETRANPRTACION pp;
    pp.pos=pos;
    string real_map;
    for(int i=0;i<mapa.size();i++){
        if(mapa[i]==' ')break;
        real_map.push_back(mapa[i]);
    }
    pp.mapa=real_map;
    puntos.push_back(pp);
}


void pintura_tile(int x,int y,int tile){
    if(x>=0&&x<mapa.tx&&y>=0&&y<mapa.ty){
        int a_tile=mapa.tiles[x][y];
        if(a_tile==tile)return;
        mapa.tiles[x][y]=tile;
        if(x+1<mapa.tx)if(mapa.tiles[x+1][y  ]==a_tile)pintura_tile(x+1,y  ,tile);
        if(y+1<mapa.tx)if(mapa.tiles[x  ][y+1]==a_tile)pintura_tile(x  ,y+1,tile);
        if(x-1>=0      )if(mapa.tiles[x-1][y  ]==a_tile)pintura_tile(x-1,y  ,tile);
        if(y-1>=0      )if(mapa.tiles[x  ][y-1]==a_tile)pintura_tile(x  ,y-1,tile);
    }
}
void pintura_wall(int x,int y,int tile){
    if(x>=0&&x<mapa.tx&&y>=0&&y<mapa.ty){
        int a_tile=mapa.walls[x][y];
        if(a_tile==tile)return;
        mapa.walls[x][y]=tile;
        if(x+1<mapa.tx)if(mapa.walls[x+1][y  ]==a_tile)pintura_wall(x+1,y  ,tile);
        if(y+1<mapa.tx)if(mapa.walls[x  ][y+1]==a_tile)pintura_wall(x  ,y+1,tile);
        if(x-1>=0      )if(mapa.walls[x-1][y  ]==a_tile)pintura_wall(x-1,y  ,tile);
        if(y-1>=0      )if(mapa.walls[x  ][y-1]==a_tile)pintura_wall(x  ,y-1,tile);
    }
}



void print_vec(vector<int>v){
    cout<<"{";
    for(int i=0;i<v.size();i++){
        cout<<v[i];
        if(i!=v.size()-1)
            cout<<",";
    }
    cout<<"}"<<endl;
}

int main(){

    srand(time(NULL));
    int a_m_z=0;
    IMG bmp_items_sprites=load_img    ("res//3.png",4);
    IMG bmp_player_sprites=load_img("res//0.png",4);
    IMG bmp_tiles_sprites=load_img("res//1.png",4);
    IMG bmp_walls_sprites=load_img("res//9.png",4);
    IMG bmp_adornos=load_img          ("res//10.png",4);
    c_tiles_sprites=al_get_bitmap_width(bmp_tiles_sprites)/64;
    c_walls_sprites=al_get_bitmap_width(bmp_walls_sprites)/64;
    c_adornos_sprites=al_get_bitmap_height(bmp_adornos)/128;
    c_player_sprites=    bh(bmp_player_sprites)    /128;
    c_items_sprites =    bw(bmp_items_sprites)     /64;

    items_sprites=new_img_h(bmp_items_sprites,64,64,0,0,c_items_sprites);
    for(int i=0;i<c_player_sprites;i++){
        player_sprites.push_back(new_img_h(bmp_player_sprites,128,128,i,0,5));
    }
    for(int i=0;i<c_tiles_sprites;i++){
        tiles_sprites.push_back(new_img_v(bmp_tiles_sprites,64,64,i,0,1));
    }
    for(int i=0;i<c_walls_sprites;i++){
        walls_sprites.push_back(new_img_v(bmp_walls_sprites,64,64,i,0,1));
    }
    int indice=0;
    while(indice<c_adornos_sprites){
        adornos_sprites.push_back(new_img_h(bmp_adornos,128,128,indice,0,1));
        indice++;
        if(indice==34){
            IMG costilla1=load_img("res/30.png",4);
            IMG costilla2=load_img("res/31.png",4);
            IMG cabeza=load_img("res/32.png",4);
            adornos_sprites.push_back({cabeza,cabeza});
            adornos_sprites.push_back({costilla1,costilla1});
            adornos_sprites.push_back({costilla2,costilla2});
            adornos_sprites.push_back({load_img("res/33.png",4),load_img("res/34.png",4)});
        }
    }
    c_adornos_sprites+=4;
    for(int i=0;i<tiles_sprites.size();i++)colores_tiles.push_back(get_color_of_bitmap(tiles_sprites[i][0]));
    for(int i=0;i<walls_sprites.size();i++)colores_walls.push_back(get_color_of_bitmap(walls_sprites[i][0]));
    for(int i=0;i<c_items_sprites;i++){
        items_sprites[i]=centrar_bitmap(items_sprites[i]);
    }




    bool a_mouse=false;
    bool a_mouse2=false;
    VECTOR a_pos_mouse;
    VECTOR a_pos_camera;
    int tile_elegida=0;
    bool ar=0,al=0,ax=0,a_espace=0;
    al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
    minimapa=al_create_bitmap(mapa.tx,mapa.ty);
    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);



/*
    IMG m=load_img("mapa.bmp",1);
    al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
    m=al_clone_bitmap(m);
    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);
    for(int i=0;i<mapa.tx;i++){
        for(int j=0;j<mapa.ty;j++){
            ALLEGRO_COLOR c=al_get_pixel(m,i,j);
            unsigned char r,g,b,a;
            al_unmap_rgba(c,&r,&g,&b,&a);
            if(r==109&&g==87&&b==15){
                mapa.walls[i][j]=138;
            }

        }
    }*/

/*
    IMG m=load_img("mapa.bmp",1);
    al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
    m=al_clone_bitmap(m);
    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);
    *//*
    for(int i=0;i<mapa.tx;i++){
        for(int j=0;j<mapa.ty;j++){

            ALLEGRO_COLOR c=al_get_pixel(m,i,j);
            unsigned char r,g,b,a;
            al_unmap_rgba(c,&r,&g,&b,&a);

            if(mapa.walls[i][j]==30){
                mapa.walls[i][j]=30;
                if(
                    mapa.walls[i+1][j  ]==-1&&
                    mapa.walls[i  ][j+1]==-1&&
                    mapa.walls[i-1][j  ]!=-1&&
                    mapa.walls[i  ][j-1]!=-1)
                mapa.walls[i][j]=33;
                if(
                    mapa.walls[i+1][j  ]!=-1&&
                    mapa.walls[i  ][j+1]!=-1&&
                    mapa.walls[i-1][j  ]==-1&&
                    mapa.walls[i  ][j-1]==-1)
                mapa.walls[i][j]=31;
                if(
                    mapa.walls[i+1][j  ]==-1&&
                    mapa.walls[i  ][j+1]!=-1&&
                    mapa.walls[i-1][j  ]!=-1&&
                    mapa.walls[i  ][j-1]==-1)
                mapa.walls[i][j]=32;
                if(
                    mapa.walls[i+1][j  ]!=-1&&
                    mapa.walls[i  ][j+1]==-1&&
                    mapa.walls[i-1][j  ]==-1&&
                    mapa.walls[i  ][j-1]!=-1)
                mapa.walls[i][j]=34;
                if(
                    mapa.walls[i+1][j  ]!=-1&&
                    mapa.walls[i-1][j  ]!=-1&&
                    mapa.walls[i  ][j-1]==-1)
                mapa.walls[i][j]=23;

                if(
                    mapa.walls[i+1][j  ]!=-1&&
                    mapa.walls[i-1][j  ]!=-1&&
                    mapa.walls[i  ][j+1]==-1)
                mapa.walls[i][j]=22;

                if(
                    mapa.walls[i  ][j+1]!=-1&&
                    mapa.walls[i  ][j-1]!=-1&&
                    mapa.walls[i+1][j  ]==-1)
                mapa.walls[i][j]=24;
                if(
                    mapa.walls[i  ][j+1]!=-1&&
                    mapa.walls[i  ][j-1]!=-1&&
                    mapa.walls[i-1][j  ]==-1)
                mapa.walls[i][j]=25;

                if(
                    mapa.walls[i+1][j  ]!=-1&&mapa.walls[i  ][j+1]!=-1&&mapa.walls[i-1][j  ]!=-1&&mapa.walls[i  ][j-1]!=-1&&
                    mapa.walls[i+1][j+1]==-1&&
                    mapa.walls[i-1][j-1]!=-1&&
                    mapa.walls[i+1][j-1]!=-1&&
                    mapa.walls[i-1][j+1]!=-1)
                mapa.walls[i][j]=26;

                if(
                    mapa.walls[i+1][j  ]!=-1&&mapa.walls[i  ][j+1]!=-1&&mapa.walls[i-1][j  ]!=-1&&mapa.walls[i  ][j-1]!=-1&&
                    mapa.walls[i+1][j+1]!=-1&&
                    mapa.walls[i-1][j-1]!=-1&&
                    mapa.walls[i+1][j-1]!=-1&&
                    mapa.walls[i-1][j+1]==-1)
                mapa.walls[i][j]=27;

                if(
                    mapa.walls[i+1][j  ]!=-1&&mapa.walls[i  ][j+1]!=-1&&mapa.walls[i-1][j  ]!=-1&&mapa.walls[i  ][j-1]!=-1&&
                    mapa.walls[i+1][j+1]!=-1&&
                    mapa.walls[i-1][j-1]==-1&&
                    mapa.walls[i+1][j-1]!=-1&&
                    mapa.walls[i-1][j+1]!=-1)
                mapa.walls[i][j]=28;

                if(
                    mapa.walls[i+1][j  ]!=-1&&mapa.walls[i  ][j+1]!=-1&&mapa.walls[i-1][j  ]!=-1&&mapa.walls[i  ][j-1]!=-1&&
                    mapa.walls[i+1][j+1]!=-1&&
                    mapa.walls[i-1][j-1]!=-1&&
                    mapa.walls[i+1][j-1]==-1&&
                    mapa.walls[i-1][j+1]!=-1)
                mapa.walls[i][j]=29;
            }
        }
    }*/





/*
    for(int i=0;i<mapa.tx;i++){
        for(int j=0;j<mapa.ty;j++){
            if(mapa.tiles[i][j]==8||mapa.tiles[i][j]==58||mapa.tiles[i][j]==59){
               mapa.tiles[i][j]=8;
               if(random(0,15)==0)
                    mapa.tiles[i][j]=random(58,59);
            }
        }
    }*/

/*
    adornos.clear();
    for(int i=0;i<mapa.tx;i++){
        for(int j=0;j<mapa.ty;j++){
            if(!mapa.solid(i,j,false)){
                if(mapa.tiles[i][j]==7||mapa.tiles[i][j]==13||mapa.tiles[i][j]==14){
                    bool permitir=true;
                    for(ADORNO&a:adornos){
                        if((a.pos-VECTOR(i*64,j*64)).get_magnitude()<256 ){
                            permitir=false;
                        }
                    }
                    if(permitir){
                        if(random(0,4)==0){
                            ADORNO a;
                            a.pos=VECTOR(i,j);
                            a.pos.multiply(64);
                            a.pos.y-=64;
                            a.id=random(4,6);
                            adornos.push_back(a);
                        }
                    }
                }
            }
        }
    }
*/
    /*
    int indice=0;
    while(indice<adornos.size()){
        if(adornos[indice].id==26||adornos[indice].id==27||adornos[indice].id==28){
            adornos.erase(adornos.begin()+indice);
        }else{
            indice++;
        }
    }
    for(int i=0;i<mapa.tx;i++){
        for(int j=0;j<mapa.ty;j++){
            if(!mapa.solid(i,j,false)){
                if(mapa.tiles[i][j]==0){
                    bool permitir=true;
                    for(ADORNO&a:adornos){
                        if(a.id==26||a.id==27||a.id==28){
                            if((a.pos-VECTOR(i*64,j*64)).get_magnitude()<128 ){
                                permitir=false;
                            }
                        }
                    }
                    if(permitir){
                        if(random(0,4)==0){

                            vector<VECTOR>puntos;
                            VECTOR pos=VECTOR(i,j);
                            pos.multiply(64);
                            int cantidad=random(0,4);
                            while(true){
                                puntos.clear();
                                for(int i=0;i<cantidad;i++){
                                    puntos.push_back(pos);
                                }
                                for(VECTOR&p:puntos){
                                    VECTOR desvio=VECTOR(random(-7,7),random(-7,7));
                                    desvio.multiply(4);
                                    p+=desvio;
                                }
                                bool igual=false;
                                for(int i=0;i<cantidad;i++){
                                    for(int j=0;j<cantidad;j++){
                                        if(i==j)continue;
                                        if((puntos[i]-puntos[j]).get_magnitude()<17){
                                            igual=true;
                                        }
                                    }
                                }
                                if(!igual)
                                    break;

                            }
                            for(VECTOR&p:puntos){
                                ADORNO a;
                                a.pos=p;
                                a.pos.y-=64;
                                a.id=random(26,28);
                                adornos.push_back(a);
                            }


                        }
                    }
                }
            }
        }
    }
*/















#define tbi 90

    INTERFACE inter= INTERFACE("1");
    INTERFACE internpc= INTERFACE("2");
    INTERFACE inter_buyitem= INTERFACE("3");
    INTERFACE inter_zona= INTERFACE("4");




    TEXT_INPUT*t=inter.add_input(VECTOR(),VECTOR(532,100),"nombre del punto de teletrasnportacion");
    TEXT_INPUT*t_nombre_npc=internpc.add_input(VECTOR(),VECTOR(532,100),"nombre del npc");
    RECT_BUTTON*boton_avanzar_pagina=internpc.add_button(VECTOR(4,4),VECTOR(tbi,tbi),"NEW",0,false);

    RECT_BUTTON*boton_voltear_npc=internpc.add_button(VECTOR(4,4),VECTOR(tbi,tbi),"><",0,false);


    RECT_BUTTON*boton_buyitem=inter_buyitem.add_button(VECTOR(),VECTOR(100,100),"",0,false);
    RECT_BUTTON*boton_borraritem=inter_buyitem.add_button(VECTOR(),VECTOR(100,50),"borrar",0,false);
    RECT_BUTTON*boton_okitem=inter_buyitem.add_button(VECTOR(),VECTOR(100,50),"ok",0,false);
    TEXT_INPUT*boton_precio=inter_buyitem.add_input(VECTOR(),VECTOR(100,50),"precio");
    TEXT_INPUT*boton_cantidad=inter_buyitem.add_input(VECTOR(),VECTOR(100,50),"cantida");
    RECT_BUTTON*boton_sum_item=inter_buyitem.add_button(VECTOR(4,0),VECTOR(50,50),"->",ALLEGRO_KEY_RIGHT,1);
    RECT_BUTTON*boton_res_item=inter_buyitem.add_button(VECTOR(4,0),VECTOR(50,50),"<-",ALLEGRO_KEY_LEFT,1);
    boton_buyitem->color_texto=COLOR(255,255,255);

    RECT_BUTTON*botones_tienda[5][5];
    for(int i=0;i<5;i++){
        for(int j=0;j<5;j++){
            botones_tienda[i][j]=internpc.add_button(VECTOR(),VECTOR(tbi,tbi),"",0,false);
            botones_tienda[i][j]->pintar_icono_y_letras=true;
            botones_tienda[i][j]->alto_letras=20;
            botones_tienda[i][j]->letras="";
            botones_tienda[i][j]->color_texto=COLOR(255,255,255);
        }
    }


    int aux_luz=1;
    int vel_luz=10;
    int npc_elegido=-1;
    int item_selecionado=0;
    RECT_BUTTON*boton_guarda_zona=      inter_zona.add_button( VECTOR(0,0),     VECTOR(350,50),"guardar las zonas",0,0);
    RECT_BUTTON*boton_borra_zona      =inter_zona.add_button(  VECTOR(0,58) ,  VECTOR(350,50),"borrar todas las zonas",0,0);
    TEXT_INPUT*xmin                      =inter_zona.add_input(VECTOR(0,58*2) ,VECTOR(350,50),"xmin");
    TEXT_INPUT*ymin                      =inter_zona.add_input(VECTOR(0,58*3) ,VECTOR(350,50),"ymin");
    TEXT_INPUT*xmax                      =inter_zona.add_input(VECTOR(0,58*4) ,VECTOR(350,50),"xmax");
    TEXT_INPUT*ymax                      =inter_zona.add_input(VECTOR(0,58*5) ,VECTOR(350,50),"ymax");
    TEXT_INPUT*tiles_en_que_spawnea      =inter_zona.add_input(VECTOR(0,58*6) ,VECTOR(350,50),"tiles_en_que_spawnea");
    TEXT_INPUT*distancia_a_la_que_spawnea=inter_zona.add_input(VECTOR(0,58*7) ,VECTOR(350,50),"distancia_a_la_que_spawnea");
    TEXT_INPUT*skin_mob                  =inter_zona.add_input(VECTOR(0,58*8) ,VECTOR(350,50),"skin_mob");
    RECT_BUTTON*img_skin_mob[30];
    for(int i=0;i<30;i++){
        img_skin_mob[i]=inter_zona.add_button(VECTOR(358+(58*i),(58*8)) ,VECTOR(50,50),"no",0,0);
    }





    RECT_BUTTON*imagenes_tiles[30];
    for(int i=0;i<30;i++)
        imagenes_tiles[i]=inter_zona.add_button(VECTOR((i*58)+358,58*6),VECTOR(50,50),"",0,0);
    xmin->letras=itostr(zona_actual.x_min);
    ymin->letras=itostr(zona_actual.y_min);
    xmax->letras=itostr(zona_actual.x_max);
    ymax->letras=itostr(zona_actual.y_max);
    distancia_a_la_que_spawnea->letras=itostr(zona_actual.distancia_a_la_que_spawnea);
    skin_mob->letras=to_str(zona_actual.skin_mob,zona_actual.prob_mob);



    while(true){

        if(tipo_accion=="ver zonas"){
            if(al_mouse_button_down(&mouse,1)){
                for(int i=0;i<zonas_de_spawn.size();i++){
                    VECTOR t_mouse=mapa.get_tile_pos(mouse_pos);
                    if((int)t_mouse.x>=zonas_de_spawn[i].x_min&&(int)t_mouse.x<zonas_de_spawn[i].x_max)
                    if((int)t_mouse.y>=zonas_de_spawn[i].y_min&&(int)t_mouse.y<zonas_de_spawn[i].y_max){
                        zona_actual=zonas_de_spawn[i];
                        zonas_de_spawn.erase(zonas_de_spawn.begin()+i);
                        tipo_accion="poner zona";
                        wiew="4";
    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
        xmin->letras=itostr(zona_actual.x_min);
        ymin->letras=itostr(zona_actual.y_min);
        xmax->letras=itostr(zona_actual.x_max);
        ymax->letras=itostr(zona_actual.y_max);
        distancia_a_la_que_spawnea->letras=itostr(zona_actual.distancia_a_la_que_spawnea);
        skin_mob->letras=to_str(zona_actual.skin_mob,zona_actual.prob_mob);
    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/



                        break;

                    }
                }
            }
        }
        if(wiew=="4"){
            zona_actual.x_min=strtoi(xmin->letras);
            zona_actual.x_max=strtoi(xmax->letras);
            zona_actual.y_min=strtoi(ymin->letras);
            zona_actual.y_max=strtoi(ymax->letras);
            for(RECT_BUTTON*b:imagenes_tiles){
                b->icon=NULL;
                b->visible=false;
            }
            for(int i=0;i<zona_actual.tiles_en_que_spawnea.size();i++){
                if(zona_actual.tiles_en_que_spawnea[i]==todas_las_tiles){
                    zona_actual.tiles_en_que_spawnea.clear();
                    zona_actual.tiles_en_que_spawnea.push_back(todas_las_tiles);
                    imagenes_tiles[0]->letras="all";
                    imagenes_tiles[0]->visible=true;
                    break;
                }
            }
            for(int i=0;i<zona_actual.tiles_en_que_spawnea.size();i++){
                if(zona_actual.tiles_en_que_spawnea[i]==todas_las_tiles)continue;
                imagenes_tiles[i]->visible=true;
                imagenes_tiles[i]->icon=tiles_sprites[zona_actual.tiles_en_que_spawnea[i]][0];
                if(imagenes_tiles[i]->dejo_de_ser_presionado()){
                    zona_actual.tiles_en_que_spawnea.erase(zona_actual.tiles_en_que_spawnea.begin()+i);
                    break;
                }
            }
            if(tiles_en_que_spawnea->is_enter_presed()){
                if(tiles_en_que_spawnea->letras=="-999"||strtoi(tiles_en_que_spawnea->letras)<tiles_sprites.size()){

                    if(zona_actual.tiles_en_que_spawnea.size()!=0){
                        if(zona_actual.tiles_en_que_spawnea[0]==todas_las_tiles){
                            zona_actual.tiles_en_que_spawnea.clear();
                        }
                    }
                    zona_actual.tiles_en_que_spawnea.push_back(strtoi(tiles_en_que_spawnea->letras));
                    tiles_en_que_spawnea->letras="";
                }
            }

            zona_actual.distancia_a_la_que_spawnea=strtoi(distancia_a_la_que_spawnea->letras);

            vector<to_vec_ret> v=to_vec(skin_mob->letras);
            zona_actual.skin_mob.clear();
            zona_actual.prob_mob.clear();
            for(to_vec_ret&i:v){
                zona_actual.skin_mob.push_back(i.skin);
                zona_actual.prob_mob.push_back(i.prob);
            }


            for(int&sk:zona_actual.skin_mob){
                if(sk>=player_sprites.size())
                    sk=0;
            }
            for(int index=0;index<30;index++){
                img_skin_mob[index]->icon=NULL;
                if(index<zona_actual.skin_mob.size()){
                    img_skin_mob[index]->icon=player_sprites[zona_actual.skin_mob[index]][0];
                    img_skin_mob[index]->pintar_icono_y_letras=true;
                    img_skin_mob[index]->letras=itostr(zona_actual.prob_mob[index]);
                }
                img_skin_mob[index]->visible=img_skin_mob[index]->icon;
            }

        }


        if(tipo_accion!="elegir npc"&&tipo_accion!="editar npc"){
            npc_elegido=-1;
        }

        for(int i=0;i<vel_luz;i++){
            luz_natural.r+=aux_luz;
            luz_natural.g+=aux_luz;
            luz_natural.b+=aux_luz;
            if(luz_natural.r==0||luz_natural.r==254)aux_luz*=-1;
        }

        if(boton_guarda_zona->dejo_de_ser_presionado()){
            tipo_accion="poner zona";
            zonas_de_spawn.push_back(zona_actual);
            zona_actual= INFO_MOB_SPAWN(-999,-999,-999,-999,{todas_las_tiles},0,{},{});
            for(TEXT_INPUT&t:inter_zona.inputs){
                t.letras.clear();
            }
        }
        if(boton_borra_zona->dejo_de_ser_presionado()){
            zonas_de_spawn.clear();
        }

        boton_voltear_npc->pos=VECTOR((5 *(tbi+8))+(camera.ancho_p/2)-(((tbi+8)*5)/2),tbi+8+((2*(tbi+8))+(358)-(((tbi+8)*5)/2)));

        boton_avanzar_pagina->  pos=VECTOR((5 *(tbi+8))+(camera.ancho_p/2)-(((tbi+8)*5)/2),(2*(tbi+8))+(358)-(((tbi+8)*5)/2));

        boton_buyitem->pos=VECTOR((camera.ancho_p/2)-(boton_buyitem->tam.x/2),4);
        boton_sum_item->pos.x=(camera.ancho_p/2)+(boton_buyitem->tam.x/2)+8;
        boton_res_item->pos.x=(camera.ancho_p/2)-(boton_buyitem->tam.x/2)-boton_res_item->tam.x-8;

        boton_sum_item->pos.y=boton_buyitem->pos.y;
        boton_res_item->pos.y=boton_buyitem->pos.y;

        t->pos=VECTOR((camera.ancho_p/2)-(t->tam.x/2),4);
        t_nombre_npc->pos=VECTOR((camera.ancho_p/2)-(t_nombre_npc->tam.x/2),4);
        boton_precio->pos=VECTOR((camera.ancho_p/2)-(boton_precio->tam.x/2),112);
        boton_cantidad->pos=VECTOR((camera.ancho_p/2)-(boton_cantidad->tam.x/2),170);
        boton_borraritem->pos=VECTOR((camera.ancho_p/2)-(boton_borraritem->tam.x/2),228);
        boton_okitem->pos=VECTOR((camera.ancho_p/2)-(boton_okitem->tam.x/2),286);


        vector<ITEM_TIENDA>tienda;
        if(npc_elegido!=-1)
            tienda=npcs[npc_elegido].tienda;
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
        int cont=0;
        for(int j=0;j<5;j++){
            for(int i=0;i<5;i++){
                botones_tienda[i][j]->pos=VECTOR((i*(tbi+8))+(camera.ancho_p/2)-(((tbi+8)*5)/2),
                                                (j*(tbi+8))+( 358 )-(((tbi+8)*5)/2));
                botones_tienda[i][j]->icon=NULL;
                botones_tienda[i][j]->letras="";
                if(cont<tienda.size()){
                    botones_tienda[i][j]->icon=items_sprites[tienda[cont].item.id];
                    botones_tienda[i][j]->letras=itostr(tienda[cont].item.cantidad)+"X"+itostr(tienda[cont].precio);
                }
                if(botones_tienda[i][j]->dejo_de_ser_presionado()&&botones_tienda[i][j]->icon!=NULL){
                    item_selecionado=cont;
                    boton_precio->letras="";
                    boton_cantidad->letras="";
                    wiew="3";
                }
                cont++;
            }
        }

        if(!tienda.empty()){
            if(item_selecionado!=-1){
                boton_buyitem->letras=itostr(tienda[item_selecionado].item.cantidad)+"X"+itostr(tienda[item_selecionado].precio);
                boton_buyitem->icon=items_sprites[tienda[item_selecionado].item.id];
            }
        }
        if(npc_elegido!=-1&&!boton_precio->letras.empty())
            tienda[item_selecionado].precio=strtoi(boton_precio->letras);
        if(npc_elegido!=-1&&!boton_cantidad->letras.empty())
            tienda[item_selecionado].item.cantidad=strtoi(boton_cantidad->letras);

        if(boton_sum_item->dejo_de_ser_presionado()){
            tienda[item_selecionado].item.id++;
            if(tienda[item_selecionado].item.id>=c_items_sprites)tienda[item_selecionado].item.id=0;
        }
        if(boton_res_item->dejo_de_ser_presionado()){
            tienda[item_selecionado].item.id--;
            if(tienda[item_selecionado].item.id<0)tienda[item_selecionado].item.id=c_items_sprites-1;
        }
        if(boton_avanzar_pagina->dejo_de_ser_presionado()){
            tienda.push_back(ITEM_TIENDA());
        }

        if(boton_borraritem->dejo_de_ser_presionado()){
            tienda.erase(tienda.begin()+item_selecionado);
            item_selecionado=-1;
            wiew="2";
        }
        if(boton_okitem->dejo_de_ser_presionado()){
            wiew="2";
        }
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////


        if(npc_elegido!=-1){
            npcs[npc_elegido].tienda=tienda;
            npcs[npc_elegido].nombre=t_nombre_npc->letras;
            if(boton_voltear_npc->dejo_de_ser_presionado()){
                npcs[npc_elegido].id*=-1;
            }
        }

        al_set_target_bitmap(minimapa);
        for(int i=0;i<mapa.tx;i++){
            for(int j=0;j<mapa.ty;j++){
                al_put_pixel(i,j,al_map_rgb(colores_tiles[mapa.tiles[i][j]].r,colores_tiles[mapa.tiles[i][j]].g,colores_tiles[mapa.tiles[i][j]].b));
                if(mapa.walls[i][j]>=0){
                    al_put_pixel(i,j,al_map_rgb(colores_walls[mapa.walls[i][j]].r,colores_walls[mapa.walls[i][j]].g,colores_walls[mapa.walls[i][j]].b));
                }
                if(wiew=="4")
                if(i>=zona_actual.x_min&&i<zona_actual.x_max)
                if(j>=zona_actual.y_min&&j<zona_actual.y_max)
                    al_put_blended_pixel(i,j,al_map_rgba(0,0,0,100));


                if(tipo_accion=="ver zonas"){
                    for(INFO_MOB_SPAWN zona:zonas_de_spawn){
                        if(i>=zona.x_min&&i<zona.x_max)
                        if(j>=zona.y_min&&j<zona.y_max)
                            al_put_blended_pixel(i,j,al_map_rgba(0,0,0,100));

                    }
                }





            }
        }
        al_set_target_backbuffer(display);

        if(al_key_down(&teclado,ALLEGRO_KEY_ESCAPE)){
            break;
        }




        if(al_key_down(&teclado,ALLEGRO_KEY_LCTRL)){
            if(al_key_down(&teclado,ALLEGRO_KEY_1)){
                tipo_accion="tile";
                wiew="";
                tile_elegida=0;
            }
            if(al_key_down(&teclado,ALLEGRO_KEY_2)){
                tipo_accion="wall";
                wiew="";
                tile_elegida=0;
            }
            if(al_key_down(&teclado,ALLEGRO_KEY_3)){
                tipo_accion="adorno";
                wiew="";
                tile_elegida=0;
            }
            if(al_key_down(&teclado,ALLEGRO_KEY_4)){
                tipo_accion="reespawn";
                wiew="";
                tile_elegida=0;
            }
            if(al_key_down(&teclado,ALLEGRO_KEY_5)){
                tipo_accion="teletransportador";
                wiew="1";
                tile_elegida=0;
            }
            if(al_key_down(&teclado,ALLEGRO_KEY_6)){
                tipo_accion="borrar teletransportador";
                wiew="";
                tile_elegida=0;
            }
            if(al_key_down(&teclado,ALLEGRO_KEY_7)){
                tipo_accion="npc";
                wiew="";
                tile_elegida=0;
            }
            if(al_key_down(&teclado,ALLEGRO_KEY_8)){
                tipo_accion="elegir npc";
                wiew="";
                tile_elegida=0;
            }
            if(al_key_down(&teclado,ALLEGRO_KEY_9)){
                tipo_accion="editar npc";
                wiew="2";
                tile_elegida=0;
            }
            if(al_key_down(&teclado,ALLEGRO_KEY_0)){
                tipo_accion="poner zona";
                wiew="4";
                tile_elegida=0;
            }
            if(al_key_down(&teclado,ALLEGRO_KEY_Q)){
                tipo_accion="ver zonas";
                wiew="";
                tile_elegida=0;
            }
        }


        if(retroceder_tile){
            if(tipo_accion== "tile"){
                tile_elegida--;
                if(tile_elegida<0)tile_elegida=0;
            }else if(tipo_accion== "wall"){
                tile_elegida--;
                if(tile_elegida<-1)tile_elegida=-1;
            }else if(tipo_accion== "adorno"){
                tile_elegida--;
                if(tile_elegida<-1)tile_elegida=-1;
            }else if(tipo_accion== "npc"){
                tile_elegida--;
                if(tile_elegida<-1)tile_elegida=-1;
            }
        }

        if(avanzar_tile){
            if(tipo_accion=="tile"){
                tile_elegida++;
                if(tile_elegida>=c_tiles_sprites)tile_elegida=c_tiles_sprites-1;
            }else if(tipo_accion=="wall"){
                tile_elegida++;
                if(tile_elegida>=c_walls_sprites)tile_elegida=c_walls_sprites-1;
            }else if(tipo_accion=="adorno"){
                tile_elegida++;
                if(tile_elegida>=c_adornos_sprites)tile_elegida=c_adornos_sprites-1;
            }
            else if(tipo_accion=="npc"){
                tile_elegida++;
                if(tile_elegida>=c_player_sprites)tile_elegida=c_player_sprites-1;
            }
        }

        VECTOR fmouse=mapa.get_tile_pos(mouse_pos);

        if(al_key_down(&teclado,ALLEGRO_KEY_SPACE))a_espace=true;else if(a_espace){a_espace=false;
            if(tipo_accion=="tile")
                pintura_tile(fmouse.x,fmouse.y,tile_elegida);
            else if(tipo_accion=="wall")
                pintura_wall(fmouse.x,fmouse.y,tile_elegida);

        }


        if(fmouse.x>0&&fmouse.x<mapa.tx&&fmouse.y>0&&fmouse.y<mapa.ty){

            if(mouse.buttons&2){
                if(!a_mouse){
                    a_pos_camera=camera.pos;
                    a_pos_mouse=VECTOR(mouse.x/camera.rel,mouse.y/camera.rel);
                }
                camera.pos=a_pos_camera;
                VECTOR dir=VECTOR(mouse.x/camera.rel,mouse.y/camera.rel)-a_pos_mouse;
                camera.pos-=dir;
                a_mouse=true;
            }else{
                a_mouse=false;
            }


            if(mouse.buttons&1){

                if(tipo_accion=="borrar teletransportador"){
                    VECTOR pos =fmouse;
                    for(int i=0;i<puntos.size();i++){
                        if((int)puntos[i].pos.x==(int)pos.x&&(int)puntos[i].pos.y==(int)pos.y){
                            puntos.erase(puntos.begin()+i);
                            break;
                        }
                    }
                }
                if(tipo_accion=="teletransportador"){
                    if(!t->letras.empty()){
                        add_punto(fmouse,t->letras);

                        t->letras.clear();

                    }
                }
                if(tipo_accion=="reespawn"){
                    mapa.reespawn=VECTOR((int)fmouse.x,(int)fmouse.y);
                }
                if(tipo_accion=="tile")
                    mapa.tiles[(int)fmouse.x][(int)fmouse.y]=tile_elegida;
                else if(tipo_accion=="wall")
                    mapa.walls[(int)fmouse.x][(int)fmouse.y]=tile_elegida;
            }
            if(tipo_accion=="adorno"){
                if(mouse.buttons&1)a_mouse2=true;else if (a_mouse2){a_mouse2=false;
                    if(tile_elegida==-1){
                        int distancia=128;
                        int id=-1;
                        for(int i=0;i<adornos.size();i++){
                            if((mouse_pos-adornos[i].pos).get_magnitude()<distancia){
                               distancia=(mouse_pos-adornos[i].pos).get_magnitude();
                               id=i;
                            }
                        }
                        if(id!=-1){
                            adornos.erase(adornos.begin()+id);
                        }

                    }else{
                        ADORNO a;
                        if(al_key_down(&teclado,ALLEGRO_KEY_LSHIFT)||al_key_down(&teclado,ALLEGRO_KEY_RSHIFT)){
                            a.pos=mouse_pos;
                        }else{
                            a.pos=VECTOR((int)fmouse.x,(int)fmouse.y);
                            a.pos.multiply(64);
                            a.pos.y-=64;
                        }
                        a.id=tile_elegida;
                        bool unica=true;
                        for(ADORNO&ad:adornos){
                            float d=(ad.pos-a.pos).get_magnitude();
                            if(d<4)unica=false;
                        }
                        if(unica)
                            adornos.push_back(a);
                    }
                }
            }


            if(tipo_accion=="npc"){
                if(mouse.buttons&1)a_mouse2=true;else if (a_mouse2){a_mouse2=false;
                    if(tile_elegida==-1){
                        int distancia=128;
                        int id=-1;
                        for(int i=0;i<npcs.size();i++){
                            if((mouse_pos-npcs[i].pos).get_magnitude()<distancia){
                               distancia=(mouse_pos-npcs[i].pos).get_magnitude();
                               id=i;
                            }
                        }
                        if(id!=-1){
                            npcs.erase(npcs.begin()+id);
                        }

                    }else{
                        NPC n;
                        n.pos=VECTOR((int)fmouse.x,(int)fmouse.y);
                        n.pos.multiply(64);
                        n.id=tile_elegida;
                        npcs.push_back(n);
                    }
                }
            }










            if(tipo_accion=="elegir npc"){

                if(mouse.buttons&1){
                    int distancia=128;
                    int id=-1;
                    for(int i=0;i<npcs.size();i++){
                        if((mouse_pos-npcs[i].pos).get_magnitude()<distancia){
                           distancia=(mouse_pos-npcs[i].pos).get_magnitude();
                           id=i;
                        }
                    }
                    if(id!=-1){
                        npc_elegido=id;
                        boton_precio->letras="";
                        boton_cantidad->letras="";
                        t_nombre_npc->letras=npcs[id].nombre;
                    }

                }
            }















        }



        if(a_m_z!=mouse.z){
            camera.set_alto(camera.alto_p+((a_m_z-mouse.z)*10) );
            a_m_z=mouse.z;
        }
        camera.limpiar(255,255,255);
        mapa.pintar();
        for(int i=0;i<adornos.size();i++)
            adornos[i].pintar(mapa.animacion);

        for(int i=0;i<npcs.size();i++){
            npcs[i].selecionado=false;
            if(i==npc_elegido)
                npcs[i].selecionado=true;
            npcs[i].pintar();

        }
        camera.luz.clear();
        al_draw_bitmap(minimapa,wiew=="4"?352:0,0,0);
        inter.pintar();
        internpc.pintar();
        inter_zona.pintar();
        inter_buyitem.pintar();
        if(tile_elegida>=0){
            if(tipo_accion=="tile")
                camera.pintar_esprite(tiles_sprites[tile_elegida][0],mouse_pos+VECTOR(32,32),0,0,0,0,1,1);
            else if(tipo_accion=="wall")
                camera.pintar_esprite(walls_sprites[tile_elegida][0],mouse_pos+VECTOR(32,32),0,0,0,0,1,1);
            else if(tipo_accion=="adorno"){
                VECTOR pos;
                if(al_key_down(&teclado,ALLEGRO_KEY_LSHIFT)||al_key_down(&teclado,ALLEGRO_KEY_RSHIFT))
                    pos=mouse_pos;
                else{
                    pos=VECTOR((int)fmouse.x,(int)fmouse.y);
                    pos.multiply(64);
                    pos.y-=64;
                }

                camera.pintar_esprite(adornos_sprites[tile_elegida][0],pos,0,0,0,0,1,1);
            }
            else if(tipo_accion=="npc"){
                VECTOR pos;
                pos=VECTOR((int)fmouse.x,(int)fmouse.y);
                pos.multiply(64);
                camera.pintar_esprite(player_sprites[tile_elegida][0],pos,0,0,0,0,1,1);
            }
        }
        else{
            camera.frect(mouse_pos,mouse_pos+VECTOR(64,64),COLOR(0,0,0));
        }

        if(tipo_accion=="reespawn"||tipo_accion=="teletransportador"||tipo_accion=="borrar teletransportador")
            camera.frect(mouse_pos,mouse_pos+VECTOR(64,64),COLOR(0,0,0));

        al_draw_textf(font[20],al_map_rgb( 50, 50,50),camera.ancho_p-108,4,ALLEGRO_ALIGN_RIGHT,"%s",tipo_accion.c_str());
        al_draw_textf(font[20],al_map_rgb( 50, 50,50),camera.ancho_p-108,20,ALLEGRO_ALIGN_RIGHT,"%s",("x:"+itostr(mapa.get_tile_pos(mouse_pos).x)+" y:"+itostr(mapa.get_tile_pos(mouse_pos).y)).c_str());
        al_draw_textf(font[20],al_map_rgb( 50, 50,50),camera.ancho_p-108,40,ALLEGRO_ALIGN_RIGHT,"zonas:%i:",(int)zonas_de_spawn.size());
        al_draw_textf(font[20],al_map_rgb( 50, 50,50),camera.ancho_p-108,60,ALLEGRO_ALIGN_RIGHT,"tile:%i:",(int)tile_elegida);

        camera.actualizar();
    }



}





































