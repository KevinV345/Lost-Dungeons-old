#include <iostream>
#include <cstdlib>
#include <string>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
using namespace std;

bool hacer_tranapsrente=false;
void pro(string path,string ext){
    if(ext!="png"&&ext!="bmp"&&ext!="jpg"){
        cout<<"no se conoce la extencion "<<ext<<endl;
        return;
    }
    ALLEGRO_BITMAP*bmp=al_load_bitmap(path.c_str());
    if(hacer_tranapsrente){
        al_convert_mask_to_alpha(bmp,al_map_rgb(255,0,255));
    }
    al_save_bitmap(path.c_str(),bmp);
    al_destroy_bitmap(bmp);
}

int main(int argc, char**argv){
    if(argc>1){

        cout<<"quieres hacer transparente la(s) imagen(es)?: ";
        string res;
        cin>>res;
        if(res=="si"||res=="yes"||res=="y"||res=="s"){
            hacer_tranapsrente=true;
        }

        al_init();
        al_init_image_addon();
        string path=argv[1];
        string name,ext;
        bool punto=false;
        for(int i=path.size()-1;i>=0;i--){
            if(path[i]=='.'){
                punto=true;
                continue;
            }
            if(!punto){
                ext.insert(ext.begin(),path[i]);
            }else{
                name.insert(name.begin(),path[i]);
            }
        }
        if(name.empty()){
            /*carpeta*/

            ALLEGRO_FS_ENTRY*d=al_create_fs_entry(path.c_str());
            al_for_each_fs_entry(d,[](ALLEGRO_FS_ENTRY *dir, void *extra)->int{
                string path=al_get_fs_entry_name(dir);
                string name,ext;
                bool punto=false;
                for(int i=path.size()-1;i>=0;i--){
                    if(path[i]=='.'){
                        punto=true;
                        continue;
                    }
                    if(!punto){
                        ext.insert(ext.begin(),path[i]);
                    }else{
                        name.insert(name.begin(),path[i]);
                    }
                }
                pro(path,ext);
                return ALLEGRO_FOR_EACH_FS_ENTRY_OK;
            },(void*) al_get_fs_entry_name(d));
            al_destroy_fs_entry(d);



        }else{
            /*archivo*/
            pro(path,ext);

        }


    }else{
        cout<<"no hay imagenes"<<endl;
    }
    system("pause");
    return 0;
}
