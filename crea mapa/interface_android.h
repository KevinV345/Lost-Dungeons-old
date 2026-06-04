bool ids_usados[ALLEGRO_TOUCH_INPUT_MAX_TOUCH_COUNT];
bool mouse_libre=true;
bool toque_libre=false;
string wiew="main";
class joy_stick{
public:
    string my_wiew;
    VECTOR pos2=VECTOR(200,512-200);
    VECTOR pos1=pos2;
    VECTOR r_pos= VECTOR(0,0);
    int r2=30;
    int r1=90;
    bool presionado= false;
    int id_touch=-1;
    bool encontrado;

    bool depende_de_la_camera=false;

    VECTOR get_vel(){
        if(wiew!=my_wiew)return VECTOR(0,0);
        #ifndef PC
        return r_pos;
        #else
        if(depende_de_la_camera){
            if(!al_mouse_button_down(&mouse, 1)||!mouse_libre)
            return VECTOR(0,0);
            VECTOR r=VECTOR(  ((mouse.x/camera.rel)-camera.ancho_p/2)
                               ,  ((mouse.y/camera.rel)-camera.alto_p/2 )  );
            return r;
        }else{
            VECTOR r;
            if(al_key_down(&teclado, ALLEGRO_KEY_W))r.y--;
            if(al_key_down(&teclado, ALLEGRO_KEY_S))r.y++;
            if(al_key_down(&teclado, ALLEGRO_KEY_A))r.x--;
            if(al_key_down(&teclado, ALLEGRO_KEY_D))r.x++;
            if(r.get_magnitude()>0)
                r.normalize();
            return r;
        }
        #endif

    }
    void pintar(){
        #ifndef PC
        if(depende_de_la_camera&&!apuntar_con_joy){
            if(toque_libre){
                r_pos=(mouse_pos-camera.pos).normalize();
            }else{
                r_pos=VECTOR(0,0);
            }
            return;
        }

        encontrado= false;
        for(int i=0;i<ALLEGRO_TOUCH_INPUT_MAX_TOUCH_COUNT ;i++){
            if(ret_state.touches[i].id>=0){
                VECTOR touch= VECTOR( (ret_state.touches[i].x/camera.rel),(ret_state.touches[i].y/camera.rel));
                if(!presionado){
                    if(!ids_usados[ret_state.touches[i].id])
                        if(VECTOR(touch.x-pos1.x,touch.y-pos1.y).get_magnitude()<r1){
                            presionado= true;
                            encontrado= true;
                            id_touch=ret_state.touches[i].id;
                            ids_usados[id_touch]= true;
                        }
                }else{
                    if(ret_state.touches[i].id==id_touch){
                        encontrado= true;
                        pos2=touch;
                        if(VECTOR(pos2.x-pos1.x,pos2.y-pos1.y).get_magnitude()>r1){
                            pos2=VECTOR(pos2.x-pos1.x,pos2.y-pos1.y);
                            pos2.normalize();
                            pos2.multiply(r1);
                            pos2.x+=pos1.x;
                            pos2.y+=pos1.y;
                        }
                        r_pos= VECTOR(pos2.x-pos1.x,pos2.y-pos1.y);
                        if(r_pos.get_magnitude()<r1/2)
                            r_pos= VECTOR(0,0);
                        else
                            r_pos.normalize();
                    }
                }
            }
        }
        if(!encontrado){
            pos2=pos1;
            r_pos= VECTOR(0,0);
            r_pos=VECTOR(0,0);
            ids_usados[id_touch]= false;
            id_touch=-1;
            presionado=false;
        }

        al_draw_circle(pos1.x, pos1.y, r1, al_map_rgb(50, 50, 50), 6);
        al_draw_filled_circle(pos2.x, pos2.y, r2, al_map_rgb(50, 50, 50));

    #endif
    }
};

class RECT_BUTTON{
public:
    string my_wiew;
    VECTOR pos= VECTOR(10,10);
    VECTOR tam= VECTOR(100,50);
    string letras="b";
    IMG icon=NULL;
    bool visible=true;

