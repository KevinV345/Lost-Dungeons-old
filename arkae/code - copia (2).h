w=225*4
h=100*4
allegro.init(w,h,6000)
allegro.on_close=system.exit

Player=function(x_,y_,color_,imagen,up,down,left,right){
    r={x:x_,y:y_,color:color_}
    r.pintar=function(){
        if(allegro.keyboard.pressed(up)){
            y--;
        }
        if(allegro.keyboard.pressed(down)){
            y++;
        }
        if(allegro.keyboard.pressed(right)){
            x++;
        }
        if(allegro.keyboard.pressed(left)){
            x--;
        }
        allegro.draw_img(imagen,x,y,color);
    }.bind(r)

    r.pintar()
    return r;
}

player1=Player(0,0,"55ff55",allegro.load_img("1.png"),allegro.keycodes.UP,allegro.keycodes.DOWN,allegro.keycodes.LEFT,allegro.keycodes.RIGHT);
player2=Player(0,0,"5555ff",allegro.load_img("5.png"),allegro.keycodes.W,allegro.keycodes.S,allegro.keycodes.A,allegro.keycodes.D);



while(1){
    allegro.clear_to_color(0,0,0)
    player1.pintar()
    player2.pintar()
    allegro.flip_display()
}




