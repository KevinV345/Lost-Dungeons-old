#ifndef HABILIDADES_H_INCLUDED
#define HABILIDADES_H_INCLUDED


#define id_hability_espadas 63
#define id_hability_bola_de_fuego 64
#define id_hability_torreta 65
#define id_hability_teletransportacion 67
#define id_hability_mina 68
#define id_hability_dardos_veneno 69
#define id_hability_campo_fuerza_reflexion 70
#define id_hability_campo_fuerza_invencibilidad 71
#define id_hability_campo_fuerza_inversion 72
#define id_hability_flechas_perseguidoras 73
#define id_hability_curacion 74
#define id_hability_zona_de_fuego 75

vector<int>habilidades_que_necesitan_pos={
        id_hability_teletransportacion,id_hability_zona_de_fuego
};
inline bool habilidad_necesita_pos(int habilidad){
    for(int&h:habilidades_que_necesitan_pos)if(habilidad==h)return true;
    return false;
}
inline int mana_de_habilidad(int habilidad){
    switch (habilidad){
        case id_hability_espadas:
            return 1;
        case id_hability_bola_de_fuego:
            return 1;
        case id_hability_torreta:
            return 2;
        case id_hability_teletransportacion:
            return 1;
        case id_hability_zona_de_fuego:
            return 6;
        case id_hability_mina:
            return 1;
        case id_hability_dardos_veneno:
            return 3;
        case id_hability_campo_fuerza_reflexion:
            return 4;
        case id_hability_campo_fuerza_invencibilidad:
            return 2;
        case id_hability_campo_fuerza_inversion:
            return 4;
        case id_hability_flechas_perseguidoras:
            return 2;
        case id_hability_curacion:
            return 2;
    }
    return 1;
}
#endif // HABILIDADES_H_INCLUDED
