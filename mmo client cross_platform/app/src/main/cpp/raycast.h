#ifndef RAYCAST_H_INCLUDED
#define RAYCAST_H_INCLUDED

VECTOR ray_cast_flechas(VECTOR posi,VECTOR posf,vector<string>&mob_que_pego){
    while(true){
        VECTOR dir=(posf-posi).normalize();
        posi+=dir;
        if(mapa.testear(posi,true)){
            return posi;
        }
        if((posi-posf).get_magnitude()<2){
            return posi;
        }

        for(auto&p:players){
            if(p.second.vida<=0)continue;
            if(p.first==name)continue;
            if(!p.second.is_mob&&!pvp)continue;
            if(p.second.is_subdit)continue;
            if(is_team(p.first))continue;
            if(posi.x>p.second.pos.x-(colisiones[p.second.skin].x/2))
                if(posi.x<p.second.pos.x+(colisiones[p.second.skin].x/2))
                    if(posi.y>p.second.pos.y-(colisiones[p.second.skin].y/2))
                        if(posi.y<p.second.pos.y+(colisiones[p.second.skin].y/2)){
                            bool encontrado=false;
                            for(int i=0;i<(int)mob_que_pego.size();i++){
                                if(mob_que_pego[i]==p.first){encontrado=true;break;}
                            }
                            if(!encontrado)
                                mob_que_pego.push_back(p.first);
                        }
        }
    }
}


VECTOR ray_cast(VECTOR posi,VECTOR posf,bool camina_sobre_el_agua,float precision){
    while(true){
        VECTOR dir=(posf-posi).normalize();
        dir.multiply(precision);
        posi+=dir;
        if(mapa.testear(posi,camina_sobre_el_agua)){
            return posi;
        }
        if((posi-posf).get_magnitude()<(precision*2)){
            return posi;
        }
    }
}
inline bool bool_ray_cast(VECTOR posi,VECTOR posf,bool camina_sobre_el_agua,float precision){
    while(true){
        VECTOR dir=(posf-posi).normalize();
        dir.multiply(precision);
        posi+=dir;
        if(mapa.testear(posi,camina_sobre_el_agua)){
            return false;
        }
        if((posi-posf).get_magnitude()<(precision*2)){
            return true;
        }
    }
}

#endif // RAYCAST_H_INCLUDED
