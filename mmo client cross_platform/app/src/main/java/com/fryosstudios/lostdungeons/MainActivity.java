package com.fryosstudios.lostdungeons;
import android.app.Activity;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ActivityInfo;
import android.content.res.Configuration;
import android.net.Uri;
import android.os.Bundle;
import android.os.Handler;
import android.util.Log;
import android.view.View;
import android.view.ViewGroup;
import android.view.MotionEvent;
import android.view.inputmethod.InputMethodManager;

import androidx.annotation.NonNull;

import com.google.android.gms.ads.AdRequest;
import com.google.android.gms.ads.LoadAdError;
import com.google.android.gms.ads.rewarded.RewardedAdLoadCallback;
import com.playerio.Callback;
import com.playerio.Client;
import com.playerio.Connection;
import com.playerio.DatabaseObject;
import com.playerio.Message;
import com.playerio.MessageListener;
import com.playerio.PlayerIO;
import com.playerio.PlayerIOError;
import com.playerio.ServerEndpoint;
import com.playerio.RoomInfo;
import org.liballeg.android.AllegroActivity;

import java.io.BufferedReader;
import java.io.FileWriter;
import java.io.InputStreamReader;
import java.net.HttpURLConnection;
import java.net.URL;
import java.util.HashMap;
import java.util.Queue;
import java.util.concurrent.LinkedBlockingQueue;


import com.google.android.gms.ads.MobileAds;
import com.google.android.gms.ads.rewarded.RewardedAd;

public class MainActivity extends AllegroActivity {


    static {
        System.loadLibrary("allegro");
        System.loadLibrary("allegro_font");
        System.loadLibrary("allegro_ttf");
        System.loadLibrary("allegro_audio");
        System.loadLibrary("allegro_acodec");
        System.loadLibrary("allegro_primitives");
        System.loadLibrary("allegro_color");
        System.loadLibrary("allegro_image");
    }


    public void open_link(String url){
        Intent view = new Intent(Intent.ACTION_VIEW, Uri.parse(url));
        startActivity(view);
    }


    public String error="";


    public String get_error(){
        return error;
    }


    private RewardedAd rewardedAd;
    public boolean anuncios_cargados=false;

    public boolean ver_anuncio=false;
    public boolean vio_anuncio=false;
    public boolean viendo_anuncio=false;
    public void anuncio() {
        ver_anuncio = true;
    }
    public void comprobar_anuncio(){
        if(!anuncios_cargados||!ver_anuncio)return;
        ver_anuncio=false;
        AdRequest adRequest = new AdRequest.Builder().build();
        RewardedAd.load(this, "ca-app-pub-3940256099942544/5224354917",
                adRequest, new RewardedAdLoadCallback() {
                    @Override
                    public void onAdFailedToLoad(@NonNull LoadAdError loadAdError) {
                        // Handle the error.
                        Log.d("TAG", loadAdError.toString());
                        rewardedAd = null;
                    }

                    @Override
                    public void onAdLoaded(@NonNull RewardedAd ad) {
                        rewardedAd = ad;
                        /*mostrar ek anuncio*/

                        Activity activityContext = MainActivity.this;
                        viendo_anuncio=true;
                        rewardedAd.show(activityContext, rewardItem -> {
                            // Handle the reward.
                            vio_anuncio=true;
                        });
                    }
                });
    }

    public boolean usuario_vio_anuncio(){
        if(viendo_anuncio)return false;
        boolean r=vio_anuncio;
        vio_anuncio=false;
        return r;
    }



















    public void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        hideSystemUI();
        final Handler h = new Handler();
        h.postDelayed(new Runnable() {
            @Override
            public void run() {
                // do stuff then
                // can call h again after work!
                comprobar_anuncio();
                h.postDelayed(this, 1000);
            }
        }, 1000); // 1 second delay (takes millis)


        getWindow().getDecorView()
                   .setOnSystemUiVisibilityChangeListener(visibility -> {
                       if ((visibility & View.SYSTEM_UI_FLAG_FULLSCREEN) == 0) {
                           hideSystemUI();
                       }
                   });
        //removeTouchListeners(getWindow().getDecorView());
    }
    private void removeTouchListeners(View view) {
        // Elimina el listener de la vista actual
        view.setOnTouchListener(null);

        // Si la vista actual es un contenedor, recorre sus vistas secundarias
        if (view instanceof ViewGroup) {
            ViewGroup viewGroup = (ViewGroup) view;
            for (int i = 0; i < viewGroup.getChildCount(); i++) {
                View child = viewGroup.getChildAt(i);
                removeTouchListeners(child); // Llama recursivamente a la funci�n para eliminar listeners
            }
        }
    }
