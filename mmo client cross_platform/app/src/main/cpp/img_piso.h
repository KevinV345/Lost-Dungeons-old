#ifndef IMG_PISO_H_INCLUDED
#define IMG_PISO_H_INCLUDED


class IMG_PISO{
public:
    IMG bmp;
    VECTOR pos;
    int duration;
    int cont_duration=0;
    unsigned char alfa=255;
    float s=1;

    void pintar(){
        if(bmp==NULL)return;
        camera.alfa_pintar_siguiente=alfa;
        camera.pintar_esprite(bmp,pos,0,false,false,true,s);
        camera.alfa_pintar_siguiente=255;
        cont_duration++;
        if(cont_duration>=duration)bmp=NULL;
    }
};
vector<IMG_PISO>imgs_piso;
void add_img_piso(IMG bmp,VECTOR pos,int duration,unsigned char alfa,float s){
    IMG_PISO p;
    p.bmp=bmp;
    p.pos=pos;
    p.duration=duration;
    p.alfa=alfa;
    p.s=s;

    for(int i=0;i<(int)imgs_piso.size();i++){
        if(imgs_piso[i].bmp==NULL){
            imgs_piso[i]=p;
            return;
        }
    }
    imgs_piso.push_back(p);
}

#endif // IMG_PISO_H_INCLUDED