    bool presionado=false;
    bool cercano=false;
    bool encontrado= false;
    int id_touch=-1;
    int key=0;
    int t_font=20;
    bool depende_del_teclado=false;
    bool primertoque=false;


    bool is_just_pressed(){
        if(!visible)return false;
        if(wiew!=my_wiew)return false;
        return primertoque;
    }
    bool is_pressed(){
        if(!visible)return false;
        if(wiew!=my_wiew)return false;

        #ifndef PC
        return presionado;
        #else
        if(depende_del_teclado){
            return al_key_down(&teclado, key);
        }
        else
            return presionado;

        #endif
    }
    bool aux_pressed=false;
    bool dejo_de_ser_presionado(){
        if(!visible)return false;
        if(wiew!=my_wiew)return false;
        if(is_pressed())aux_pressed=true;
        else if(aux_pressed){
            aux_pressed=false;
            return true;
        }
        return false;
    }
    int alto_letras=0;
    bool pintar_icono_y_letras=false;
    COLOR color_texto=COLOR(50, 50, 50);
    void pintar(){
        if(!visible)return;
        #ifdef PC

        if(!depende_del_teclado){
            VECTOR mouse_p=VECTOR((mouse.x/camera.rel),(mouse.y/camera.rel));

            primertoque=false;
            if(mouse_p.x>pos.x&&mouse_p.y>pos.y&& mouse_p.x<pos.x+tam.x&&mouse_p.y<pos.y+tam.y){
                cercano=true;
                mouse_libre=false;
                if(al_mouse_button_down(&mouse, 1)){
                    if(!presionado)
                        primertoque=true;
                    presionado=true;
                }else{
                    presionado=false;
                }
            }else{
                presionado=false;
                cercano=false;
            }



        }else{



            primertoque=false;
            if(al_key_down(&teclado, key)){
                if(!presionado)
                    primertoque=true;
                presionado=true;
            }else{
                presionado=false;
            }

        }
        #else
        encontrado= false;
        primertoque= false;
        for(int i=0;i<ALLEGRO_TOUCH_INPUT_MAX_TOUCH_COUNT ;i++){
            if(ret_state.touches[i].id>=0){
                VECTOR touch= VECTOR( (ret_state.touches[i].x/camera.rel),(ret_state.touches[i].y/camera.rel));
                if(!presionado){
                    if(!ids_usados[ret_state.touches[i].id])
                        if(touch.x>pos.x&&touch.y>pos.y&& touch.x<pos.x+tam.x&&touch.y<pos.y+tam.y){
                            presionado= true;
                            encontrado= true;
                            id_touch=ret_state.touches[i].id;
                            ids_usados[id_touch]= true;
                            primertoque= true;
                        }
                }else{
                    if(ret_state.touches[i].id==id_touch){
                        encontrado= true;
                    }
                }
            }
        }
        if(!encontrado){
            ids_usados[id_touch]= false;
            id_touch=-1;
            presionado=false;
        }
        #endif


            al_draw_filled_rounded_rectangle(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,8,8,al_map_rgba(50, 50, 50,100));
#ifndef PC
        if(is_pressed())
#else
            if(depende_del_teclado)return;
            if(cercano)
#endif
            al_draw_filled_rounded_rectangle(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,8,8,al_map_rgb(100, 100, 100));



        al_draw_rounded_rectangle(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,8,8,al_map_rgb(50, 50, 50),4);

        if(icon!=NULL){
            float scale;
            if(al_get_bitmap_width(icon)>al_get_bitmap_height(icon))
               scale=(tam.y*0.75)/al_get_bitmap_width(icon);
            else
               scale=(tam.y*0.75)/al_get_bitmap_height(icon);

            int x=((tam.x/2)-(  (al_get_bitmap_width (icon)*scale)  /2))+pos.x;
            int y=((tam.y/2)-(  (al_get_bitmap_height(icon)*scale)  /2))+pos.y;
            al_draw_scaled_rotated_bitmap(icon,0, 0, x, y, scale, scale,0, 0);




        }
        if(icon==NULL||pintar_icono_y_letras)
            al_draw_textf(font[t_font], al_map_rgb(color_texto.r, color_texto.g, color_texto.b), pos.x+(tam.x/2), (pos.y+(tam.y/2)-4)+alto_letras, ALLEGRO_ALIGN_CENTRE,"%s",letras.c_str());

    }

};











