#ifndef PC
#include "allegro5/allegro.h"
#include "allegro5/allegro_font.h"
#include "allegro5/allegro_font.h"
#include"allegro5/allegro_ttf.h"
#include"allegro5/allegro_image.h"
#include "allegro5/allegro_primitives.h"
#include "allegro5/allegro_android.hpp"
#include <jni.h>
#include <android/native_activity.h>
#include <android/input.h>
#include <android/keycodes.h>
#include <sys/stat.h>
#include <android/log.h>
#define  LOG_TAG    "NDK"
#define  LOGI(...)  __android_log_print(ANDROID_LOG_INFO,LOG_TAG,__VA_ARGS__)
#define  LOGE(...)  __android_log_print(ANDROID_LOG_ERROR,LOG_TAG,__VA_ARGS__)
#else
#define LOGI printf
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include<allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#endif




#include<functional>
#include<fstream>
#include<stdio.h>
#include <thread>
#include<mutex>
#include<fstream>
#include<string>
#include <vector>
#include<math.h>
#include <dirent.h>
#include<map>
#ifndef M_PI
#define M_PI 3.14159265359
#endif
#define alto_camera 512
using namespace std;

typedef ALLEGRO_BITMAP* IMG;
IMG load_img(string path,float s){
    IMG r=al_load_bitmap(path.c_str());
    al_convert_mask_to_alpha(r, al_map_rgb(255,0,255));

    IMG aux=r;
    r=al_create_bitmap(al_get_bitmap_width(aux)*s,al_get_bitmap_height(aux)*s);
    IMG atarget=al_get_target_bitmap();
    al_set_target_bitmap(r);


    al_draw_scaled_rotated_bitmap(aux,0,0,0,0,s,s,0,0);

    al_set_target_bitmap(atarget);
    al_destroy_bitmap(aux);
    return r;
}

ALLEGRO_TOUCH_INPUT_STATE ret_state;
ALLEGRO_DISPLAY *display;
ALLEGRO_EVENT_QUEUE*queue;
ALLEGRO_EVENT_QUEUE*queue_display;
ALLEGRO_EVENT_QUEUE*queuekey;
ALLEGRO_TIMER*timer;
ALLEGRO_KEYBOARD_STATE teclado;
ALLEGRO_MOUSE_STATE mouse;
ALLEGRO_EVENT eventa;
ALLEGRO_EVENT eventkey;
#define t_max_font 200
ALLEGRO_FONT *font[t_max_font];
string itostr(int num){
    char cat[10];
    memset (cat,0,10);
    sprintf(cat,"%i",num);
    return cat;
}
int strtoi(string str){

    char cat[1024];
    memset (cat,0,1024);
    strcpy(cat,str.c_str());
    return atoi(cat);

}
string ftostr(float num){
    char cat[100];
    memset (cat,0,10);
    sprintf(cat,"%f",num);
    return cat;
}
float strtof(string str){

    char cat[1024];
    memset (cat,0,1024);
    strcpy(cat,str.c_str());
    return atof(cat);

}

class VECTOR{
public:
    float y=0;
    float x=0;
    VECTOR(){}
    VECTOR(float x_,float y_){
        x=x_;
        y=y_;
    }
    VECTOR multiply(float number){
        x=x*number;
        y=y*number;
        return *this;
    }
    VECTOR divide(float number){
        if(number!=0){
            x=x/number;
            y=y/number;
        }else{
            x=0;
            y=0;
        }
        return *this;
    }
    float get_magnitude(){
        return sqrt((x*x)+(y*y));
    }

    VECTOR rotate(float angle){
        float mag=get_magnitude();
        float ang=get_angle();
        x=mag*cos(((angle/180) *M_PI)+((ang/180) *M_PI));
        y=mag*sin(((angle/180) *M_PI)+((ang/180) *M_PI));
        return *this;
    }
    VECTOR normalize(){
        float mag=sqrt((x*x)+(y*y));
        if(mag!=0){
            x=x/mag;
            y=y/mag;
        }
        return *this;
    }
    float get_angle(){
        return atan2(y,x)*(180.0/M_PI);
    }
};
VECTOR mouse_pos;
float distance(VECTOR p1,VECTOR p2){
    return VECTOR(p1.x-p2.x,p1.y-p2.y).get_magnitude();
}

