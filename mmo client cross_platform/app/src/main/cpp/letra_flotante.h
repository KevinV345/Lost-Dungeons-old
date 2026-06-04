#ifndef LETRA_FLOTANTE_H_INCLUDED
#define LETRA_FLOTANTE_H_INCLUDED

class LETRA_FLOTANTE{
public:
    float animacion=0;
    VECTOR pos;
    COLOR col;
    string str;
    LETRA_FLOTANTE(VECTOR pos_,COLOR col_,string str_){
        pos=pos_;
        col=col_;
        str=str_;
    }
    inline void pintar(){
        camera.text(pos-VECTOR(0,(int)animacion),col,20,str);
        animacion+=2.0/fps_mod;
    }
};
vector<LETRA_FLOTANTE>letras_flotantes;
inline void add_letra_flotante(LETRA_FLOTANTE l){
    letras_flotantes.push_back(l);
}
inline void pintar_letras_flotantes(){
    int p=0;
    while(p<(int)letras_flotantes.size()){
        if(letras_flotantes[p].animacion>120)
            letras_flotantes.erase(letras_flotantes.begin()+p);
        else p++;
    }
    for(int i=0;i<(int)letras_flotantes.size();i++){
        letras_flotantes[i].pintar();
    }
}

#endif // LETRA_FLOTANTE_H_INCLUDED
