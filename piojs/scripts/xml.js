
function XMLHttpRequest(){
    this.withCredentials=false
    this.open=function(a,b){
        this.method=a;
        this.url=b
    }
    this.send=function(a){
        var r=nativeHttpRequest(this.method,this.url,a)
        this.responseText=r.data
        if(this.onload){
            this.onload()
            return;
        }
        var t=this
        var id=setInterval(function(){
            if(t.onload){
                t.onload()
                clearInterval(id);
            }
        },100)
    }
}






