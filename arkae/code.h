w=225*4
h=100*4
allegro.init(w,h,6000)
img=[]
i=1
while(i<=5){
    img.push(allegro.load_img(i+".png"))
    i++
}

allegro.on_close=function(){
    console.write(global)
    system.exit(0)
}






random_color=function(){
    letras=['0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f']
    r="";
    l=0;
    while(l<6){
        r+=letras.[math.random(0,letras.length-1)]
        l++
    }
    return r;
}
rebotador=function(x_,y_){
    imagen=img.[math.random(0,4)]

    color=random_color()
    vx=1;
    vy=1;
    if(math.random(0,1)){
        vx=-1;
    }
    if(math.random(0,1)){
        vy=-1;
    }


    r={x:x_,y:y_}
    r.pintar=function(){
        x+=(vx*4);
        y+=(vy*4);



        if((64+x)>w){
            vx=-1;
        }
        if((64+y)>h){
            vy=-1;
        }
        if(x<0){
            vx=1;
        }
        if(y<0){
            vy=1;
        }

        allegro.draw_img(imagen,x,y,color);
    }.bind(r)

    return r;
}


a=[]
i=10;
while((i--)>0){
    a.push(rebotador(math.random(0,w),math.random(0,h)));
}
x=0
y=0
vx=0
vy=0
allegro.keyboard.on_down(allegro.keycodes.A,()=>{vx=-5})
allegro.keyboard.on_down(allegro.keycodes.D,()=>{vx=5})
allegro.keyboard.on_down(allegro.keycodes.W,()=>{vy=-5})
allegro.keyboard.on_down(allegro.keycodes.S,()=>{vy=5})

allegro.keyboard.on_up(allegro.keycodes.A,()=>{vx=0})
allegro.keyboard.on_up(allegro.keycodes.D,()=>{vx=0})
allegro.keyboard.on_up(allegro.keycodes.W,()=>{vy=0})
allegro.keyboard.on_up(allegro.keycodes.S,()=>{vy=0})



while(1){
    allegro.clear_to_color(0,0,0)
    i=0
    while(i<a.length){
        a.[i++].pintar()
    }
    allegro.draw_img(img.[1],x,y,"ffffff");
    x+=vx;
    y+=vy;
    allegro.flip_display()
}