VECTOR operator+(VECTOR v1,VECTOR v2){
    return VECTOR(v1.x+v2.x,v1.y+v2.y);
}
VECTOR operator-(VECTOR v1,VECTOR v2){
    return VECTOR(v1.x-v2.x,v1.y-v2.y);
}
basic_ostream<char>&operator<<(basic_ostream<char>&o,VECTOR v){
    o<<"x:"<<v.x<<" y:"<<v.y;
    return o;
}


void operator+=(VECTOR&v1,VECTOR v2){
    v1.x+=v2.x;
    v1.y+=v2.y;
}
void operator-=(VECTOR&v1,VECTOR v2){
    v1.x-=v2.x;
    v1.y-=v2.y;
}

bool operator==(VECTOR v1,VECTOR v2){
    return v1.x==v2.x&&v1.y==v2.y;
}
bool operator!=(VECTOR v1,VECTOR v2){
    return v1.x!=v2.x||v1.y!=v2.y;
}

#define default_color 0
struct COLOR{
    unsigned char r=default_color,g=default_color,b=default_color;
    COLOR(){}
    COLOR(unsigned char r_,unsigned char g_,unsigned char b_){
        r=r_;
        g=g_;
        b=b_;
    }
    int get_force(){
        float r=r+g+b;
        return r/3;
    }
};




class LUZ{
public:
    VECTOR pos;
    COLOR c;
    int distancia=512;
    LUZ(VECTOR pos_,COLOR c_,int distancia_){
        pos=pos_;
        c=c_;
        distancia=distancia_;
    }
};
COLOR operator+=(COLOR c,COLOR c2){
    int r=((int)c.r+c2.r)/2;
    int g=((int)c.g+c2.g)/2;
    int b=((int)c.b+c2.b)/2;
    return COLOR(r,g,b);
}

IMG centrar_bitmap(IMG img_){
    al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
    IMG img=al_clone_bitmap(img_);
    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);
    int x_max=0;
    int y_max=0;
    int x_min=al_get_bitmap_width(img);
    int y_min=al_get_bitmap_height(img);
    for(int i=0;i<al_get_bitmap_width(img);i++){
        for(int j=0;j<al_get_bitmap_height(img);j++){
            unsigned char r,g,b,a;
            al_unmap_rgba(al_get_pixel(img,i,j),&r,&g,&b,&a);
            if(a!=0){
                if(i<x_min)x_min=i;
                if(j<y_min)y_min=j;
                if(i>x_max)x_max=i;
                if(j>y_max)y_max=j;
            }
        }
    }
    IMG r=al_create_bitmap(x_max-x_min,y_max-y_min);
    al_set_target_bitmap(r);
    al_draw_bitmap_region(img,
    x_min, y_min, x_max-x_min,y_max-y_min, 0, 0, 0);
    al_set_target_backbuffer(display);
    al_destroy_bitmap(img);
    al_destroy_bitmap(img_);
    return r;
}


void actualizar_entradas();



COLOR luz_natural=COLOR(55,55,55);
struct CAMERA{
    vector<LUZ>luz;
    int add_luz(LUZ l){
        luz.push_back(l);
        return luz.size()-1;
    }


    ALLEGRO_TRANSFORM camt;

    float rel=1;
    float ancho_p=1;
    float alto_p=1;
    VECTOR pos=VECTOR(0,0);

    void limpiar(int r,int g,int b){
        actualizar_entradas();
        al_identity_transform(&camt); // Reset
        //al_translate_transform(&camt, rel, rel); // Center the camera
        al_scale_transform(&camt, rel,rel); // Scale to range from -1 to 1
        al_translate_transform(&camt, 0,0); // Move the camera around
        al_use_transform(&camt); // Use the transform
        al_clear_to_color(al_map_rgb(r,g,b));
    }


