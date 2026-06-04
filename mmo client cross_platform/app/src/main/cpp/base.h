#ifndef PC
#include "allegro5/allegro.h"
#include "allegro5/allegro_font.h"
#include "allegro5/allegro_font.h"
#include"allegro5/allegro_ttf.h"
#include"allegro5/allegro_image.h"
#include "allegro5/allegro_primitives.h"
#include "allegro5/allegro_audio.h"
#include "allegro5/allegro_acodec.h"
#include "allegro5/allegro_android.hpp"
#include "allegro5/allegro_color.h"
#include <jni.h>
#include <android/native_activity.h>
#include <android/input.h>
#include <android/keycodes.h>
#include <sys/stat.h>
#include <android/log.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#define  LOG_TAG    "NDK"
#define  LOGI(...)  __android_log_print(ANDROID_LOG_INFO,LOG_TAG,__VA_ARGS__)
#define  LOGE(...)  __android_log_print(ANDROID_LOG_ERROR,LOG_TAG,__VA_ARGS__)
#else

#define LOGI printf
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <allegro5/allegro_native_dialog.h>
#include <allegro5/allegro_windows.h>
#include <allegro5/allegro_color.h>
#include <allegro5/allegro_opengl.h>
#include <allegro5/allegro_direct3d.h>
#endif



#include<sstream>
#include<functional>
#include<fstream>
#include<stdio.h>
#include <thread>
#include<mutex>
#include<fstream>
#include<string>
#include <vector>
//#include<math.h>
#include<cmath>
#include <dirent.h>
#include<map>
#include <clocale>
#include <algorithm>
#include "random.h"
#include <queue>
#ifndef M_PI
#define M_PI 3.14159265359
#endif
#define alto_camera 512

ALLEGRO_SHADER*shader;
bool controles_sencillos=false;
inline bool nombre_es_valido(string n){
    if(n[0]=='_')return false;
    for(char c:n){
        if(c==' ')return false;
    }
    return true;
}
void save_file(string,string);
ALLEGRO_DISPLAY *display;
#include "pio.h"
#include "colision.h"
typedef ALLEGRO_BITMAP* IMG;
inline IMG load_img(string path,float s=1){
    IMG r=al_load_bitmap(path.c_str());
    al_convert_mask_to_alpha(r, al_map_rgb(255,0,255));
    if(s==1)return r;

    IMG aux=r;
    r=al_create_bitmap(al_get_bitmap_width(aux)*s,al_get_bitmap_height(aux)*s);
    IMG atarget=al_get_target_bitmap();
    al_set_target_bitmap(r);
    al_clear_to_color(al_map_rgba(0,0,0,0));

    al_draw_scaled_rotated_bitmap(aux,0,0,0,0,s,s,0,0);

    al_set_target_bitmap(atarget);
    al_destroy_bitmap(aux);
    return r;
}

bool funcion(string str){
    cout<<str<<endl;
    return true;
}

ALLEGRO_TOUCH_INPUT_STATE ret_state;
ALLEGRO_EVENT_QUEUE*queue_timer;
ALLEGRO_EVENT_QUEUE*queue_display;
ALLEGRO_EVENT_QUEUE*queuekey;
ALLEGRO_TIMER*timer;
ALLEGRO_TIMER*clockt;
ALLEGRO_KEYBOARD_STATE teclado;
ALLEGRO_MOUSE_STATE mouse;
ALLEGRO_EVENT eventkey;
#define t_max_font 200
ALLEGRO_FONT *font[t_max_font];
static float minimap_scale=1;

class VECTOR{
public:
    float y=0;
    float x=0;
    VECTOR(){}
    inline VECTOR(float x_,float y_){
        x=x_;
        y=y_;
    }
    inline VECTOR multiply(float number){
        x=x*number;
        y=y*number;
        return *this;
    }
    inline VECTOR divide(float number){
        if(number!=0){
            x=x/number;
            y=y/number;
        }else{
            x=0;
            y=0;
        }
        return *this;
    }
    inline float get_magnitude(){
        return sqrt((x*x)+(y*y));
    }

    inline VECTOR rotate(float angle){
        float mag=get_magnitude();
        float ang=get_angle();
        x=mag*cos(((angle/180) *M_PI)+((ang/180) *M_PI));
        y=mag*sin(((angle/180) *M_PI)+((ang/180) *M_PI));
        return *this;
    }
    inline VECTOR normalize(){
        float mag=sqrt((x*x)+(y*y));
        if(mag!=0){
            x=x/mag;
            y=y/mag;
        }
        return *this;
    }
    inline float get_angle(){
        return atan2(y,x)*(180.0/M_PI);
    }
};
#include "pathFind2.hpp"

VECTOR mouse_pos;
inline float distance(VECTOR p1,VECTOR p2){
    return VECTOR(p1.x-p2.x,p1.y-p2.y).get_magnitude();
}

inline VECTOR operator+(VECTOR v1,VECTOR v2){
    return VECTOR(v1.x+v2.x,v1.y+v2.y);
}
inline VECTOR operator*(VECTOR v1,VECTOR v2){
    return VECTOR(v1.x*v2.x,v1.y*v2.y);
}
inline VECTOR operator-(VECTOR v1,VECTOR v2){
    return VECTOR(v1.x-v2.x,v1.y-v2.y);
}
inline basic_ostream<char>&operator<<(basic_ostream<char>&o,VECTOR v){
    o<<"x:"<<v.x<<" y:"<<v.y;
    return o;
}
inline VECTOR ochodir(VECTOR v){
    if(v.get_magnitude()==0)
        return v;
    v.normalize();
    float angle=v.get_angle();

    angle+=360;
    angle+=(45/2);

    angle=(angle/360)*8;
//    angle=(angle/8)*360;
    angle=(int)angle*45;
    v=VECTOR(1,0);
    v.rotate(angle);

    v.multiply(2);
    v.x=(int)v.x;
    v.y=(int)v.y;
    v.normalize();


    return v;
}


inline void operator+=(VECTOR&v1,VECTOR v2){
    v1.x+=v2.x;
    v1.y+=v2.y;
}
inline void operator-=(VECTOR&v1,VECTOR v2){
    v1.x-=v2.x;
    v1.y-=v2.y;
}

inline bool operator==(VECTOR v1,VECTOR v2){
    return v1.x==v2.x&&v1.y==v2.y;
}
inline bool operator!=(VECTOR v1,VECTOR v2){
    return v1.x!=v2.x||v1.y!=v2.y;
}

#define default_color 0
struct COLOR{
    unsigned char r=default_color,g=default_color,b=default_color;
    COLOR(){}
    ALLEGRO_COLOR to_allegro(){
        return al_map_rgb(r,g,b);
    }
    inline COLOR(unsigned char r_,unsigned char g_,unsigned char b_){
        r=r_;
        g=g_;
        b=b_;
    }
    inline ALLEGRO_COLOR get_color(){
        return al_map_rgb(r,g,b);
    }
};

inline bool operator==(COLOR&c1,COLOR&c2){
    return c1.r==c2.r&&c1.g==c2.g&&c1.b==c2.b;
}
inline bool operator!=(COLOR&c1,COLOR&c2){
    return !(c1==c2);
}



