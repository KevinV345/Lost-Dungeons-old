#ifndef PARTICULA_H_INCLUDED
#define PARTICULA_H_INCLUDED

class PARTICULA{
public:
    VECTOR pos;
    float angulo=0;
    bool flip;
    int imagen=0;
    float animacion=0;
    inline void pintar(){
        camera.pintar_esprite(particulas_sprites[imagen][(int)animacion],pos,angulo,false,flip,true,4);
    }
};
vector<PARTICULA>particulas1;
vector<PARTICULA>particulas2;

inline void add_particula(VECTOR pos_,int imagen_,bool f,float angulo_,bool background){
    if(low_mode)return;
    PARTICULA p;
    p.flip=f;
    p.angulo=angulo_;
    p.pos=pos_;
    p.imagen=imagen_;
    p.animacion=0;
    if(background)
        particulas1.push_back(p);
    else
        particulas2.push_back(p);
}
inline void pintaparticulas1(){
    int p=0;
    while(p<(int)particulas1.size()){
        particulas1[p].animacion+=0.3/fps_mod;
        if(particulas1[p].animacion>=particulas_sprites[particulas1[p].imagen].size())
            particulas1.erase(particulas1.begin()+p);
        else p++;
    }
    for(int i=0;i<(int)particulas1.size();i++){
        particulas1[i].pintar();
    }
}
inline void pintaparticulas2(){
    int p=0;
    while(p<(int)particulas2.size()){
        particulas2[p].animacion+=0.3/fps_mod;
        if(particulas2[p].animacion>=particulas_sprites[particulas2[p].imagen].size())
            particulas2.erase(particulas2.begin()+p);
        else p++;
    }
    for(int i=0;i<(int)particulas2.size();i++){
        particulas2[i].pintar();
    }
}

#endif // PARTICULA_H_INCLUDED
