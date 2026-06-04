#include<iostream>
#include<string>
#include<string.h>
#include<cstdlib>
using namespace std;
int main(){
    system("git add .");
    char cambio[1024];
    memset(cambio,0,1024);
    cout<<"cambio:";
    cin.getline(cambio,1024,'\n');
    system(((string)"git commit -m \""+(string)cambio+"\"").c_str() );
    system("git push");
    system("pause");
    return 0;
}
