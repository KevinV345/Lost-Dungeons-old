#ifndef C_FUNCTIONS_H_INCLUDED
#define C_FUNCTIONS_H_INCLUDED

var c_fun_to_fun(function<var(var)>f){
    shared_ptr<Function>fun(new Function());
    fun->c_fun=f;
    return fun;
}
#endif // C_FUNCTIONS_H_INCLUDED