    void actualizar(){
        al_flip_display();
    }
    void set_alto(float alto_){/*
        if(alto_>2048)
            alto_=2048;
        if(alto_<128)
            alto_=128;*/
        alto_p=alto_;
        float ancho_=alto_*((float)al_get_display_width(display)/(float)al_get_display_height(display));
        alto_p=alto_;
        ancho_p=ancho_;
        rel=al_get_display_width(display)/ancho_;
    }
    bool is_on_screen(VECTOR posi,int w,int h){
        return ((posi.x-(w))-(pos.x-(ancho_p/2))<ancho_p&&(posi.x)-(pos.x-(ancho_p/2))>w*-1&&(posi.y-(h))-(pos.y-(alto_p/2))<alto_p&&(posi.y)-(pos.y-(alto_p/2))>h*-1);
    }

    void text(VECTOR posi,COLOR c,int t,string text){
        posi.x=(posi.x+(ancho_p/2))-(pos.x);
        posi.y=(posi.y+(alto_p /2))-(pos.y);
        al_draw_text(font[t],al_map_rgb(c.r,c.g,c.b), posi.x, posi.y, ALLEGRO_ALIGN_CENTRE,text.c_str());
    }
    void line3(VECTOR p1,VECTOR p2,COLOR c,float t){
        vector<VECTOR>puntos;
        p1.x=(p1.x+(ancho_p/2))-(pos.x);
        p1.y=(p1.y+(alto_p /2))-(pos.y);
        p2.x=(p2.x+(ancho_p/2))-(pos.x);
        p2.y=(p2.y+(alto_p /2))-(pos.y);
        bool terminado=false;
        while(!terminado){
            al_draw_filled_circle(p1.x,p1.y,4,al_map_rgba(c.r,c.g,c.b,100));
            for(int i=0;i<20;i++){
                VECTOR dir=(p2-p1).normalize();
                if((p2-p1).get_magnitude()<2){
                    terminado=true;
                    break;
                }
                p1+=dir;
            }
        }
    }
    void line2(VECTOR p1,VECTOR p2,COLOR c,float t){

        p1.x=(p1.x+(ancho_p/2))-(pos.x);
        p1.y=(p1.y+(alto_p /2))-(pos.y);
        p2.x=(p2.x+(ancho_p/2))-(pos.x);
        p2.y=(p2.y+(alto_p /2))-(pos.y);
        al_draw_line(p1.x,p1.y,p2.x,p2.y,al_map_rgba(c.r,c.g,c.b,100),t);
    }

