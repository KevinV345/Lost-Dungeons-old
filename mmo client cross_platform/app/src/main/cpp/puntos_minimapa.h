#ifndef PUNTOS_MINIMAPA_H_INCLUDED
#define PUNTOS_MINIMAPA_H_INCLUDED

class PUNTOS_MINIMAPA{
public:
    int id=0;
    VECTOR pos;
    PUNTOS_MINIMAPA(VECTOR p,int id_){
        pos=p;
        id=id_;
    }
};
vector<PUNTOS_MINIMAPA>puntos_minimapa;

#endif // PUNTOS_MINIMAPA_H_INCLUDED
