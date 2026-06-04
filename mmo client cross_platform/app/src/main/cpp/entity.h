class Player;
class ADORNO;
class NPC;
class PLANTA;
class entidad_a_pintar{
public:
    NPC*n=NULL;
    Player*p=NULL;
    ADORNO*a=NULL;
    PLANTA*pl=NULL;
    int get_y();
    void pintar();
};
inline bool operator <(entidad_a_pintar a,entidad_a_pintar b){
    return a.get_y()<b.get_y();
}