    void line(VECTOR p1,VECTOR p2,COLOR c,float t){

        p1.x=(p1.x+(ancho_p/2))-(pos.x);
        p1.y=(p1.y+(alto_p /2))-(pos.y);
        p2.x=(p2.x+(ancho_p/2))-(pos.x);
        p2.y=(p2.y+(alto_p /2))-(pos.y);
        al_draw_line(p1.x,p1.y,p2.x,p2.y,al_map_rgb(c.r,c.g,c.b),t);
    }
    void frect(VECTOR p1,VECTOR p2,COLOR c){

        p1.x=(p1.x+(ancho_p/2))-(pos.x);
        p1.y=(p1.y+(alto_p /2))-(pos.y);
        p2.x=(p2.x+(ancho_p/2))-(pos.x);
        p2.y=(p2.y+(alto_p /2))-(pos.y);
        al_draw_filled_rectangle(p1.x,p1.y,p2.x,p2.y,al_map_rgb(c.r,c.g,c.b));
    }
    void rect(VECTOR p1,VECTOR p2,COLOR c,float t){

        p1.x=(p1.x+(ancho_p/2))-(pos.x);
        p1.y=(p1.y+(alto_p /2))-(pos.y);
        p2.x=(p2.x+(ancho_p/2))-(pos.x);
        p2.y=(p2.y+(alto_p /2))-(pos.y);
        al_draw_rectangle(p1.x,p1.y,p2.x,p2.y,al_map_rgb(c.r,c.g,c.b),t);
    }
    void pintar_esprite(IMG b,VECTOR posi,float angulo,bool flipx,bool flipy,bool usar_luz,float sx,float sy){
        if(b==NULL)
            return;

        if(distance(pos,posi)> hypot(al_get_bitmap_width(b)/2,al_get_bitmap_height(b)/2)+hypot(alto_p/2,ancho_p/2) ){return;}


        int cr=luz_natural.r;
        int cg=luz_natural.g;
        int cb=luz_natural.b;
        if(usar_luz){
            for(int i=0;i<luz.size();i++){
                if(luz[i].c.r<cr||cr==255)continue;
                float d=luz[i].distancia-VECTOR(posi.x-luz[i].pos.x,posi.y-luz[i].pos.y).get_magnitude();
                if(d<0)d=0;
                d=(d*(float)luz[i].c.r)/(float)luz[i].distancia;
                if(d>cr){cr=d;}
            }
            for(int i=0;i<luz.size();i++){
                if(luz[i].c.g<cg||cg==255)continue;
                float d=luz[i].distancia-VECTOR(posi.x-luz[i].pos.x,posi.y-luz[i].pos.y).get_magnitude();
                if(d<0)d=0;
                d=(d*(float)luz[i].c.g)/(float)luz[i].distancia;
                if(d>cg){cg=d;}
            }
            for(int i=0;i<luz.size();i++){
                if(luz[i].c.b<cb||cb==255)continue;
                float d=luz[i].distancia-VECTOR(posi.x-luz[i].pos.x,posi.y-luz[i].pos.y).get_magnitude();
                if(d<0)d=0;
                d=(d*(float)luz[i].c.b)/(float)luz[i].distancia;
                if(d>cb){cb=d;}
            }
        }else {cr=255;cg=255;cb=255;}



        int flag=0;
        if(flipx&&flipy)
            flag=ALLEGRO_FLIP_VERTICAL|ALLEGRO_FLIP_HORIZONTAL;
        if(flipx&&!flipy)
            flag=ALLEGRO_FLIP_VERTICAL;
        if(!flipx&&flipy)
            flag=ALLEGRO_FLIP_HORIZONTAL;



        posi.x=(posi.x+(ancho_p/2))-(pos.x);
        posi.y=(posi.y+(alto_p /2))-(pos.y);
 //       al_draw_tinted_rotated_bitmap       (b,al_map_rgb(c,c,c),al_get_bitmap_width(b) /2,al_get_bitmap_height(b)/2,posi.x,posi.y,     angulo*M_PI/180,flag);
        al_draw_tinted_scaled_rotated_bitmap(
                                             b,
                                             al_map_rgb(cr,cg,cb),
                                             al_get_bitmap_width(b) /2,
                                             al_get_bitmap_height(b) /2,
                                             posi.x,
                                             posi.y,
                                             sx,
                                             sy,
                                             angulo*M_PI/180,
                                             flag);




        return;
    }



}camera;




void fhilokey();


void actualizar_entradas(){

    while(true){

        al_wait_for_event(queue, &eventa);
        if(eventa.type==ALLEGRO_EVENT_TIMER)
            break;
    }
    while(!al_is_event_queue_empty(queue_display)){
        al_get_next_event(queue_display,&eventa);
        if(eventa.type==ALLEGRO_EVENT_DISPLAY_CLOSE){
            al_destroy_display(display);
            exit(1);
        }
        if(eventa.type==ALLEGRO_EVENT_DISPLAY_RESIZE){
            al_acknowledge_resize(display);
            if(al_get_display_width(display)<400){
                al_resize_display(display,400 , al_get_display_height(display));
            }
            if(al_get_display_height(display)<300){
                al_resize_display(display,al_get_display_width(display) ,300 );
            }
            camera.set_alto(alto_camera);
        }

    }
    fhilokey();
#ifdef PC
    mouse_pos= VECTOR( (((float)mouse.x)-(al_get_display_width (display)/2))/camera.rel,(((float)mouse.y)-(al_get_display_height(display)/2))/camera.rel   )+camera.pos;
    al_get_mouse_state(&mouse);
#else
    al_get_touch_input_state(&ret_state);
#endif
    al_get_keyboard_state(&teclado);

}




