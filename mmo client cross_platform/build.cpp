#include<iostream>
#include<sstream>
#include<string>
#include<stdlib.h>
#include<vector>
#include<fstream>
using namespace std;

inline string load_file(string path){
    ifstream t(path.c_str());
    stringstream buffer;
    buffer << t.rdbuf();
    return buffer.str();
}
inline void save_file(string path,string data){
    ofstream t(path.c_str());
    t<<data;
    t.close();
}

vector<string>get_lines(string code,char d){
    vector<string>lines;
    string buf;
    for(char&c:code){
        if(c==d){
            if(!buf.empty()){
                lines.push_back(buf);
                buf="";
            }
        }else{
            buf.push_back(c);
        }
    }
    if(!buf.empty()){
        lines.push_back(buf);
        buf="";
    }
    return lines;
}
inline int strtoi(string str){
    stringstream ss;
    ss << str;
    int r;
    ss>>r;
    return r;

}
inline string itostr(int num){
    stringstream ss;
    ss << num;
    return ss.str();
}

int main(){
    cout<<1<<endl;
    string code=load_file("app/src/main/cpp/defines.h");
    cout<<2<<endl;
    vector<string>lines=get_lines(code,'\n');
    cout<<3<<endl;
    string version=get_lines(lines[2],' ')[2];
    cout<<4<<endl;
    version.erase(version.begin());
    cout<<5<<endl;
    version.pop_back();
    cout<<6<<endl;
    version=itostr(strtoi(version)+1);
    cout<<7<<endl;
    code="//#define debug\n#define full_screen true\n#define version ";
    cout<<8<<endl;

    code+="\""+version+"\"";
    cout<<9<<endl;
    save_file("app/src/main/cpp/defines.h",code);
    cout<<10<<endl;

    system("build.bat");
    cout<<11<<endl;


    code="#define debug\n#define full_screen false\n#define version ";
    cout<<12<<endl;
    code+="\""+version+"\"";
    cout<<13<<endl;
    save_file("app/src/main/cpp/defines.h",code);
    cout<<14<<endl;

    system(((string)"\"set server version/PlayerIO Client Example/bin/Release/net5.0/PlayerIO Client Example.exe\" "+version).c_str());
    cout<<15<<endl;
    system("pause");
    cout<<16<<endl;
}