class LUZ{
public:
    VECTOR pos;
    COLOR c;
    float distancia=512;
    inline LUZ(){}
    inline LUZ(VECTOR pos_,COLOR c_,float distancia_){
        pos=pos_;
        c=c_;
        distancia=distancia_;
    }
};
inline COLOR operator+=(COLOR c,COLOR c2){
    int r=((int)c.r+c2.r)/2;
    int g=((int)c.g+c2.g)/2;
    int b=((int)c.b+c2.b)/2;
    return COLOR(r,g,b);
}
inline bool bitmap_is_empty(IMG img_){
    al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
    IMG img=al_clone_bitmap(img_);
    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);
    for(int i=0;i<al_get_bitmap_width(img);i++){
        for(int j=0;j<al_get_bitmap_height(img);j++){
            unsigned char r,g,b,a;
            al_unmap_rgba(al_get_pixel(img,i,j),&r,&g,&b,&a);
            if(a!=0){
                al_destroy_bitmap(img);
                return false;
            }
        }
    }
    al_destroy_bitmap(img);
    return true;
}
inline IMG centrar_bitmap(IMG img_){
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
    x_max++;
    y_max++;
    IMG r=al_create_bitmap(x_max-x_min,y_max-y_min);
    al_set_target_bitmap(r);
    al_clear_to_color(al_map_rgba(0,0,0,0));
    al_draw_bitmap_region(img,
    x_min, y_min, (x_max-x_min),(y_max-y_min), 0, 0, 0);
    al_set_target_backbuffer(display);
    al_destroy_bitmap(img);
    al_destroy_bitmap(img_);
    return r;
}
string get_str(string);
void arreglar_str(string&str){

    if(str.empty())return;
    string a_str=str;
    for(int i=0;i<str.size();i++){
        bool borrar=false;
        bool continuar=false;
        switch(str[i]){
            case -31:str[i]=17;continuar=true;break;
            case -23:str[i]=18;continuar=true;break;
            case -19:str[i]=19;continuar=true;break;
            case -13:str[i]=20;continuar=true;break;
            case -6 :str[i]=21;continuar=true;break;
            case -63:str[i]=22;continuar=true;break;
            case -55:str[i]=23;continuar=true;break;
            case -51:str[i]=24;continuar=true;break;
            case -45:str[i]=25;continuar=true;break;
            case -38:str[i]=26;continuar=true;break;
            case -65:str[i]=27;continuar=true;break;
        }
        if(continuar)continue;

        if(i+1>=str.size())break;




        if(str[i]==-62&&str[i+1]==-65){
            str[i]=27;
            borrar=true;
        }else if(str[i]==-61){
            switch(str[i+1]){
                case -95:str[i]=17;borrar=true;break;
                case -87:str[i]=18;borrar=true;break;
                case -83:str[i]=19;borrar=true;break;
                case -77:str[i]=20;borrar=true;break;
                case -70:str[i]=21;borrar=true;break;
                case -127:str[i]=22;borrar=true;break;
                case -119:str[i]=23;borrar=true;break;
                case -115:str[i]=24;borrar=true;break;
                case -109:str[i]=25;borrar=true;break;
                case -102:str[i]=26;borrar=true;break;
            }
        }
        if(borrar){
            str.erase(str.begin()+i+1);
        }
    }
}

inline void actualizar_entradas();
COLOR combine_color(COLOR a,COLOR bb){
    float r=(float)bb.r/255;
    float g=(float)bb.g/255;
    float b=(float)bb.b/255;
    return COLOR(a.r*r,a.g*g,a.b*b);
}
ALLEGRO_COLOR get_inverse_color(ALLEGRO_COLOR color) {
    // Obtener los componentes RGBA del color
    float r, g, b, a;
    al_unmap_rgba_f(color, &r, &g, &b, &a);
    // Calcular el inverso de cada componente
    r = 1.0f - r;
    g = 1.0f - g;
    b = 1.0f - b;

    // Crear un nuevo color con los componentes invertidos y la misma transparencia
    return al_map_rgba_f(r, g, b, a);
}
IMG get_img_white_atlas(IMG bmp);

COLOR luz_natural=COLOR(255,255,255);
COLOR luz_natural_dia=COLOR(255,255,255);
COLOR luz_natural_noche=COLOR(55,55,55);
//COLOR luz_natural_noche=COLOR(0,0,0);
struct CAMERA{
    vector<LUZ>luz;

    bool anim_golpeado=false;
    bool interactuable=false;

    ALLEGRO_TRANSFORM camt;

    float rel=1;
    float ancho_p=1;
    float alto_p=1;
    float angle=0;
    VECTOR pos=VECTOR(0,0);
    COLOR pintar_siguiente=COLOR(255,255,255);
    int alfa_pintar_siguiente=255;
    inline void add_luz(LUZ l){
        if(RectBall(pos.x,pos.y,ancho_p,alto_p,l.pos.x,l.pos.y,l.distancia)){
            luz.push_back(l);
        }
    }
    inline void limpiar(int r,int g,int b){
        actualizar_entradas();

        al_identity_transform(&camt);
        al_scale_transform(&camt, rel,rel);
        al_translate_transform(&camt,-((ancho_p/2)*rel),-((alto_p/2)*rel));
        al_rotate_transform(&camt, angle*M_PI/180);
        al_translate_transform(&camt,(ancho_p/2)*rel,(alto_p/2*rel));


        al_use_transform(&camt); // Use the transform
        if(r>=0)al_clear_to_color(al_map_rgb(r,g,b));
    }


    inline void actualizar(){
        al_flip_display();
    }
    inline void set_alto(float alto_){
        /*
        if(alto_>2048)
            alto_=2048;
        if(alto_<128)
            alto_=128;*/
        alto_p=alto_;
        float ancho_=alto_*((float)al_get_display_width(display)/(float)al_get_display_height(display));
        alto_p=alto_;
        ancho_p=ancho_;
        rel=al_get_display_width(display)/ancho_;
        al_identity_transform(&camt);
        al_scale_transform(&camt, rel,rel);
        al_translate_transform(&camt,-((ancho_p/2)*rel),-((alto_p/2)*rel));
        al_rotate_transform(&camt, angle*M_PI/180);
        al_translate_transform(&camt,(ancho_p/2)*rel,(alto_p/2*rel));
        al_use_transform(&camt);
    }
    inline bool is_on_screen(VECTOR posi,int w,int h){
        return ((posi.x-(w))-(pos.x-(ancho_p/2))<ancho_p&&(posi.x)-(pos.x-(ancho_p/2))>w*-1&&(posi.y-(h))-(pos.y-(alto_p/2))<alto_p&&(posi.y)-(pos.y-(alto_p/2))>h*-1);
    }

