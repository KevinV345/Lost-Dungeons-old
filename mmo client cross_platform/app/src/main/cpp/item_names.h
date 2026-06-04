#ifndef ITEM_NAMES_H_INCLUDED
#define ITEM_NAMES_H_INCLUDED

//string idioma="";
bool configurar_idioma=true;


string read_file(string path){
    ALLEGRO_FILE*file=al_fopen(path.c_str(), "r");
    char buf[al_fsize(file)+1];
    memset(buf,0,al_fsize(file)+1);
    al_fread(file, buf, al_fsize(file));
    al_fclose(file);
    return buf;
}

vector<string>idiomas;
map<string,string>lang_data;

string get_str(string key){
    string r=lang_data[key];
    if(r.empty()){
        cout<<key<<" esta vacia"<<endl;
        return key;
    }
    return r;
}


void cargar_idiomas(){
    idiomas.clear();
    string data=read_file("res/strings.csv").c_str();
    vector<string>lines;
    string buf;
    bool back_slash=false;
    for(char&c:data){
        if(c=='\n'||c==';'){
            if(!trim(buf).empty()){
                lines.push_back(trim(buf));
            }
            buf.clear();
        }else{
            if(c=='\\')
                back_slash=true;
            else{
                if(back_slash){
                    if(c=='n'){
                        buf.push_back('\n');
                    }
                    if(c=='0')buf.push_back(1);//�
                    if(c=='1')buf.push_back(2);//�
                    if(c=='2')buf.push_back(3);//�
                    if(c=='3')buf.push_back(4);//�
                    if(c=='4')buf.push_back(5);//�
                    if(c=='5')buf.push_back(6);//�
                    if(c=='6')buf.push_back(7);//�
                    if(c=='7')buf.push_back(14);//�
                    if(c=='8')buf.push_back(15);//�
                    if(c=='9')buf.push_back(16);//�
                    if(c=='o')buf.push_back(96);//�
                }
                else
                    buf.push_back(c);
                back_slash=false;
            }
        }
    }
    if(!trim(buf).empty()){
        lines.push_back(trim(buf));
    }
    buf.clear();

    for(string&s:lines)
        arreglar_str(s);




    idiomas.push_back(lines[1]);
    idiomas.push_back(lines[2]);
    idiomas.push_back(lines[3]);



    for(int i=4;i<(int)lines.size();i+=idiomas.size()+1){

        if(i+index_idioma+1>=(int)lines.size()){
            break;
        }

        lang_data[lines[i]]=lines[i+index_idioma+1];
    }

}
inline string get_item_name(int id){
    return get_str((string)"item_"+itostr(id));
}
inline string get_item_decription(int id){
    return get_str((string)"item_d_"+itostr(id));
}

#endif // ITEM_NAMES_H_INCLUDED










