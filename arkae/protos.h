r={}
r.string={}
r.array={}
r.function={}


r.string.print=function(str){
    console.log(str)
}
r.array.print=r.string.print;


r.array.push=function(a,b){
    array_push(a,b);
}
r.array.unshift=function(a,b){
    array_unshift(a,b);
}
r.array.shift=function(a){
    array_shift(a);
}
r.array.pop=function(a){
    array_pop(a);
}
r.array.foreach=function(arr,cb){
    i=0;
    while(i<arr.length){
        cb(arr.[i],i,arr)
        i++
    }
}


r.function.bind=function(f,o){
    return bind_function(f,o)
}

return r