    inline void text(VECTOR posi,COLOR c,int t,string text,int flag=ALLEGRO_ALIGN_CENTRE){

        posi.x=(posi.x+(ancho_p/2))-(pos.x);
        posi.y=(posi.y+(alto_p /2))-(pos.y);
        al_draw_text(font[t],al_map_rgb(c.r,c.g,c.b), posi.x, posi.y,flag ,text.c_str());
    }
    inline void line3(VECTOR p1,VECTOR p2,COLOR c,float t){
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
    inline void line2(VECTOR p1,VECTOR p2,COLOR c,float t){

        p1.x=(p1.x+(ancho_p/2))-(pos.x);
        p1.y=(p1.y+(alto_p /2))-(pos.y);
        p2.x=(p2.x+(ancho_p/2))-(pos.x);
        p2.y=(p2.y+(alto_p /2))-(pos.y);
        al_draw_line(p1.x,p1.y,p2.x,p2.y,al_map_rgba(c.r,c.g,c.b,100),t);
    }

    inline void line(VECTOR p1,VECTOR p2,COLOR c,float t){

        p1.x=(p1.x+(ancho_p/2))-(pos.x);
        p1.y=(p1.y+(alto_p /2))-(pos.y);
        p2.x=(p2.x+(ancho_p/2))-(pos.x);
        p2.y=(p2.y+(alto_p /2))-(pos.y);
        al_draw_line(p1.x,p1.y,p2.x,p2.y,al_map_rgb(c.r,c.g,c.b),t);
    }
    inline void line4(VECTOR p1,VECTOR p2,COLOR c,float t){

        p1.x=(p1.x+(ancho_p/2))-(pos.x);
        p1.y=(p1.y+(alto_p /2))-(pos.y);
        p2.x=(p2.x+(ancho_p/2))-(pos.x);
        p2.y=(p2.y+(alto_p /2))-(pos.y);
        al_draw_line(p1.x,p1.y,p2.x,p2.y,al_map_rgba(c.r,c.g,c.b,170),t+4);
        al_draw_line(p1.x,p1.y,p2.x,p2.y,al_map_rgba(c.r,c.g,c.b,200),t+2);
        al_draw_line(p1.x,p1.y,p2.x,p2.y,al_map_rgba(c.r,c.g,c.b,255),t);

        al_draw_filled_circle(p2.x,p2.y,t+4,al_map_rgba(c.r,c.g,c.b,170));
        al_draw_filled_circle(p2.x,p2.y,t+2,al_map_rgba(c.r,c.g,c.b,200));
        al_draw_filled_circle(p2.x,p2.y,t  ,al_map_rgba(c.r,c.g,c.b,255));
    }
    inline void frect(VECTOR p1,VECTOR p2,COLOR c,unsigned char alfa=255){

        p1.x=(p1.x+(ancho_p/2))-(pos.x);
        p1.y=(p1.y+(alto_p /2))-(pos.y);
        p2.x=(p2.x+(ancho_p/2))-(pos.x);
        p2.y=(p2.y+(alto_p /2))-(pos.y);
        al_draw_filled_rectangle(p1.x,p1.y,p2.x,p2.y,al_map_rgba(c.r,c.g,c.b,alfa));
    }
    inline void rect(VECTOR p1,VECTOR p2,COLOR c,float t){
        p1.x=(p1.x+(ancho_p/2))-(pos.x);
        p1.y=(p1.y+(alto_p /2))-(pos.y);
        p2.x=(p2.x+(ancho_p/2))-(pos.x);
        p2.y=(p2.y+(alto_p /2))-(pos.y);
        al_draw_rectangle(p1.x,p1.y,p2.x,p2.y,al_map_rgb(c.r,c.g,c.b),t);
    }
    void set_clipping(VECTOR p,VECTOR tam){
        p.x=(((p.x-pos.x)*rel)+(al_get_display_width (display)/2));
        p.y=(((p.y-pos.y)*rel)+(al_get_display_height(display)/2));
        al_set_clipping_rectangle(p.x,p.y,tam.x*rel,tam.y*rel);
    }
    inline void circle(VECTOR p,int r,COLOR c,float t,unsigned char a=255){
        p.x=(p.x+(ancho_p/2))-(pos.x);
        p.y=(p.y+(alto_p /2))-(pos.y);
        al_draw_circle(p.x,p.y,r,al_map_rgba(c.r,c.g,c.b,a),t);
    }
    inline void fcircle(VECTOR p,int r,COLOR c,unsigned char a=255){
        p.x=(p.x+(ancho_p/2))-(pos.x);
        p.y=(p.y+(alto_p /2))-(pos.y);
        al_draw_filled_circle(p.x,p.y,r,al_map_rgba(c.r,c.g,c.b,a));
    }
    inline void pintar_esprite(IMG b,VECTOR posi,float angulo,bool flipx,bool flipy,bool usar_luz,float s, float x_g=-99999,float y_g=-99999){
        if(b==NULL)
            return;

        if(distance(pos,posi)> hypot((al_get_bitmap_width(b)*s)/2,(al_get_bitmap_height(b)*s)/2)+hypot(alto_p/2,ancho_p/2) ){
            return;
        }

        if(x_g==-99999)
            x_g=(float)al_get_bitmap_width(b) /2;
        if(y_g==-99999)
            y_g=(float)al_get_bitmap_height(b) /2;





        int cr=luz_natural.r;
        int cg=luz_natural.g;
        int cb=luz_natural.b;
        if(usar_luz){

                for(int i=0;i<(int)luz.size();i++){
                    if(luz[i].c.r<cr||cr==255)continue;
                    float d=luz[i].distancia-VECTOR(posi.x-luz[i].pos.x,posi.y-luz[i].pos.y).get_magnitude();
                    if(d<0)d=0;
                    d=(d*(float)luz[i].c.r)/(float)luz[i].distancia;
                    if(d>cr){cr=d;}
                }
                for(int i=0;i<(int)luz.size();i++){
                    if(luz[i].c.g<cg||cg==255)continue;
                    float d=luz[i].distancia-VECTOR(posi.x-luz[i].pos.x,posi.y-luz[i].pos.y).get_magnitude();
                    if(d<0)d=0;
                    d=(d*(float)luz[i].c.g)/(float)luz[i].distancia;
                    if(d>cg){cg=d;}
                }
                for(int i=0;i<(int)luz.size();i++){
                    if(luz[i].c.b<cb||cb==255)continue;
                    float d=luz[i].distancia-VECTOR(posi.x-luz[i].pos.x,posi.y-luz[i].pos.y).get_magnitude();
                    if(d<0)d=0;
                    d=(d*(float)luz[i].c.b)/(float)luz[i].distancia;
                    if(d>cb){cb=d;}
                }
        }else {cr=pintar_siguiente.r;cg=pintar_siguiente.g;cb=pintar_siguiente.b;}
        COLOR color = combine_color(COLOR(cr,cg,cb),pintar_siguiente);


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
        float sy=s;
        if(anim_golpeado){
            b=get_img_white_atlas(b);
            sy=s*0.8;
        }

        al_draw_tinted_scaled_rotated_bitmap(
                                             b,
                                             al_map_rgba(color.r,color.g,color.b,alfa_pintar_siguiente),
                                             x_g,
                                             y_g,
                                             posi.x,
                                             posi.y,
                                             s,
                                             sy,
                                             angulo*M_PI/180,
                                             flag);
        al_use_shader(NULL);






        return;
    }
    void rayo(VECTOR ini,VECTOR fin,bool bifurcar=true){
        vector<VECTOR>p=calc_rayo(ini,fin,bifurcar);
        for(int i=0;i<(int)p.size();i+=2){
            line(p[i],p[i+1],COLOR(255,255,255),4);
        }
    }
    vector<VECTOR>calc_rayo(VECTOR ini,VECTOR fin,bool bifurcar=true){
        bool ya=false;
        vector<VECTOR>puntos_rayo;
        while(!ya){
            float vel=random(16,64);
            float dist=(ini-fin).get_magnitude();
            if(vel>dist){
                vel=dist;
                ya=true;
            }
            VECTOR dir(vel,0);
            dir.rotate((fin-ini).get_angle()+random(-30,30));
            VECTOR a_ini=ini;
            ini+=dir;
            puntos_rayo.push_back(ini);
            puntos_rayo.push_back(a_ini);
            if(bifurcar&&random(0,4)==0){
                int bifurcaciones=random(1,3);
                for(int i=0;i<bifurcaciones;i++){
                    VECTOR dir=ini-a_ini;
                    dir.normalize();
                    dir.multiply(random(16,128));
                    vector<VECTOR>p=calc_rayo(a_ini,a_ini+dir,false);
                    for(VECTOR&v:p)puntos_rayo.push_back(v);
                }
            }


        }
        return puntos_rayo;
    }



}camera;

/*
ALLEGRO_SHADER*load_shader(string name){

    if(al_get_display_flags(display)&ALLEGRO_OPENGL){
        ALLEGRO_SHADER*shader=al_create_shader(ALLEGRO_SHADER_GLSL);
        if(!shader){cout<<"no se pudo crear el shader "<<al_get_shader_log(shader)<<endl;return NULL;}
        if(!al_attach_shader_source_file(shader,ALLEGRO_VERTEX_SHADER,("res/shaders/"+name+" vertex.glsl").c_str())){cout<<"error en vertex shader "<<al_get_shader_log(shader)<<endl;return NULL;}
        if(!al_attach_shader_source_file(shader,ALLEGRO_PIXEL_SHADER,("res/shaders/"+name+" pixel.glsl").c_str())){cout<<"error en pixel shader "<<al_get_shader_log(shader)<<endl;return NULL;}
        if(!al_build_shader(shader)){
            cout<<"no se contruyo el shader "<<al_get_shader_log(shader)<<endl;
        }
        cout<<"bien"<<endl;
        return shader;
    }else if(al_get_display_flags(display)&ALLEGRO_DIRECT3D_INTERNAL){
        ALLEGRO_SHADER*shader=al_create_shader(ALLEGRO_SHADER_HLSL);
        if(!shader){cout<<"no se pudo crear el shader "<<al_get_shader_log(shader)<<endl;return NULL;}
        if(!al_attach_shader_source_file(shader,ALLEGRO_VERTEX_SHADER,("res/shaders/"+name+" vertex.hlsl").c_str())){cout<<"error en vertex shader "<<al_get_shader_log(shader)<<endl;return NULL;}
        if(!al_attach_shader_source_file(shader,ALLEGRO_PIXEL_SHADER,("res/shaders/"+name+" pixel.hlsl").c_str())){cout<<"error en pixel shader "<<al_get_shader_log(shader)<<endl;return NULL;}
        if(!al_build_shader(shader)){
            cout<<"no se contruyo el shader "<<al_get_shader_log(shader)<<endl;
        }
        cout<<"bien"<<endl;
        return shader;
    }
    cout<<"shaders no disponibles"<<endl;
    return NULL;

}*/

map<string,ALLEGRO_SAMPLE*>cache_audio;
float volumen=1.0f;
ALLEGRO_SAMPLE*get_sample(string name){
    ALLEGRO_SAMPLE*s=cache_audio[name];
    if(s==NULL){
        s=al_load_sample(((string)"res/sounds/"+name).c_str());
        cache_audio[name]=s;
    }
    return s;
}
map<string,ALLEGRO_SAMPLE*>cache_music;
ALLEGRO_SAMPLE*get_music(string name){
    ALLEGRO_SAMPLE*s=cache_music[name];
    if(s==NULL){
        s=al_load_sample(((string)"res/music/"+name).c_str());
        cache_music[name]=s;
    }
    return s;
}


ALLEGRO_SAMPLE_INSTANCE*music=nullptr;
void play_music(string name){
    if(music!=nullptr){
        al_destroy_sample_instance(music);
    }
    music=al_create_sample_instance(get_sample(name));
    al_attach_sample_instance_to_mixer(music,al_get_default_mixer());
}
string music_name="";
string current_music_name="";
float music_volume=1.0;
float true_music_volume=1.0;
string music_to_force;


class Contenedor_audio{
public:
    ALLEGRO_SAMPLE_INSTANCE*si=nullptr;
    string file_name;
    bool reproduciendo(){
        if(!si)return false;
        return al_get_sample_instance_playing(si);
    }
    void update_pos(VECTOR pos){
        if(!si)return;
        float v=(pos-camera.pos).get_magnitude()/1024;
        if(v>1)v=1;
        v=1-v;
        float pan_value=pos.x-camera.pos.x;
        if(pan_value>256)pan_value=256;
        if(pan_value<-256)pan_value=-256;
        pan_value/=256;


        float n_gain=v*volumen;
        float n_pan=pan_value;
        float a_gain=al_get_sample_instance_gain(si);
        float a_pan=al_get_sample_instance_pan(si);


        al_set_sample_instance_gain(si,n_gain);
        al_set_sample_instance_pan(si,n_pan);
    }
    void set_file(string name,bool loop,VECTOR pos){
        if(si){
            al_destroy_sample_instance(si);
            si=nullptr;
        }
        file_name=name;
        if(name.empty())return;
        si=al_create_sample_instance(get_sample(name));
        al_attach_sample_instance_to_mixer(si,al_get_default_mixer());
        if(loop)
            al_set_sample_instance_playmode(music,ALLEGRO_PLAYMODE_LOOP);
        else
            al_set_sample_instance_playmode(music,ALLEGRO_PLAYMODE_ONCE);
        update_pos(pos);
        al_play_sample_instance(si);
    }

};

bool fuera_de_pantalla=false;
void actualizar_musica(){
    if(!music_to_force.empty()){
        music_name=music_to_force;
    }
    if(music_name.empty())return;
    if(fuera_de_pantalla){
        music_volume-=true_music_volume/30;
        if(music_volume<0)music_volume=0;
    }else if(music_name!=current_music_name){
        music_volume-=true_music_volume/30;
        if(music_volume<0||current_music_name.empty())music_volume=0;
        if(music_volume==0){
            music_volume=true_music_volume;
            current_music_name=music_name;
            if(music!=nullptr){
                al_destroy_sample_instance(music);
            }
            music=al_create_sample_instance(get_music(music_name));
            al_attach_sample_instance_to_mixer(music,al_get_default_mixer());
            al_play_sample_instance(music);
            al_set_sample_instance_playmode(music,ALLEGRO_PLAYMODE_LOOP);
        }
    }else{
        music_volume+=true_music_volume/30;
        if(music_volume>true_music_volume)music_volume=true_music_volume;
    }
    if(music){
        al_set_sample_instance_gain(music,music_volume);
        al_set_sample_instance_playmode(music,ALLEGRO_PLAYMODE_LOOP);
    }else cout<<"no music"<<endl;
}

inline void play_sound(string name,VECTOR pos){
    if(fuera_de_pantalla)return;
    ALLEGRO_SAMPLE*s=get_sample(name);
    float v=(pos-camera.pos).get_magnitude()/1024;
    if(v>1)v=1;
    v=1-v;

    float pan_value=pos.x-camera.pos.x;
    if(pan_value>256)pan_value=256;
    if(pan_value<-256)pan_value=-256;
    pan_value/=256;
    float random_value=(float)random(-10,10)/10/7.5f;

    al_play_sample(s, v*volumen, pan_value, 1.0f+random_value,ALLEGRO_PLAYMODE_ONCE, NULL);
}

inline void flitro_numeros(string&str){
    int i=0;
    while(i<(int)str.size()){
        switch(str[i]){
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
            case '0':i++;break;
            default:str.erase(str.begin()+i);break;
        }
    }
}
bool back_ground=false;
inline void dispatch_event(ALLEGRO_EVENT eventa){
    if(eventa.type==ALLEGRO_EVENT_JOYSTICK_CONFIGURATION){
        al_reconfigure_joysticks();
        LOGI("reconfigurando gamepad\n");
    }
    if(eventa.type==ALLEGRO_EVENT_DISPLAY_SWITCH_IN){
        fuera_de_pantalla=false;
    }
    if(eventa.type==ALLEGRO_EVENT_DISPLAY_SWITCH_OUT){
        al_clear_keyboard_state(display);
        fuera_de_pantalla=true;
    }
    if(eventa.type==ALLEGRO_EVENT_DISPLAY_CLOSE
       #ifndef PC
       ||eventa.type==ALLEGRO_EVENT_DISPLAY_DISCONNECTED||
       eventa.type==ALLEGRO_EVENT_DISPLAY_LOST
       #endif
       ){
        salir();
    }
    if(eventa.type==ALLEGRO_EVENT_DISPLAY_HALT_DRAWING){
        al_acknowledge_drawing_halt(display);
        back_ground=true;
    }
    if(eventa.type==ALLEGRO_EVENT_DISPLAY_RESUME_DRAWING){
        al_acknowledge_drawing_resume(display);
        back_ground=false;
    }

    if(eventa.type==ALLEGRO_EVENT_DISPLAY_RESIZE){
        al_acknowledge_resize(display);
        camera.set_alto(alto_camera);
    }
}
ALLEGRO_JOYSTICK_STATE joy_state;
bool gamepad=false;
signed char char_input=0;
bool a_boton_pantalla_completa;
inline void actualizar_entradas(){
    anim_inc=!anim_inc;
    if(fps_mod==1)anim_inc=true;
    actualizar_musica();

    /*teclado*/
    if(!al_is_event_queue_empty(queuekey)){
        ALLEGRO_EVENT eventa;
        al_get_next_event(queuekey, &eventa);

        if(eventa.type==ALLEGRO_EVENT_KEY_CHAR){
            if(eventa.keyboard.keycode==ALLEGRO_KEY_RIGHT){
                char_input=-1;
            }
            else if(eventa.keyboard.keycode==ALLEGRO_KEY_LEFT){
                char_input=-2;
            }
            else if(eventa.keyboard.unichar==8)
                char_input=-4;
            else if(eventa.keyboard.unichar==13)
                char_input=-3;


            else if(eventa.keyboard.unichar==231)
                char_input=1;
            else if(eventa.keyboard.unichar==199)
                char_input=2;


            else if(eventa.keyboard.unichar==225)char_input=17;
            else if(eventa.keyboard.unichar==233)char_input=18;
            else if(eventa.keyboard.unichar==237)char_input=19;
            else if(eventa.keyboard.unichar==243)char_input=20;
            else if(eventa.keyboard.unichar==250)char_input=21;
            else if(eventa.keyboard.unichar==193)char_input=22;
            else if(eventa.keyboard.unichar==201)char_input=23;
            else if(eventa.keyboard.unichar==205)char_input=24;
            else if(eventa.keyboard.unichar==211)char_input=25;
            else if(eventa.keyboard.unichar==218)char_input=26;
            else if(eventa.keyboard.unichar==191)char_input=27;


            else if(eventa.keyboard.unichar==241)
                char_input='~';
            else if(eventa.keyboard.unichar==209)
                char_input='^';
            else {
                char_input=0;
                string caracteres_permitidos="ABCDEFGHIJKLMNOPQRSTUVWXYZ abcdefghijklmnopqrstuvwxyz0123456789_()[]=><!?#$%&/*\"\\.:,;";
                for(int i=0;i<(int)caracteres_permitidos.size();i++){
                    if((signed char)eventa.keyboard.unichar==caracteres_permitidos[i]){
                        char_input=eventa.keyboard.unichar;
                    }
                }

            }

        }
    }
    /*teclado*/





    do{
        while(!al_is_event_queue_empty(queue_display)){
            ALLEGRO_EVENT eventa;
            al_get_next_event(queue_display,&eventa);
            dispatch_event(eventa);
        }
    }while(back_ground);

    while(true){
        ALLEGRO_EVENT eventa;
        al_wait_for_event(queue_timer, &eventa);
        if(eventa.type==ALLEGRO_EVENT_TIMER){
            while(!al_is_event_queue_empty(queue_timer)){
                al_get_next_event(queue_timer,&eventa);
            }
            break;
        }
    }
#ifdef PC
    mouse_pos= VECTOR( (((float)mouse.x)-(al_get_display_width (display)/2))/camera.rel,(((float)mouse.y)-(al_get_display_height(display)/2))/camera.rel   )+camera.pos;
    al_get_mouse_state(&mouse);
#else
    al_get_touch_input_state(&ret_state);
#endif
    al_get_keyboard_state(&teclado);
    if(al_key_down(&teclado, ALLEGRO_KEY_BACK)){
        salir();
    }
#ifdef PC
    if(al_key_down(&teclado,ALLEGRO_KEY_SPACE)&&(al_key_down(&teclado,ALLEGRO_KEY_RCTRL)||al_key_down(&teclado,ALLEGRO_KEY_LCTRL)))a_boton_pantalla_completa=true;
    else if(a_boton_pantalla_completa){
        a_boton_pantalla_completa=false;
        al_set_display_flag(display,ALLEGRO_FULLSCREEN_WINDOW,!(al_get_display_flags(display)&ALLEGRO_FULLSCREEN_WINDOW));
        camera.set_alto(alto_camera);
        cout<<al_get_display_width(display)<<endl;
        cout<<al_get_display_height(display)<<endl;
    }

    if(al_get_num_joysticks()){
#else
    if(al_get_num_joysticks()>1){
#endif
        if(!gamepad){
            LOGI("gamepad detectado\n");
        }
        gamepad=true;
#ifdef PC
        ALLEGRO_JOYSTICK*joy=al_get_joystick(0);
#else
        ALLEGRO_JOYSTICK*joy=al_get_joystick(1);
#endif
        al_get_joystick_state(joy, &joy_state);
    }else{
        gamepad=false;
    }
}




inline bool compare_angle(int a1,int a2,int ran){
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








inline bool is_dir(string dir){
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
    inline void execute(){
        if(al_get_timer_count(timer)>=intervalo){
            al_set_timer_count(timer,0);
            t();
        }
    }
};
inline signed char get_char_for_text_input(){
    signed char r=char_input;
    char_input=0;
    return  r;
}



inline void create_display(bool fullsecreen){
#ifndef PC
    al_set_new_display_option(ALLEGRO_SUPPORTED_ORIENTATIONS,ALLEGRO_DISPLAY_ORIENTATION_LANDSCAPE, ALLEGRO_REQUIRE);
#endif


    al_set_new_display_option(ALLEGRO_VSYNC,1, ALLEGRO_SUGGEST);

    if(fullsecreen){
        al_set_new_display_flags(ALLEGRO_FULLSCREEN_WINDOW);
    }
    //al_set_new_display_refresh_rate(FPS*fps_mod);



    display = al_create_display(500, 300);
    if(!fullsecreen){
        al_set_window_constraints(display,500, 300, 0, 0);
    }
    #ifdef PC
    HWND window_handle = al_get_win_window_handle(display);
    ShowWindow(window_handle , SW_RESTORE);

    if(!display){
        cout<<"no se pudo crear la pantalla"<<endl;
        system("pause");
    }
    #endif // PC

}

inline void comprobar_app_data(){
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
}


void clear_events(){
    al_stop_timer(timer);
    while(true){

        if(al_is_event_queue_empty(queue_timer))break;
        ALLEGRO_EVENT e;
        al_get_next_event(queue_timer,&e);
        dispatch_event(e);
    }
    al_start_timer(timer);
}

string load_file(string);
int index_idioma=0;
void cargar_idiomas();
bool ver_fps=true;

#include "defines.h"
#define MINIMP3_ONLY_MP3
//#define MINIMP3_ONLY_SIMD
//#define MINIMP3_NO_SIMD
//#define MINIMP3_NONSTANDARD_BUT_LOGICAL
#define MINIMP3_IMPLEMENTATION
#include "minimp3.h"
inline void init(){

    if (!al_init()) {
        exit(1);
    }
    #if defined(GUERRA)||defined(ESPIRITISMO)||defined(FESTIVIDADES)
    #if defined(PC)
    al_init_native_dialog_addon();
    al_show_native_message_box(
        NULL,
        "Error",
        "�Que has hecho?",
        "�Por que lo hiciste?",
        NULL,
        ALLEGRO_MESSAGEBOX_ERROR
    );
    #endif // PC
    exit(404);
    #endif // PC

    if(!al_inhibit_screensaver(true)){
        LOGI("al_inhibit_screensaver fallo");
    }
    al_set_app_name("Lost Dungeons");
    comprobar_app_data();
    fps_mod=strtoi(load_file(app_data_path+"fps.txt"));
    if(!fps_mod)fps_mod=1;

    al_init_image_addon();
    al_init_font_addon();
    al_install_joystick();
    setlocale(LC_CTYPE,"Spanish");
    set_seed(time(NULL));
    srand(time(NULL));


    al_init_acodec_addon();
    al_install_audio();
    al_register_sample_loader(".mp3",decodeMP3);
    al_restore_default_mixer();
    al_set_mixer_quality(al_get_default_mixer(),ALLEGRO_MIXER_QUALITY_CUBIC);
    if(!al_reserve_samples(100)){
        cout<<"no se pudo reservar audio"<<endl;
        salir();
    }


    al_init_ttf_addon();
    al_init_primitives_addon();
    timer = al_create_timer((float)1.0 / (FPS*fps_mod));
    clockt = al_create_timer(1);
    queue_timer = al_create_event_queue();
    queue_display = al_create_event_queue();
    queuekey= al_create_event_queue();


    al_register_event_source(queue_display,al_get_joystick_event_source());
    al_register_event_source(queue_timer, al_get_timer_event_source(timer));
#ifndef PC
    al_install_touch_input();

    //al_register_event_source(queue_timer,al_get_touch_input_event_source());
    al_set_new_display_option(ALLEGRO_SUPPORTED_ORIENTATIONS, ALLEGRO_DISPLAY_ORIENTATION_ALL, ALLEGRO_REQUIRE);

    al_android_set_apk_file_interface();
    al_android_set_apk_fs_interface();
#else
    al_install_mouse();
#endif

    al_install_keyboard();
    for(int i=0;i<t_max_font;i++)
        font[i] = al_load_ttf_font("res/f.ttf", i, ALLEGRO_TTF_MONOCHROME);
        //font[i] = al_create_builtin_font();
    al_start_timer(timer);
    al_start_timer(clockt);

    create_display(full_screen);



    al_set_display_icon(display, load_img("res/icons/ico.png"));



    string idioma=load_file(app_data_path+"lang.txt");
    if(!idioma.empty())
        index_idioma=strtoi(idioma);

    cargar_idiomas();

    camera.set_alto(alto_camera);
    camera.limpiar(0,0,0);
    camera.text(VECTOR(0,-15),COLOR(255,255,255),50,get_str("cargando"));
    camera.actualizar();



    al_register_event_source(queue_display, al_get_display_event_source(display));
    al_register_event_source(queuekey, al_get_keyboard_event_source());
//    shader=load_shader("light");
}

mutex log_mutex;
void log(string s){
    log_mutex.lock();
    cout<<s<<endl;
    log_mutex.unlock();
}


inline vector <ALLEGRO_BITMAP*> new_img_h(ALLEGRO_BITMAP*sprites,int mx,int my,int y,int x1,int x2){
    vector <ALLEGRO_BITMAP*>retorno;

    for(int i=x1;i<=x2;i++){
        IMG b=al_create_bitmap(mx,my);
        al_set_target_bitmap(b);
        al_clear_to_color(al_map_rgba(0,0,0,0));
        al_draw_bitmap_region(sprites,mx*i,my*y,mx,my,0,0,0);
        retorno.push_back(b);
        al_set_target_backbuffer(display);
    }

    return retorno;
}
inline vector <ALLEGRO_BITMAP*> new_img_v(ALLEGRO_BITMAP*sprites,int mx,int my,int x,int y1,int y2){
    vector <ALLEGRO_BITMAP*>retorno;

    for(int i=y1;i<=y2;i++){
        retorno.push_back(al_create_bitmap(mx,my));
        al_set_target_bitmap(retorno[retorno.size()-1]);
        al_clear_to_color(al_map_rgba(0,0,0,0));
        al_draw_bitmap_region(sprites,mx*x,my*i,mx,my,0,0,0);
    }
    al_set_target_backbuffer(display);
    return retorno;
}

map<IMG,int>cache_altura;
inline int obtener_altura_de_sprite(IMG img_){
    int pr=cache_altura[img_];
    if(pr!=0)return pr;
    al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
    IMG img=al_clone_bitmap(img_);
    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);

    int max_y=0;
    for(int x=0;x<al_get_bitmap_width(img);x++){
        for(int y=0;y<al_get_bitmap_height(img);y++){
            unsigned char r,g,b,a;
            al_unmap_rgba(al_get_pixel(img,x,y),&r,&g,&b,&a);
            if(a!=0){
                if(y>max_y)
                    max_y=y;
            }
        }
    }
    max_y=(max_y+1)-(al_get_bitmap_height(img)/2);
    max_y*=4;

    cache_altura[img_]=max_y;

    al_destroy_bitmap(img);
    return max_y;
}
inline int calcular_colision_y(IMG bmp_){
    al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
    IMG bmp=al_clone_bitmap(bmp_);
    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);
    int max_y=0;
    for(int x=0;x<al_get_bitmap_height(bmp);x++){
        for(int y=al_get_bitmap_width(bmp)/2;y<al_get_bitmap_width(bmp);y++){
            unsigned char r,g,b,a;
            al_unmap_rgba(al_get_pixel(bmp,x,y),&r,&g,&b,&a);
            if(a){
                if(y>max_y)max_y=y;
            }
        }
    }
    max_y-=al_get_bitmap_height(bmp)/2;
    max_y++;
    max_y*=2;
    al_destroy_bitmap(bmp);
    return max_y;
}
inline int calcular_colision_x(IMG bmp_){
    al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
    IMG bmp=al_clone_bitmap(bmp_);
    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);
    int max_x=0;
    for(int x=al_get_bitmap_height(bmp)/2;x<al_get_bitmap_width(bmp);x++){
        for(int y=0;y<al_get_bitmap_height(bmp);y++){
            unsigned char r,g,b,a;
            al_unmap_rgba(al_get_pixel(bmp,x,y),&r,&g,&b,&a);
            if(a){
                if(x>max_x)max_x=x;
            }
        }
    }
    max_x-=al_get_bitmap_width(bmp)/2;
    max_x++;
    max_x*=2;
    al_destroy_bitmap(bmp);
    return max_x;
}

