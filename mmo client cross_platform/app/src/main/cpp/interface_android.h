#ifndef PC
bool ids_usados[ALLEGRO_TOUCH_INPUT_MAX_TOUCH_COUNT];
#endif // PC
bool mouse_libre=true;
bool toque_libre=false;
string wiew="main";
bool a_button_teleport=false;
ALLEGRO_COLOR color_de_fondo;
ALLEGRO_COLOR color_lineas;
ALLEGRO_COLOR color_lineas_seleccionado;

void inter_rect(float x1,float y1,float x2,float y2,ALLEGRO_COLOR color){
    //al_draw_rounded_rectangle(x1,y1,x2,y2,8,8,color,4);
    al_draw_rectangle(x1,y1,x2,y2,color,4);
}
void inter_frect(float x1,float y1,float x2,float y2,ALLEGRO_COLOR color){
    //al_draw_filled_rounded_rectangle(x1,y1,x2,y2,8,8,color);
    al_draw_filled_rectangle(x1,y1,x2,y2,color);
}


#define tipo_joy_dinamico 0
#define tipo_joy_statico 1
class joy_stick{
public:
    unsigned char tipo=tipo_joy_dinamico;
    string my_wiew;
    VECTOR pos2;
    VECTOR pos1;
    VECTOR truepos;
    VECTOR r_pos= VECTOR(0,0);
    int r2=30;
    int r1=90;
    bool presionado= false;
    int id_touch=-1;
    bool encontrado;