char aux_char_text_intput;
char get_just_perssed_char_for_text_input(){
    if(al_key_down(&teclado,ALLEGRO_KEY_LCTRL))return 0;
    char r=get_char_for_text_input();
    if(aux_char_text_intput!=r){
        aux_char_text_intput=r;
        return r;
    }
    return 0;
}





/*
class TEXT_INPUT{
public:
    string my_wiew;
    VECTOR pos= VECTOR(10,10);
    VECTOR tam= VECTOR(100,50);
    bool activo=false;
    string letras;
    string nombre;

    bool presionado=false;
    bool encontrado= false;
    int id_touch=-1;
    int t_font=20;
    bool primertoque=false;


    bool is_just_pressed(){
        if(wiew!=my_wiew)return false;
        return primertoque;
    }
    bool enter_pressed=false;
    bool is_enter_presed(){
        if(wiew!=my_wiew||!activo)return false;
        bool r=enter_pressed;
        enter_pressed=false;
        return r;
    }
    int cont_cursor=0;
    bool cursor=false;

    void pintar(){

        string letras_p=letras;
        if(activo){
            cont_cursor++;
            if(cont_cursor>10){
                cont_cursor=0;
                cursor=!cursor;
            }


            char c=get_just_perssed_char_for_text_input();
            if(c=='+'){
                enter_pressed=true;
            }else
            if(c=='<'){
                if(!letras.empty())
                    letras.erase(letras.begin()+letras.size()-1);
            }else if(c){
                letras.push_back(c);
            }
            letras_p.push_back(cursor?' ':'|');

        }else{
            letras_p.push_back(' ');
        }




        #ifdef PC

        VECTOR mouse_p=VECTOR((mouse.x/camera.rel),(mouse.y/camera.rel));

        primertoque=false;
        if(mouse_p.x>pos.x&&mouse_p.y>pos.y&& mouse_p.x<pos.x+tam.x&&mouse_p.y<pos.y+tam.y){
            mouse_libre=false;
            if(al_mouse_button_down(&mouse, 1)){
                if(!presionado){
                    primertoque=true;
                }
                presionado=true;
            }else{
                presionado=false;
            }
        }else{
            presionado=false;
        }



        #else
        encontrado= false;
        primertoque= false;
        for(int i=0;i<ALLEGRO_TOUCH_INPUT_MAX_TOUCH_COUNT ;i++){
            if(ret_state.touches[i].id>=0){
                VECTOR touch= VECTOR( (ret_state.touches[i].x/camera.rel),(ret_state.touches[i].y/camera.rel));
                if(!presionado){
                    if(!ids_usados[ret_state.touches[i].id])
                        if(touch.x>pos.x&&touch.y>pos.y&& touch.x<pos.x+tam.x&&touch.y<pos.y+tam.y){
                            presionado= true;
                            encontrado= true;
                            id_touch=ret_state.touches[i].id;
                            ids_usados[id_touch]= true;
                            primertoque= true;
                        }
                }else{
                    if(ret_state.touches[i].id==id_touch){
                        encontrado= true;
                    }
                }
            }
        }
        if(!encontrado){
            ids_usados[id_touch]= false;
            id_touch=-1;
            presionado=false;
        }
    #endif

        al_draw_filled_rounded_rectangle(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,8,8,al_map_rgba(50, 50, 50,100));
        al_draw_rounded_rectangle(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,8,8,al_map_rgb(50, 50, 50),4);


        while(al_get_text_width(font[t_font], letras_p.c_str())>tam.x-8){
            if(letras_p.empty())break;
            letras_p.erase(letras_p.begin());
        }





        al_draw_textf(font[t_font],
            (letras.empty()&&!activo)?al_map_rgb(70, 70, 70):al_map_rgb(50, 50, 50),
            pos.x+(tam.x/2),
            pos.y+(tam.y/2)-4,
            ALLEGRO_ALIGN_CENTRE,
            "%s",
            (letras.empty()&&!activo)?nombre.c_str():letras_p.c_str()
        );


    }
};*/