inline COLOR get_color_of_bitmap(IMG img_){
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
vector<string>split_space(string&str){
    vector<string>r;
    string buf;
    for(char&c:str){
        if(c==' '){
            r.push_back(buf);
            buf="";
        }else{
            buf.push_back(c);
        }
    }
    if(!buf.empty())r.push_back(buf);
    return r;
}
class RoomData{
public:
    string id,mapa;
    int ver;
    int online;
    RoomData(){}
    RoomData(string data,int _online){
        online=_online;
        vector<string>v=split(data,'#');
        if(v.size()!=3){cout<<"error parseando room"<<endl;return;}
        mapa=v[0];
        id=v[1];
        ver=strtoi(v[2]);
    }
};

vector<RoomData>parseRoomData(string str){
    vector<RoomData>r;
    vector<string>datos=split(str,' ');
    for(string&d1:datos){
        vector<string>d=split(d1,':');
        if(d.size()!=2){cout<<"error parseando room"<<endl;continue;}
        r.push_back(RoomData(d[0],strtoi(d[1])));
    }
    return r;
}


int get_ancho_of_sprite(IMG bmp_){
    al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
    IMG bmp=al_clone_bitmap(bmp_);
    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);
    int max_ancho=0;
    for(int y=0;y<al_get_bitmap_height(bmp);y++){
        int maxa=-1,mina=-1;
        for(int x=0;x<al_get_bitmap_width(bmp);x++){
            unsigned char r,g,b,a;
            al_unmap_rgba(al_get_pixel(bmp,x,y),&r,&g,&b,&a);
            if(a){
                if(mina==-1)mina=x;
                maxa=x;
            }
        }
        int ancho=maxa-mina;
        if(ancho>max_ancho)max_ancho=ancho;
    }
    al_destroy_bitmap(bmp);
    return max_ancho;
}
bool operator<(ALLEGRO_COLOR a,ALLEGRO_COLOR b){
    unsigned char r1,g1,b1;
    unsigned char r2,g2,b2;
    al_unmap_rgb(a,&r1,&g1,&b1);
    al_unmap_rgb(b,&r2,&g2,&b2);
    int c1=r1+g1+b1;
    int c2=r2+g2+b2;
    return c1<c2;
}
IMG get_portion_of_img(IMG bmp,int x,int y,int w,int h){
    IMG r=al_create_bitmap(w,h);
    al_set_target_bitmap(r);
    al_draw_bitmap_region(bmp,x,y,w,h,0,0,0);
    al_set_target_backbuffer(display);
    return r;
}