    bool depende_de_la_camera=false;
    int ignorar_siguiente_entrada=0;
    VECTOR pos_calcular;
    inline VECTOR get_vel(){
        if(ignorar_siguiente_entrada>0){
            ignorar_siguiente_entrada--;
            return VECTOR(0,0);
        }

        if(wiew!=my_wiew)return VECTOR(0,0);
        #ifndef PC
        return r_pos;
        #else
        if(depende_de_la_camera){
            if(!al_mouse_button_down(&mouse, 1)||!mouse_libre)
            return VECTOR(0,0);
            VECTOR r;

            r=VECTOR(  ((mouse.x/camera.rel)-camera.ancho_p/2)
                            ,  ((mouse.y/camera.rel)-camera.alto_p/2 )  );
            r-=pos_calcular;
            r+=camera.pos;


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
    inline void pintar(){
        #ifndef PC
        if(controles_sencillos)return;
        if(depende_de_la_camera&&!config.apuntar_con_joy){
            if(toque_libre){
                r_pos=(mouse_pos-(depende_de_la_camera?pos_calcular:camera.pos)).normalize();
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
                    if(!ids_usados[ret_state.touches[i].id]){

                        if(VECTOR(touch.x-pos1.x,touch.y-pos1.y).get_magnitude()<r1){
                            if(tipo==tipo_joy_dinamico)
                                pos1=touch;
                            presionado= true;
                            encontrado= true;
                            id_touch=ret_state.touches[i].id;
                            ids_usados[id_touch]= true;
                        }
                    }
                }else{
                    if(ret_state.touches[i].id==id_touch){
                        encontrado= true;
                        pos2=touch;
                        if(VECTOR(pos2.x-pos1.x,pos2.y-pos1.y).get_magnitude()>r1){
                            if(tipo==tipo_joy_statico){
                                pos2=VECTOR(pos2.x-pos1.x,pos2.y-pos1.y);
                                pos2.normalize();
                                pos2.multiply(r1);
                                pos2.x+=pos1.x;
                                pos2.y+=pos1.y;
                            }else if(tipo==tipo_joy_dinamico){
                                pos1=VECTOR(pos1.x-pos2.x,pos1.y-pos2.y);
                                pos1.normalize();
                                pos1.multiply(r1);
                                pos1.x+=pos2.x;
                                pos1.y+=pos2.y;
                            }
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
            pos1=truepos;
            pos2=pos1;
            r_pos= VECTOR(0,0);
            r_pos=VECTOR(0,0);
            ids_usados[id_touch]= false;
            id_touch=-1;
            presionado=false;
        }
        al_draw_circle(pos1.x, pos1.y, r1, color_lineas, 6);
        al_draw_filled_circle(pos2.x, pos2.y, r2, color_lineas);
    #endif


    }
};
COLOR color_tinte_botones_cambian_dia_noche;

string new_wiew_to_set="";
class RECT_BUTTON{
public:
    bool cambia_dia_noche=false;
    bool presionado_por_gamepad=false;
    string url="";
    string new_wiew="";
    float icon_rel=0.75;
    unsigned char porcentaje=100;
    RECT_BUTTON*set_url(string str){
        url=str;
        return this;
    }
    RECT_BUTTON*set_new_wiew(string str){
        new_wiew=str;
        return this;
    }

    string my_wiew;
    VECTOR pos= VECTOR(10,10);
    VECTOR tam= VECTOR(100,50);
    string letras="b";
    IMG icon=NULL;
    bool visible=true;
    COLOR color_tinte=COLOR(255,255,255);

    bool presionado=false;
    bool cercano=false;
    bool encontrado= false;
    int id_touch=-1;
    int key=0;
    int t_font=20;
    bool depende_del_teclado=false;
    bool primertoque=false;
    bool activo=false;
    bool activo_gamepad=false;
    short pintar_marcador=-1;
    short cont_pintar_marcador=0;


    inline bool is_just_pressed(){
        if(!visible||porcentaje!=100)return false;
        if(wiew!=my_wiew)return false;
        return primertoque;
    }
    inline bool is_pressed(){
        if(!visible||porcentaje!=100)return false;
        if(wiew!=my_wiew)return false;
        if(gamepad&&presionado_por_gamepad)return true;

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
    inline bool dejo_de_ser_presionado(){
        if(!visible||porcentaje!=100)return false;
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
    COLOR color_texto=COLOR(200, 200, 200);
    inline void pintar(){
        if(!visible){return;}

        if(cambia_dia_noche)
            color_tinte=color_tinte_botones_cambian_dia_noche;

        #ifdef PC
        if(!depende_del_teclado){
            VECTOR mouse_p=VECTOR((mouse.x/camera.rel),(mouse.y/camera.rel));

            if(!gamepad)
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
            //error
            inter_frect(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,color_de_fondo);
            //error
#ifndef PC
        if(is_pressed()||activo||activo_gamepad)
#else
            if(depende_del_teclado)return;
            if(cercano||activo||activo_gamepad)
#endif
            inter_frect(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,al_map_rgb(100, 100, 100));
        if(porcentaje!=100){
            float t=(((tam.y-8)/100)*porcentaje)+8;
            inter_frect(pos.x,pos.y,pos.x+tam.x,pos.y+t,al_map_rgba(0, 0, 0,150));
        }


        if(icon!=NULL){
            float scale;
            if(al_get_bitmap_width(icon)>al_get_bitmap_height(icon))
               scale=(tam.y*icon_rel)/al_get_bitmap_width(icon);
            else
               scale=(tam.y*icon_rel)/al_get_bitmap_height(icon);

            int x=((tam.x/2)-(  (al_get_bitmap_width (icon)*scale)  /2))+pos.x;
            int y=((tam.y/2)-(  (al_get_bitmap_height(icon)*scale)  /2))+pos.y;
            if(porcentaje==100)
                al_draw_tinted_scaled_rotated_bitmap(icon,al_map_rgb(color_tinte.r,color_tinte.g,color_tinte.b),0, 0, x, y, scale, scale,0, 0);
            else
                al_draw_tinted_scaled_rotated_bitmap(icon,al_map_rgb(100,100,100),0, 0, x, y, scale, scale,0, 0);

        }
        if(activo_gamepad&&gamepad)
            inter_rect(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,color_lineas_seleccionado);
        else
            inter_rect(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,color_lineas);

        if(icon==NULL||pintar_icono_y_letras)
            al_draw_textf(font[t_font], al_map_rgb(color_texto.r, color_texto.g, color_texto.b), pos.x+(tam.x/2), (pos.y+(tam.y/2)-4)+alto_letras, ALLEGRO_ALIGN_CENTRE,"%s",letras.c_str());
        if(pintar_marcador!=-1){
            VECTOR centro=pos;
            centro.x+=tam.x/2;
            centro.y+=tam.y/2;
            inter_rect(centro.x-pintar_marcador-(tam.x/2),
                                      centro.y-pintar_marcador-(tam.y/2),
                                      centro.x+pintar_marcador+(tam.x/2),
                                      centro.y+pintar_marcador+(tam.y/2),color_lineas);
            pintar_marcador++;
            if(pintar_marcador>=10){
                pintar_marcador=0;
                cont_pintar_marcador++;
                if(cont_pintar_marcador>=5){
                    pintar_marcador=-1;
                    cont_pintar_marcador=0;
                }
            }
        }

        if(!url.empty()){
            if(dejo_de_ser_presionado()){
                open_url(url);
                salir();
            }
        }else if(!new_wiew.empty()){
            if(dejo_de_ser_presionado()){
                new_wiew_to_set=new_wiew;
            }
        }
    }
};


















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
        if(filtrar_numeros){
            flitro_numeros(letras);
        }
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

        inter_frect(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,color_de_fondo);
        inter_rect(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,color_lineas);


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
            (letras.empty()&&!activo)?text_color_inactivo.get_color():text_color_activo.get_color(),
            pos.x+(tam.x/2),
            pos.y+(tam.y/2)-4,
            ALLEGRO_ALIGN_CENTRE,
            "%s",
            (letras.empty()&&!activo)?nombre.c_str():letras_p.c_str()
        );


    }
};






struct CHAR2{
    unsigned short td=USHRT_MAX;
    char c;
    COLOR col;
};
class CONSOLA{
public:
    bool consola_tipo_dialogo=true;
    string my_wiew;
    VECTOR pos,tam;
    int y_scroll=0;
    bool bordes=true;
    bool barra=true;
    int fs=20;
    int a_m_z=0;
    CONSOLA(VECTOR pos_,VECTOR tam_,string wiew_,bool bordes_,bool barra_=true,int fs_=20,bool dialogo=false){
        pos=pos_;
        tam=tam_;
        my_wiew=wiew_;
        bordes=bordes_;
        barra=barra_;
        fs=fs_;
        consola_tipo_dialogo=dialogo;
    }
    vector<CHAR2>str;
    inline void clear(){
        str.clear();
        y_scroll=INT_MAX;
    }

    inline void log(string s,COLOR col=COLOR(255,255,255),unsigned short td=USHRT_MAX){

        for(char c:s){
            CHAR2 char2;
            char2.c=c;
            char2.col=col;
            char2.td=td;
            str.push_back(char2);
        }
        y_scroll=INT_MIN;
    }
    inline void log_especial(string s){
        string buf="";
        bool saltar=false;
        COLOR c=COLOR(255,255,255);
        for(int i=0;i<s.size();i++){
            if(saltar){
                saltar=false;
                continue;
            }

            if(s[i]=='#'){
                log(buf,c);
                switch(s[i+1]){
                    case '1':c=COLOR(100,100,200);break;
                    case '2':c=COLOR(255,255,255);break;
                    case '3':c=COLOR(0,162,232);break;
                }

                buf="";
                saltar=true;
            }else{
                buf.push_back(s[i]);
            }
        }
        if(!buf.empty())
            log(buf,c);
    }

    vector<string>lineas_dialogo;
    string sobro_lineas_dialogo;
    bool dialogo_disponible=false;
    int cont_dialogo=0;
    int max_dialog_str_size=0;
    #define sel 2
    int get_text_width(string str){
        int cont=0;
        for(char&c:str){
            cont+=al_get_glyph_width(font[fs], c==' '?'j':c)+sel;
        }
        return cont;
    }
    void dialogar(string str){

        max_dialog_str_size=0;
        dialogo_disponible=!str.empty();
        lineas_dialogo.clear();
        sobro_lineas_dialogo.clear();

        vector<string>palabras;
        string buf_palabras;
        for(char&c:str){
            if(c==' '){
                palabras.push_back(buf_palabras);
                buf_palabras.clear();
            }else
                buf_palabras.push_back(c);
        }if(!buf_palabras.empty())palabras.push_back(buf_palabras);
        string buf;
        for(string&p:palabras){
            if(lineas_dialogo.size()>=4){
                if(!buf.empty()){
                    sobro_lineas_dialogo=buf;
                    buf.clear();
                }
                sobro_lineas_dialogo+=p+" ";
                continue;
            }
            if(get_text_width(buf+p)>tam.x-fs){
                if(!trim(buf).empty()){
                    lineas_dialogo.push_back(buf);
                }
                buf=p+" ";
            }else{
                buf+=p+" ";
            }
        }if(!buf.empty()){
            if(!lineas_dialogo.empty()){
                if(al_get_text_width(font[fs],(lineas_dialogo[lineas_dialogo.size()-1]+buf).c_str())>tam.x-fs){
                    if(!trim(buf).empty()){
                        lineas_dialogo.push_back(buf);
                    }
                }else{
                    lineas_dialogo[lineas_dialogo.size()-1]+=buf;
                }
            }else {
                if(!trim(buf).empty()){
                    lineas_dialogo.push_back(buf);
                }
            }
        }

        cont_dialogo=60;
        for(int i=0;i<lineas_dialogo.size();i++){
            cont_dialogo+=lineas_dialogo[i].size();
        }
    }


    inline int get_max_scroll(){
        int x=4,y=0;
        for(int i=0;i<(int)str.size();i++){
            if(x==4&&str[i].c==' ')continue;
            static int cont_glifos=0;
            if(str[i].c!='\n'){
                cont_glifos++;
            }

            if(str[i].c!='\n'){
                if(str[i].c==' ')
                    x+=al_get_glyph_width(font[fs], 'j')+sel;
                else
                    x+=al_get_glyph_width(font[fs], str[i].c)+sel;
            }

            if((x>tam.x-fs||str[i].c=='\n')&&i!=(int)str.size()-1&&cont_glifos){
                x=4;
                y+=al_get_font_line_height(font[fs]);
                cont_glifos=0;
            }
        }
        return y;
    }


    bool encontrado=false;
    bool presionado=false;
    int id_touch=-1;
    float y_primer_toque=0;
    inline void pintar(){
        if(wiew!=my_wiew){
            return;
        }
        if(consola_tipo_dialogo){
            if(cont_dialogo>0){
                cont_dialogo--;

                if(max_dialog_str_size<INT_MAX)max_dialog_str_size++;

                string str_to_log;
                for(int i=0;i<lineas_dialogo.size();i++){
                    if(str_to_log.size()>max_dialog_str_size){
                        break;
                    }
                    str_to_log+=lineas_dialogo[i]+"\n";
                }
                if(str_to_log.size()>max_dialog_str_size)
                    str_to_log.resize(max_dialog_str_size);
                str.clear();
                log(str_to_log);
            }else{
                if(!sobro_lineas_dialogo.empty()){
                    dialogar(sobro_lineas_dialogo);
                }else{
                    lineas_dialogo.clear();
                    dialogo_disponible=false;
                }
            }
        }



        while(str.size()>1024*50){
            str.erase(str.begin());
        }
        int index=0;
        while(index<(int)str.size()){
            if(str[index].td!=USHRT_MAX){
                str[index].td--;
                if(str[index].td==0){
                    str.erase(str.begin()+index);
                    continue;
                }
            }
            index++;
        }

        int my=get_max_scroll();
        int max_y=(my*-1)+tam.y-(fs+5);
        if(y_scroll<max_y)y_scroll=max_y;
        if(y_scroll>0)y_scroll=0;

        #ifdef PC
        if(a_m_z!=mouse.z&&bordes){
            y_scroll+=(mouse.z-a_m_z)*10;
            a_m_z=mouse.z;
            if(y_scroll<max_y)y_scroll=max_y;
            if(y_scroll>0)y_scroll=0;
        }
        #else
        if(bordes){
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
        }
        #endif // PC


        if(bordes){
            inter_frect(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,color_de_fondo);

            //barra
            if(barra){
                float scala_barra=tam.y/my;
                if(scala_barra>1)scala_barra=1;

                inter_frect(pos.x+tam.x+8,pos.y                             ,pos.x+tam.x+24,pos.y+tam.y,color_de_fondo);
                inter_rect       (pos.x+tam.x+8,pos.y                             ,pos.x+tam.x+24,pos.y+tam.y,color_lineas);
                inter_frect(pos.x+tam.x+8,pos.y+((y_scroll*scala_barra) *-1),pos.x+tam.x+24,pos.y+((y_scroll*scala_barra)*-1)+((tam.y-(scala_barra==1?0:25))*scala_barra)  ,color_lineas);
            }
            //barra
        }

        int x=4;
        int y=y_scroll;
        al_set_clipping_rectangle(pos.x*camera.rel, pos.y*camera.rel, tam.x*camera.rel, tam.y*camera.rel);
        for(int i=0;i<(int)str.size();i++){
            if(x==4&&str[i].c==' ')continue;
            static int cont_glifos=0;
            if(str[i].c!='\n'){
                if(y>=-24&&y<tam.y)al_draw_glyph(font[fs] ,al_map_rgb(str[i].col.r,str[i].col.g,str[i].col.b), x+pos.x, y+pos.y,str[i].c);
                cont_glifos++;
            }

            if(str[i].c!='\n'){
                if(str[i].c==' ')
                    x+=al_get_glyph_width(font[fs], 'j')+sel;
                else
                    x+=al_get_glyph_width(font[fs], str[i].c)+sel;
            }

            if((x>tam.x-fs||str[i].c=='\n')&&cont_glifos){
                cont_glifos=0;
                x=4;
                y+=al_get_font_line_height(font[fs]);
            }
        }
        al_reset_clipping_rectangle();
        if(bordes)inter_rect(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,color_lineas);

    }

};












class DESLIZADOR{
public:
    int value=0;
    int max=100;
    string my_wiew;
    VECTOR pos= VECTOR(10,10);
    VECTOR tam= VECTOR(100,50);
    bool visible=true;
    bool presionado=false;
    bool cercano=false;
    bool encontrado= false;
    int id_touch=-1;
    int key=0;
    bool primertoque=false;
    bool activo=false;
    int toque_x=0;
    inline bool is_just_pressed(){
        if(!visible)return false;
        if(wiew!=my_wiew)return false;
        return primertoque;
    }
    inline bool is_pressed(){
        if(!visible)return false;
        if(wiew!=my_wiew)return false;

        #ifndef PC
        return presionado;
        #else

        return presionado;

        #endif
    }
    bool aux_pressed=false;
    inline bool dejo_de_ser_presionado(){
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
    COLOR color_texto=COLOR(200, 200, 200);
    inline void pintar(){
        if(!visible){return;}
        #ifdef PC


        VECTOR mouse_p=VECTOR((mouse.x/camera.rel),(mouse.y/camera.rel));

        primertoque=false;
        if(mouse_p.x>pos.x&&mouse_p.y>pos.y&& mouse_p.x<pos.x+tam.x&&mouse_p.y<pos.y+tam.y){
            cercano=true;
            mouse_libre=false;
            if(al_mouse_button_down(&mouse, 1)){
                if(!presionado)
                    primertoque=true;
                presionado=true;
                toque_x=mouse_p.x-pos.x;
            }else{
                presionado=false;
            }
        }else{
            presionado=false;
            cercano=false;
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
                            toque_x=touch.x-pos.x;
                            presionado= true;
                            encontrado= true;
                            id_touch=ret_state.touches[i].id;
                            ids_usados[id_touch]= true;
                            primertoque= true;
                        }
                }else{
                    if(ret_state.touches[i].id==id_touch){
                        encontrado= true;
                        toque_x=touch.x-pos.x;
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


            inter_frect(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,color_de_fondo);
#ifndef PC
        if(is_pressed()||activo)
#else
            if(cercano||activo)
#endif
            inter_frect(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,al_map_rgb(100, 100, 100));



        inter_rect(pos.x,pos.y,pos.x+tam.x,pos.y+tam.y,color_lineas);

        #define margin (tam.y/2)
        double rel=max/(tam.x-(margin*2));
        al_draw_line(pos.x+margin,(pos.y+tam.y/2),pos.x+tam.x-margin,(pos.y+tam.y/2),color_lineas,5);
        al_draw_filled_circle((margin)+(value/rel)+pos.x,(pos.y+tam.y/2),10,color_lineas);
        if(is_pressed()){
            value=((double)(toque_x-(margin))*rel);
            if(value>max)value=max;
            if(value<0)value=0;
        }

    }

};



CONSOLA console(VECTOR(4,62),VECTOR(783,442),"chat",true);
CONSOLA console_mision(VECTOR(62,4),VECTOR(783,442),"misiones",true);
CONSOLA console_prev(VECTOR(4,178),VECTOR(340,200),"main",false);
CONSOLA console_item(VECTOR(),VECTOR(600,250),"item",true);
CONSOLA console_dialogo(VECTOR(),VECTOR(400,250),"dialogo",true,false,30,true);




class Interface;
vector<Interface*>interfaces;
class Interface{
public:
    string my_wiew;
    Interface(string wiew_name){
        my_wiew=wiew_name;
        interfaces.push_back(this);
    }
    vector<joy_stick*> joys;
    vector<RECT_BUTTON*> buttons;
    vector<TEXT_INPUT*> inputs;;
    vector<DESLIZADOR*> deslizadores;


    ~Interface(){
        #ifdef PC
        al_set_system_mouse_cursor(display,ALLEGRO_SYSTEM_MOUSE_CURSOR_DEFAULT);
        #else
        for(int i=0;i<ALLEGRO_TOUCH_INPUT_MAX_TOUCH_COUNT;i++)
            ids_usados[i]=false;
        #endif // PC

        for(RECT_BUTTON*b:buttons)delete b;
        for(TEXT_INPUT *b:inputs)delete b;
        for(DESLIZADOR *b:deslizadores)delete b;
        for(joy_stick  *b:joys)delete b;
        for(int i=0;i<(int)interfaces.size();i++){
            if(this==interfaces[i]){
                interfaces.erase(interfaces.begin()+i);
                break;
            }
        }
    }
    inline DESLIZADOR*add_deslizador(VECTOR pos,VECTOR tam,int max){
        DESLIZADOR*d=new DESLIZADOR();
        d->my_wiew=my_wiew;
        d->max=max;
        d->pos=pos;
        d->tam=tam;
        deslizadores.push_back(d);
        return d;
    }
    inline RECT_BUTTON*add_button(VECTOR pos,VECTOR tam,string str,int key,bool depende_del_teclado,IMG ico=NULL){
        RECT_BUTTON*b= new RECT_BUTTON();
        b->my_wiew=my_wiew;
        b->depende_del_teclado=depende_del_teclado;
        b->key=key;
        b->letras=str;
        b->pos=pos;
        b->tam=tam;
        b->icon=ico;
        buttons.push_back(b);
        return b;
    }
    inline TEXT_INPUT*add_input(VECTOR pos,VECTOR tam,string nombre_){
        TEXT_INPUT*b= new TEXT_INPUT();
        b->my_wiew=my_wiew;
        b->nombre=nombre_;
        b->pos=pos;
        b->tam=tam;
        inputs.push_back(b);
        return b;
    }
    inline joy_stick*add_joy(VECTOR pos, int r1,int r2,bool depende_de_la_camera){
        joy_stick*j= new joy_stick;
        j->my_wiew=my_wiew;
        j->depende_de_la_camera=depende_de_la_camera;
        j->truepos=pos;
        j->pos2=pos;
        j->pos1=pos;
        j->r1=r1;
        j->r2=r2;
        joys.push_back(j);
        return j;
    }
    bool interface_generica_para_gamepad=true;
    int indice_boton_seleccionado=0;
    inline void pintar() {
        if(wiew!=my_wiew)return;

        if(interface_generica_para_gamepad&&gamepad){
            if(gamepad_buttons.boton_derecho.dejo_de_ser_presionado()){
                indice_boton_seleccionado++;
                if(indice_boton_seleccionado>=(int)buttons.size()){
                    indice_boton_seleccionado=0;
                }
            }
            if(gamepad_buttons.boton_izquierdo.dejo_de_ser_presionado()){
                indice_boton_seleccionado--;
                if(indice_boton_seleccionado<0){
                    indice_boton_seleccionado=buttons.size()-1;
                }
            }
            for(RECT_BUTTON*b:buttons){
                b->activo_gamepad=false;
                b->primertoque=false;
            }
            buttons[indice_boton_seleccionado]->activo_gamepad=true;
            if(gamepad_buttons.a.dejo_de_ser_presionado()){
                if(!buttons[indice_boton_seleccionado]->presionado_por_gamepad)
                    buttons[indice_boton_seleccionado]->primertoque=true;
                buttons[indice_boton_seleccionado]->presionado_por_gamepad=true;
            }else{
                buttons[indice_boton_seleccionado]->presionado_por_gamepad=false;
            }
        }


        mouse_libre = true;
        bool pintar_Interface = true;
        #ifndef PC
        for(int i=0;i<ALLEGRO_TOUCH_INPUT_MAX_TOUCH_COUNT;i++){
            if(ret_state.touches[i].id==-1){
                ids_usados[i]=false;
            }
        }
        for (int i = 0; i < inputs.size(); i++) {
            if (inputs[i]->activo) {
                VECTOR apos = inputs[i]->pos;
                inputs[i]->pos.y = 4;
                inputs[i]->pos.x = (camera.ancho_p/2)-(inputs[i]->tam.x/2);
                inputs[i]->pintar();
                inputs[i]->pos = apos;
                pintar_Interface = false;
                break;
            }
        }
        #else
        bool boton_cercano=false;
        for(int i=0;i<(int)buttons.size();i++){
            if(buttons[i]->cercano&&buttons[i]->visible){
                boton_cercano=true;
                al_set_system_mouse_cursor(display,ALLEGRO_SYSTEM_MOUSE_CURSOR_LINK);
                break;
            }
        }
        for(int i=0;i<(int)deslizadores.size();i++){
            if(deslizadores[i]->cercano&&deslizadores[i]->visible){
                boton_cercano=true;
                al_set_system_mouse_cursor(display,ALLEGRO_SYSTEM_MOUSE_CURSOR_LINK);
                break;
            }
        }



        for(int i=0;i<(int)inputs.size();i++){
            if(inputs[i]->cercano){
                boton_cercano=true;
                al_set_system_mouse_cursor(display,ALLEGRO_SYSTEM_MOUSE_CURSOR_EDIT);
                break;
            }
        }
        if(!boton_cercano){
            al_set_system_mouse_cursor(display,ALLEGRO_SYSTEM_MOUSE_CURSOR_DEFAULT);
        }
        #endif // PC

        if (pintar_Interface){
            console_prev.pintar();
            console.pintar();
            console_mision.pintar();
            console_item.pintar();
            console_dialogo.pintar();
            for (int i = 0; i < (int)inputs.size(); i++) {
                inputs[i]->pintar();
                if (inputs[i]->is_just_pressed()) {
                    for (int j = 0; j < (int)inputs.size(); j++) {
                        inputs[j]->activo = false;
                    }
                    inputs[i]->activo = true;
                    char_input=0;

                }
            }
        for (int i = 0; i < (int)buttons.size(); i++)buttons[i]->pintar();
        for (int i = 0; i < (int)deslizadores.size(); i++)deslizadores[i]->pintar();
        for (int i = 0; i < (int)joys.size(); i++)joys[i]->pintar();
    }
        #ifndef PC
        for(int i=0;i<ALLEGRO_TOUCH_INPUT_MAX_TOUCH_COUNT;i++){
            if(ret_state.touches[i].id!=-1){
                if(!ids_usados[i]){
                    for(int t=0;t<inputs.size();t++){
                        inputs[t]->activo=false;
                    }
                }
            }
        }
        #else
        if(al_mouse_button_down(&mouse, 1)){
            if(mouse_libre){
                for(int t=0;t<(int)inputs.size();t++){
                    inputs[t]->activo=false;
                }
            }
        }
        #endif // PC
        #ifndef PC
        bool encontrado=false;
        for(int i=0;i<inputs.size();i++){
            if(inputs[i]->activo){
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

void pintar_interfaces(){
    if(!new_wiew_to_set.empty()){
        wiew=new_wiew_to_set;
        new_wiew_to_set.clear();
    }
    for(Interface*i:interfaces){
        i->pintar();
    }
}

