bool compare_angle(int a1,int a2,int ran){
    if(a1==a2)return true;
    a1+=180;
    a2+=180;
    int aa1=a1;
    for(int i=0;i<ran;i++){
        a1++;
        if(a1>360)a1-=360;
        if(a1==a2)return true;
    }
    a1=aa1;
    for(int i=0;i<ran;i++){
        a1--;
        if(a1<0)a1+=360;
        if(a1==a2)return true;
    }
    return false;
}








bool is_dir(string dir){
    DIR * directorio= opendir(dir.c_str());
    if (directorio){
        closedir(directorio);
        return true;
    }
    else{
        return false;
    }
    return false;
}
bool allegro_is_installed=false;
class timer_function{
    ALLEGRO_TIMER*timer;
    function<void(void)> t;
    int intervalo;
public:
    ~timer_function(){
        al_destroy_timer(timer);
    }
    timer_function(function<void(void)> t_,int intervalo_){
        intervalo=intervalo_;
        timer = al_create_timer(0.001);
        al_start_timer(timer);
        t=t_;
    }
    void execute(){
        if(al_get_timer_count(timer)>=intervalo){
            al_set_timer_count(timer,0);
            t();
        }
    }
};
mutex mutex_hilo;
char char_input=0;
char get_char_for_text_input(){
    mutex_hilo.lock();
    char r=char_input;
    char_input=0;
    mutex_hilo.unlock();
    return  r;
}
bool avanzar_tile=false;
bool retroceder_tile=false;
void fhilokey(){
    avanzar_tile=false;
    retroceder_tile=false;
    while (!al_is_event_queue_empty(queuekey)){
        ALLEGRO_EVENT eventa;
        al_wait_for_event(queuekey, &eventa);
        mutex_hilo.lock();

        if(eventa.type==ALLEGRO_EVENT_KEY_CHAR){
            if(eventa.keyboard.keycode==ALLEGRO_KEY_RIGHT){
                char_input=-1;
                avanzar_tile=true;
            }
            else if(eventa.keyboard.keycode==ALLEGRO_KEY_LEFT){
                char_input=-2;
                retroceder_tile=true;
            }
            else if(eventa.keyboard.unichar==8)
                char_input=-4;
            else if(eventa.keyboard.unichar==13)
                char_input=-3;


            else if(eventa.keyboard.unichar==231)
                char_input=1;
            else if(eventa.keyboard.unichar==199)
                char_input=2;




            else if(eventa.keyboard.unichar==241)
                char_input='~';
            else if(eventa.keyboard.unichar==209)
                char_input='^';
            else {
                char_input=0;
                string caracteres_permitidos="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-,:";
                for(int i=0;i<(int)caracteres_permitidos.size();i++){
                    if((signed char)eventa.keyboard.unichar==caracteres_permitidos[i]){
                        char_input=eventa.keyboard.unichar;
                    }
                }

            }

        }
        mutex_hilo.unlock();
    }
}
#include<iostream>
void init(){



    if (!al_init()) {
        exit(1);
    }



    al_set_app_name("f345");
    string appdata=al_path_cstr(al_get_standard_path(ALLEGRO_USER_DATA_PATH), '/');

    if(is_dir(appdata)){
        LOGI("%s%s",appdata.c_str()," si existe\n");
    }
    else{
        LOGI("%s%s",appdata.c_str()," no existe\n");
        LOGI("creando\n");
        al_make_directory(appdata.c_str());
        if(is_dir(appdata))
            LOGI("correcto\n");
        else
            LOGI("fallo\n");
    }
    app_data_path=appdata;











    al_init_image_addon();
    al_init_font_addon();


    srand(time(NULL));


    al_init_ttf_addon();
    al_init_primitives_addon();
    timer = al_create_timer((float)1.0 / FPS);
    queue = al_create_event_queue();
    queuekey= al_create_event_queue();
    queue_display= al_create_event_queue();



    al_register_event_source(queue, al_get_timer_event_source(timer));
#ifndef PC
    al_install_touch_input();

    //al_register_event_source(queue,al_get_touch_input_event_source());
    al_set_new_display_option(ALLEGRO_SUPPORTED_ORIENTATIONS, ALLEGRO_DISPLAY_ORIENTATION_ALL, ALLEGRO_REQUIRE);

    al_android_set_apk_file_interface();
#else
    al_install_mouse();
#endif

    al_install_keyboard();
    for(int i=0;i<t_max_font;i++)
        font[i] = al_load_ttf_font("res//f.ttf", i, ALLEGRO_TTF_MONOCHROME);//al_create_builtin_font();
    al_start_timer(timer);
    al_set_new_display_flags(ALLEGRO_RESIZABLE);
    al_set_new_display_flags(ALLEGRO_FULLSCREEN_WINDOW);


    display = al_create_display(800/2, 600/2);

    al_clear_to_color(al_map_rgb(50,50,50));
    al_flip_display();
    camera.set_alto(alto_camera);
    al_register_event_source(queue_display, al_get_display_event_source(display));
    al_register_event_source(queuekey, al_get_keyboard_event_source());
#ifndef PC
    pio.carga();
#endif

}




