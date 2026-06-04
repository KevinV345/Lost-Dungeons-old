using PlayerIO.GameLibrary;
using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Collections.Specialized;
using System.Drawing;
using System.Linq;
using System.Text.RegularExpressions;
using System.Runtime.InteropServices;
using System.Runtime.Remoting.Messaging;
using System.Security.Permissions;



[RoomType("game")]
public class GameCode : Game<Player> {

    int[] skines_que_vuelan={
        13,27,31,32,105
    };
    public bool skin_vuela(int s){
        foreach(int sk in skines_que_vuelan){
            if(s==sk)return true;
        }
        return false;
    }
    public List<VECTOR> colisiones = new List<VECTOR>();
    Player boss = null;
    List<string> admins = new List<string>();
    public MAPA mapa;
    public Player[] mobs = new Player[1000];
    public List<ITEM_PISO> items_piso = new List<ITEM_PISO>();
    public bool pvp = false;
    public bool invertir_day = false;
    public bool day = true;
    Dictionary<int, Dictionary<int, Lienzo>> lienzos = new Dictionary<int, Dictionary<int, Lienzo>>();

    public List<ZONA_EFECTO> zonas = new List<ZONA_EFECTO>();
    Player search_player(string nombre) {
        foreach(Player p in Players) {
            if(p.nombre == nombre)
                return p;
        }
        return null;
    }
    Player search_mob(string nombre) {
        foreach(Player p in mobs) {
            if(p != null && p.nombre == nombre)
                return p;
        }

        return null;
    }
        
    public PlayerIO.GameLibrary.Timer Schedulecallback(Action a, int t) {
        try {
            return ScheduleCallback(a, t);
        } catch(Exception e) {
            Console.WriteLine(e);
        }
        return null;
    }


    void delegado_timer_mobs(Player m) {
        if(m.Objetivo == null) {
            if(m.timer_ataque != null) {
                m.timer_ataque.Stop();
                m.timer_ataque = null;
            }
        }
        if(m.vida <= 0) return;
        if(!m.get_vivo()) return;
        /**//*mina*//**/
        if(m.skin == 15) {
            if(m.dueño == null) return;
            List<Player> players_cerca = new List<Player>();
            if(pvp) {
                foreach(Player p in Players) {
                    if(p == m.dueño) continue;
                    if(m.dueño.is_team(p)) continue;
                    if(new VECTOR(m.pos.x - p.pos.x, m.pos.y - p.pos.y).get_magnitude() < 64) {
                        players_cerca.Add(p);
                    }
                }
            }
            foreach(Player p in mobs) {
                if(p == null || !p.get_vivo()) continue;
                if(p.dueño != null) continue;
                if(new VECTOR(m.pos.x - p.pos.x, m.pos.y - p.pos.y).get_magnitude() < 64) {
                    players_cerca.Add(p);
                }
            }

            if(players_cerca.Count != 0) {
                foreach(Player p in players_cerca) {
                    p.hit(m, m.dueño, false, 10, false, this);
                }
                m.vida = 0;

            }
            return;
        }
        /**//*mina*//**/




        if(m.getMobType()==MobType.Agresivo&&m.Objetivo == null) {
            if(m.dueño == null) {
                Player mas_cercano = null;
                foreach(Player p in Players) {
                    if(p.vida <= 0) continue;
                    float d = new VECTOR(p.pos.x - m.pos.x, p.pos.y - m.pos.y).get_magnitude();
                    if(d < m.rango_vision) {
                        if(mapa.ray_cast(m.pos, p.pos, true)) {
                            if(mas_cercano==null|| d<new VECTOR(mas_cercano.pos.x - m.pos.x, mas_cercano.pos.y - m.pos.y).get_magnitude())
                                mas_cercano = p;
                        }
                    }
                }
                m.Objetivo = mas_cercano;

            } 
        }
































        if(m.dueño!=null&&(!m.validado||m.Objetivo==null)){
            if(!m.validado&&m.Objetivo!=null){
                m.validado=true;
                Schedulecallback(()=>m.validado=false,1000);
            }
            Player mas_cercano = null;
            foreach(Player p in mobs) {
                if(p == null || p == m) continue;
                if(p.vida <= 0) continue;
                if(!p.get_vivo()) continue;
                if(p.dueño != null) continue;
                float d = new VECTOR(p.pos.x - m.pos.x, p.pos.y - m.pos.y).get_magnitude();
                if(d < m.rango_vision) {
                    if(mapa.ray_cast(m.pos, p.pos, true)) {
                        if(mas_cercano == null || d < new VECTOR(mas_cercano.pos.x - m.pos.x, mas_cercano.pos.y - m.pos.y).get_magnitude())
                            mas_cercano = p;
                    }
                }
            }
            if(pvp) {
                foreach(Player p in Players) {
                    if(p == m.dueño) continue;
                    if(m.dueño.is_team(p)) continue;
                    if(p.vida <= 0) continue;
                    float d = new VECTOR(p.pos.x - m.pos.x, p.pos.y - m.pos.y).get_magnitude();
                    if(d < m.rango_vision) {
                        if(mapa.ray_cast(m.pos, p.pos, true)) {
                            if(mas_cercano == null || d < new VECTOR(mas_cercano.pos.x - m.pos.x, mas_cercano.pos.y - m.pos.y).get_magnitude())
                                mas_cercano = p;
                        }
                    }
                }
            }

            foreach(Player p in mobs) {
                if(p == null || p == m) continue;
                if(p.vida <= 0) continue;
                if(!p.get_vivo()) continue;
                if(p.dueño != null) continue;
                float d = new VECTOR(p.pos.x - m.dueño.pos.x, p.pos.y - m.dueño.pos.y).get_magnitude();
                if(d < m.rango_vision) {
                    if(mapa.ray_cast(m.dueño.pos, p.pos, true)) {
                        if(mas_cercano == null || d < new VECTOR(mas_cercano.pos.x - m.dueño.pos.x, mas_cercano.pos.y - m.dueño.pos.y).get_magnitude())
                            mas_cercano = p;
                    }
                }
            }
            if(pvp) {
                foreach(Player p in Players) {
                    if(p == m.dueño) continue;
                    if(m.dueño.is_team(p)) continue;
                    if(p.vida <= 0) continue;
                    float d = new VECTOR(p.pos.x - m.dueño.pos.x, p.pos.y - m.dueño.pos.y).get_magnitude();
                    if(d < m.rango_vision) {
                        if(mapa.ray_cast(m.dueño.pos, p.pos, true)) {
                            if(mas_cercano == null || d < new VECTOR(mas_cercano.pos.x - m.dueño.pos.x, mas_cercano.pos.y - m.dueño.pos.y).get_magnitude())
                                mas_cercano = p;
                        }
                    }
                }
            }

            if(mas_cercano!=null&&mas_cercano.is_mob){
                if(mas_cercano.getMobType()!=MobType.Agresivo&&mas_cercano.Objetivo!=m.dueño){
                    mas_cercano=null;
                }
            }

            m.Objetivo = mas_cercano;
        }














        if(m.Objetivo != null) {
            if(m.Objetivo.vida <= 0) m.Objetivo = null;
        }
        if(m.Objetivo != null) {
            if(new VECTOR(m.Objetivo.pos.x - m.pos.x, m.Objetivo.pos.y - m.pos.y).get_magnitude() > 900) {
                m.Objetivo = null;
            }

        }
        if(m.dueño != null) {
            if(m.skin != 14/*torreta*/ && new VECTOR(m.dueño.pos.x - m.pos.x, m.dueño.pos.y - m.pos.y).get_magnitude() > 600) {
                m.pos = new VECTOR(m.dueño.pos);
            }
        }

        /**/





        Player defensor_cercano=null;
        if(m.getMobType()==MobType.Pasivo&&m.Atacador==null){
            foreach(Player d in mobs){
                if(d==null || d==m || d.dueño!=null || d.vida<=0)continue;
                if(d.skin==get_defensor(m.skin)){
                    if(defensor_cercano==null || new VECTOR(m.pos.x-d.pos.x,m.pos.y-d.pos.y).get_magnitude()<new VECTOR(m.pos.x-defensor_cercano.pos.x,m.pos.y-defensor_cercano.pos.y).get_magnitude()){
                        defensor_cercano=d;
                    }
                }
            }
        }

        if(defensor_cercano!=null||(m.dueño != null && m.Objetivo == null && m.skin != 14/*torreta*/) ){
            if(defensor_cercano!=null)
                m.Objetivo = defensor_cercano;
            else 
                m.Objetivo = m.dueño;
            m.rango_ataque = 64;
            m.rango_escape = 56;
            
        }

        

        m.procesa_mob(this);


        if(m.Objetivo == m.dueño||m.Objetivo==defensor_cercano) { m.Objetivo = null; }
        if(m.dueño != null && !m.mele) {
            m.rango_ataque = 256;
            m.rango_escape = 192;
        }
        /**/
    }

    uint cont_mobs = 0;
    public void add_mob(VECTOR pos, bool mele, int skin, int level, string name, int danio, int defensa, Player dueño,int velata,int vida,int vel,Player obj=null) {
        Player m = new Player();
        if(skin == 14 || skin == 31 || (skin == 13 && dueño != null)) {
            m.rango_vision = 600;
            m.rango_ataque_distance = 600;
        }
        m.Objetivo=obj;
        m.mob_defense = defensa;
        m.mob_danio = danio;
        m.mele = mele;
        m.is_mob = true;
        m.skin = skin;
        m.vel_ataque = velata;
        m.vida_max_mob = vida;
        m.mob_vel = vel;
        m.set_level(level);
        if(mele) {
            m.rango_ataque = 64;
            m.rango_escape = 56;
        }
        m.pos = pos;

        m.nombre = (dueño != null ? "_" : "") + "_" + name + "_" + cont_mobs++;
        m.vida = m.get_vida_max();



        m.timeref = AddTimer(()=>delegado_timer_mobs(m), 25);

        if(dueño != null) {
            if(dueño.subditos.Count >= dueño.max_subditos) {
                dueño.subditos[0].vida = 0;
                dueño.subditos.Remove(dueño.subditos[0]);
            }
            dueño.subditos.Add(m);
            m.dueño = dueño;
        }

        if(Player.is_boss(m.skin)) {
            if(boss == null) {
                boss = m;
                foreach(Player player in Players) {
                    if(is_admin(player)) {
                        player.Send("message", "server", "admins", "el boss: " + m.nombre + " ha spawneado");
                    }
                }
            }
        }
        for(int i = 0; i < mobs.Length; i++) {
            lock(mobs) {
                if(mobs[i] == null) {
                    mobs[i] = m;
                    return;
                } else {
                    if(!mobs[i].get_vivo()) {
                        if(mobs[i].timeref != null)
                            mobs[i].timeref.Stop();

                        if(mobs[i].timer_ataque!=null)
                            mobs[i].timer_ataque.Stop();

                        mobs[i] = m;
                        return;
                    }
                }
            }
        }
        PlayerIO.ErrorLog.WriteError("no se encontro espacio para el mob");
    }