ALLEGRO_COLOR randomize_color(unsigned char r,unsigned char g,unsigned char b,int rango=10){
    return al_map_rgb(
        r+ (r>(254-rango)?(random((rango*2)*-1,0)):(r>=rango?random(-rango,rango):random(0,rango*2))),
        g+ (g>(254-rango)?(random((rango*2)*-1,0)):(g>=rango?random(-rango,rango):random(0,rango*2))),
        b+ (b>(254-rango)?(random((rango*2)*-1,0)):(b>=rango?random(-rango,rango):random(0,rango*2)))
        );
}
vector<ALLEGRO_COLOR>get_default_colors(){
    return {
        al_color_name("black"),
        al_color_name("white"),
        al_color_name("aliceblue"),
        al_color_name("antiquewhite"),
        al_color_name("aqua"),
        al_color_name("aquamarine"),
        al_color_name("azure"),
        al_color_name("beige"),
        al_color_name("bisque"),
        al_color_name("blanchedalmond"),
        al_color_name("blue"),
        al_color_name("blueviolet"),
        al_color_name("brown"),
        al_color_name("burlywood"),
        al_color_name("cadetblue"),
        al_color_name("chartreuse"),
        al_color_name("chocolate"),
        al_color_name("coral"),
        al_color_name("cornflowerblue"),
        al_color_name("cornsilk"),
        al_color_name("crimson"),
        al_color_name("cyan"),
        al_color_name("darkblue"),
        al_color_name("darkcyan"),
        al_color_name("darkgoldenrod"),
        al_color_name("darkgray"),
        al_color_name("darkgreen"),
        al_color_name("darkkhaki"),
        al_color_name("darkmagenta"),
        al_color_name("darkolivegreen"),
        al_color_name("darkorange"),
        al_color_name("darkorchid"),
        al_color_name("darkred"),
        al_color_name("darksalmon"),
        al_color_name("darkseagreen"),
        al_color_name("darkslateblue"),
        al_color_name("darkslategray"),
        al_color_name("darkturquoise"),
        al_color_name("darkviolet"),
        al_color_name("deeppink"),
        al_color_name("deepskyblue"),
        al_color_name("dimgray"),
        al_color_name("dodgerblue"),
        al_color_name("firebrick"),
        al_color_name("floralwhite"),
        al_color_name("forestgreen"),
        al_color_name("fuchsia"),
        al_color_name("gainsboro"),
        al_color_name("ghostwhite"),
        al_color_name("goldenrod"),
        al_color_name("gold"),
        al_color_name("gray"),
        al_color_name("green"),
        al_color_name("greenyellow"),
        al_color_name("honeydew"),
        al_color_name("hotpink"),
        al_color_name("indianred"),
        al_color_name("indigo"),
        al_color_name("ivory"),
        al_color_name("khaki"),
        al_color_name("lavenderblush"),
        al_color_name("lavender"),
        al_color_name("lawngreen"),
        al_color_name("lemonchiffon"),
        al_color_name("lightblue"),
        al_color_name("lightcoral"),
        al_color_name("lightcyan"),
        al_color_name("lightgoldenrodyellow"),
        al_color_name("lightgreen"),
        al_color_name("lightgrey"),
        al_color_name("lightpink"),
        al_color_name("lightsalmon"),
        al_color_name("lightseagreen"),
        al_color_name("lightskyblue"),
        al_color_name("lightslategray"),
        al_color_name("lightsteelblue"),
        al_color_name("lightyellow"),
        al_color_name("lime"),
        al_color_name("limegreen"),
        al_color_name("linen"),
        al_color_name("magenta"),
        al_color_name("maroon"),
        al_color_name("mediumaquamarine"),
        al_color_name("mediumblue"),
        al_color_name("mediumorchid"),
        al_color_name("mediumpurple"),
        al_color_name("mediumseagreen"),
        al_color_name("mediumslateblue"),
        al_color_name("mediumspringgreen"),
        al_color_name("mediumturquoise"),
        al_color_name("mediumvioletred"),
        al_color_name("midnightblue"),
        al_color_name("mintcream"),
        al_color_name("mistyrose"),
        al_color_name("moccasin"),
        al_color_name("avajowhite"),
        al_color_name("navy"),
        al_color_name("oldlace"),
        al_color_name("olive"),
        al_color_name("olivedrab"),
        al_color_name("orange"),
        al_color_name("orangered"),
        al_color_name("orchid"),
        al_color_name("palegoldenrod"),
        al_color_name("palegreen"),
        al_color_name("paleturquoise"),
        al_color_name("palevioletred"),
        al_color_name("papayawhip"),
        al_color_name("peachpuff"),
        al_color_name("peru"),
        al_color_name("pink"),
        al_color_name("plum"),
        al_color_name("powderblue"),
        al_color_name("purple"),
        al_color_name("rebeccapurple"),
        al_color_name("red"),
        al_color_name("rosybrown"),
        al_color_name("royalblue"),
        al_color_name("saddlebrown"),
        al_color_name("salmon"),
        al_color_name("sandybrown"),
        al_color_name("seagreen"),
        al_color_name("seashell"),
        al_color_name("sienna"),
        al_color_name("silver"),
        al_color_name("skyblue"),
        al_color_name("slateblue"),
        al_color_name("slategray"),
        al_color_name("snow"),
        al_color_name("springgreen"),
        al_color_name("steelblue"),
        al_color_name("tan"),
        al_color_name("teal"),
        al_color_name("thistle"),
        al_color_name("tomato"),
        al_color_name("turquoise"),
        al_color_name("violet"),
        al_color_name("wheat"),
        al_color_name("whitesmoke"),
        al_color_name("yellow"),
        al_color_name("yellowgreen")
    };
}
void draw_inverse_rectangle(float x1,float y1,float x2,float y2){
    for(int x=x1-1;x<x2;x++){
        for(int y=y1-1;y<y2;y++){
            if(x==x1-1||y==y1-1||x==x2-1||y==y2-1){
                al_put_pixel(x,y,get_inverse_color(al_get_pixel(al_get_target_bitmap(),x,y)));
            }
        }
    }

}
map<IMG,float*>cache_center;
float get_center_of_img(IMG bmp_){

    float*pr=cache_center[bmp_];
    if(pr)return *pr;
    pr=new float;





    al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
    IMG bmp=al_clone_bitmap(bmp_);
    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);
    int max_x=0;
    int min_x=99999;
    for(int x=0;x<al_get_bitmap_height(bmp);x++){
        for(int y=0;y<al_get_bitmap_width(bmp);y++){
            unsigned char r,g,b,a;
            al_unmap_rgba(al_get_pixel(bmp,x,y),&r,&g,&b,&a);
            if(a){
                if(x>max_x)max_x=x;
                if(x<min_x)min_x=x;
            }
        }
    }
    max_x++;
    al_destroy_bitmap(bmp);


    *pr=(min_x+((max_x-min_x)/2))-(al_get_bitmap_width(bmp_)/2);
    cache_center[bmp_]=pr;
    return *pr;
}
map<IMG,IMG>cache_img_white_atlas;
IMG get_img_white_atlas(IMG bmp){
    IMG pr=cache_img_white_atlas[bmp];
    if(pr)return pr;

    al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
    IMG bmp_=al_clone_bitmap(bmp);
    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);
    al_set_target_bitmap(bmp_);
    for(int x=0;x<al_get_bitmap_width(bmp_);x++){
        for(int y=0;y<al_get_bitmap_height(bmp_);y++){
            ALLEGRO_COLOR c=al_get_pixel(bmp_,x,y);
            unsigned char r,g,b,a;
            al_unmap_rgba(c,&r,&g,&b,&a);
            if(a){
                al_put_pixel(x,y,al_map_rgba(255,255,255,255));
            }
        }
    }
    al_set_target_backbuffer(display);
    IMG aux=bmp_;
    bmp_=al_clone_bitmap(bmp_);
    al_destroy_bitmap(aux);



    cache_img_white_atlas[bmp]=bmp_;
    return bmp_;

}



