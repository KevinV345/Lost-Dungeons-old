#ifndef FLECHA_H_INCLUDED
#define FLECHA_H_INCLUDED

class FLECHA{
    VECTOR apos;
    float angulo=0;
    int skin=0;
    int particula=-1;
    int particula_choque=-1;
    int intermitencia_particula=8;
public:
    string a_quien_retroceder_al_final="";
    int tiempo_desaparecer=30*5;
    bool desaparecer_al_chocar;
    VECTOR pos1;
    VECTOR pos2;
    int vel=1;


    int cantidad_particulas_vuelo=1;
    int random_particula_vuelo=0;
    bool usar_angulo_particula_vuelo=true;
    int cantidad_particulas_choque=1;
    int random_particula_choque=0;

    FLECHA(){}
    inline FLECHA(VECTOR inicio,VECTOR destino,int skin_,int vel_,int particula_,int particula_choque_,int intermitencia_particula_,bool desaparecer_al_chocar_,int cantidad_particulas_vuelo_,int random_particula_vuelo_,bool usar_angulo_particula_vuelo_,int cantidad_particulas_choque_,int random_particula_choque_,string&_a_quien){
        a_quien_retroceder_al_final=_a_quien;
        _a_quien="";
        cantidad_particulas_vuelo=cantidad_particulas_vuelo_;
        random_particula_vuelo=random_particula_vuelo_;
        usar_angulo_particula_vuelo=usar_angulo_particula_vuelo_;
        cantidad_particulas_choque=cantidad_particulas_choque_;
        random_particula_choque=random_particula_choque_;


        if((inicio-destino).get_magnitude()>980||!flecha_no_desaparece(skin_)){
            tiempo_desaparecer=0;
        }


        angulo=(destino-inicio).get_angle();
        particula=particula_;
        intermitencia_particula=intermitencia_particula_;
        particula_choque=particula_choque_;
        pos1=inicio;
        apos=inicio;
        pos2=destino;
        skin=skin_;
        vel=vel_;
        desaparecer_al_chocar=desaparecer_al_chocar_;
        if(skin_==2)
            play_sound("fireball.ogg",inicio);
        else if(skin_==8||skin_==9)
            play_sound("iceball.ogg",inicio);
        else
            play_sound("lanza flecha.ogg",inicio);
    }
    inline void pintar(){
        for(int v=0;v<vel;v++){
            if((pos2-pos1).get_magnitude()<2){
                if(skin==2)
                    play_sound("fireball explosion.ogg",pos1);
                else if(skin==8)
                    play_sound("iceball 2.ogg",pos1);
                else
                    play_sound("golpea.ogg",pos1);
                vel=0;
                if(particula_choque>=0){
                    for(int i=0;i<cantidad_particulas_choque;i++)
                        add_particula(pos1+VECTOR(12*random(-random_particula_choque,random_particula_choque),12*random(-random_particula_choque,random_particula_choque)),particula_choque,false,0,true);
                }
            }
            pos1+=(pos2-pos1).normalize().divide(fps_mod);
            if(particula>=0){
                if((int)(apos-pos1).get_magnitude()%intermitencia_particula==0){
                    for(int i=0;i<cantidad_particulas_vuelo;i++)
                        add_particula(pos1+VECTOR(12*random(-random_particula_vuelo,random_particula_vuelo),12*random(-random_particula_vuelo,random_particula_vuelo)),particula,false,usar_angulo_particula_vuelo?angulo:0,true);
                }
            }
        }
        camera.pintar_esprite(flechas_sprites[skin],pos1,angulo,false,false,true,4);
    }
};

#endif // FLECHA_H_INCLUDED