    Random random_ = new Random();
    public int random(int a, int b) {
        lock(random_) {
            return random_.Next(a, b);
        }
    }

    public int get_defensor(int sk){
        switch(sk){
            case 113:return 115;
        }
        return -1;
    }
    int todas_las_tiles = -999;
    bool permitir_spawn_boss = true;
    void spawnear_mobs_random(INFO_MOB_SPAWN info) {
        if(mapa.data.Length == 0) return;
        int cont_nuevos_mobs = 0;
        bool vuela=false;
        foreach(int sk in info.skin_mob){
            if(skin_vuela(sk)){
                vuela=true;
                break;
            }
        }
        if(Player.is_boss(info.skin_mob[0])) {
            if(!permitir_spawn_boss) return;
            permitir_spawn_boss = false;
            VECTOR pos = new VECTOR(0, 0);
            while(true) {
                pos = new VECTOR(random(info.x_min, info.x_max + 1), random(info.y_min, info.y_max + 1));
                if(mapa.solid((int)pos.x, (int)pos.y, vuela)) continue;

                bool es_la_tile = false;
                foreach(int t in info.tiles_en_que_spawnea) {
                    if(mapa.tiles[(int)pos.x][(int)pos.y] == t || t == todas_las_tiles) {
                        es_la_tile = true;
                        break;
                    }
                }
                if(!es_la_tile) continue;
                break;
            }




                
            double[] pesosAcumulados = info.prob_mob.Aggregate((IEnumerable<double>)new List<double>(),
                        (x, i) => x.Concat(new[] { x.LastOrDefault() + i })).ToArray();
            double rando = 0;
            lock(random_) 
                rando = random_.NextDouble() * info.prob_mob.Sum();
            int posicionArray = pesosAcumulados.ToList().IndexOf(pesosAcumulados.Where(x => x > rando).FirstOrDefault());
                    
                
            int skin = info.skin_mob[posicionArray];


            add_mob(new VECTOR(pos.x * 64, pos.y * 64), random(1, 101) <= datos_enemigos[skin].mele, skin, datos_enemigos[skin].level, datos_enemigos[skin].nombre, datos_enemigos[skin].danio, datos_enemigos[skin].defensa, null, datos_enemigos[skin].velata, datos_enemigos[skin].vida, datos_enemigos[skin].vel);

        } else {
            for(int x = info.x_min; x < info.x_max; x += 2) {
                for(int y = info.y_min; y < info.y_max; y += 2) {
                    if(random(0, 5) != 0
                        || mapa.solid(x, y, vuela)
                        || x <= 0 || y <= 0 || x >= mapa.tx - 1 || y >= mapa.ty - 1
                        || mapa.solid(x + 1, y, vuela)
                        || mapa.solid(x, y + 1, vuela)
                        || mapa.solid(x - 1, y, vuela)
                        || mapa.solid(x, y - 1, vuela)
                        || mapa.solid(x + 1, y + 1, vuela)
                        || mapa.solid(x - 1, y - 1, vuela)
                        || mapa.solid(x - 1, y + 1, vuela)
                        || mapa.solid(x + 1, y - 1, vuela)
                        ) continue;



                    

                    bool es_la_tile = false;
                    foreach(int t in info.tiles_en_que_spawnea) {
                        if(mapa.tiles[x][y] == t || t == todas_las_tiles) {
                            es_la_tile = true;
                            break;
                        }
                    }
                    if(es_la_tile) {
                        bool permitir = true;
                        foreach(Player m in mobs) {
                            if(m != null && m.get_vivo() && m.dueño == null) {
                                if(new VECTOR(m.pos.x - (x * 64), m.pos.y - (y * 64)).get_magnitude() < info.distancia_a_la_que_spawnea) {
                                    permitir = false;
                                }
                            }
                        }
                    


                        bool players_cerca = false;
                        foreach(Player player in Players) {
                            if(new VECTOR(player.pos.x - (x * 64), player.pos.y - (y * 64)).get_magnitude() <= 2048) {
                                players_cerca = true;
                                break;
                            }
                        }
                        if(!permitir||!players_cerca)continue;

                        double[] pesosAcumulados = info.prob_mob.Aggregate((IEnumerable<double>)new List<double>(),
                            (xx, i) => xx.Concat(new[] { xx.LastOrDefault() + i })).ToArray();
                        double rando = 0;
                        lock(random_)
                            rando = random_.NextDouble() * info.prob_mob.Sum();
                        int posicionArray = pesosAcumulados.ToList().IndexOf(pesosAcumulados.Where(xx => xx > rando).FirstOrDefault());


                        int skin = info.skin_mob[posicionArray];

                        if(Player.getMobType(skin)==MobType.Agresivo){
                            foreach(NPC n in mapa.npcs){
                                if(new VECTOR(n.pos.x - (x * 64), n.pos.y - (y * 64)).get_magnitude()<1024){
                                    if(mapa.ray_cast(new VECTOR(x * 64,y * 64),n.pos,false)){
                                        permitir=false;
                                        break;
                                    }
                                }
                            }
                        }
                        if(permitir && players_cerca) {
                            

                            cont_nuevos_mobs++;

                            int cantidad=1;
                            if(Player.getMobType(skin)==MobType.Pasivo){
                                cantidad=random(1,3);
                            }
                            for(int i=0;i<cantidad;i++) {
                                VECTOR p=new VECTOR(x * 64, y * 64);
                            
                                p.x+=((float)random(-100,101)/200.0f);
                                p.y+=((float)random(-100,101)/200.0f);
                                
                                add_mob(p, random(1, 101) <= datos_enemigos[skin].mele, skin, datos_enemigos[skin].level, datos_enemigos[skin].nombre, datos_enemigos[skin].danio, datos_enemigos[skin].defensa, null,datos_enemigos[skin].velata, datos_enemigos[skin].vida, datos_enemigos[skin].vel);
                            }
                            if(Player.getMobType(skin)==MobType.Pasivo){
                                //defensor
                                skin=get_defensor(skin);
                                VECTOR p=new VECTOR(x * 64, y * 64);
                                if(skin>=0)
                                    add_mob(p, random(1, 101) <= datos_enemigos[skin].mele, skin, datos_enemigos[skin].level, datos_enemigos[skin].nombre, datos_enemigos[skin].danio, datos_enemigos[skin].defensa, null,datos_enemigos[skin].velata, datos_enemigos[skin].vida, datos_enemigos[skin].vel);
                            }
                        }
                    }
                }
            }
        }


        if(cont_nuevos_mobs != 0)
            Console.WriteLine("se han spawneado " + cont_nuevos_mobs + " mobs");

    }
    void delete_mobs() {
        foreach(Player m in mobs) {
            if(m == null || Player.is_boss(m.skin) || m.dueño != null) continue;
            bool player_cerca=false;
            foreach(Player player in Players) {
                if(new VECTOR(player.pos.x - m.pos.x, player.pos.y - m.pos.y).get_magnitude() <= 2048) {
                    player_cerca=true;
                    break;
                }
            }
            if(!player_cerca)m.vida = 0;
        }
    }
    void fire_damage(IEnumerable<Player> players) {

        foreach(Player player in players) {
            if(player == null) continue;
            foreach(EFECTO e in player.efectos) {
                if(e.id == id_efecto.efecto_fuego) {
                    player.hit(e.responsable, e.responsable, false, 5, false, this);
                }
            }

        }

    }
    void veneno_damage(IEnumerable<Player> players) {

        foreach(Player player in players) {
            if(player == null) continue;
            foreach(EFECTO e in player.efectos) {
                if(e.id == id_efecto.efecto_veneno) {
                    player.hit(e.responsable, e.responsable, false, 5, false,this);
                }
            }

        }

    }
    void curacion_efect(IEnumerable<Player> players) {

        foreach(Player player in players) {
            if(player == null) continue;
            foreach(EFECTO e in player.efectos) {
                if(e.id == id_efecto.efecto_curacion) {
                    player.vida += (int)Math.Ceiling((double)player.get_vida_max() / 15);
                    if(player.vida > player.get_vida_max()) player.vida = player.get_vida_max();
                }
            }

        }

    }
    void espadas_efect(IEnumerable<Player> players) {

        foreach(Player player in players) {
            if(player == null) continue;
            foreach(EFECTO e in player.efectos) {

                if(e.id == id_efecto.efecto_espadas) {
                    if(!player.is_mob) {
                        foreach(Player p in mobs) {
                            if(p == null || p == player) continue;
                            if(new VECTOR(p.pos.x - player.pos.x, p.pos.y - player.pos.y).get_magnitude() <= 230) {
                                p.hit(player, player, false, 5, false, this);
                            }
                        }

                    }
                    if(pvp || player.is_mob) {
                        foreach(Player p in Players) {
                            if(p == null || p == player) continue;
                            if(new VECTOR(p.pos.x - player.pos.x, p.pos.y - player.pos.y).get_magnitude() <= 230) {
                                p.hit(player, player, false, 1, false, this);
                            }
                        }
                    }
                }
            }

        }

    }
    void regeneracion_mana_players() {
        foreach(Player p in Players) {
            if(p.mana < p.get_mana_max()) {
                p.mana++;
            }
        }
    }
    void regeneracion_vida_players() {
        foreach(Player p in Players) {
            if(p.vida < p.get_vida_max()) {
                p.vida++;
            }
        }
    }
    void comprobar_mensajes() {
        foreach(Player player in Players) {
            if(player.nombre.Length == 0) continue;
            PlayerIO.BigDB.LoadOrCreate("mensajes", player.nombre, delegate (DatabaseObject o) {
                foreach(KeyValuePair<string, object> key in o) {
                    string de_quien = key.Key;
                    string a_quien = player.nombre;
                    string mensaje = (string)key.Value;
                    player.Send("message", de_quien, a_quien, mensaje);
                }
                o.Clear();
                o.Save();
            });
        }
    }