map<IMG,IMG>cache_img_borde;
IMG get_img_borde(IMG bmp){
    IMG pr=cache_img_borde[bmp];
    if(pr)return pr;

    al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
    IMG bmp_=al_create_bitmap(al_get_bitmap_width(bmp)+2,al_get_bitmap_height(bmp)+2);
    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);
    al_set_target_bitmap(bmp_);
    al_clear_to_color(al_map_rgba(0,0,0,0));
    al_draw_bitmap(bmp,1,1,0);
    al_set_target_backbuffer(display);


    al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
    IMG bmp_lectura=al_clone_bitmap(bmp_);
    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);



    al_set_target_bitmap(bmp_);
    for(int x=0;x<al_get_bitmap_width(bmp_);x++){
        for(int y=0;y<al_get_bitmap_height(bmp_);y++){
            ALLEGRO_COLOR c=al_get_pixel(bmp_lectura,x,y);
            unsigned char r,g,b,a;
            al_unmap_rgba(c,&r,&g,&b,&a);
            if(!a){
                bool pintar=false;

                for(int xx=x-1;xx<=x+1;xx++){
                    for(int yy=y-1;yy<=y+1;yy++){
                        if(xx>=0&&xx<al_get_bitmap_width(bmp_)&& yy>=0&&yy<al_get_bitmap_height(bmp_)){
                            if(xx==x&&yy==y)continue;

                            if(xx==x-1&&yy==y-1)continue;
                            if(xx==x+1&&yy==y+1)continue;
                            if(xx==x-1&&yy==y+1)continue;
                            if(xx==x+1&&yy==y-1)continue;

                            ALLEGRO_COLOR cc=al_get_pixel(bmp_lectura,xx,yy);
                            unsigned char rr,gg,bb,aa;
                            al_unmap_rgba(cc,&rr,&gg,&bb,&aa);
                            if(aa){
                                pintar=true;
                                break;
                            }
                        }
                    }
                }

                if(pintar){
                    al_put_pixel(x,y,al_map_rgba(255,255,255,255));
                }
            }
        }
    }
    al_set_target_backbuffer(display);
    IMG aux=bmp_;
    bmp_=al_clone_bitmap(bmp_);
    al_destroy_bitmap(aux);
    al_destroy_bitmap(bmp_lectura);



    cache_img_borde[bmp]=bmp_;
    return bmp_;

}





class Colision{
public:
    int arriba=32,abajo=32,derecha=32,izquierda=32;
    Colision(){}
    Colision(IMG bmp_){
        al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);
        IMG bmp=al_clone_bitmap(bmp_);
        al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);
        int max_x=-999;
        int max_y=-999;
        int min_x=999;
        int min_y=999;
        for(int x=0;x<al_get_bitmap_width(bmp);x++){
            for(int y=0;y<al_get_bitmap_height(bmp);y++){
                unsigned char r,g,b,a;
                al_unmap_rgba(al_get_pixel(bmp,x,y),&r,&g,&b,&a);
                if(a){
                    if(x>max_x)max_x=x;
                    if(y>max_y)max_y=y;
                    if(x<min_x)min_x=x;
                    if(y<min_y)min_y=y;
                }
            }
        }
        arriba=((al_get_bitmap_height(bmp)/2)-min_y)*4;
        abajo=((max_y-(al_get_bitmap_height(bmp)/2))*4)+4;
        derecha=((max_x-(al_get_bitmap_width(bmp)/2))*4)+4;
        izquierda=((al_get_bitmap_width(bmp)/2)-min_x)*4;

        al_destroy_bitmap(bmp);
    }
};
vector<Colision>colisiones_mapa;




















