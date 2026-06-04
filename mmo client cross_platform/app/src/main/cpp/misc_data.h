#ifndef MISC_DATA_H_INCLUDED
#define MISC_DATA_H_INCLUDED

vector<int>mis_habilidades={-1,-1,-1,-1};
vector<int>mis_skines={0,1,2};
vector<int>items_que_son_piedras={
    85,86,87,88
};
vector<int>items_que_son_armas={
    0,1,2,3,4,5,6,7,8,9,
    10,11,12,13,14,15,16,17,18,19,
    78,79,80,81,82,83
};
vector<int> tiles_que_son_agua_pero_puente={
    11,12
};
vector<int> tiles_que_son_agua={
    6,9,11,12,23
};
vector<int> walls_que_brillan={
    15,57,68,110,112,113
};
vector<int> tiles_que_brillan={
    9,11,18,19,20,21,23
};
vector<int> flechas_que_no_desaparecen_cuando_chocan={
    0
};
vector<int> skines_que_vuelan={
    13,27,31,32,105
};
vector<int>tiles_que_no_usan_luz={
    9,23
};
vector<int>espadas_que_son_martillo={
    10,13,15
};
vector<int>espadas_que_son_lanza={
    11
};
vector<int>espadas_que_son_magual={
    12
};
vector<int> arcos_que_son_laser={
    10
};
vector<int> arcos_que_son_repetidora={
    11
};
vector<int> arcos_que_son_ballesta={
    12
};
vector<int>skines_que_son_montura={
    3,82,91
};
vector<int>frames_animacion_portal={0,1,2,3,4,5,6,3,4,5,6,3,4,5,6,7,8};
inline bool es_montura(int&id){
    for(int&i:skines_que_son_montura)
        if(i==id)return true;
    return false;
}

map<int,string>datos_adornos_que_dan_items={
    //id adorno,mision que lo pide
    {31        ,"misionCaballo"},
    {53        ,"misionArq1"},
    {46        ,"misionArq2"}
};

string obtener_variaciones_de_dialogo(string key){
    if(key=="misionpescador_active"){
        return key+"("+itostr(random(1,2))+")";
    }
    return key;
}

inline bool es_arma(int&id){
    for(int&i:items_que_son_armas)
        if(i==id)return true;
    return false;
}
inline bool es_piedra(int&id){
    for(int&i:items_que_son_piedras)
        if(i==id)return true;
    return false;
}


inline bool es_magual(int&id){
    for(int&i:espadas_que_son_magual)
        if(i==id)return true;
    return false;
}
inline bool es_ballesta(int&id){
    for(int&i:arcos_que_son_ballesta)
        if(i==id)return true;
    return false;
}
inline bool es_lanza(int&id){
    for(int&i:espadas_que_son_lanza)
        if(i==id)return true;
    return false;
}
inline bool es_repetidora(int&id){
    for(int&i:arcos_que_son_repetidora)
        if(i==id)return true;
    return false;
}
inline bool es_laser(int&id){
    for(int&i:arcos_que_son_laser)
        if(i==id)return true;
    return false;
}
inline bool es_martillo(int&id){
    for(int&i:espadas_que_son_martillo)
        if(i==id){
            return true;
        }
    return false;
}

inline COLOR get_wall_light_color(int id){
    switch(id){
        case 112:
        case 113:
            return COLOR(200,200,200);
        default:return COLOR(255,242,0);
            //default:return COLOR(255,255,255);
    }
}
inline COLOR get_tile_light_color(int id){
    switch(id){
        default:return COLOR(255,242,0);
            //default:return COLOR(255,255,255);
    }
}
inline bool flecha_no_desaparece(int f){
    for(int i:flechas_que_no_desaparecen_cuando_chocan){
        if(i==f)return true;
    }
    return false;
}
inline bool skin_vuela(int s){
    for(int&sk:skines_que_vuelan){
        if(s==sk)return true;
    }
    return false;
}

inline bool tile_es_agua(int t){
    for(int i:tiles_que_son_agua){
        if(i==t)return true;
    }
    return false;
}
inline bool tile_es_agua_per_no_puente(int t){
    for(int i:tiles_que_son_agua_pero_puente){
        if(i==t)return false;
    }
    return tile_es_agua(t);
}
inline bool wall_brilla(int w){
    for(int i:walls_que_brillan){
        if(i==w)return true;
    }
    return false;
}
inline bool tile_brilla(int t){
    for(int i:tiles_que_brillan){
        if(i==t)return true;
    }
    return false;
}
inline bool tile_no_usa_luz(int t){
    for(int i:tiles_que_no_usan_luz){
        if(i==t)return true;
    }
    return false;
}
map<int,int>skines_que_tienen_descuadre_en_y;

#endif // MISC_DATA_H_INCLUDED