    void enviar_mensaje_privado(string a_quien, string de_quien, string mensaje, Player player_que_intenta_enviar_el_mensaje) {
        PlayerIO.BigDB.Load("mensajes", a_quien, delegate (DatabaseObject o) {
            if(o == null) {
                player_que_intenta_enviar_el_mensaje.Send("error", "el jugador " + a_quien + " no existe");
                return;
            }
            o.Set(de_quien, mensaje);
            o.Save();
            int cont = 0;
            bool terminado = false;
            PlayerIO.GameLibrary.Timer timerref = null;
            timerref = AddTimer(delegate () {
                if(timerref == null) return;
                PlayerIO.BigDB.LoadOrCreate("mensajes", a_quien, delegate (DatabaseObject oo) {
                    if(terminado) return;
                    if(oo.Contains(de_quien)) {
                        cont++;
                        if(cont == 10) {
                            oo.Remove(de_quien);
                            oo.Save();
                            player_que_intenta_enviar_el_mensaje.Send("error", "el jugador " + a_quien + " no esta conectado");
                            timerref.Stop();
                            terminado = true;
                        }
                    } else {
                        terminado = true;
                        player_que_intenta_enviar_el_mensaje.Send("message", de_quien, a_quien, mensaje);
                        timerref.Stop();
                    }
                });
            }, 300);

        }, delegate (PlayerIOError error) {
            player_que_intenta_enviar_el_mensaje.Send("error", "el jugador " + a_quien + " no existe");
        });
    }
    public bool get_day() {
        bool r = DateTime.UtcNow.Minute > 30;
        if(invertir_day) r = !r;
        return r;
    }
    void comprobar_version(string this_version) {
        string version = "";
        int numeral_encontrado = 0;
        for(int i = 0; i < RoomId.Length; i++) {
            if(RoomId[i] == '#') {
                numeral_encontrado++;
            } else if(numeral_encontrado == 2) {
                version += RoomId[i];
            }
        }
        if(version != this_version) {

            foreach(Player p in Players) {
                p.Send("disconect_reason", "please update");
                Schedulecallback(()=>{p.Disconnect();},1000);
            }

            return;
        }
    }