/*
    // Ignorar eventos t�ctiles en la actividad (opcional)
    @Override
    public boolean dispatchTouchEvent(MotionEvent ev) {
        Log.i("jijijijija",ev.toString());
        return true; // Devuelve true para ignorar todos los eventos t�ctiles en la actividad
    }*/


    public void cargar_anuncios(){
        MobileAds.initialize(this, initializationStatus -> anuncios_cargados=true);
    }

    public void esconder_teclado(){
        InputMethodManager imm = ( InputMethodManager )getSystemService( Context.INPUT_METHOD_SERVICE );
        imm.hideSoftInputFromWindow( this.getWindow().getCurrentFocus().getWindowToken(), 0 );
    }



    public void ver_teclado(){
        InputMethodManager imm = (InputMethodManager)getSystemService( Context.INPUT_METHOD_SERVICE );
        imm.showSoftInput(this.getWindow().getCurrentFocus() , InputMethodManager.SHOW_FORCED );
    }
    private void hideSystemUI() {
        View decorView = getWindow().getDecorView();
        decorView.setSystemUiVisibility(
              View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
            | View.SYSTEM_UI_FLAG_FULLSCREEN
            | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION

            | View.SYSTEM_UI_FLAG_LAYOUT_STABLE
            | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
            | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN

            );
    }












    @Override
    public void onResume() {
        super.onResume();
        viendo_anuncio=false;
    }
    @Override
    public void onPause() {
        super.onPause();
    }







    public MainActivity() {
        super("libnative-lib.so");
    }





    Client client;
    Connection connection;
    boolean exito;
    boolean terminado=false;
    String game_id;
    Message message_a_enviar;
    Queue<Message>mensajes= new LinkedBlockingQueue<>();

    public int messege_queue_size(){
        return mensajes.size();
    }

    public boolean registrar(String name,String contra){
        terminado=false;
        HashMap<String, String> authenticationArguments = new HashMap<>();
        authenticationArguments.put("register", "true");
        authenticationArguments.put("username", name);
        authenticationArguments.put("password", contra);
        PlayerIO.authenticate(
                this,                                  //Your main Activity
                game_id,           //Your game id
                "public",                              //Your connection id
                authenticationArguments,               //Authentication arguments
                null,                                  //PlayerInsight segments
                new Callback<Client>() {
                    public void onSuccess(Client cliente) {
                        exito=true;
                        client=cliente;
                        terminado=true;
                    }
                    public void onError(PlayerIOError e) {
                        error=e.errorCode.toString().toString();
                        exito=false;
                        terminado=true;
                    }
                }
        );
        while (!terminado){
            try {
                Thread.sleep(1);
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }
        return exito;
    }
    public void set_development_server(){
        client.multiplayer.setDevelopmentServer(new ServerEndpoint("192.168.1.50",8184));
    }
    public boolean iniciar(String name,String contra){
        terminado=false;
        HashMap<String, String> authenticationArguments = new HashMap<>();
        authenticationArguments.put("username",name);
        authenticationArguments.put("password", contra);
        PlayerIO.authenticate(
                this,                                  //Your main Activity
                game_id,           //Your game id
                "public",                              //Your connection id
                authenticationArguments,               //Authentication arguments
                null,                                  //PlayerInsight segments
                new Callback<Client>() {
                    public void onSuccess(Client cliente) {
                        exito=true;
                        client=cliente;
                        terminado=true;
                    }
                    public void onError(PlayerIOError e) {
                        error=e.errorCode.toString();
                        exito=false;
                        terminado=true;
                    }
                }
        );
        while (!terminado){
            try {
                Thread.sleep(1);
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }


        return exito;
    }

    public static String getHTML(String urlToRead) throws Exception {
        StringBuilder result = new StringBuilder();
        URL url = new URL(urlToRead);
        HttpURLConnection conn = (HttpURLConnection) url.openConnection();
        conn.setRequestMethod("GET");
        try (BufferedReader reader = new BufferedReader(
                new InputStreamReader(conn.getInputStream()))) {
            for (String line; (line = reader.readLine()) != null; ) {
                result.append(line);
            }
        }
        return result.toString();
    }

    String str_room = "";
    public String load_rooms(){
        str_room = "";
        terminado=false;
        client.multiplayer.listRooms("game", null, 0, 0,new Callback<RoomInfo[]>() {
            public void onSuccess(RoomInfo[] info_rooms) {
                for(RoomInfo info:info_rooms) {
                    str_room += info.getId()+":"+info.getOnlineUsers()+" ";
                }
                terminado=true;
            }
            public void onError(PlayerIOError e) {
                error=e.errorCode.toString();
                terminado=true;
            }
        });

        while (!terminado){
            try {
                Thread.sleep(1);
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }
        return str_room.trim();
    }



    public void desconectar(){
        connection.disconnect();
    }
    public void set_game_id(String id){
        game_id=id;
    }
    String app_data;
    public void set_app_data(String s){
        app_data=s;
    }
    boolean is_conected(){
        return connection.isConnected();
    }
    public boolean conectar(String tipo_room,String mapa,String roomid){
        terminado=false;
        HashMap<String,String>roomdata= new HashMap<>();
        roomdata.put("mapa",mapa);
        client.multiplayer.createJoinRoom(
                roomid,
                tipo_room,
                true,
                roomdata,
                null,
                new Callback<Connection>() {
                    public void onSuccess(Connection c) {
                        connection=c;
                        connection.addMessageListener("*", new MessageListener() {
                            @Override
                            public void onMessage(Message message) {
                                if(message.getType().equals("mapa_url")){
                                    try {
                                        FileWriter file = new FileWriter(app_data+"dat.dat");
                                        file.write(getHTML(message.getString(0)));
                                        file.close();
                                    } catch (Exception e){
                                        e.printStackTrace();
                                    }
                                }
                                mensajes.add(message);
                            }
                        });
                        exito=true;
                        terminado=true;
                    }
                    public void onError(PlayerIOError e) {
                        error=e.errorCode.toString();
                        exito=true;
                        terminado=true;
                    }
                }
        );
        while (!terminado){
            try {
                Thread.sleep(1);
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }


        return exito;
    }
    public boolean hay_mensaje(){
        return mensajes.size()>0;
    }
    public void borrar_mensaje(){
        mensajes.poll();
    }
    public String mensaje_get_tipo(){
        return mensajes.peek().getType();
    }
    public String mensaje_get_string(int index){
        return mensajes.peek().getString(index);
    }
    public float mensaje_get_float(int index){
        return mensajes.peek().getFloat(index);
    }
    public int mensaje_get_int(int index){
        return mensajes.peek().getInt(index);
    }
    public boolean mensaje_get_bool(int index){
        return mensajes.peek().getBoolean(index);
    }
    public void mensaje_enviar(){
        connection.send(message_a_enviar);
    }
    public void mensaje_create(String tipo){
        message_a_enviar=Message.create(tipo);
    }
    public void mensaje_add_string(String value){
        message_a_enviar.add(value);
    }
    public void mensaje_add_int(int value){
        message_a_enviar.add(value);
    }
    public void mensaje_add_float(float value){
        message_a_enviar.add(value);
    }
    public void mensaje_add_bool(boolean value){
        message_a_enviar.add(value);
    }
    String r_value="";
    public String get_value(String index){
        terminado=false;
        r_value="";
        client.bigDB.loadMyPlayerObject(new Callback<DatabaseObject>() {

            @Override
            public void onSuccess(DatabaseObject entries) {
                try {
                    r_value=entries.getString(index,"");
                } catch (PlayerIOError e) {
                    error=e.errorCode.toString();
                    e.printStackTrace();
                }
                terminado=true;
            }

            @Override
            public void onError(PlayerIOError e) {
                error=e.errorCode.toString();
                terminado=true;
            }
        });
        while (!terminado){
            try {
                Thread.sleep(1);
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }
        return r_value;
    }
    public void set_value(String key__,String value__){
        terminado=false;
        client.bigDB.loadMyPlayerObject(new Callback<DatabaseObject>() {

            @Override
            public void onSuccess(DatabaseObject entries) {
                try {
                    entries.set(key__,value__);
                    entries.save();
                } catch (PlayerIOError e) {
                    error=e.errorCode.toString();
                    e.printStackTrace();
                }
                terminado=true;
            }

            @Override
            public void onError(PlayerIOError e) {
                error=e.errorCode.toString();
                terminado=true;
            }
        });
        while (!terminado){
            try {
                Thread.sleep(1);
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }
    }

}
