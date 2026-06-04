#ifndef TIMERS_H_INCLUDED
#define TIMERS_H_INCLUDED


int timerIdsCont=0;
class timer{
public:
    int timerId=0;
    long time=0;
    long interval=0;
    bool una_vez=false;
    timer(long t){
        interval=t;
        time=clock();
        timerId=timerIdsCont++;
    }
    bool test(){
        if(clock()-time>=interval){
            time+=interval;
            return true;
        }
        return false;
    }
};

vector<timer>timers;
int setInterval(long t){
    timers.push_back(timer(t));
    return timers[timers.size()-1].timerId;
}
int setTimeout(long t){
    timers.push_back(timer(t));
    timers[timers.size()-1].una_vez=true;
    return timers[timers.size()-1].timerId;
}
void delete_callback(int id);
void clearInterval(int id){
    for(int i=0;i<timers.size();i++){
        if(timers[i].timerId==id){
            delete_callback(id);
            timers.erase(timers.begin()+i);
            return;
        }
    }
}
void eval(string);
void call_timers(){
    vector<int>id_borrar;
    for(int i=0;i<timers.size();i++){
        if(timers[i].test()){
            eval("callTimerFunctionCallbacks('"+itostr(timers[i].timerId)+"')");
            if(timers[i].una_vez){
                id_borrar.push_back(timers[i].timerId);
            }
        }
    }
    for(int&id:id_borrar){
        clearInterval(id);
    }
}


#endif // TIMERS_H_INCLUDED