    public override void GameStarted() {

        if(InDevelopmentServer) {
            mapa = new MAPA(350, 200, () => {
                cargar_configuracion();
                PlayerIO.Web.Get(PlayerIO.GameFS.GetUrl("/mapas/" + RoomData["mapa"] + ".txt"), (HttpResponse res) => {
                    Schedulecallback(() => { mapa.carga(res.Text, iniciar_juego, Schedulecallback,this); }, 25);
                });
            }, Schedulecallback);
        } else {
            mapa = new MAPA(350, 200, () => {
                cargar_configuracion();

                PlayerIO.BigDB.LoadOrCreate("mapas", RoomData["mapa"], delegate (DatabaseObject o) {
                    if(o.Contains("0")) {
                        Schedulecallback(() => {
                            string data = "";
                            int cont = 0;
                            while(o.Contains(cont.ToString())) {
                                data += o.GetString(cont.ToString()) + " ";
                                cont++;
                            }
                            Schedulecallback(() => { mapa.carga(data, iniciar_juego, Schedulecallback,this); }, 25);
                        }, 25);

                    } else
                        PlayerIO.ErrorLog.WriteError("el usuario " + Players.ToArray()[0].ConnectUserId + " pidio el mapa " + RoomData["mapa"] + " pero no esta en la base");

                });
            }, Schedulecallback);
        }




    }
    List<string> grocerias = new List<string>();
    public List<Colision>colisiones_mapa=new List<Colision>();
    bool todos_son_admin=false;
    void cargar_configuracion() {
        PlayerIO.BigDB.LoadOrCreate("configuracion", "configuracion", delegate (DatabaseObject o) {
            comprobar_version(o.GetString("version"));
            grocerias = o.GetString("grocerias").Split(',').ToList();
            pvp = o.GetBool("pvp", pvp);
            todos_son_admin=o.GetBool("todos_son_admin", todos_son_admin);
            /*colisiones*/
            DatabaseObject colo = o.GetObject("colisiones");
            List<VECTOR> coll = new List<VECTOR>();
            int i = 0;
            while(colo.Contains(i.ToString() + "_x")) {
                VECTOR v = new VECTOR();
                v.x = colo.GetFloat(i.ToString() + "_x");
                v.y = colo.GetFloat(i.ToString() + "_y");
                coll.Add(v);
                datos_enemigos.Add(new mob_data());
                i++;
            }
            colisiones = coll;



            colo = o.GetObject("colisiones_mapa");
            List<Colision> colm = new List<Colision>();
            i = 0;
            while(colo.Contains(i.ToString() + "_a")) {
                Colision c = new Colision();
                c.arriba = colo.GetInt(i.ToString() + "_a");
                c.abajo = colo.GetInt(i.ToString() + "_b");
                c.derecha = colo.GetInt(i.ToString() + "_c");
                c.izquierda = colo.GetInt(i.ToString() + "_d");
                colm.Add(c);
                i++;
            }
            colisiones_mapa = colm;





            /*colisiones*/



            if(!InDevelopmentServer && o.GetBool("desconectar", false))
                foreach(Player p in Players) {
                    p.Send("disconect_reason", "servers are closed for development");
                    Schedulecallback(()=>{p.Disconnect();},1000);
                        
                }
        });
    }
    bool is_admin(Player p) {
        foreach(string n in admins) {
            if(p.ConnectUserId == n) return true;
        }
        return false;
    }
    public List<Player> get_admins() {
        List<Player> r = new List<Player>();
        foreach(Player p in Players) {
            if(is_admin(p))
                r.Add(p);
        }
        return r;
    }
    void mandar_pos_a_admins() {
        bool avisar = false;
        if(cargando_datos_de_mobs_en_vivo && !a_cargando_datos_de_mobs_en_vivo&&get_admins().Count!=0) {
            a_cargando_datos_de_mobs_en_vivo = true;
            AddTimer(() => cargar_datos_de_mobs(), 1000);
            avisar = true;
        }

        List<Player> adminsp = get_admins();
        foreach(Player p in adminsp) {
            if(avisar)
                p.Send("message", "el servidor", "admins", "actualizando datos de enemigos en vivo");



            Message m = Message.Create("all_pos");
            m.Add(PlayerCount - 1);
            foreach(Player pp in Players) {
                if(pp.ConnectUserId == p.ConnectUserId) continue;
                m.Add(pp.pos.x);
                m.Add(pp.pos.y);
            }
            m.Add(boss != null);
            if(boss != null) {
                m.Add(boss.pos.x);
                m.Add(boss.pos.y);
            }

            p.Send(m);
        }
    }
    void broadcast(string tipo, VECTOR pos, int distancia, params object[] p) {
        foreach(Player pp in Players) {
            if(new VECTOR(pos.x - pp.pos.x, pos.y - pp.pos.y).get_magnitude() < distancia) {
                pp.Send(tipo, p);
            }
        }
    }
    void broadcast(VECTOR pos, int distancia,Message m) {
        foreach(Player pp in Players) {
            if(new VECTOR(pos.x - pp.pos.x, pos.y - pp.pos.y).get_magnitude() < distancia) {
                pp.Send(m);
            }
        }
    }
    void actualizar_teams() {
        foreach(Player player in Players) {

            List<Player> team = new List<Player>();
            foreach(Player player2 in Players) {
                if(player2.ConnectUserId == player.ConnectUserId) continue;
                if(
                    (player2.team == player.team && player.team.Length != 0) ||

                    player2.nombre == player.team ||
                    player2.team == player.nombre


                    ) team.Add(player2);
            }
            player.my_team = team;

        }
    }
    void enviar_zonas() {

        lock(zonas) {
            List<ZONA_EFECTO> zonas_a_borrar = new List<ZONA_EFECTO>();
            foreach(ZONA_EFECTO z in zonas) {
                if(z.dueño != null && z.estado == estados_zonas.activo) {
                    List<Player> objetivos = new List<Player>();
                    if(z.dueño.is_mob) {
                        foreach(Player p in Players) objetivos.Add(p);
                    } else {
                        foreach(Player p in mobs) {
                            if(p == null || p.dueño != null) continue;
                            objetivos.Add(p);
                        }
                        if(pvp) foreach(Player p in Players) objetivos.Add(p);
                    }
                    foreach(Player o in objetivos) {
                        if(new VECTOR(o.pos.x - z.pos.x, o.pos.y - z.pos.y).get_magnitude() <= z.r) {
                            if(o != z.dueño && !z.dueño.is_team(o)) {
                                o.try_add_efect(new EFECTO(id_efecto.efecto_fuego, z.dueño), 3000, Schedulecallback);
                                o.hit(z.dueño, z.dueño, false, 5, false, this);
                            }
                        }
                    }


                } else if(z.estado == estados_zonas.inactivo) {
                    zonas_a_borrar.Add(z);
                }
            }
            foreach(ZONA_EFECTO z in zonas_a_borrar) {
                zonas.Remove(z);
            }
        }



        foreach(Player player in Players) {
            lock(zonas) {
                Message m = Message.Create("zonas");
                List<ZONA_EFECTO> zonas_cerca = new List<ZONA_EFECTO>();
                foreach(ZONA_EFECTO zona in zonas) {
                    if(new VECTOR(zona.pos.x - player.pos.x, zona.pos.y - player.pos.y).get_magnitude() < 1024) {
                        zonas_cerca.Add(zona);
                    }
                }
                m.Add(zonas_cerca.Count);
                foreach(ZONA_EFECTO zona in zonas_cerca) {
                    m.Add(zona.pos.x);
                    m.Add(zona.pos.y);
                    m.Add(zona.r);
                    m.Add(zona.estado);
                    m.Add(zona.id_efecto);
                }
                player.Send(m);
            }
        }
    }
    public List<mob_data> datos_enemigos= new List<mob_data>();
    bool cargando_mobs = false;
    bool datos_de_los_mobs_cambiaron = false;
    void cargar_datos_de_mobs() {
        if(cargando_mobs) return;
        cargando_mobs = true;
        PlayerIO.BigDB.LoadOrCreate("configuracion", "mobdata", (DatabaseObject oo) => {
            for(int i = 0; i < colisiones.Count; i++) {
                DatabaseObject o = oo.GetObject(i.ToString());
                if(o != null && o.Contains("nombre")) {
                    mob_data md = new mob_data();
                    md.nombre = o.GetString("nombre", "mob");
                    try {

                        md.level = Convert.ToInt32(o.GetValue("level"));
                        md.danio = Convert.ToInt32(o.GetValue("danio"));
                        md.defensa = Convert.ToInt32(o.GetValue("defensa"));
                        md.vida = Convert.ToInt32(o.GetValue("vida"));
                        md.vel = Convert.ToInt32(o.GetValue("vel"));
                        md.velata = Convert.ToInt32(o.GetValue("velata"));
                        md.mele = Convert.ToInt32(o.GetValue("mele"));

                    } catch(Exception e) {
                        foreach(Player p in get_admins()) {
                            p.Send("message", "el servidor", "admins", "error en un dato del enemigo, posiblemente sea un valor muy alto:" + e.ToString());
                        }
                    }



                    if(!datos_enemigos[i].Equals(md)) {
                        datos_de_los_mobs_cambiaron = true;
                    }

                    datos_enemigos[i] = md;
                }


                cargando_mobs = false;
                if(datos_de_los_mobs_cambiaron) {
                    datos_de_los_mobs_cambiaron = false;
                    foreach(Player m in mobs) {
                        if(m != null) {
                            m.vida = 0;
                        }
                    }
                    foreach(Player p in get_admins()) {
                        p.Send("message", "el servidor", "admins", "enemigos reiniciados");
                    }
                }
            }
        });


            
    }
    bool cargando_datos_de_mobs_en_vivo = false;
    bool a_cargando_datos_de_mobs_en_vivo = false;
    void iniciar_juego() {
        Console.WriteLine("juego iniciado");
            

        carga_misiones();
        cargar_datos_de_mobs();

        PlayerIO.BigDB.LoadOrCreate("admins", "admins", delegate (DatabaseObject o) {
            int cont = 0;
            while(o.Contains(cont.ToString())) {
                admins.Add(o.GetString(cont.ToString()));
                cont++;
            }
            foreach(Player p in Players) {
                if(is_admin(p)) {
                    cargando_datos_de_mobs_en_vivo = true;
                }
            }                   

        });

        AddTimer(mandar_pos_a_admins, 1000);
        AddTimer(enviar_zonas, 200);
        AddTimer(cargar_configuracion, 5000);

        AddTimer(delegate () {
            bool a_day = day;
            day = get_day();
            if(a_day != day) {
                Broadcast("day", day, true);
            }
        }, 1000);
        AddTimer(delegate () { fire_damage(Players); }, 2000);
        AddTimer(delegate () { fire_damage(mobs); }, 2000);
        AddTimer(delegate () { veneno_damage(Players); }, 1000);
        AddTimer(delegate () { veneno_damage(mobs); }, 1000);
        AddTimer(delegate () { curacion_efect(Players); }, 1000);
        AddTimer(delegate () { curacion_efect(mobs); }, 1000);
        AddTimer(delegate () { espadas_efect(Players); }, 1000);
        AddTimer(delegate () { espadas_efect(mobs); }, 1000);

        AddTimer(actualizar_teams, 100);
        AddTimer(regeneracion_vida_players, 3000);
        AddTimer(regeneracion_mana_players, 10000);
        AddTimer(comprobar_mensajes, 1000);
        //AddTimer(RefreshDebugView, 25);
        AddTimer(envia_players, 250);
        AddTimer(envia_my_player, 250);
        AddTimer(envia_items_piso, 500);
            
        AddTimer(envia_lienzos, 1000);
        AddTimer(delete_mobs, 1000);
        AddTimer(comprueba_misiones, 100);
        foreach(INFO_MOB_SPAWN info in mapa.zonas) {
            Schedulecallback(() => spawnear_mobs_random(info), 25);
            AddTimer(delegate () {
                spawnear_mobs_random(info);
            }, 10000);
        }
    }
    void envia_my_player() {
        foreach(Player player in Players) {
            List<Player>lista_de_mobs_enemigos=new List<Player>();
            foreach(Player mob in mobs){
                if(mob==null||mob.vida<=0||mob.dueño!=null)continue;
                if(mob.Objetivo==player){
                    lista_de_mobs_enemigos.Add(mob);
                }
            }
            while(lista_de_mobs_enemigos.Count>10){
                Player mas_lejano=null;
                foreach(Player mob in lista_de_mobs_enemigos){
                    if(mas_lejano==null || 
                     new VECTOR(player.pos.x-mas_lejano.pos.x,player.pos.y-mas_lejano.pos.y).get_magnitude()
                    <new VECTOR(player.pos.x-mob.pos.x,player.pos.y-mob.pos.y).get_magnitude()
                    )mas_lejano=mob;
                }
                lista_de_mobs_enemigos.Remove(mas_lejano);
                mas_lejano.vida=0;
            }


            //recoger oro
            List<ITEM_PISO> items_a_remover = new List<ITEM_PISO>();
            foreach(ITEM_PISO item in items_piso) {
                string nombre_no_recoger = "";
                string n = item.dueño;
                if(n.Length!=0&&n[0] == '_') {
                    for(int i = 1; i < n.Length; i++) {
                        nombre_no_recoger += n[i];
                    }
                }

                if(item.item.id == 66&&( (item.dueño==player.nombre||item.dueño.Length==0) || (nombre_no_recoger.Length!=0&&nombre_no_recoger!=player.nombre) ) ) {
                    if(new VECTOR(item.pos.x - player.pos.x, item.pos.y - player.pos.y).get_magnitude() < 64) {
                        items_a_remover.Add(item);
                    }
                }
            }
            foreach(ITEM_PISO item in items_a_remover) {
                item.item = player.add_item(item.item);
                if(item.item.cantidad <= 0) {
                    items_piso.Remove(item);
                }
            }
            if(items_a_remover.Count != 0) {
                player.enviar_inventario();
            }




                if(player.vida > player.get_vida_max()) player.vida = player.get_vida_max();
            if(player.mana > player.get_mana_max() || is_admin(player)) player.mana = player.get_mana_max();

            if(player.vida <= 0 && player.vida != -9999) {
                player.vida = -9999;
                broadcast("delete_player", player.pos, 1500, player.nombre);
                foreach(EFECTO e in player.efectos) {
                    e.id = -1;
                }
                foreach(Player s in player.subditos) {
                    s.vida = 0;
                }
                Schedulecallback(() => {
                    player.Send("repos", player.nombre, mapa.respawn.x, mapa.respawn.y);
                    player.pos = new VECTOR(mapa.respawn);
                    player.vida = player.get_vida_max();
                }, 1000);

            }
            Message m = Message.Create("my_player");

            m.Add(player.log_de_la_mision);
            player.log_de_la_mision="";



                



            m.Add(player.get_porcentaje_de_carga_habilidad(0));
            m.Add(player.get_porcentaje_de_carga_habilidad(1));
            m.Add(player.get_porcentaje_de_carga_habilidad(2));
            m.Add(player.get_porcentaje_de_carga_habilidad(3));




            m.Add(player.my_team.Count);
            foreach(Player t in player.my_team) {
                m.Add(t.nombre);
            }
            m.Add(player.team.Length == 0 ? player.nombre : player.team);
            m.Add(player.a_quienes_pego_la_ulti);
            m.Add(PlayerCount);
            m.Add(player.mana);
            m.Add(player.get_mana_max());
            m.Add(player.vel());
            m.Add(pvp);
            m.Add(player.max_items);
            m.Add(player.skin);
            m.Add(player.mostrar_armadura ? player.get_skin_armadura() : -1);
            m.Add(player.mostrar_armadura ? player.get_skin_casco() : -1);
            m.Add(player.mostrar_armadura ? player.get_skin_escudo() : -1);

            m.Add(player.get_skin_espada());
            m.Add(player.get_skin_arco());
            if(player.tiene_laser()) {
                m.Add(player.cont_uso_laser);
            }
            m.Add(player.modificador_arco);
            m.Add(player.modificador_espada);



            m.Add(player.vida);
            m.Add(player.get_vida_max());
            ulong xp = 0;
            if(player.xp != player.axp) {
                xp = player.xp;
                player.axp = player.xp;
            }
            m.Add(xp == 0 ? "" : xp.ToString());
            m.Add(player.get_level());
            List<EFECTO> efectos = new List<EFECTO>();
            foreach(EFECTO e in player.efectos) {
                if(e.id != -1) efectos.Add(e);
            }
            m.Add(efectos.Count);
            foreach(EFECTO e in efectos) {
                m.Add(e.id);
            }
            player.Send(m);
        }
    }
    void envia_players() {
        foreach(Player player in Players) {
            List<Player> players_cerca = new List<Player>();
            Message m = Message.Create("players");
            m.Add(player.skin_montura);

            foreach(Player p in mobs) {
                if(p == null) continue;
                if(p.get_vivo() && p.nombre != null && new VECTOR(player.pos.x - p.pos.x, player.pos.y - p.pos.y).get_magnitude() < 1024) {
                    if(players_cerca.Count <= 30)
                        players_cerca.Add(p);
                    else {
                        foreach(Player pc in players_cerca) {
                            int distanciapc = (int)new VECTOR(player.pos.x - pc.pos.x, player.pos.y - pc.pos.y).get_magnitude();
                            int distanciap = (int)new VECTOR(player.pos.x - p.pos.x, player.pos.y - p.pos.y).get_magnitude();
                            if(distanciap < distanciapc) {
                                players_cerca.Add(p);
                                players_cerca.Remove(pc);
                                break;
                            }
                        }
                    }
                }
            }
            foreach(Player p in Players) {
                if(p.ConnectUserId == player.ConnectUserId) continue;
                if(new VECTOR(player.pos.x - p.pos.x, player.pos.y - p.pos.y).get_magnitude() < 1024) {
                    players_cerca.Add(p);
                }
            }

            m.Add(players_cerca.Count);
            foreach(Player p in players_cerca) {
                m.Add(p.nombre);
                if(!p.is_mob)
                    m.Add(p.team.Length == 0 ? p.nombre : p.team);
                m.Add(p.pos.x);
                m.Add(p.pos.y);
                m.Add(p.ataque);
                m.Add(p.a_quienes_pego_la_ulti);
                m.Add(p.a_quien);
                m.Add(p.angulo);
                m.Add(p.pos_destino_flecha.x);
                m.Add(p.pos_destino_flecha.y);
                m.Add(p.mele);
                m.Add(p.vel());
                m.Add(p.skin);
                if(!p.is_mob) {
                    m.Add(p.get_skin_arco());

                    if(p.tiene_laser()) {
                        m.Add(p.cont_uso_laser);
                    }
                    m.Add(p.modificador_arco);
                    m.Add(p.modificador_espada);


                    m.Add(p.skin_montura);

                    m.Add(p.get_skin_espada());
                    if(p.tiene_martillo()) {
                        m.Add(p.ultimo_ataque_martillo.x);
                        m.Add(p.ultimo_ataque_martillo.y);
                        int cont = p.jugadores_afectados_por_martillo.Count;
                        m.Add(cont);
                        for(int i = 0; i < cont; i++) {
                            m.Add(p.jugadores_afectados_por_martillo[i]);
                        }
                    }

                    m.Add(p.mostrar_armadura ? p.get_skin_casco() : -1);
                    m.Add(p.mostrar_armadura ? p.get_skin_escudo() : -1);
                    m.Add(p.mostrar_armadura ? p.get_skin_armadura() : -1);
                }
                m.Add(p.vida);
                m.Add(p.get_vida_max());
                if(!p.is_mob) {
                    ulong xp = p.xp;
                    m.Add(xp.ToString());
                }
                m.Add(p.get_level());


                List<EFECTO> efectos = new List<EFECTO>();
                foreach(EFECTO e in p.efectos) if(e.id != -1) efectos.Add(e);
                m.Add(efectos.Count);
                foreach(EFECTO e in efectos) {
                    m.Add(e.id);
                }
            }
            player.Send(m);
        }
        foreach(Player player in Players) {
            player.ataque = false;
            player.a_quien = "";
            player.a_quienes_pego_la_ulti = "";
            player.jugadores_afectados_por_martillo.Clear();
        }
        foreach(Player mob in mobs) {
            if(mob == null) continue;
            mob.ataque = false;
            mob.a_quien = "";
            if(mob.vida <= 0 && mob.vida != -9999 && mob.get_vivo()) {
                mob.vida = -9999;
                if(mob == boss) {
                    foreach(Player player in get_admins()) {
                        player.Send("message", "server", "admins", "el boss: " + mob.nombre + " ha muerto");
                    }
                    boss = null;
                    Schedulecallback(() => permitir_spawn_boss = true, 60000);
                }
                Schedulecallback(() => mob.set_vivo(false), 1000);
            }
        }
    }
    void envia_items_piso() {
        foreach(Player player in Players) {
            Message m = Message.Create("items_piso");
            List<ITEM_PISO> items_cerca = new List<ITEM_PISO>();
            foreach(ITEM_PISO i in items_piso) {
                if(new VECTOR(player.pos.x - i.pos.x, player.pos.y - i.pos.y).get_magnitude() < 960) {
                    items_cerca.Add(i);
                }
            }
            m.Add(items_cerca.Count);
            foreach(ITEM_PISO i in items_cerca) {
                m.Add(i.pos.x);
                m.Add(i.pos.y);
                m.Add(i.item.id);
                if(i.item.id != 66) {
                    m.Add(i.dueño == player.nombre||i.dueño.Length==0);
                }
            }
            player.Send(m);
        }
    }
    public override void GameClosed() {
        Console.WriteLine("chiubua");
        Console.WriteLine("jijijija");
        Console.WriteLine("papu nooo");
    }

