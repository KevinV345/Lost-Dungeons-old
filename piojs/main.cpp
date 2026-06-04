#include <stdio.h>
#include "duktape.h"
#include <curl/curl.h>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <fstream>
#include <functional>
#include <time.h>
using namespace std;
#include "http.h"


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

#include "timers.h"

static duk_ret_t native_clear(duk_context *ctx) {
    system("cls");
    return 0;
}
static duk_ret_t native_exit(duk_context *ctx) {
    exit(duk_get_int(ctx,0));
    return 0;
}

static duk_ret_t native_print(duk_context *ctx) {
	duk_push_string(ctx, " ");
	duk_insert(ctx, 0);
	duk_join(ctx, duk_get_top(ctx) - 1);
	printf("%s\n", duk_safe_to_string(ctx, -1));
	return 0;
}


static duk_ret_t native_http(duk_context *ctx) {

    string metodo=duk_require_string(ctx,0);
    string url=duk_require_string(ctx,1);
    string body=duk_require_string(ctx,2);
    duk_pop_3(ctx);

    Response r;
    if(metodo=="post"){
        r=http_post(url,body);
    }else cout<<"error metodo "<<metodo<<" desconocido"<<endl;

    duk_push_object(ctx);

    duk_push_int(ctx,r.http_code);
    duk_put_prop_string(ctx,0,"code");

    duk_push_string(ctx,r.data.c_str());
    duk_put_prop_string(ctx,0,"data");


	return 1;
}



static duk_ret_t native_SetInterval(duk_context *ctx) {
    int interval=duk_require_int(ctx,1);
    duk_pop(ctx);
    duk_get_global_string(ctx,"timerFunctionCallbacks");
    duk_insert(ctx,0);
    int id=setInterval(interval);
    duk_put_prop_string(ctx,0,itostr(id).c_str());
    duk_pop(ctx);
    duk_push_int(ctx,id);
	return 1;
}
static duk_ret_t native_SetTimeout(duk_context *ctx) {
    int interval=duk_require_int(ctx,1);
    duk_pop(ctx);
    duk_get_global_string(ctx,"timerFunctionCallbacks");
    duk_insert(ctx,0);
    int id=setTimeout(interval);
    duk_put_prop_string(ctx,0,itostr(id).c_str());
    duk_pop(ctx);
    duk_push_int(ctx,id);
	return 1;
}

static duk_ret_t native_clearInterval(duk_context *ctx) {
    int id=duk_require_int(ctx,0);
    clearInterval(id);
	return 0;
}


void load_js_functions(duk_context *ctx){

    duk_push_c_function(ctx, native_http, DUK_VARARGS);
	duk_put_global_string(ctx, "nativeHttpRequest");


    duk_push_c_function(ctx, native_SetInterval, DUK_VARARGS);
	duk_put_global_string(ctx, "setInterval");

    duk_push_c_function(ctx, native_SetTimeout, DUK_VARARGS);
	duk_put_global_string(ctx, "setTimeout");

    duk_push_c_function(ctx, native_clearInterval, DUK_VARARGS);
	duk_put_global_string(ctx, "clearInterval");


    duk_idx_t console_id=duk_push_object(ctx);

	duk_push_c_function(ctx, native_print, DUK_VARARGS);
	duk_put_prop_string(ctx,console_id, "log");

    duk_push_c_function(ctx, native_clear, DUK_VARARGS);
	duk_put_prop_string(ctx,console_id, "clear");

	duk_put_global_string(ctx, "console");


	duk_idx_t system_id=duk_push_object(ctx);

	duk_push_c_function(ctx, native_exit, DUK_VARARGS);
	duk_put_prop_string(ctx,system_id, "exit");


	duk_put_global_string(ctx, "system");



}

duk_context*ctx;

void delete_callback(int id){
    duk_get_global_string(ctx,"timerFunctionCallbacks");
    duk_del_prop_string(ctx,0,itostr(id).c_str());
    duk_pop(ctx);
}

void load_script(string path){
    if (duk_peval_string(ctx,load_file(path).c_str()) != 0) {
        printf("eval failed on file %s: %s\n",path.c_str(), duk_safe_to_string(ctx, -1));
    }
    duk_pop(ctx);
}
void eval(string code){
    if (duk_peval_string(ctx,code.c_str()) != 0) {
        printf("eval failed on code %s: %s\n",code.c_str(), duk_safe_to_string(ctx, -1));
    }
    duk_pop(ctx);
}

int main(int argc, char *argv[]) {


    ctx=duk_create_heap_default();
    load_js_functions(ctx);
    load_script("scripts/timer.js");
    load_script("scripts/bluebird.min.js");
    load_script("scripts/fetch.js");
    load_script("scripts/xml.js");
    load_script("scripts/PlayerIOClient.development.js");
    load_script("scripts/main.js");
    while(true){
        call_timers();
    }

}












