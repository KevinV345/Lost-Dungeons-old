//#define debug
#define ALLEGRO_API
#include "arkae/arkae.h"


int main(int argc,char**argv){
    try{
        cargar_scope();
        if(argc==1){


            string comando;
            shared_ptr<Scope> s=shared_ptr<Scope>(new Scope());
            s->parent=global;
            while(true){
                string buffer;
                cout<<green<<"->"<<white;
                cin>>buffer;
                comando+=buffer;
                char en_string=0;
                int en_array=0;
                int en_objeto=0;
                int en_parentesis=0;
                for(char&c:comando){
                    if(c=='"'||c=='\''){
                        if(en_string==0)en_string=c;
                        else if(en_string==c)en_string=0;
                    }
                    if(!en_string){
                        if(c=='['){en_array++;}
                        if(c==']'){en_array--;}
                        if(c=='{'){en_objeto++;}
                        if(c=='}'){en_objeto--;}
                        if(c=='('){en_parentesis++;}
                        if(c==')'){en_parentesis--;}
                    }
                }
                if(en_string){
                    comando.clear();
                    cout<<red<<"error"<<white<<endl;
                }else{
                    if(!en_parentesis&&!en_array&&!en_objeto){
                        try{
                            Expresion e=compilar_expresion(comando);
                            var r;
                            e.execute(s,r);
                            cout<<green<<r<<white<<endl;
                        }catch(string str){
                            cout<<red<<str<<white<<flush<<endl;
                        }
                        comando.clear();
                    }
                }
            }





        }else{
            Function Main=cargar_compilar(argv[1]);
            var r;
            Main.execute({},r);
        }

    }catch(string str){
        cout<<red<<str<<white<<flush<<endl;
    }

}















