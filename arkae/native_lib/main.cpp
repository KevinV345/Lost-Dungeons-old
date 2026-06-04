#include "../arkae/arkae.h"
#include "main.h"
#include<allegro5/allegro.h>
#include<allegro5/allegro_image.h>
typedef ALLEGRO_BITMAP* IMG;



bool ya_inicio=false;
var init(var arg){
    if(ya_inicio)return var();
    ya_inicio=true;
    al_init();
    al_init_image_addon();
    return var();
}


var load_img(var arg){
    return (int)al_load_bitmap(((string)arg[0]).c_str());
}
var flip_display(var arg){
    al_flip_display();
    return var();
}
var clear_to_color(var arg){
    al_clear_to_color(al_map_rgb((int)arg[0],(int)arg[1],(int)arg[2]));
}

var draw_img(var arg){
    al_draw_bitmap((IMG)((int)arg[0]),arg[1],arg[2],0);
    return var();
}



var new_display(var arg){
    ALLEGRO_DISPLAY*r=al_create_display(arg[0],arg[1]);
    return var((int)r);
}



var DLL_EXPORT Main(){
    var r;
    r.set_as_object();
    r["new_display"]=c_fun_to_fun(new_display);
    r["load_img"]=c_fun_to_fun(load_img);
    r["draw_img"]=c_fun_to_fun(draw_img);
    r["flip_display"]=c_fun_to_fun(flip_display);
    r["clear_to_color"]=c_fun_to_fun(clear_to_color);
    r["init"]=c_fun_to_fun(init);


    return r;
}




