#ifndef ITEMS_H_INCLUDED
#define ITEMS_H_INCLUDED


class ITEM{
public:
    int id = 0;
    int cantidad = 0;
    int modificador=-1;
    ITEM() { }
    ITEM(int id_,int cantidad_,int modificador_) {
        id=id_;
        cantidad = cantidad_;
        modificador=modificador_;
    }
};
class ITEM_TIENDA{
public:
    ITEM item;
    int precio=0;
};
vector<ITEM_TIENDA>tienda;




class ITEM_PISO;
ITEM_PISO*item_piso_selecionado=nullptr;
class ITEM_PISO{
public:
    VECTOR pos=VECTOR(64*20,64*20);
    int id_item;
    bool se_puede_recoger=true;
    inline void pintar(){
        if(item_piso_selecionado==this){
            camera.pintar_esprite(get_img_borde(items_sprites[id_item]),pos,0,0,0,true,4);
            item_piso_selecionado=nullptr;
        }else
            camera.pintar_esprite(items_sprites[id_item],pos,0,0,0,true,4);
    }
};

vector<ITEM_PISO>items_piso;
vector<ITEM>mi_inventario;
int max_items;
inline bool tiene_y_quitar_item(int ite_id){
    for(ITEM&i:mi_inventario){
        if (i.id == ite_id&&i.cantidad>0){
            i.cantidad--;
            return true;
        }
    }
    return false;
}

#endif // ITEMS_H_INCLUDED