vector <ALLEGRO_BITMAP*> new_img_h(ALLEGRO_BITMAP*sprites,int mx,int my,int y,int x1,int x2){
    vector <ALLEGRO_BITMAP*>retorno;

    for(int i=x1;i<=x2;i++){
        retorno.push_back(al_create_bitmap(mx,my));
        al_set_target_bitmap(retorno[retorno.size()-1]);
        al_draw_bitmap_region(sprites,mx*i,my*y,mx,my,0,0,0);
    }
    al_set_target_backbuffer(display);
    return retorno;
}
vector <ALLEGRO_BITMAP*> new_img_v(ALLEGRO_BITMAP*sprites,int mx,int my,int x,int y1,int y2){
    vector <ALLEGRO_BITMAP*>retorno;

    for(int i=y1;i<=y2;i++){
        retorno.push_back(al_create_bitmap(mx,my));
        al_set_target_bitmap(retorno[retorno.size()-1]);
        al_draw_bitmap_region(sprites,mx*x,my*i,mx,my,0,0,0);
    }
    al_set_target_backbuffer(display);
    return retorno;
}
string to_str(vector<int>v,vector<int>prob){
    if(v.empty())return "";
    string r;
    for(int i=0;i<v.size();i++){
        r+=itostr(v[i])+":"+itostr(prob[i])+",";
    }
    r.pop_back();
    return r;
}
struct to_vec_ret{
    int skin;
    int prob;
    to_vec_ret(string str){
        string s1;
        string s2;
        bool s1e=false;
        for(char&c:str){
            if(c==':')
                s1e=true;
            else{
                if(s1e)
                    s2.push_back(c);
                else
                    s1.push_back(c);
            }
        }
        skin=strtoi(s1);
        prob=strtoi(s2);
        if(s2.empty()){
            prob=-1;
        }
    }
};

vector<to_vec_ret> to_vec(string str){
    string buf;
    vector<to_vec_ret> r;
    for(char&c:str){
        if(c==','){
            if(!buf.empty())
                r.push_back(to_vec_ret(buf));
            buf.clear();
        }else{
            buf.push_back(c);
        }
    }
    if(!buf.empty())
    r.push_back(to_vec_ret(buf));
    return r;
}



COLOR get_color_of_bitmap(IMG img_){
    al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
    IMG img=al_clone_bitmap(img_);
    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);
    map<char,map<char,map<char,int>>>  colores;
    for(int i=0;i<al_get_bitmap_width(img);i++){
        for(int j=0;j<al_get_bitmap_height(img);j++){
            unsigned char r,g,b,a;
            al_unmap_rgba(al_get_pixel(img,i,j),&r,&g,&b,&a);
            if(a!=0){
                colores[r][g][b]++;
            }
        }
    }
    COLOR ret;
    int votos=0;
    for(auto r:colores)
        for(auto g:r.second)
            for(auto b:g.second){
                if(b.second>votos){
                    votos=b.second;
                    ret=COLOR(r.first,g.first,b.first);
                }
            }

    return ret;

}
int bh(IMG img){
    return al_get_bitmap_height(img);
}
int bw(IMG img){
    return al_get_bitmap_width(img);
}
