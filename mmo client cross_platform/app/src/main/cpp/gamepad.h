#ifndef GAMEPAD_H_INCLUDED
#define GAMEPAD_H_INCLUDED


struct gamepad_joystick{
    int stick,axis;
    gamepad_joystick(){
        stick=-1;
        axis=-1;
    }
    gamepad_joystick(int stick_,int axis_){
        stick=stick_;
        axis=axis_;
    }
};
namespace GAMEPAD_BUTTON_TYPES{
    enum{
        gamepad,teclado,axis
    };
}



class gamepad_button{
public:
    unsigned char type=255;
    int v1=0;
    int v2=0;
    char v3=1;
    bool pressed(){
        switch (type) {
            case GAMEPAD_BUTTON_TYPES::gamepad:
                return joy_state.button[v1];
                break;
            case GAMEPAD_BUTTON_TYPES::teclado:
                return al_key_down(&teclado,v1);
                break;
            case GAMEPAD_BUTTON_TYPES::axis:
                return joy_state.stick[v1].axis[v2]==v3;
                break;
        }
        LOGI("ja ni idea de que es este boton");
        return false;
    }
    bool aux=false;
    bool dejo_de_ser_presionado(){
        if(pressed()){
            aux=true;
        }else if(aux){
            aux=false;
            return true;
        }
        return false;
    }
};
gamepad_button search_gamepad_button(){
    gamepad_button r;
    for(int i=0;i<ALLEGRO_KEY_MAX;i++){
        if(al_key_down(&teclado,i)){
            r.type=GAMEPAD_BUTTON_TYPES::teclado;
            r.v1=i;
            return r;
        }
    }
    if(gamepad){
        for(int i=0;i< _AL_MAX_JOYSTICK_BUTTONS;i++){
            if(joy_state.button[i]){
                r.type=GAMEPAD_BUTTON_TYPES::gamepad;
                r.v1=i;
                return r;
            }
        }
        float me=0;
        int v1=0;
        int v2=0;
        int v3=0;
        for(int i=0;i<_AL_MAX_JOYSTICK_STICKS;i++){
            for(int j=0;j<_AL_MAX_JOYSTICK_AXES;j++){
                float tme=joy_state.stick[i].axis[j];
                if(tme>-0.1&&tme<0.1)tme=0;
                if(tme){
                    float value=tme;
                    if(value<0)value*=-1;
                    if(value>me) {
                        me = value;
                        v1 = i;
                        v2 = j;
                        v3 = tme>0?1:-1;
                    }
                }
            }
        }
        if(me){
            r.type=GAMEPAD_BUTTON_TYPES::axis;
            r.v1=v1;
            r.v2=v2;
            r.v3=v3;
            return r;
        }

    }
    return r;

}

struct{
    gamepad_button start;
    gamepad_button select;
    gamepad_button a;
    gamepad_button b;
    gamepad_button x;
    gamepad_button y;
    gamepad_button gatillo_derecho;
    gamepad_button gatillo_izquierdo;
    gamepad_button boton_derecho;
    gamepad_button boton_izquierdo;

    gamepad_joystick joy_stick_derecho_x;
    gamepad_joystick joy_stick_derecho_y;
    gamepad_joystick joy_stick_izquierdo_x;
    gamepad_joystick joy_stick_izquierdo_y;
    gamepad_button arriba;
    gamepad_button abajo;
    gamepad_button derecha;
    gamepad_button izquierda;
}gamepad_buttons;
float get_gamepad_axis(gamepad_joystick&id){
    if(id.axis==-1||id.stick==-1)return false;
    if(joy_state.stick[id.stick].axis[id.axis]>-0.1&&joy_state.stick[id.stick].axis[id.axis]<0.1)return 0;
    return joy_state.stick[id.stick].axis[id.axis];
}








#endif // GAMEPAD_H_INCLUDED