class TEXT_INPUT{
public:
    string my_wiew;
    VECTOR pos= VECTOR(10,10);
    VECTOR tam= VECTOR(100,50);

    bool ocultar=false;
    COLOR text_color_activo=COLOR(200,200,200);
    COLOR text_color_inactivo=COLOR(150,150,150);
    bool activo=false;
    bool cercano=false;
    string letras;
    string nombre;
    bool filtrar_numeros=false;
    int max_length=1024;
    bool presionado=false;
    bool encontrado= false;
    int id_touch=-1;
    int t_font=20;
    bool primertoque=false;
    string caracteres_prohibidos="|";
    int cursor_pos=0;
    inline bool is_just_pressed(){
        if(wiew!=my_wiew)return false;
        return primertoque;
    }
    bool enter_pressed=false;
    inline bool is_enter_presed(){
        if(wiew!=my_wiew||!activo)return false;
        bool r=enter_pressed;
        enter_pressed=false;
        return r;
    }
    int cont_cursor=0;
    bool cursor=false;
    bool aumentar_pos=false;
    inline void pintar(){
        if((int)letras.size()>max_length)
            letras.resize(max_length);
        if(aumentar_pos){
            aumentar_pos=false;
            cursor_pos++;
        }
        if(cursor_pos>(int)letras.size()-1)cursor_pos=letras.size();
        if(letras.empty())cursor_pos=0;
        string letras_p=letras;
        if(ocultar){
            for(int i=0;i<(int)letras_p.size();i++){
                letras_p[i]='*';
            }
        }
        if(activo){
            cont_cursor++;
            if(cont_cursor>10){
                cont_cursor=0;
                cursor=!cursor;
            }


            signed char c=get_char_for_text_input();

            for(signed char cc:caracteres_prohibidos){
                if (cc==c){
                    c=0;
                    break;
                }
            }
            if(c==-2){
                cursor_pos--;
                if(cursor_pos<0)cursor_pos=0;
            }
            else if(c==-1){
                cursor_pos++;
                if(cursor_pos>(int)letras.size()-1)cursor_pos=letras.size();
            }
            else if(c==-3){
                enter_pressed=true;
            }else
            if(c==-4){
                if(!letras.empty()){
                    if(cursor_pos>0&&cursor_pos<=(int)letras.size()){
                        letras.erase(letras.begin()+(--cursor_pos));
                        letras_p.erase(letras_p.begin()+(cursor_pos));
                    }
                }
            }else if(c){
                //letras.push_back(c);
                string sss;
                sss.push_back(c);
                letras.insert(cursor_pos,sss.c_str());
                aumentar_pos=true;
            }
            letras_p.insert(cursor_pos,cursor?" ":"|");
            //letras_p.push_back(cursor?' ':'|');
        }else{
            letras_p.push_back(' ');
        }


        int x_click=-990;

        #ifdef PC

        VECTOR mouse_p=VECTOR((mouse.x/camera.rel),(mouse.y/camera.rel));

        primertoque=false;
        cercano=false;
        if(mouse_p.x>pos.x&&mouse_p.y>pos.y&& mouse_p.x<pos.x+tam.x&&mouse_p.y<pos.y+tam.y){
            cercano=true;
            mouse_libre=false;
            if(al_mouse_button_down(&mouse, 1)){
                if(!presionado){
                    primertoque=true;
                    x_click=(mouse_p.x-pos.x);
                }
                presionado=true;
            }else{
                presionado=false;
            }
        }else{
            presionado=false;
        }



        #else
        encontrado= false;
        primertoque= false;
        for(int i=0;i<ALLEGRO_TOUCH_INPUT_MAX_TOUCH_COUNT ;i++){
            if(ret_state.touches[i].id>=0){
                VECTOR touch= VECTOR( (ret_state.touches[i].x/camera.rel),(ret_state.touches[i].y/camera.rel));
                if(!presionado){
                    if(!ids_usados[ret_state.touches[i].id])
                        if(touch.x>pos.x&&touch.y>pos.y&& touch.x<pos.x+tam.x&&touch.y<pos.y+tam.y){
                            presionado= true;
                            encontrado= true;
                            id_touch=ret_state.touches[i].id;
                            ids_usados[id_touch]= true;
                            primertoque= true;
                            x_click=(touch.x-pos.x);
                        }
                }else{
                    if(ret_state.touches[i].id==id_touch){
                        encontrado= true;
                    }
                }
            }
        }
        if(!encontrado){
            ids_usados[id_touch]= false;
            id_touch=-1;
            presionado=false;
        }
    #endif

        al_draw_filled_rounded_rectangle(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,8,8,al_map_rgba(50, 50, 50,100));
        al_draw_rounded_rectangle(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,8,8,al_map_rgb(50, 50, 50),4);



        int borrados=0;
        while(al_get_text_width(font[t_font], ("T"+letras_p.substr(cursor_pos,letras_p.size())).c_str())>tam.x-8){
            if(letras_p.empty())break;
            letras_p.erase(letras_p.begin()+letras_p.size()-1);
        }

        while(al_get_text_width(font[t_font], (letras_p.substr(0,letras_p.size())).c_str())>tam.x-8){
            if(letras_p.empty())break;
            letras_p.erase(letras_p.begin());
            borrados++;
        }

        if(x_click!=-990){
            int w=al_get_text_width(font[t_font],(letras.empty()&&!activo)?nombre.c_str():letras_p.c_str());
            if(x_click>=(tam.x/2)-(w/2)&&x_click<(tam.x/2)+(w/2)){
                int xxx=(tam.x/2)-(w/2);
                for(int i=0;i<(int)letras_p.size();i++){
                    string sc;
                    sc.push_back(letras_p[i]);
                    int cw=al_get_text_width(font[t_font],sc.c_str());
                    if(x_click>=xxx&&x_click<xxx+cw){
                        cursor_pos=i+borrados;
                        break;
                    }
                    xxx+=cw;
                }
            }else if(x_click>=(tam.x/2)+(w/2)){
                cursor_pos=letras_p.size()+borrados;
            }else if(x_click<(tam.x/2)-(w/2)) {
                cursor_pos=borrados;
            }


        }
        al_draw_textf(font[t_font],
            (letras.empty()&&!activo)?al_map_rgb(70, 70, 70):al_map_rgb(50, 50, 50),
            pos.x+(tam.x/2),
            pos.y+(tam.y/2)-4,
            ALLEGRO_ALIGN_CENTRE,
            "%s",
            (letras.empty()&&!activo)?nombre.c_str():letras_p.c_str()
        );
    }
};




