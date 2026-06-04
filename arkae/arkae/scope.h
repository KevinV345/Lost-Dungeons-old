#ifndef SCOPE_H_INCLUDED
#define SCOPE_H_INCLUDED

class Scope{
public:
    var storage;
    Scope(){
        storage.set_as_object();
    }
    Scope(var obj){
        storage=obj;
    }
    shared_ptr<Scope>parent=nullptr;
    bool var_exist(string name){
        if(storage.object_have_member(name))
            return true;
        if(parent==nullptr)return false;
        return parent->var_exist(name);
    }


    var&get(string name){
        if(var_exist(name)){
            if(storage.object_have_member(name))return storage[name];
            if(parent!=nullptr)return parent->get(name);
        }
        return storage[name];
    }

};


#endif // SCOPE_H_INCLUDED
