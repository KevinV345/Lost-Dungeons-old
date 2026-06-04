#ifndef ALLEGRO_FUNCTIONS_H_INCLUDED
#define ALLEGRO_FUNCTIONS_H_INCLUDED
#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_color.h>
#define undefined var()


ALLEGRO_DISPLAY*display;
float fps=0;
ALLEGRO_EVENT_QUEUE*queue=NULL;
ALLEGRO_EVENT_QUEUE*keyqueue=NULL;
ALLEGRO_EVENT event;
var mouse;
ALLEGRO_MOUSE_STATE mouse_state;
ALLEGRO_KEYBOARD_STATE keyboard_state;
var flip_display(var arg){
    while(!al_is_event_queue_empty(keyqueue)){
        ALLEGRO_EVENT e;
        al_get_next_event(keyqueue,&e);
        switch(e.type){
            case ALLEGRO_EVENT_KEY_UP:{
                var cb=global->get("allegro")["_on_up_callbacks"];
                var fun=cb[itostr(e.keyboard.keycode)];
                if(fun.get_type()==Datatypes::Function){
                    fun({});
                }
            }break;
            case ALLEGRO_EVENT_KEY_DOWN:{
                var cb=global->get("allegro")["_on_down_callbacks"];
                var fun=cb[itostr(e.keyboard.keycode)];
                if(fun.get_type()==Datatypes::Function){
                    fun({});
                }
            }break;
            case ALLEGRO_EVENT_KEY_CHAR:{
                var cb=global->get("allegro")["_on_char_callbacks"];
                var fun=cb[itostr(e.keyboard.keycode)];
                if(fun.get_type()==Datatypes::Function){
                    fun({});
                }
            }break;

        }
    }

    while(al_wait_for_event_timed(queue,&event,fps)){
        switch(event.type){
        case ALLEGRO_EVENT_DISPLAY_CLOSE:
            var on_display_close=global->get("allegro")["on_close"];
            if(on_display_close.get_type()==Datatypes::Function){
                on_display_close({});
            }
            break;
        }
    }
    /*mouse*/
    al_get_mouse_state(&mouse_state);
    mouse["x"]=mouse_state.x;
    mouse["y"]=mouse_state.y;
    mouse["z"]=mouse_state.z;
    mouse["w"]=mouse_state.w;
    mouse["buttons"].set_as_array();
    for(int i=0;i<al_get_mouse_num_buttons();i++){
        var v;
        v.set_bool(al_mouse_button_down(&mouse_state, i+1));
        mouse["buttons"].push_back(v);
    }
    /*mouse*/
    /*teclado*/
    al_get_keyboard_state(&keyboard_state);
    /*teclado*/



    al_flip_display();
    return undefined;
}
var init(var arg){
    al_init();
    al_init_image_addon();
    al_install_mouse();
    al_install_keyboard();
    display=al_create_display(arg[0],arg[1]);
    fps=(1.0/(int)arg[2]);
    queue=al_create_event_queue();
    keyqueue=al_create_event_queue();
    al_register_event_source(queue,al_get_display_event_source(display));
    al_register_event_source(keyqueue,al_get_keyboard_event_source());
    flip_display(var());
    return undefined;
}