struct CHAR2{
    char c;
    COLOR col;
};
class CONSOLA{
public:
    string my_wiew;
    VECTOR pos,tam;
    int y_scroll=0;
    CONSOLA(VECTOR pos_,VECTOR tam_,string wiew_){
        pos=pos_;
        tam=tam_;
        my_wiew=wiew_;
    }
    vector<CHAR2>str;
    void log(string s,COLOR col){
        for(char c:s){
            CHAR2 char2;
            char2.c=c;
            char2.col=col;
            str.push_back(char2);
        }
    }
    int fs=20;
    int a_m_z=0;
    int get_max_scroll(){
        int x=4,y=0;
        for(int i=0;i<str.size();i++){
            if(x==4&&str[i].c==' ')continue;
            if(str[i].c==' ')
                x+=al_get_glyph_width(font[fs], 'j')+2;
            else
                x+=al_get_glyph_width(font[fs], str[i].c)+2;

            if(x>tam.x-20||str[i].c=='\n'){
                x=4;
                y+=al_get_font_line_height(font[fs]);
            }
        }
        return y;
    }
    bool encontrado=false;
    bool presionado=false;
    int id_touch=-1;
    float y_primer_toque=0;
    void pintar(){
        if(wiew!=my_wiew){
            return;
        }
        while(str.size()>1024)
            str.erase(str.begin());
        int my=get_max_scroll();
        #ifdef PC
        if(a_m_z!=mouse.z){
            y_scroll+=(mouse.z-a_m_z)*10;
            a_m_z=mouse.z;
            int max_y=(my*-1)+tam.y-25;
            if(y_scroll<max_y)y_scroll=max_y;
            if(y_scroll>0)y_scroll=0;
        }
        #else
        encontrado= false;
        for(int i=0;i<ALLEGRO_TOUCH_INPUT_MAX_TOUCH_COUNT ;i++){
            if(ret_state.touches[i].id>=0){
                VECTOR touch= VECTOR( (ret_state.touches[i].x/camera.rel),(ret_state.touches[i].y/camera.rel));
                if(!presionado){
                    if(!ids_usados[ret_state.touches[i].id])
                        if(touch.x>pos.x&&touch.y>pos.y&& touch.x<pos.x+tam.x&&touch.y<pos.y+tam.y){
                            presionado= true;
                            encontrado= true;
                            id_touch=ret_state.touches[i].id;
                            ids_usados[id_touch]= true;
                            y_primer_toque=touch.y;
                            a_m_z=0;
                        }
                }else{
                    if(ret_state.touches[i].id==id_touch){
                        encontrado= true;
                        int mouse_z=(y_primer_toque-touch.y);
                        if(a_m_z!=mouse_z){
                            y_scroll+=(a_m_z-mouse_z);
                            a_m_z=mouse_z;
                            int max_y=(my*-1)+tam.y-25;
                            if(y_scroll<max_y)y_scroll=max_y;
                            if(y_scroll>0)y_scroll=0;
                        }
                    }
                }
            }
        }
        if(!encontrado){
            ids_usados[id_touch]= false;
            id_touch=-1;
            presionado=false;
        }
        #endif // PC


        al_draw_filled_rounded_rectangle(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,8,8,al_map_rgba(50, 50, 50,100));
        al_draw_rounded_rectangle(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,8,8,al_map_rgb(50, 50, 50),4);
        //barra
        float scala_barra=tam.y/my;
        if(scala_barra>1)scala_barra=1;

        al_draw_filled_rounded_rectangle(pos.x+tam.x+8,pos.y                             ,pos.x+tam.x+24,pos.y+tam.y,8,8,al_map_rgba(50, 50, 50,100));
        al_draw_rounded_rectangle       (pos.x+tam.x+8,pos.y                             ,pos.x+tam.x+24,pos.y+tam.y,8,8,al_map_rgb(50, 50, 50),4);
        al_draw_filled_rounded_rectangle(pos.x+tam.x+8,pos.y+((y_scroll*scala_barra) *-1),pos.x+tam.x+24,pos.y+((y_scroll*scala_barra)*-1)+((tam.y-(scala_barra==1?0:25))*scala_barra)  ,8,8,al_map_rgb(50,50,50));

        //barra


        int x=4;
        int y=y_scroll;
        for(int i=0;i<str.size();i++){
            if(x==4&&str[i].c==' ')continue;
            if(str[i].c!='\n'&&y>=0&&y<tam.y-24)
                al_draw_glyph(font[fs] ,al_map_rgb(str[i].col.r,str[i].col.g,str[i].col.b), x+pos.x, y+pos.y,str[i].c);

            if(str[i].c==' ')
                x+=al_get_glyph_width(font[fs], 'j')+2;
            else
                x+=al_get_glyph_width(font[fs], str[i].c)+2;

            if(x>tam.x-20||str[i].c=='\n'){
                x=4;
                y+=al_get_font_line_height(font[fs]);
            }
        }

    }

};