    public override void UserJoined(Player player) {
        player.log("hola");
         

        Schedulecallback(() => {
            string letras = "abcdefghijklmnopqrstevwxyzABCDEFGHIJKLMNOPQRSTUWVXYZ1234567890";
            int size = random(5, 20);
            string code = "";
            for(int i = 0; i < size; i++) {
                code += letras[random(0, letras.Length)];
            }
            player.string_to_validate = get_code_to_validate(code);
            player.Send("valid", code);
            Schedulecallback(() => {
                if(!player.validado) {
                    PlayerIO.ErrorLog.WriteError(player.ConnectUserId + " no se valido correctamente");
                    player.Disconnect();
                } else {
                    Console.WriteLine(player.ConnectUserId + " validado correctamente");
                }
            }, 10000);

        }, 25);


        Schedulecallback(() => {
            PlayerIO.BigDB.LoadOrCreate("players", player.ConnectUserId, delegate (DatabaseObject o) {

                if(o.Contains("ban")) {
                    player.Send("disconect_reason", "you are banned: " + o.GetString("ban"));
                    Schedulecallback(()=>{player.Disconnect();},1000);
                        
                    return;
                }
                o.Set("online", true);
                o.Set("last_online", DateTime.Now);
                o.Save();
                Schedulecallback(() => player.cargar_datos(o, mapa, PlayerIO.BigDB, Schedulecallback), 25);
                Schedulecallback(() => {
                    if(player.nombre.Length != 0) {
                        if(!nombre_es_valido(player.nombre) || censurar(player.nombre) != player.nombre) {
                            player.banear("bad name", PlayerIO.BigDB,Schedulecallback);
                        }
                    }
                }, 25);


            });
        }, 25);

        Schedulecallback(() => player.Send("day", get_day(), false), 25);

        Schedulecallback(() => {
            Message m = Message.Create("prices");
            m.Add(prices.Length);
            foreach(float p in prices) {
                m.Add(p);
            }
            player.Send(m);
        }, 25);


        Schedulecallback(() => {
            foreach(KeyValuePair<int, Dictionary<int, Lienzo>> xp in lienzos) {
                foreach(KeyValuePair<int,Lienzo> yp in xp.Value) {
                    int x = xp.Key;
                    int y = yp.Key;
                    Lienzo l = yp.Value;
                    lock(l) {
                        if(l.colors.Length!=0)
                            player.Send("data_lienzo", x, y, l.colors);    
                    }
                }
            }
        }, 25);





    }
    public override void UserLeft(Player player) {
        broadcast("delete_player", player.pos, 1500, player.nombre);
        foreach(Player p in mobs) {
            if(p != null && p.Objetivo == player)
                p.anular_objetivo = true;
        }
        if(player.pos.get_magnitude() != 0) {
            player.GetPlayerObject(delegate (DatabaseObject o) {
                o.Set("up", (int)player.pos.x + " " + (int)player.pos.y);
                o.Save();
            });
        }
        PlayerIO.BigDB.LoadOrCreate("players", player.ConnectUserId, delegate (DatabaseObject o) {
            o.Set("online", false);
            o.Set("last_online", DateTime.Now);
            o.Save();
            if(player.cargado)
                player.guardar_datos(o);
        });
        foreach(Player p in player.subditos) {
            p.vida = 0;
        }
        foreach(KeyValuePair<int, Dictionary<int, Lienzo>> xp in lienzos) {
            foreach(KeyValuePair<int, Lienzo> yp in xp.Value) {
                Lienzo l = yp.Value;
                lock(l) {
                    if(l.usuario == player) {
                        l.timeref.Stop();
                        l.usuario = null;
                    }
                }
            }
        }


    }
    public string censurar(string mensaje) {
        foreach(string groceria in grocerias) {
            if(groceria.Length == 0) continue;
            mensaje = Regex.Replace(mensaje, @"\b" + @groceria + @"\b", "***");
            mensaje = mensaje.Replace("_" + groceria, "_***");
            mensaje = mensaje.Replace(groceria + "_", "***_");
            string mtlc = mensaje.ToLower();
            string a_mtlc = mtlc;
            mtlc = Regex.Replace(mtlc, @"\b" + @groceria + @"\b", "***");
            mtlc = mtlc.Replace("_" + groceria, "_***");
            mtlc = mtlc.Replace(groceria + "_", "***_");
            if(mtlc != a_mtlc) mensaje = mtlc;
        }
        return mensaje;
    }
    void comando(Player player, string comando) {
        Console.WriteLine(player.nombre + " uso el comando " + comando);
        try {
            string[] data = comando.Split(' ');


            if(data[0] == "/carnero") {
                for(int i=0;i<4;i++){
                    add_mob(new VECTOR(player.pos.x+i,player.pos.y),true, 114, 100, "carnero", 1, 1, null,2000,10,4);;
                }
            }

            if(data[0] == "/tp") {
                Player p1 = search_player(data[1]);
                Player p2 = search_player(data[2]);
                p1.Send("repos", p1.nombre, p2.pos.x, p2.pos.y);
            }
            if(data[0] == "/clearmision") {
                Player p=search_player(data[1]);
                p.misiones_activas.Clear();
                p.mobs_eliminados.Clear();
                p.enviar_misiones_activas();
                player.log("ok");

            }
            if(data[0] == "/skin") {
                Player p = search_player(data[1]);
                p.skines = new int[colisiones.Count];
                for(int i = 0; i < p.skines.Length; i++)
                    p.skines[i] = i;
                p.enviar_skines();
                player.log("ok");
            }
            if(data[0] == "/upcol") {
                player.Send("colisiones");
            }
            if(data[0] == "/montura") {
                Player p = search_player(data[1]);
                if(p.skin_montura == -1) {
                    p.skin_montura = 3;
                } else {
                    p.skin_montura = -1;
                }
                player.log("ok");
            }

            if(data[0] == "/level") {
                Player p = search_player(data[1]);
                p.set_level(int.Parse(data[2]));
                p.vida = p.get_vida_max();
                p.mana = p.get_mana_max();
                player.log("ok");
            }
            if(data[0] == "/mmob") {
                for(int i=0;i<10;i++){
                    add_mob(new VECTOR(player.pos.x+i,player.pos.y),true, 12, 10, "slime", 1, 1, null,2000,10,4);
                }
            }
            if(data[0] == "/dmob") {
                for(int i=0;i<10;i++){
                    add_mob(new VECTOR(player.pos.x+i,player.pos.y),false, 84, 10, "slime", 1, 1, null,2000,10,4);
                }
            }
            if(data[0] == "/mod") {
                player.modificador_espada = 85;
                player.log("ok");
            }
            if(data[0] == "/kill") {
                search_player(data[1]).vida = 0;
                player.log("ok");
            }
            if(data[0] == "/godmode") {
                Player p = search_player(data[1]);
                if(p != null) {
                    player.log("ok");
                    AddTimer(() => p.vida = p.get_vida_max(), 25);
                }else player.log("no existe "+data[1]);
            }
            if(data[0] == "/close") {
                foreach(Player p in Players) p.Disconnect();
            }
            if(data[0] == "/day") {
                if(!day) {
                    invertir_day = !invertir_day;
                    Broadcast("day", get_day(), true);
                }
                player.log("ok");
            }
            if(data[0] == "/night") {
                if(day) {
                    invertir_day = !invertir_day;
                    Broadcast("day", get_day(), true);
                }
                player.log("ok");
            }
            if(data[0] == "/pvp") {
                bool npvp = bool.Parse(data[1]);
                PlayerIO.BigDB.LoadOrCreate("configuracion", "configuracion", delegate (DatabaseObject o) {
                    o.Set("pvp", npvp);
                    o.Save();
                    pvp = npvp;
                    player.log("pvp ahora es " + pvp);
                });
            }
            if(data[0] == "/arrow") {
                Player p = search_player(data[1]);
                p.add_item(new ITEM(50, int.Parse(data[2])));
            }
            if(data[0] == "/gift") {
                Player p = search_player(data[1]);
                if(is_admin(p) && p != player) {
                    player.log("no puedes usar este comando en un admin");
                    return;
                }
                lock(p.Inventario) p.Inventario.Clear();
                for(int i = 0; i < 89; i++) {
                    p.add_item(new ITEM(i, Player.get_max_stack_of_item_by_id(i)));
                }
                player.log("ok");
                player.enviar_inventario();
            }
            if(data[0] == "/dps") {
                Player p = search_player(data[1]);
                if(p == null) p = search_mob(data[1]);
                p.show_dps(Schedulecallback, player);
            }
            if(data[0] == "/ban") {
                Player p = search_player(data[1]);
                if(is_admin(p)) {
                    player.log("no puedes banear a un admin");
                    return;
                }
                p.banear("an administrator banned you", PlayerIO.BigDB,Schedulecallback);
                player.log("ok");


            }

        } catch(Exception e) {
            player.Send("message", "comando", player.nombre, "error:\n" + e.ToString());
        }
    }
    float[] prices = {
        5,25,500,2500,12500,50000, 100000,100000,150000,300000,//arcos
        5,25,500,2500,12500,50000, 100000,100000,150000,300000,//espadas
        5,25,500,2500,12500,50000, 100000,100000,150000,300000,//escudos
        5,25,500,2500,12500,50000, 100000,100000,150000,300000,//cascos
        5,25,500,2500,12500,50000, 100000,100000,150000,300000,//armaduras
        0.25f,//flechas
        0.5f,0.5f,//pociones
        0,0,0,0,0,0, 0,0,0,0,//llaves
        2500,//espadas gira 
        50,//bola de fuego         xxxxx
        100,//torreta              xxxxx
        0,//oro
        25,//teletransportacion    xxxxx
        2500,//mina
        2500,//dardos venenosos
        10000,//campo fuerza rojo
        50,//campo fuerza azul     xxxxx
        10000,//campo fuerza verde
        50,//flechas triples       xxxxxx
        2500,//curacion,
        20000,//zona fuego,
        20000,//huevo de dragon
        20000,//transmisor intergalactico
    };
    string get_code_to_validate(string code) {
        string new_code = "";
        for(int i = 0; i < code.Length; i += 2) {
            new_code += ((int)code[i]).ToString();
        }
        for(int i = 1; i < code.Length; i += 2) {
            new_code += ((int)code[i]).ToString();
        }
        return new_code;
    }
    public void envia_lienzos() {
        foreach(KeyValuePair<int, Dictionary<int, Lienzo>> xp in lienzos) {
            foreach(KeyValuePair<int,Lienzo> yp in xp.Value) {
                int x = xp.Key;
                int y = yp.Key;
                Lienzo l = yp.Value;
                lock(l) {
                    if(l.cambio) {
                        foreach(Player p in Players) {
                            if(p != l.usuario) 
                                p.Send("data_lienzo", x, y, l.colors);
                        }
                        l.cambio = false;
                    }
                }
            }
        }
    }
    public Dictionary<string, Mision> misiones = new Dictionary<string, Mision>();
    void carga_misiones() {
        Mision m = new Mision();
        m.cantidad_mobs_objetivo = 20;
        m.id_mobs_objetivo = 87;
        m.recompensas.Add(new ITEM(66, 250));
        misiones.Add("misionpescador", m);

        m = new Mision();
        m.requisitos.Add(new ITEM(53,1));
        m.recompensas.Add(new ITEM(84, 1));
        misiones.Add("misionCaballo", m);

        m = new Mision();
        m.requisitos.Add(new ITEM(1,1));
        m.requisitos.Add(new ITEM(11,1));
        m.requisitos.Add(new ITEM(21,1));
        m.requisitos.Add(new ITEM(31,1));
        m.requisitos.Add(new ITEM(41,1));
        m.recompensas.Add(new ITEM(66, 800));
        misiones.Add("misionAventurero", m);

        m = new Mision();
        m.cantidad_mobs_objetivo=15;
        m.id_mobs_objetivo=99;
        m.recompensas.Add(new ITEM(66, 800));
        misiones.Add("misionGranjero", m);

        ////////////////////////////////
        m = new Mision();
        m.cantidad_mobs_objetivo=1;
        m.id_mobs_objetivo=21;
        m.recompensas.Add(new ITEM(66, 1000));
        misiones.Add("misionExplorador", m);
        ///////////////////////
            

        m = new Mision();
        m.requisitos.Add(new ITEM(57,1));
        m.recompensas.Add(new ITEM(66, 5000));
        misiones.Add("misionArq1", m);

        m = new Mision();
        m.requisitos.Add(new ITEM(58,1));
        m.recompensas.Add(new ITEM(66, 10000));
        misiones.Add("misionArq2", m);

        m = new Mision();
        m.requisitos.Add(new ITEM(55,50));
        m.recompensas.Add(new ITEM(66, 35000));
        misiones.Add("misionTela", m);

        m = new Mision();
        m.requisitos.Add(new ITEM(56,30));
        m.recompensas.Add(new ITEM(69, 1));
        misiones.Add("misionVeneno", m);


            
    }
    void comprueba_misiones() {
        foreach(Player player in Players) {
            foreach(string mision_name in player.misiones_activas) {
                if(mision_name[0] == '_') continue;
                Mision m = misiones[mision_name];
                if(m.id_mobs_objetivo != -1) {
                    if(!player.mobs_eliminados.ContainsKey(m.id_mobs_objetivo)) {
                        player.mobs_eliminados.Add(m.id_mobs_objetivo, 0);
                    }
                }
            }
        }
    }

        
    public int get_item_from_mision(string mision){
        switch(mision){
            case "misionCaballo":return 53;
            case "misionArq1": return 57;
            case "misionArq2": return 58;
        }
        return -1;
    }
    public override void GotMessage(Player player, Message message) {
        try {
            if(message.Type=="ver_misiones"){
                string r="";
                foreach(string mision in player.misiones_activas){
                    if(mision[0]=='_')continue;
                    r+="#1[-"+mision+"] \n"+player.GetMisionLog(mision,this)+"\n";
                }
                player.Send("ver_misiones",r);
            }
            if(message.Type == "leave_team") {
                player.team="";
            }
            if(message.Type == "pedir_item") {
                ITEM item=new ITEM(-1,-1);
                int id_item=get_item_from_mision(message.GetString(0));
                if(id_item==-1){
                    PlayerIO.ErrorLog.WriteError("el jugador "+player.ConnectUserId+" pidio el item "+message.GetString(0)+" pero no se conoce (1)");
                    return;
                }                
                if(!player.tiene_cantidad_item(id_item,1)){
                    bool mision_Activa=false;
                    foreach (string str in player.misiones_activas){
                        if(str==message.GetString(0)){
                            mision_Activa=true;
                            break;
                        }
                    }
                    if(mision_Activa){
                        if(player.add_item(new ITEM(id_item,1)).cantidad>0){
                            player.Send("inventario lleno");
                        }else{
                            player.enviar_inventario();
                            player.Send("notificar_nuevo_item",id_item);
                        }
                    }
                }

                    
                
            }
            if(message.Type == "imbuir") {
                int arma_a_imbuir = message.GetInt(0);
                int piedra_a_imbuir = message.GetInt(1);
                ITEM indice_arma = null;
                ITEM indice_piedra = null;
                lock(player.Inventario) {
                    for(int i = 0; i < player.Inventario.Count;i++) {
                        if(player.Inventario[i].id == arma_a_imbuir && player.Inventario[i].modificador == -1)
                            indice_arma = player.Inventario[i];
                        if(player.Inventario[i].id == piedra_a_imbuir)
                            indice_piedra= player.Inventario[i];
                    }
                    if(indice_piedra != null && indice_arma != null) {
                        player.Inventario.Remove(indice_arma);
                        player.tiene_y_quitar_item(piedra_a_imbuir);
                        player.add_item(new ITEM(arma_a_imbuir, 1, piedra_a_imbuir));
                        player.Send("imbuir exito");
                        player.enviar_inventario();
                    }
                    else player.Send("imbuir fail");
                        

                }

            }
            if(message.Type == "usar_montura") {
                if(player.skin_montura != -1) player.skin_montura = -1;
                else {
                    player.equipar_montura();
                }
            }
            if(message.Type == "comprobar_mision") {

                string mision = message.GetString(0);
                Console.WriteLine(player.nombre + " comprobo la mision " + mision);
                if(misiones.ContainsKey(mision)) {
                    foreach(string m in player.misiones_activas) {
                        if(m == mision) {
                            if(misiones[m].test(player)) {
                                player.misiones_activas.Remove(m);
                                player.misiones_activas.Add("_" + m);
                                bool puede_borrar_datos_de_mobs = true;
                                foreach(string mm in player.misiones_activas) {
                                    if(mm[0] == '_') continue;
                                    if(misiones[mm].id_mobs_objetivo== misiones[m].id_mobs_objetivo) {
                                        puede_borrar_datos_de_mobs = false;
                                        break;
                                    }
                                }
                                if(puede_borrar_datos_de_mobs) {
                                    player.mobs_eliminados.Remove(misiones[m].id_mobs_objetivo);
                                }

                                List<ITEM> items_ganados = new List<ITEM>();
                                foreach(ITEM item in misiones[m].recompensas)items_ganados.Add(new ITEM(item.id, item.cantidad));
                                foreach(ITEM item in items_ganados) {
                                    ITEM_PISO sobro = new ITEM_PISO();
                                    sobro.item = player.add_item(item);
                                    if(sobro.item.cantidad > 0) {
                                        sobro.pos =new  VECTOR(player.pos);
                                        items_piso.Add(sobro);
                                    }
                                }
                                player.Send("mision_completa", m);
                                player.enviar_misiones_activas();
                            } else {
                                player.Send("mision_activa",m);
                            }
                            return;
                        }
                    }
                }
                            
            }



            if(message.Type == "activar_mision") {

                string mision = message.GetString(0);
                if(misiones.ContainsKey(mision)) {
                    foreach(string m in player.misiones_activas) {
                        if(m == mision) return;
                        if(m == "_" + mision) {
                            return;
                        }
                    }
                    player.misiones_activas.Add(mision);
                    player.enviar_misiones_activas();
                } else {
                    PlayerIO.ErrorLog.WriteError("la mision " + mision + " no existe "+player.ConnectUserId);
                }
                
                    
            }
            if(message.Type == "response") {
                if(message.GetString(0) == player.string_to_validate) {
                    player.validado = true;
                    player.string_to_validate = null;
                }
            }
            if(message.Type == "act_lienzo") {
                int x = message.GetInt(0);
                int y = message.GetInt(1);
                lock(lienzos[x][y]) {
                    if(lienzos[x][y].usuario == player) {
                        lienzos[x][y].colors = message.GetString(2);
                        lienzos[x][y].cambio = true;
                    } else {
                        PlayerIO.ErrorLog.WriteError("el player " + player.ConnectUserId + " intento actualizar un lienzo pero el no lo usaba");
                    }
                }
            }
            if(message.Type == "deja_lienzo") {
                int x = message.GetInt(0);
                int y = message.GetInt(1);
                lock(lienzos[x][y]) {
                    if(lienzos[x][y].usuario == player) {
                        lienzos[x][y].usuario = null;
                        lienzos[x][y].timeref.Stop();
                        lienzos[x][y].colors = message.GetString(2);
                        lienzos[x][y].cambio = true;
                    } else {
                        PlayerIO.ErrorLog.WriteError("el player " + player.ConnectUserId + " comunico que iba a dejar de usar un lienzo pero el no lo usaba");
                    }
                }
            }
            if(message.Type == "use_lienzo") {
                int x = message.GetInt(0);
                int y = message.GetInt(1);
                if(!lienzos.ContainsKey(x)) {
                    lienzos.Add(x, new Dictionary<int, Lienzo>());
                }
                if(!lienzos[x].ContainsKey(y)) {
                    lienzos[x].Add(y, new Lienzo());
                }

                Lienzo l = lienzos[x][y];
                lock(l) {
                    if(l.usuario == null) {
                        l.usuario = player;
                        player.Send("puede_usar_lienzo");
                        l.timeref=Schedulecallback(() => {
                            lock(l) {
                                if(l.usuario == player) {
                                    l.usuario = null;
                                    player.Send("mucho_tiempo_lienzo");
                                }
                            }
                        }, 5 * 1000 * 60);
                    } else {
                        if(l.usuario == player) {
                            PlayerIO.ErrorLog.WriteError("el jugador " + player.ConnectUserId + " pido usar el lienzo 2 veces");
                        } else player.Send("lienzo_ocupado");
                    }
                }


            }
            if(message.Type == "desequipar_item") {
                int item = message.GetInt(0);
                if(!player.tiene_espacio_para(new ITEM(item, 1))) return;
                if(player.escudo == item) {
                    player.escudo = -1;
                } else if(player.armadura == item) {
                    player.armadura = -1;
                } else if(player.casco == item) {
                    player.casco = -1;
                } else if(player.item_montura== item) {
                    player.item_montura = -1;
                    player.skin_montura = -1;
                    player.Send("tiene_montura",player.item_montura!=-1);
                } else return;
                player.add_item(new ITEM(item, 1));
                player.send_detail();
            }
            if(message.Type == "detail") {
                player.send_detail();
            }
            if(message.Type == "mostrar_armadura") {
                player.mostrar_armadura = message.GetBoolean(0);
            }
            if(message.Type == "colisiones") {
                if(is_admin(player)) {
                    List<VECTOR> new_col = new List<VECTOR>();
                    uint index = 0;
                    int n = message.GetInt(index++);
                    for(int i = 0; i < n; i++) {
                        VECTOR v = new VECTOR();
                        v.x = message.GetFloat(index++);
                        v.y = message.GetFloat(index++);
                        new_col.Add(v);
                    }
                    n = message.GetInt(index++);
                        
                    List<Colision>Colisiones_mapa=new List<Colision>();
                    for(int i = 0; i < n; i++) {
                        Colision c=new Colision();
                        c.arriba=message.GetInt(index++);
                        c.abajo=message.GetInt(index++);
                        c.derecha=message.GetInt(index++);
                        c.izquierda=message.GetInt(index++);
                        Colisiones_mapa.Add(c);
                    }

                    PlayerIO.BigDB.LoadOrCreate("configuracion", "configuracion", delegate (DatabaseObject o) {
                        DatabaseObject colo = new DatabaseObject();
                        int i = 0;
                        foreach(VECTOR v in new_col) {
                            colo.Set(i.ToString() + "_x", v.x);
                            colo.Set(i.ToString() + "_y", v.y);
                            i++;
                        }
                        o.Set("colisiones", colo);



                        colo = new DatabaseObject();
                        i = 0;
                        foreach(Colision c in Colisiones_mapa) {
                            colo.Set(i.ToString() + "_a", c.arriba);
                            colo.Set(i.ToString() + "_b", c.abajo);
                            colo.Set(i.ToString() + "_c", c.derecha);
                            colo.Set(i.ToString() + "_d", c.izquierda);
                            i++;
                        }
                        o.Set("colisiones_mapa", colo);



                        o.Save();
                        colisiones = new_col;
                        colisiones_mapa=Colisiones_mapa;
                        player.log("colisiones actualizadas");
                    });
                }
            }
            if(message.Type == "accept_team") {
                player.team = message.GetString(0);
            }
            if(message.Type == "invite_team") {
                int team_count = 0;
                foreach(Player p in Players) {
                    if(p.team == player.nombre) team_count++;
                }
                if(team_count >= 5) {
                    player.Send("invite_team_muchos");
                } else {
                    Player p = search_player(message.GetString(0));
                    if(p == null) return;
                    foreach(Player pp in Players) {
                        if(pp.team == p.nombre) {
                            //es lider, no se puede invitar
                            player.Send("invite_team_es_lider", p.nombre);
                            return;
                        }
                    }
                    p.Send("invite_team", player.nombre);
                }
            }

            if(message.Type == "get_friends") {
                player.enviar_amigos(PlayerIO.BigDB);
            }
            if(message.Type == "add_friend") {
                Player friend = search_player(message.GetString(0));
                if(friend == null) return;
                foreach(string f in player.friends) {
                    if(f == friend.ConnectUserId) return;
                }
                player.friends.Add(friend.ConnectUserId);
                player.enviar_amigos(PlayerIO.BigDB);
            }



            if(message.Type == "use_hability") {
                    
                int index_habilidad = message.GetInt(0);


                if((DateTime.Now - player.tiempo_habilidades[index_habilidad]).TotalMilliseconds < 0) return;

                int tiempo = player.get_tiempo_de_habilidad(player.habilidades[index_habilidad]);

                if(player.habilidades[index_habilidad] == id_hability.teletransportacion) {
                    if(player.mana >= player.mana_de_habilidad(player.habilidades[index_habilidad])) {
                        VECTOR pos = new VECTOR(message.GetInt(1), message.GetInt(2));
                        if(new VECTOR(pos.x - player.pos.x, pos.y - player.pos.y).get_magnitude() > 768 && !is_admin(player)) {
                            return;
                        }
                        pos = mapa.get_tile_pos(pos);

                        VECTOR tpos = new VECTOR(pos);
                        pos.multiply(64);

                        if(!mapa.solid((int)tpos.x, (int)tpos.y, player.puede_caminar_sobre_liquidos(this))) {
                            Broadcast("repos", player.nombre, pos.x, pos.y);
                            player.pos = new VECTOR(pos);
                            player.mana -= player.mana_de_habilidad(player.habilidades[index_habilidad]);
                            player.tiempo_habilidades[index_habilidad] = DateTime.Now.AddSeconds(tiempo);
                        }
                    }
                } else if(player.habilidades[index_habilidad] == id_hability.zona_fuego) {





                    if(player.mana >= player.mana_de_habilidad(player.habilidades[index_habilidad])) {
                        VECTOR pos = new VECTOR(message.GetInt(1), message.GetInt(2));
                        if(new VECTOR(pos.x - player.pos.x, pos.y - player.pos.y).get_magnitude() > 768 && !is_admin(player)) {
                            return;
                        }
                        player.mana -= player.mana_de_habilidad(player.habilidades[index_habilidad]);
                        player.tiempo_habilidades[index_habilidad] = DateTime.Now.AddSeconds(tiempo);
                        lock(zonas) {
                            ZONA_EFECTO z = new ZONA_EFECTO();
                            z.pos = pos;
                            z.dueño = player;
                            z.estado = estados_zonas.advertencia;
                            z.id_efecto = id_efecto.efecto_fuego;
                            zonas.Add(z);
                            Schedulecallback(() => {
                                lock(zonas) {
                                    z.estado = estados_zonas.activo;
                                    Schedulecallback(() => { z.estado = estados_zonas.inactivo; }, 10000);
                                }
                            }, 1000);
                        }
                    }







                } else
                    player.use_hability(index_habilidad,this);
            }


            if(message.Type == "set_skin") {
                int index = message.GetInt(0);
                if(index < 0 || index >= player.skines.Length) {
                    PlayerIO.ErrorLog.WriteError("el player " + player.ConnectUserId + " pidio el skin " + index + " pero no esta");
                } else {
                    player.skin = player.skines[index];
                }
            }
            if(message.Type == "inventario") {
                player.enviar_inventario();
            }
            if(message.Type == "get_mapa") {
                player.Send("mapa_url", PlayerIO.GameFS.GetUrl("/mapas/" + RoomData["mapa"] + ".txt"));
            }
            if(message.Type == "buy_item") {
                int id_npc = message.GetInt(0);
                int id_item = message.GetInt(1);
                if(id_npc >= mapa.npcs.Count || id_npc < 0) {
                    PlayerIO.ErrorLog.WriteError("el usuario " + player.ConnectUserId + " no tiene los datos en el rango correcto para comprar items");
                    return;
                }
                if(id_item >= mapa.npcs[id_npc].tienda_npc.Count || id_item < 0) {
                    PlayerIO.ErrorLog.WriteError("el usuario " + player.ConnectUserId + " no tiene los datos en el rango correcto para comprar items");
                    return;
                }

                ITEM_TIENDA item_a_comprar = mapa.npcs[id_npc].tienda_npc[id_item];
                if(player.tiene_espacio_para(item_a_comprar.item)) {
                    if(player.tiene_y_quitar_cantidad_item(66, item_a_comprar.precio)) {
                        ITEM item_nuevo = new ITEM();
                        item_nuevo.id = item_a_comprar.item.id;
                        item_nuevo.cantidad = item_a_comprar.item.cantidad;
                        ITEM r = player.add_item(item_nuevo);
                        if(r.cantidad != 0) {
                            ITEM_PISO nuevo_item_piso = new ITEM_PISO();
                            nuevo_item_piso.item.id = r.id;
                            nuevo_item_piso.item.cantidad = r.cantidad;
                            nuevo_item_piso.pos.x = player.pos.x;
                            nuevo_item_piso.pos.y = player.pos.y;
                            items_piso.Add(nuevo_item_piso);
                        }
                        player.Send("comprado");
                    } else {
                        player.Send("no gold");
                    }
                } else {
                    player.Send("inventario lleno");
                }
                player.enviar_inventario();


            }
            if(message.Type == "use_item") {
                player.usar_item(message.GetInt(0),Schedulecallback);
            }








            if(message.Type == "sell_item") {
                int index = message.GetInt(0);
                int cant = message.GetInt(1);
                ITEM item;
                lock(player.Inventario) item = player.Inventario[index];

                if(cant > item.cantidad) cant = item.cantidad;
                int precio = (int)(prices[item.id] * cant);
                if(precio > 0 && player.tiene_espacio_para(new ITEM(66, precio))) {
                    item.cantidad -= cant;
                    if(item.cantidad <= 0) lock(player.Inventario) player.Inventario.Remove(item);

                    ITEM r = player.add_item(new ITEM(66, precio));


                    if(r.cantidad > 0) {
                        ITEM_PISO i = new ITEM_PISO();
                        i.item = r;
                        i.pos = new VECTOR(player.pos);
                        items_piso.Add(i);
                    }
                    player.Send("vendido");
                } else {
                    player.Send("inventario lleno");
                }
                player.enviar_inventario();
            }





            if(message.Type == "drop_item") {
                lock(player.Inventario) {
                    int index = message.GetInt(0);
                    int cant = message.GetInt(1);
                    ITEM_PISO p = new ITEM_PISO();
                    p.pos = new VECTOR(player.pos.x, player.pos.y);
                    p.item.cantidad = player.Inventario[index].cantidad;
                    p.item.id = player.Inventario[index].id;
                    p.item.modificador = player.Inventario[index].modificador;
                    if(p.item.cantidad > cant) {
                        player.Inventario[index].cantidad = p.item.cantidad - cant;
                        p.item.cantidad = cant;
                    } else {
                        player.Inventario.Remove(player.Inventario[index]);
                    }
                    if(p.item.id == 66) {
                        p.dueño = "_"+player.nombre;
                        Schedulecallback(() => p.dueño = "", 10000);
                    }
                    items_piso.Add(p);
                    player.enviar_inventario();
                }
            }
            if(message.Type == "message") {
                string a_quien = message.GetString(0);
                string mensaje = message.GetString(1);
                if(mensaje[0] == '/') {
                    if(todos_son_admin||is_admin(player)) {
                        comando(player, mensaje);
                        return;
                    }
                }

                mensaje = censurar(mensaje);




                if(a_quien.Length == 0) {
                    Broadcast("message", player.nombre, a_quien, mensaje);
                } else {
                    Player otro = search_player(a_quien);
                    if(otro != null) {
                        otro.Send("message", player.nombre, a_quien, mensaje);
                        player.Send("message", player.nombre, a_quien, mensaje);
                    } else {
                        enviar_mensaje_privado(a_quien, player.nombre, mensaje, player);
                    }
                }

            }
            if(message.Type == "ping") {
                player.Send(message);
            }
            if(message.Type == "pos") {

                VECTOR npos = new VECTOR();
                npos.x = message.GetFloat(0);
                npos.y = message.GetFloat(1);
                if(mapa.testear(npos, player.puede_caminar_sobre_liquidos(this)) && (npos.x != 0 || npos.y != 0) && (npos.x != -999 || npos.y != -999)) {
                    Broadcast("repos", player.nombre, mapa.respawn.x, mapa.respawn.y);
                    player.pos = new VECTOR(mapa.respawn);
                } else {
                    player.pos = npos;
                }



                bool ataque = message.GetBoolean(2);
                string a_quien = message.GetString(3);


                if(!player.mele && player.tiene_laser()) {
                    if(ataque) {
                        for(int i = 0; i < 10; i++)
                            if(player.cont_uso_laser<255)
                                player.cont_uso_laser +=0.3f;
                            else {
                                player.add_efect(new EFECTO(id_efecto.efecto_electricidad, null), 2500, Schedulecallback);  
                            }
                    } else
                        for(int i=0;i<10;i++)
                            if(player.cont_uso_laser > 0)
                                player.cont_uso_laser --;   
                    if(player.cont_uso_laser<0){
                        player.cont_uso_laser=0;
                    }
                }


                if(ataque && !player.mele&&!player.tiene_laser()) {
                    bool tiene_flechas = player.tiene_y_quitar_item(50);
                    if(!tiene_flechas) {
                        ataque = false;
                        a_quien = "";
                    }
                }

                player.angulo = message.GetFloat(4);

                if(ataque) player.ataque = true;


                if(player.tiene_martillo() && player.mele && player.ataque && player.permitir_ataque) {

                    player.permitir_ataque = false;
                    Schedulecallback(() => { player.permitir_ataque = true; }, 350);
                    VECTOR pa = new VECTOR(64, 0);
                    pa.rotate(player.angulo);
                    pa.x += player.pos.x;
                    pa.y += player.pos.y;
                    foreach(Player p in mobs) {
                        if(p == null) continue;
                        if(player.RectBall(p.pos.x, p.pos.y, colisiones[p.skin].x, colisiones[p.skin].y, pa.x, pa.y, 64)) {
                            p.hit(player, player, true, 1, true, this);
                            player.jugadores_afectados_por_martillo.Add(p.nombre);
                        }
                    }
                    if(pvp) {
                        foreach(Player p in Players) {
                            if(p == player || p.is_team(player)) continue;
                            if(player.RectBall(p.pos.x, p.pos.y, colisiones[p.skin].x, colisiones[p.skin].y, pa.x, pa.y, 64)) {
                                p.hit(player, player, true, 1, true, this);
                                player.jugadores_afectados_por_martillo.Add(p.nombre);
                            }
                        }
                    }
                    if(player.jugadores_afectados_por_martillo.Count!=0){
                        player.ultimo_ataque_martillo = pa;
                        Message m = Message.Create("mr");
                        m.Add(pa.x);
                        m.Add(pa.y);
                        m.Add(player.jugadores_afectados_por_martillo.Count);
                        foreach(string str in player.jugadores_afectados_por_martillo) {
                            m.Add(str);
                        }
                        player.Send(m);
                    }
                } else if(player.tiene_lanza() && player.mele && player.ataque && player.permitir_ataque) {

                    player.permitir_ataque = false;
                    Schedulecallback(() => { player.permitir_ataque = true; }, 350);
                    VECTOR pa = new VECTOR(138, 0);
                    pa.rotate(player.angulo);
                    pa.x += player.pos.x;
                    pa.y += player.pos.y;






                    List<Player> pp = new List<Player>();
                    if(pvp){ 
                        foreach(Player p in Players) {
                            if(p == player || p.is_team(player)) continue;
                            if(new VECTOR(p.pos.x - player.pos.x, p.pos.y - player.pos.y).get_magnitude() < 500) {
                                pp.Add(p);
                            }
                        }
                    }

                    foreach(Player p in mobs) {
                        if(p == null) continue;
                        if(new VECTOR(p.pos.x - player.pos.x, p.pos.y - player.pos.y).get_magnitude() < 500) {
                            pp.Add(p);
                        }
                    }
                    List<Player> m = mapa.ray_cast_lanza(player.pos, pa, true, pp.ToArray(), colisiones);




                    if(a_quien.Length != 0) {
                        Player p = search_mob(a_quien);
                        if(p == null && pvp) p = search_player(a_quien);
                        if(p != null) {
                            if(new VECTOR(p.pos.x-player.pos.x, p.pos.y-player.pos.y).get_magnitude() <= 200) {
                                bool ya_esta = false;
                                foreach(Player o in m) {
                                    if(p == o) {
                                        ya_esta = true;
                                        break;
                                    }
                                }
                                if(!ya_esta) 
                                    m.Add(p);                                      
                            }
                        }
                    }




                    foreach(Player p in m) {
                        p.hit(player, player, true, 1, true, this);
                    }



                        

                }else if(a_quien.Length != 0) {
                    player.a_quien = a_quien;
                    Player otro = search_mob(a_quien);
                    if(otro == null && pvp) {
                        otro = search_player(a_quien);
                    }
                    if(otro != null) {
                        /**//**//**//**//**//**//**//*/*//**//**//**/
                        /**//**//**//*seguridad*//**//**//**//**//**/
                        /**//**//**//**//**//**//**//*/*//**//**//**/
                        bool permitir_golpe = true;
                        if(player.mele) {
                            if(new VECTOR(player.pos.x - otro.pos.x, player.pos.y - otro.pos.y).get_magnitude() > 164) {
                                permitir_golpe = false;
                            }
                        } else {

                            if(new VECTOR(player.pos.x - otro.pos.x, player.pos.y - otro.pos.y).get_magnitude() > 1024) {
                                permitir_golpe = false;
                            }
                        }
                        if(player.tiene_efecto(id_efecto.efecto_electricidad)) permitir_golpe = false;
                        /**//**//**//**//**//**//**//**//**//**//**/
                        /**//**//**//*seguridad*//**//**//**//**//**/
                        /**//**//**//**//**//**//**//**//**/
                        if(permitir_golpe) {
                            if(player.permitir_ataque) {
                                player.permitir_ataque = false;
                                Schedulecallback(() => { player.permitir_ataque = true; }, 25);
                                if(!player.mele && player.tiene_repetidora())
                                    otro.hit(player, player, true, 0.3f, true, this);
                                else if(!player.mele && player.tiene_laser())
                                    otro.hit(player, player, true, 0.15f, true, this);
                                else if(!player.mele && player.tiene_ballesta())
                                    otro.hit(player, player, true, 2.5f, true, this);
                                else
                                    otro.hit(player, player, true, 1, true, this);
                            }
                        }
                    }
                }




                player.pos_destino_flecha.x = message.GetFloat(5);
                player.pos_destino_flecha.y = message.GetFloat(6);
                player.mele = message.GetBoolean(7);
                bool tomar_item = message.GetBoolean(8);

                if(tomar_item) {
                    ITEM_PISO item_elegido = null;

                    foreach(ITEM_PISO ite in items_piso) {
                        if((ite.dueño.Length==0|| player.nombre==ite.dueño)&&ite.item.id!=66&&new VECTOR(ite.pos.x - player.pos.x, ite.pos.y - player.pos.y).get_magnitude() < 128) {
                            item_elegido = ite;
                            break;
                        }
                    }


                    if(item_elegido != null) {
                        int id=item_elegido.item.id;
                        item_elegido.item = player.add_item(item_elegido.item);
                        if(item_elegido.item.cantidad <= 0) {
                            items_piso.Remove(item_elegido);
                        }




                        bool item_de_mision=false;
                        int cantidad_de_la_mision=-1;
                        foreach(string str in player.misiones_activas){
                            if(str[0]=='_')continue;
                            Mision m=misiones[str];
                            foreach(ITEM i in m.requisitos){
                                if(i.id==id){
                                    item_de_mision=true;
                                    cantidad_de_la_mision=i.cantidad;
                                    break;
                                }
                            }

                        }
                        if(item_de_mision){
                            int cantidad_adquirida=0;
                            foreach(ITEM i in player.Inventario){
                                if(i.id==id){
                                    cantidad_adquirida+=i.cantidad;
                                }
                            }
                            player.log_de_la_mision=""+cantidad_adquirida+"/"+cantidad_de_la_mision;
                        }


                        player.enviar_inventario();
                    } else {
                        player.probar_monturas = true;
                    }   
                }
            }
            if(message.Type == "name") {
                PlayerIO.BigDB.LoadOrCreate("players", player.ConnectUserId, delegate (DatabaseObject o) {
                    string nombre = message.GetString(0);
                    string contra = message.GetString(1);
                    player.nombre = nombre;
                    o.Set("contra", contra);
                    o.Save();

                    if(!nombre_es_valido(player.nombre) || censurar(player.nombre) != player.nombre)
                        player.banear("bad name", PlayerIO.BigDB,Schedulecallback);

                    if("simple" + nombre != player.ConnectUserId) {
                        PlayerIO.ErrorLog.WriteError("simple" + nombre + "!=" + player.ConnectUserId);
                    }

                });

                //Broadcast("message", "server", "", player.nombre + " se conecto por primera vez");
            }

        }catch(Exception E) {
            PlayerIO.ErrorLog.WriteError(player.ConnectUserId + ": " + message.Type+": " + E.ToString());
        }
    }
    bool nombre_es_valido(string n) {
        if(n[0] == '_') return false;
        foreach(char c in n) {
            if(c == ' ') return false;
        }
        return true;
    }
}