var get_allegro_funcitons(){
    var r;
    r.set_as_object();
    r["init"]=c_fun_to_fun(init);
    r["clear_to_color"]=c_fun_to_fun([](var arg)->var{
        if(arg.array_size()==3)arg.push_back(255);
        al_clear_to_color(al_map_rgba((int)arg[0],(int)arg[1],(int)arg[2],(int)arg[3]));
        return undefined;
    });
    r["flip_display"]=c_fun_to_fun(flip_display);
    r["load_img"]=c_fun_to_fun([](var arg)->var{
        ALLEGRO_BITMAP*r=al_load_bitmap(((string)arg[0]).c_str());
        al_convert_mask_to_alpha(r,al_map_rgb(255,0,255));
        return (int)r;
    });
    r["draw_img"]=c_fun_to_fun([](var arg)->var{
        al_draw_tinted_bitmap((ALLEGRO_BITMAP*)((int)arg[0]),al_color_html(((string)arg[3]).c_str()),(int)arg[1],(int)arg[2],0);
        return undefined;
    });
    r["keyboard"].set_as_object();

    r["keyboard"]["on_up"]=c_fun_to_fun([](var arg)->var{
        var cb=global->get("allegro")["_on_up_callbacks"];
        cb[itostr((int)arg[0])]=arg[1];
        return undefined;
    });
    r["keyboard"]["on_down"]=c_fun_to_fun([](var arg)->var{
        var cb=global->get("allegro")["_on_down_callbacks"];
        cb[itostr((int)arg[0])]=arg[1];
        return undefined;
    });
    r["keyboard"]["on_char"]=c_fun_to_fun([](var arg)->var{
        var cb=global->get("allegro")["_on_char_callbacks"];
        cb[itostr((int)arg[0])]=arg[1];
        return undefined;
    });

    r["_on_up_callbacks"].set_as_object();
    r["_on_down_callbacks"].set_as_object();
    r["_on_char_callbacks"].set_as_object();


    r["keyboard"]["pressed"]=c_fun_to_fun([](var arg)->var{
        return al_key_down(&keyboard_state,arg[0]);
    });
    mouse.set_as_object();
    r["mouse"]=mouse;
    r["keycodes"].set_as_object();

    r["keycodes"]["A"]=ALLEGRO_KEY_A;
    r["keycodes"]["B"]=ALLEGRO_KEY_B;
    r["keycodes"]["C"]=ALLEGRO_KEY_C;
    r["keycodes"]["D"]=ALLEGRO_KEY_D;
    r["keycodes"]["E"]=ALLEGRO_KEY_E;
    r["keycodes"]["F"]=ALLEGRO_KEY_F;
    r["keycodes"]["G"]=ALLEGRO_KEY_G;
    r["keycodes"]["H"]=ALLEGRO_KEY_H;
    r["keycodes"]["I"]=ALLEGRO_KEY_I;
    r["keycodes"]["J"]=ALLEGRO_KEY_J;
    r["keycodes"]["K"]=ALLEGRO_KEY_K;
    r["keycodes"]["L"]=ALLEGRO_KEY_L;
    r["keycodes"]["M"]=ALLEGRO_KEY_M;
    r["keycodes"]["N"]=ALLEGRO_KEY_N;
    r["keycodes"]["O"]=ALLEGRO_KEY_O;
    r["keycodes"]["P"]=ALLEGRO_KEY_P;
    r["keycodes"]["Q"]=ALLEGRO_KEY_Q;
    r["keycodes"]["R"]=ALLEGRO_KEY_R;
    r["keycodes"]["S"]=ALLEGRO_KEY_S;
    r["keycodes"]["T"]=ALLEGRO_KEY_T;
    r["keycodes"]["U"]=ALLEGRO_KEY_U;
    r["keycodes"]["V"]=ALLEGRO_KEY_V;
    r["keycodes"]["W"]=ALLEGRO_KEY_W;
    r["keycodes"]["X"]=ALLEGRO_KEY_X;
    r["keycodes"]["Y"]=ALLEGRO_KEY_Y;
    r["keycodes"]["Z"]=ALLEGRO_KEY_Z;

    r["keycodes"]["K_0"]=ALLEGRO_KEY_0;
    r["keycodes"]["K_1"]=ALLEGRO_KEY_1;
    r["keycodes"]["K_2"]=ALLEGRO_KEY_2;
    r["keycodes"]["K_3"]=ALLEGRO_KEY_3;
    r["keycodes"]["K_4"]=ALLEGRO_KEY_4;
    r["keycodes"]["K_5"]=ALLEGRO_KEY_5;
    r["keycodes"]["K_6"]=ALLEGRO_KEY_6;
    r["keycodes"]["K_7"]=ALLEGRO_KEY_7;
    r["keycodes"]["K_8"]=ALLEGRO_KEY_8;
    r["keycodes"]["k_9"]=ALLEGRO_KEY_9;

    r["keycodes"]["KP_0"]=ALLEGRO_KEY_PAD_0;
    r["keycodes"]["KP_1"]=ALLEGRO_KEY_PAD_1;
    r["keycodes"]["KP_2"]=ALLEGRO_KEY_PAD_2;
    r["keycodes"]["KP_3"]=ALLEGRO_KEY_PAD_3;
    r["keycodes"]["KP_4"]=ALLEGRO_KEY_PAD_4;
    r["keycodes"]["KP_5"]=ALLEGRO_KEY_PAD_5;
    r["keycodes"]["KP_6"]=ALLEGRO_KEY_PAD_6;
    r["keycodes"]["KP_7"]=ALLEGRO_KEY_PAD_7;
    r["keycodes"]["KP_8"]=ALLEGRO_KEY_PAD_8;
    r["keycodes"]["KP_9"]=ALLEGRO_KEY_PAD_9;

    r["keycodes"]["F1"]=ALLEGRO_KEY_F1;
    r["keycodes"]["F2"]=ALLEGRO_KEY_F2;
    r["keycodes"]["F3"]=ALLEGRO_KEY_F3;
    r["keycodes"]["F4"]=ALLEGRO_KEY_F4;
    r["keycodes"]["F5"]=ALLEGRO_KEY_F5;
    r["keycodes"]["F6"]=ALLEGRO_KEY_F6;
    r["keycodes"]["F7"]=ALLEGRO_KEY_F7;
    r["keycodes"]["F8"]=ALLEGRO_KEY_F8;
    r["keycodes"]["F9"]=ALLEGRO_KEY_F9;
    r["keycodes"]["F10"]=ALLEGRO_KEY_F10;
    r["keycodes"]["F11"]=ALLEGRO_KEY_F11;
    r["keycodes"]["F12"]=ALLEGRO_KEY_F12;


    r["keycodes"]["ESCAPE"]=ALLEGRO_KEY_ESCAPE;
    r["keycodes"]["TILDE"]=ALLEGRO_KEY_TILDE;
    r["keycodes"]["MINUS"]=ALLEGRO_KEY_MINUS;
    r["keycodes"]["EQUALS"]=ALLEGRO_KEY_EQUALS;
    r["keycodes"]["BACKSPACE"]=ALLEGRO_KEY_BACKSPACE;
    r["keycodes"]["TAB"]=ALLEGRO_KEY_TAB;
    r["keycodes"]["OPENBRACE"]=ALLEGRO_KEY_OPENBRACE;
    r["keycodes"]["CLOSEBRACE"]=ALLEGRO_KEY_CLOSEBRACE;
    r["keycodes"]["ENTER"]=ALLEGRO_KEY_ENTER;
    r["keycodes"]["SEMICOLON"]=ALLEGRO_KEY_SEMICOLON;
    r["keycodes"]["QUOTE"]=ALLEGRO_KEY_QUOTE;
    r["keycodes"]["BACKSLASH"]=ALLEGRO_KEY_BACKSLASH;
    r["keycodes"]["BACKSLASH2"]=ALLEGRO_KEY_BACKSLASH2;
    r["keycodes"]["COMMA"]=ALLEGRO_KEY_COMMA;
    r["keycodes"]["FULLSTOP"]=ALLEGRO_KEY_FULLSTOP;
    r["keycodes"]["SLASH"]=ALLEGRO_KEY_SLASH;
    r["keycodes"]["SPACE"]=ALLEGRO_KEY_SPACE;
    r["keycodes"]["INSERT"]=ALLEGRO_KEY_INSERT;
    r["keycodes"]["DELETE"]=ALLEGRO_KEY_DELETE;
    r["keycodes"]["HOME"]=ALLEGRO_KEY_HOME;
    r["keycodes"]["END"]=ALLEGRO_KEY_END;
    r["keycodes"]["PGUP"]=ALLEGRO_KEY_PGUP;
    r["keycodes"]["PGDN"]=ALLEGRO_KEY_PGDN;
    r["keycodes"]["LEFT"]=ALLEGRO_KEY_LEFT;
    r["keycodes"]["RIGHT"]=ALLEGRO_KEY_RIGHT;
    r["keycodes"]["UP"]=ALLEGRO_KEY_UP;
    r["keycodes"]["DOWN"]=ALLEGRO_KEY_DOWN;
    r["keycodes"]["PAD_SLASH"]=ALLEGRO_KEY_PAD_SLASH;
    r["keycodes"]["PAD_ASTERISK"]=ALLEGRO_KEY_PAD_ASTERISK;
    r["keycodes"]["PAD_MINUS"]=ALLEGRO_KEY_PAD_MINUS;
    r["keycodes"]["PAD_PLUS"]=ALLEGRO_KEY_PAD_PLUS;
    r["keycodes"]["PAD_DELETE"]=ALLEGRO_KEY_PAD_DELETE;
    r["keycodes"]["PAD_ENTER"]=ALLEGRO_KEY_PAD_ENTER;
    r["keycodes"]["PRINTSCREEN"]=ALLEGRO_KEY_PRINTSCREEN;
    r["keycodes"]["PAUSE"]=ALLEGRO_KEY_PAUSE;
    r["keycodes"]["ABNT_C1"]=ALLEGRO_KEY_ABNT_C1;
    r["keycodes"]["YEN"]=ALLEGRO_KEY_YEN;
    r["keycodes"]["KANA"]=ALLEGRO_KEY_KANA;
    r["keycodes"]["CONVERT"]=ALLEGRO_KEY_CONVERT;
    r["keycodes"]["NOCONVERT"]=ALLEGRO_KEY_NOCONVERT;
    r["keycodes"]["AT"]=ALLEGRO_KEY_AT;
    r["keycodes"]["CIRCUMFLEX"]=ALLEGRO_KEY_CIRCUMFLEX;
    r["keycodes"]["COLON2"]=ALLEGRO_KEY_COLON2;
    r["keycodes"]["KANJI"]=ALLEGRO_KEY_KANJI;
    r["keycodes"]["LSHIFT"]=ALLEGRO_KEY_LSHIFT;
    r["keycodes"]["RSHIFT"]=ALLEGRO_KEY_RSHIFT;
    r["keycodes"]["LCTRL"]=ALLEGRO_KEY_LCTRL;
    r["keycodes"]["RCTRL"]=ALLEGRO_KEY_RCTRL;
    r["keycodes"]["ALT"]=ALLEGRO_KEY_ALT;
    r["keycodes"]["ALTGR"]=ALLEGRO_KEY_ALTGR;
    r["keycodes"]["LWIN"]=ALLEGRO_KEY_LWIN;
    r["keycodes"]["RWIN"]=ALLEGRO_KEY_RWIN;
    r["keycodes"]["MENU"]=ALLEGRO_KEY_MENU;
    r["keycodes"]["SCROLLLOCK"]=ALLEGRO_KEY_SCROLLLOCK;
    r["keycodes"]["NUMLOCK"]=ALLEGRO_KEY_NUMLOCK;
    r["keycodes"]["CAPSLOCK"]=ALLEGRO_KEY_CAPSLOCK;
    r["keycodes"]["PAD_EQUALS"]=ALLEGRO_KEY_PAD_EQUALS;
    r["keycodes"]["BACKQUOTE"]=ALLEGRO_KEY_BACKQUOTE;
    r["keycodes"]["SEMICOLON2"]=ALLEGRO_KEY_SEMICOLON2;
    r["keycodes"]["COMMAND"]=ALLEGRO_KEY_COMMAND;





    return r;
}


#endif // ALLEGRO_FUNCTIONS_H_INCLUDED