CONSOLA console(VECTOR(4,62),VECTOR(466,400),"chat");

class INTERFACE{
public:
    string my_wiew;
    INTERFACE(string wiew_name){
        my_wiew=wiew_name;
    }
    joy_stick joys[2];int c_j=0;
    RECT_BUTTON buttons[200];int c_b=0;
    TEXT_INPUT inputs[15];int c_i=0;
    ~INTERFACE(){
        for(int i=0;i<ALLEGRO_TOUCH_INPUT_MAX_TOUCH_COUNT;i++)
            ids_usados[i]=false;
    }
    RECT_BUTTON*add_button(VECTOR pos,VECTOR tam,string str,int key,bool depende_del_teclado){
        RECT_BUTTON b;
        b.my_wiew=my_wiew;
        b.depende_del_teclado=depende_del_teclado;
        b.key=key;
        b.letras=str;
        b.pos=pos;
        b.tam=tam;
        buttons[c_b]=b;
        c_b++;
        return &buttons[c_b-1];
    }
    TEXT_INPUT*add_input(VECTOR pos,VECTOR tam,string nombre_){
        TEXT_INPUT b;
        b.my_wiew=my_wiew;
        b.nombre=nombre_;
        b.pos=pos;
        b.tam=tam;
        inputs[c_i]=b;
        c_i++;
        return &inputs[c_i-1];
    }
    joy_stick*add_joy(VECTOR pos, int r1,int r2,bool depende_de_la_camera){
        joy_stick j;
        j.my_wiew=my_wiew;
        j.depende_de_la_camera=depende_de_la_camera;
        j.pos2=pos;
        j.pos1=pos;
        j.r1=r1;
        j.r2=r2;
        joys[c_j]=j;
        c_j++;
        return &joys[c_j-1];
    }
    void pintar() {
        if(wiew!=my_wiew)return;
        mouse_libre = true;
        bool pintar_interface = true;
        #ifndef PC
        for (int i = 0; i < c_i; i++) {
            if (inputs[i].activo) {
                VECTOR apos = inputs[i].pos;
                inputs[i].pos.y = 4;
                inputs[i].pos.x = (camera.ancho_p/2)-(inputs[i].tam.x/2);
                inputs[i].pintar();
                inputs[i].pos = apos;
                pintar_interface = false;
                break;
            }
        }
        #endif // PC

        if (pintar_interface){
            console.pintar();
            for (int i = 0; i < c_i; i++) {
                inputs[i].pintar();
                if (inputs[i].is_just_pressed()) {
                    for (int j = 0; j < c_i; j++) {
                        inputs[j].activo = false;
                    }
                    inputs[i].activo = true;
                    mutex_hilo.lock();
                    char_input=0;
                    mutex_hilo.unlock();

                }
            }
        for (int i = 0; i < c_b; i++)buttons[i].pintar();
        for (int i = 0; i < c_j; i++)joys[i].pintar();
    }
        #ifndef PC
        for(int i=0;i<ALLEGRO_TOUCH_INPUT_MAX_TOUCH_COUNT;i++){
            if(ret_state.touches[i].id!=-1){
                if(!ids_usados[i]){
                    for(int t=0;t<c_i;t++){
                        inputs[t].activo=false;
                    }
                }
            }
        }
        #else
        if(al_mouse_button_down(&mouse, 1)){
            if(mouse_libre){
                for(int t=0;t<c_i;t++){
                    inputs[t].activo=false;
                }
            }
        }
        #endif // PC
        #ifndef PC
        bool encontrado=false;
        for(int i=0;i<c_i;i++){
            if(inputs[i].activo){
                encontrado=true;
                if(!viendo_taclado){
                    mostrar_teclado();
                    break;
                }
            }
        }
        if(!encontrado){
            if(viendo_taclado)
                esconder_teclado();
        }
        toque_libre=false;
        for(int i=0;i<ALLEGRO_TOUCH_INPUT_MAX_TOUCH_COUNT;i++){
            if(ret_state.touches[i].id!=-1){
                if(!ids_usados[ret_state.touches[i].id]){
                    toque_libre=true;
                    mouse_pos= VECTOR( (((float)ret_state.touches[i].x)-(al_get_display_width (display)/2))/camera.rel,(((float)ret_state.touches[i].y)-(al_get_display_height(display)/2))/camera.rel   )+camera.pos;
                    break;
                }

            }
        }
        #endif // PC

    }
};




























