var timerFunctionCallbacks={}
function callTimerFunctionCallbacks(id){
    timerFunctionCallbacks[id]()
}

