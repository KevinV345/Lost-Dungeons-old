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

public class Player : BasePlayer {
    public List<string> jugadores_afectados_por_martillo = new List<string>();
    public VECTOR ultimo_ataque_martillo = new VECTOR();

    public Dictionary<int, ulong> mobs_eliminados = new Dictionary<int, ulong>();
    public List<string> misiones_activas = new List<string>();

    public int get_porcentaje_de_carga_habilidad(int index) {
        if(mana < mana_de_habilidad(habilidades[index])) return 0;
        double tiempo_recarga_habilidad = (DateTime.Now - tiempo_habilidades[index]).TotalMilliseconds * -1;
        if(tiempo_recarga_habilidad < 0) {
            tiempo_recarga_habilidad = 0;
            tiempo_habilidades[index] = DateTime.Now;
        }
        return 100 - (int)((tiempo_recarga_habilidad / (get_tiempo_de_habilidad(habilidades[index]) * 1000)) * 100);
    }
    public void equipar_montura() {
        switch(item_montura) {
            case 84:
                skin_montura = 3;
                break;
            case 54:
                skin_montura = 91;
                break;
        }
    }
    static public int getMobType(int sk){
        switch(sk){
            case 113:return MobType.Pasivo;
            case 114:return MobType.Neutral;
            case 115:return MobType.Neutral;
        }
        return MobType.Agresivo;
    }
    public int getMobType(){
        return getMobType(skin);
    }
    public bool puede_caminar_sobre_liquidos(GameCode gc) {
        if(skin_montura == 91)
            return true;
        return gc.skin_vuela(skin);
    }
    public bool tiene_laser() {
        foreach(int i in new int[] { 10 })
            if(i == get_skin_arco()) return true;
        return false;
    }
    public bool tiene_repetidora() {
        foreach(int i in new int[] { 11 })
            if(i == get_skin_arco()) return true;
        return false;
    }
    public bool tiene_ballesta() {
        foreach(int i in new int[] { 12 })
            if(i == get_skin_arco()) return true;
        return false;
    }
    public bool tiene_martillo() {
        foreach(int i in new int[] { 10, 13 })
            if(i == get_skin_espada()) return true;
        return false;
    }
    public bool tiene_lanza() {
        foreach(int i in new int[] { 11 })
            if(i == get_skin_espada()) return true;
        return false;
    }
    public float cont_uso_laser = 0;


    public bool validado = false;
    public string string_to_validate;
    public bool probar_monturas = false;

    public bool permitir_ataque = true;
    public List<string> friends = new List<string>();
    public string team = "";
    public string a_quienes_pego_la_ulti = "";
    public List<int> habilidades = (new int[] { -1, -1, -1, -1 }).ToList();
    public List<DateTime> tiempo_habilidades = (new DateTime[] { DateTime.Now, DateTime.Now, DateTime.Now, DateTime.Now }).ToList();
    public List<Player> subditos = new List<Player>();
    public int max_subditos = 3;
    public Player dueño = null;
    public int mana = 0;
    public bool puede_curarse = true;
    public int[] skines = { 0, 1, 2 };
    public EFECTO[] efectos = EFECTO.create_array(30);
    public void log(string str) {
        Send("log", str);
    }
    public void banear(string razon, BigDB b, Func<Action, int, PlayerIO.GameLibrary.Timer> Schedulecallback) {
        b.LoadOrCreate("players", ConnectUserId, delegate (DatabaseObject o) {
            o.Set("ban", razon);
            o.Save();
            Send("disconect_reason", "you are banned: " + razon);

            Schedulecallback(() => { Disconnect(); }, 1000);
        });
    }

    public List<ITEM> Inventario = new List<ITEM>();
    public int max_items = 115;
    public string nombre = "", a_quien = "";
    public float angulo = 0;

    public bool tiene_efecto(int id) {
        foreach(EFECTO e in efectos) {
            if(e.id == id) return true;
        }
        return false;
    }
    int custom_vel = -1;
    public int mob_vel = 4;
    public int vel() {
        if(dueño != null) return (int)(dueño.vel() * 0.8);
        if(custom_vel != -1) return custom_vel;
        bool congelado = false;
        foreach(EFECTO e in efectos) {
            if(e.id == id_efecto.efecto_electricidad) return 0;
            if(e.id == id_efecto.efecto_hielo) {
                congelado = true;
                break;
            }
        }
        int r = is_mob ? mob_vel : 6;
        if(congelado) r /= 2;
        if(skin_montura != -1) {
            if(skin_montura != 91)
                r += 2;
        }
        return r;
    }
    public VECTOR pos = new VECTOR();
    public VECTOR pos_destino_flecha = new VECTOR(0, 0);
    public bool ataque = false, mele = false;
    public bool _vivo = true;
    public bool get_vivo() {
        return _vivo;
    }
    public void set_vivo(bool v) {
        _vivo = v;
    }


    public int skin = 0;

    public int modificador_espada = -1;
    public int modificador_arco = -1;
    public int espada = 10;
    public int arco = 0;
    public int casco = -1;
    public int armadura = -1;
    public int escudo = -1;
    public int item_montura = -1;

    public int m_espada = 0;
    public int m_arco = 0;
    public int m_casco = -1;
    public int m_armadura = -1;
    public int m_escudo = -1;
    public bool mostrar_armadura = true;

    public int skin_montura = -1;

    public int get_level_espada() {
        if(is_mob) return m_espada;
        switch(espada) {
            case 10: return 0;
            case 11: return 1;
            case 12: return 2;
            case 13: return 3;
            case 14: return 4;
            case 15: return 5;
            case 16: return 6;
            case 17: return 7;
            case 18: return 8;
            case 19: return 9;
            case 78: return 5;
            case 82: return 5;
            case 83: return 5;
        }
        Console.WriteLine("no level espada");
        return -1;
    }
    public int get_level_arco() {
        if(is_mob) return m_arco;
        switch(arco) {
            case 0: return 0;
            case 1: return 1;
            case 2: return 2;
            case 3: return 3;
            case 4: return 4;
            case 5: return 5;
            case 6: return 6;
            case 7: return 7;
            case 8: return 8;
            case 9: return 9;
            case 79: return 5;
            case 80: return 5;
            case 81: return 5;
        }
        Console.WriteLine("no level arco");
        return -1;
    }
    public int get_skin_espada() {
        if(is_mob) return m_espada;
        switch(espada) {
            case 10: return 0;
            case 11: return 1;
            case 12: return 2;
            case 13: return 3;
            case 14: return 4;
            case 15: return 5;
            case 16: return 6;
            case 17: return 7;
            case 18: return 8;
            case 19: return 9;
            case 78: return 10;
            case 82: return 11;
            case 83: return 12;
        }
        return -1;
    }
    public int get_skin_arco() {
        if(is_mob) return m_arco;
        switch(arco) {
            case 0: return 0;
            case 1: return 1;
            case 2: return 2;
            case 3: return 3;
            case 4: return 4;
            case 5: return 5;
            case 6: return 6;
            case 7: return 7;
            case 8: return 8;
            case 9: return 9;
            case 79: return 10;
            case 80: return 11;
            case 81: return 12;
        }
        return -1;
    }
    public int get_skin_casco() {
        if(is_mob) return m_casco;
        switch(casco) {
            case 30: return 0;
            case 31: return 1;
            case 32: return 2;
            case 33: return 3;
            case 34: return 4;
            case 35: return 5;
            case 36: return 6;
            case 37: return 7;
            case 38: return 8;
            case 39: return 9;
        }
        return -1;
    }
    public int get_skin_armadura() {
        if(is_mob) return m_armadura;
        switch(armadura) {
            case 40: return 0;
            case 41: return 1;
            case 42: return 2;
            case 43: return 3;
            case 44: return 4;
            case 45: return 5;
            case 46: return 6;
            case 47: return 7;
            case 48: return 8;
            case 49: return 9;
        }
        return -1;
    }
    public int get_skin_escudo() {
        if(is_mob) return m_escudo;
        switch(escudo) {
            case 20: return 0;
            case 21: return 1;
            case 22: return 2;
            case 23: return 3;
            case 24: return 4;
            case 25: return 5;
            case 26: return 6;
            case 27: return 7;
            case 28: return 8;
            case 29: return 9;
        }
        return -1;
    }


    public int vida = 10;
    public ulong xp = 0;
    public ulong axp = 0;
    public bool is_mob = false;

    public void enviar_skines() {
        Message m = Message.Create("skines");
        m.Add(skines.Length);
        foreach(int s in skines) {
            m.Add(s);
        }
        Send(m);
    }
    public void enviar_misiones_activas() {
        Message m = Message.Create("misiones_activas");
        m.Add(misiones_activas.Count);
        foreach(string s in misiones_activas) {
            m.Add(s);
        }
        Send(m);
    }
    public void enviar_amigos(BigDB b) {
        Message m = Message.Create("clear_friends");
        Send(m);
        foreach(string s in friends) {
            b.LoadOrCreate("players", s, delegate (DatabaseObject o) {
                Message me = Message.Create("friend");
                me.Add(o.GetString("name", "player"));
                me.Add(o.GetBool("online", false));
                Send(me);
            });
        }
    }
    public void try_add_efect(EFECTO efect, int time, Func<Action, int, PlayerIO.GameLibrary.Timer> Schedulecallback) {
        if(
            !tiene_efecto(id_efecto.efecto_invencibilidad) &&
            !tiene_efecto(id_efecto.efecto_inversion_de_danio) &&
            !tiene_efecto(id_efecto.efecto_reflexion_de_danio)
            ) add_efect(efect, time, Schedulecallback);
    }
    public void add_efect(EFECTO efect, int time, Func<Action, int, PlayerIO.GameLibrary.Timer> Schedulecallback) {

        List<EFECTO> efectos_a_borrar = new List<EFECTO>();
        foreach(EFECTO e in efectos) {
            if(e.id == efect.id) {
                efectos_a_borrar.Add(e);
            }
        }
        foreach(EFECTO e in efectos_a_borrar) {
            if(e.timeref != null) {
                e.timeref.Stop();
            }
            e.id = -1;
        }
        for(int i = 0; i < efectos.Length; i++) {
            if(efectos[i].id == -1) {
                efectos[i] = efect;
                break;
            }
        }

        efect.timeref = Schedulecallback(delegate () {

            efect.id = -1;

        }, time);

    }

    public void enviar_habilidades() {
        Send("habilidades", habilidades[0], habilidades[1], habilidades[2], habilidades[3]);
    }
    public void enviar_inventario() {
        List<ITEM> items_a_borrar = new List<ITEM>();
        Message m = Message.Create("inventario");
        lock(Inventario) {
            foreach(ITEM ite in Inventario) {
                if(ite.cantidad <= 0) {
                    items_a_borrar.Add(ite);
                }
            }
            foreach(ITEM ite in items_a_borrar) {
                Inventario.Remove(ite);
            }
            m.Add(Inventario.Count);
            foreach(ITEM i in Inventario) {
                m.Add(i.id);
                m.Add(i.cantidad);
                m.Add(i.modificador);
            }
        }
        Send(m);
    }
    double cbrt(ulong v) {
        return Math.Pow(v, (double)1 / 3);
    }
    int xp_to_level(ulong xp) {
        return (int)cbrt((xp) * 5 / 4) + 1;
    }
    ulong level_to_xp(int level) {
        return (ulong)(4 * Math.Pow(level, 3)) / 5;
    }


    public int get_level() {
        return xp_to_level(xp);
    }
    public void set_level(int level_) {
        xp = level_to_xp(level_);
    }
    public List<Player> my_team = new List<Player>();
    public bool is_team(Player p) {
        foreach(Player pp in my_team) {
            if(pp == p) return true;
        }
        return false;
    }
    public string GetMisionLog(string mision,GameCode gc){
        string r="";

        Mision m=gc.misiones[mision];
        foreach(ITEM i in m.requisitos){
            r+="#2>[buscar] [item_"+i.id+"]:#3 ";
            int cantidad_de_la_mision=i.cantidad;
            int cantidad_adquirida=0;
            foreach(ITEM ite in Inventario){
                if(ite.id==i.id){
                    cantidad_adquirida+=ite.cantidad;
                }
            }
            r+=""+cantidad_adquirida+"/"+cantidad_de_la_mision+"\n";
        }
        if(mobs_eliminados.ContainsKey(m.id_mobs_objetivo)){
            
            r+="#2>[eliminar] "+gc.datos_enemigos[m.id_mobs_objetivo].nombre+": #3"+mobs_eliminados[m.id_mobs_objetivo] + "/" + m.cantidad_mobs_objetivo+"\n";
        }

        return r;
    }
    public void subir_xp(Player que_elimino, float modificador = 1.0f) {
        if(que_elimino.getMobType()!=MobType.Agresivo)return;
        if(dueño != null) {
            dueño.subir_xp(que_elimino);
            return;
        }
        if(is_mob) return;
        int a_level = get_level();
        xp += (ulong)Math.Ceiling(que_elimino.get_level() * (is_boss(que_elimino.skin) ? 30 : 3) * modificador);
        if(modificador != 0.25f) foreach(Player p in my_team) {
                p.subir_xp(que_elimino, 0.25f);
            }


        if(a_level != get_level()) {
            vida = get_vida_max();
        }
    }
    public int vida_max_mob = 10;
    public int get_vida_max() {
        if(is_mob) return vida_max_mob;

        return 10 * (get_level());
    }
    public int get_mana_max() {
        int r = 4 + (get_level() / 10);
        if(r > 15) r = 15;
        return r;
    }
    public int get_tiempo_de_habilidad(int habilidad) {
        switch(habilidad) {
            case id_hability.espadas:
                return 15;
            case id_hability.bola_de_fuego:
                return 1;
            case id_hability.torreta:
                return 1;
            case id_hability.teletransportacion:
                return 1;
            case id_hability.zona_fuego:
                return 5;
            case id_hability.invoca_dragon:
                return 1;
            case id_hability.invoca_ovni:
                return 1;
            case id_hability.mina:
                return 1;
            case id_hability.dardos_veneno:
                return 1;
            case id_hability.campo_fuerza_reflexion:
                return 20;
            case id_hability.campo_fuerza_invencibilidad:
                return 15;
            case id_hability.campo_fuerza_inversion:
                return 20;
            case id_hability.flechas_perseguidoras:
                return 1;
            case id_hability.curacion:
                return 15;
        }
        return -1;
    }
    public int mana_de_habilidad(int habilidad) {
        switch(habilidad) {
            case id_hability.espadas:
                return 1;
            case id_hability.bola_de_fuego:
                return 2;
            case id_hability.torreta:
                return 2;
            case id_hability.teletransportacion:
                return 1;
            case id_hability.zona_fuego:
            case id_hability.invoca_dragon:
            case id_hability.invoca_ovni:
                return 6;
            case id_hability.mina:
                return 1;
            case id_hability.dardos_veneno:
                return 3;
            case id_hability.campo_fuerza_reflexion:
                return 4;
            case id_hability.campo_fuerza_invencibilidad:
                return 2;
            case id_hability.campo_fuerza_inversion:
                return 4;
            case id_hability.flechas_perseguidoras:
                return 1;
            case id_hability.curacion:
                return 2;
        }
        return -1;
    }
    public void use_hability(int index, GameCode gc) {
        if(index > 3) return;
        if(index < 0) return;
        int cantidad_de_mana_necesaria = mana_de_habilidad(habilidades[index]);
        if(cantidad_de_mana_necesaria == -1) {
            Console.WriteLine("la habilidad " + habilidades[index] + " no tiene una cantidad de mana valida");
            return;
        }
        if(mana < cantidad_de_mana_necesaria) return;

        int tiempo_para_volver_usar_la_habilidad = get_tiempo_de_habilidad(habilidades[index]);


        switch(habilidades[index]) {
            case id_hability.invoca_dragon:
                gc.add_mob(gc.mapa.get_tile_pos(pos).multiply(64), false, 13, get_level(), gc.datos_enemigos[13].nombre, gc.datos_enemigos[13].danio, gc.datos_enemigos[13].defensa, this, gc.datos_enemigos[13].velata, gc.datos_enemigos[13].vida, gc.datos_enemigos[13].vel);
                mana -= cantidad_de_mana_necesaria;
                tiempo_habilidades[index] = DateTime.Now.AddSeconds(tiempo_para_volver_usar_la_habilidad);
                break;
            case id_hability.invoca_ovni:
                gc.add_mob(gc.mapa.get_tile_pos(pos).multiply(64), false, 31, get_level(), gc.datos_enemigos[31].nombre, gc.datos_enemigos[31].danio, gc.datos_enemigos[31].defensa, this, gc.datos_enemigos[31].velata, gc.datos_enemigos[31].vida, gc.datos_enemigos[31].vel);
                mana -= cantidad_de_mana_necesaria;
                tiempo_habilidades[index] = DateTime.Now.AddSeconds(tiempo_para_volver_usar_la_habilidad);
                break;


            case id_hability.espadas:
                if(tiene_efecto(id_efecto.efecto_espadas)) return;
                add_efect(new EFECTO(id_efecto.efecto_espadas, this), 10000, gc.Schedulecallback);
                mana -= cantidad_de_mana_necesaria;
                tiempo_habilidades[index] = DateTime.Now.AddSeconds(tiempo_para_volver_usar_la_habilidad);
                break;
            case id_hability.campo_fuerza_reflexion:
                if(tiene_efecto(id_efecto.efecto_reflexion_de_danio)) return;
                add_efect(new EFECTO(id_efecto.efecto_reflexion_de_danio, this), 10000, gc.Schedulecallback);
                mana -= cantidad_de_mana_necesaria;
                tiempo_habilidades[index] = DateTime.Now.AddSeconds(tiempo_para_volver_usar_la_habilidad);
                break;
            case id_hability.campo_fuerza_invencibilidad:
                if(tiene_efecto(id_efecto.efecto_invencibilidad)) return;
                add_efect(new EFECTO(id_efecto.efecto_invencibilidad, this), 10000, gc.Schedulecallback);
                mana -= cantidad_de_mana_necesaria;
                tiempo_habilidades[index] = DateTime.Now.AddSeconds(tiempo_para_volver_usar_la_habilidad);
                break;
            case id_hability.campo_fuerza_inversion:
                if(tiene_efecto(id_efecto.efecto_inversion_de_danio)) return;
                add_efect(new EFECTO(id_efecto.efecto_inversion_de_danio, this), 10000, gc.Schedulecallback);
                mana -= cantidad_de_mana_necesaria;
                tiempo_habilidades[index] = DateTime.Now.AddSeconds(tiempo_para_volver_usar_la_habilidad);
                break;
            case id_hability.curacion:
                if(tiene_efecto(id_efecto.efecto_curacion)) return;
                add_efect(new EFECTO(id_efecto.efecto_curacion, this), 10000, gc.Schedulecallback);
                mana -= cantidad_de_mana_necesaria;
                tiempo_habilidades[index] = DateTime.Now.AddSeconds(tiempo_para_volver_usar_la_habilidad);
                break;


            case id_hability.torreta:
                int skin_torreta = 14;
                //add_mob(VECTOR pos, bool mele, int skin, int level, string name, int arma, int casco, int armadura, int escudo, Player dueño)
                gc.add_mob(gc.mapa.get_tile_pos(pos).multiply(64), false, skin_torreta, get_level(), gc.datos_enemigos[skin_torreta].nombre, gc.datos_enemigos[skin_torreta].danio, gc.datos_enemigos[skin_torreta].defensa, this, gc.datos_enemigos[skin_torreta].velata, gc.datos_enemigos[skin_torreta].vida, gc.datos_enemigos[skin_torreta].vel);
                mana -= cantidad_de_mana_necesaria;
                tiempo_habilidades[index] = DateTime.Now.AddSeconds(tiempo_para_volver_usar_la_habilidad);
                break;



            case id_hability.flechas_perseguidoras:
                List<Player> players_que_pego = new List<Player>();
                if(gc.pvp) {
                    foreach(Player p in gc.Players) {
                        if(p == this) continue;
                        if(new VECTOR(p.pos.x - pos.x, p.pos.y - pos.y).get_magnitude() < 512) {
                            if(gc.mapa.ray_cast(pos, p.pos, true)) {
                                if(players_que_pego.Count < 3) {
                                    players_que_pego.Add(p);
                                } else {
                                    for(int i = 0; i < players_que_pego.Count; i++) {
                                        if(new VECTOR(pos.x - players_que_pego[i].pos.x, pos.y - players_que_pego[i].pos.y).get_magnitude() > new VECTOR(pos.x - p.pos.x, pos.y - p.pos.y).get_magnitude()) {
                                            players_que_pego[i] = p;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                foreach(Player p in gc.mobs) {
                    if(p == null || !p.get_vivo() || p.vida<=0) continue;
                    if(p.dueño != null) continue;
                    if(new VECTOR(p.pos.x - pos.x, p.pos.y - pos.y).get_magnitude() < 512) {
                        if(gc.mapa.ray_cast(pos, p.pos, true)) {
                            if(players_que_pego.Count < 3) {
                                players_que_pego.Add(p);
                            } else {
                                for(int i = 0; i < players_que_pego.Count; i++) {
                                    if(new VECTOR(pos.x - players_que_pego[i].pos.x, pos.y - players_que_pego[i].pos.y).get_magnitude() > new VECTOR(pos.x - p.pos.x, pos.y - p.pos.y).get_magnitude()) {
                                        players_que_pego[i] = p;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }

                a_quienes_pego_la_ulti = "";
                foreach(Player p in players_que_pego) {
                    p.hit(this, this, false, 5, false, gc);
                    a_quienes_pego_la_ulti += p.nombre + ">";
                }
                if(a_quienes_pego_la_ulti.Length != 0) {
                    mana -= cantidad_de_mana_necesaria;
                    tiempo_habilidades[index] = DateTime.Now.AddSeconds(tiempo_para_volver_usar_la_habilidad);
                }
                break;
            case id_hability.dardos_veneno:


                players_que_pego = new List<Player>();
                if(gc.pvp) {
                    foreach(Player p in gc.Players) {
                        if(p == this) continue;
                        if(new VECTOR(p.pos.x - pos.x, p.pos.y - pos.y).get_magnitude() < 512) {
                            if(gc.mapa.ray_cast(pos, p.pos, true)) {
                                if(players_que_pego.Count < 3) {
                                    players_que_pego.Add(p);
                                } else {
                                    for(int i = 0; i < players_que_pego.Count; i++) {
                                        if(new VECTOR(pos.x - players_que_pego[i].pos.x, pos.y - players_que_pego[i].pos.y).get_magnitude() > new VECTOR(pos.x - p.pos.x, pos.y - p.pos.y).get_magnitude()) {
                                            players_que_pego[i] = p;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                foreach(Player p in gc.mobs) {
                    if(p == null || !p.get_vivo() || p.vida<=0) continue;
                    if(p.dueño != null) continue;
                    if(new VECTOR(p.pos.x - pos.x, p.pos.y - pos.y).get_magnitude() < 512) {
                        if(gc.mapa.ray_cast(pos, p.pos, true)) {
                            if(players_que_pego.Count < 3) {
                                players_que_pego.Add(p);
                            } else {
                                for(int i = 0; i < players_que_pego.Count; i++) {
                                    if(new VECTOR(pos.x - players_que_pego[i].pos.x, pos.y - players_que_pego[i].pos.y).get_magnitude() > new VECTOR(pos.x - p.pos.x, pos.y - p.pos.y).get_magnitude()) {
                                        players_que_pego[i] = p;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }

                a_quienes_pego_la_ulti = "";
                foreach(Player p in players_que_pego) {
                    p.hit(this, this, false, 5, false, gc);
                    p.try_add_efect(new EFECTO(id_efecto.efecto_veneno, this), 10000, gc.Schedulecallback);
                    a_quienes_pego_la_ulti += p.nombre + "<";
                }
                if(a_quienes_pego_la_ulti.Length != 0) {
                    mana -= cantidad_de_mana_necesaria;
                    tiempo_habilidades[index] = DateTime.Now.AddSeconds(tiempo_para_volver_usar_la_habilidad);
                }
                break;
            case id_hability.bola_de_fuego:





                players_que_pego = new List<Player>();
                if(gc.pvp) {
                    foreach(Player p in gc.Players) {
                        if(p == this) continue;
                        if(new VECTOR(p.pos.x - pos.x, p.pos.y - pos.y).get_magnitude() < 512) {
                            if(gc.mapa.ray_cast(pos, p.pos, true)) {
                                if(players_que_pego.Count < 3) {
                                    players_que_pego.Add(p);
                                } else {
                                    for(int i = 0; i < players_que_pego.Count; i++) {
                                        if(new VECTOR(pos.x - players_que_pego[i].pos.x, pos.y - players_que_pego[i].pos.y).get_magnitude() > new VECTOR(pos.x - p.pos.x, pos.y - p.pos.y).get_magnitude()) {
                                            players_que_pego[i] = p;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                foreach(Player p in gc.mobs) {
                    if(p == null || !p.get_vivo() || p.vida<=0) continue;
                    if(p.dueño != null) continue;
                    if(new VECTOR(p.pos.x - pos.x, p.pos.y - pos.y).get_magnitude() < 512) {
                        if(gc.mapa.ray_cast(pos, p.pos, true)) {
                            if(players_que_pego.Count < 1) {
                                players_que_pego.Add(p);
                            } else {
                                for(int i = 0; i < players_que_pego.Count; i++) {
                                    if(new VECTOR(pos.x - players_que_pego[i].pos.x, pos.y - players_que_pego[i].pos.y).get_magnitude() > new VECTOR(pos.x - p.pos.x, pos.y - p.pos.y).get_magnitude()) {
                                        players_que_pego[i] = p;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }

                a_quienes_pego_la_ulti = "";
                foreach(Player p in players_que_pego) {
                    p.hit(this, this, false, 8, false, gc);
                    p.try_add_efect(new EFECTO(id_efecto.efecto_fuego, this), 10000, gc.Schedulecallback);
                    a_quienes_pego_la_ulti += p.nombre;
                }
                if(a_quienes_pego_la_ulti.Length != 0) {
                    mana -= cantidad_de_mana_necesaria;
                    tiempo_habilidades[index] = DateTime.Now.AddSeconds(tiempo_para_volver_usar_la_habilidad);
                }
                break;


            case id_hability.mina:
                //add_mob(VECTOR pos, bool mele, int skin, int level, string name, int arma, int casco, int armadura, int escudo, Player dueño)
                gc.add_mob(gc.mapa.get_tile_pos(pos).multiply(64), false, 15, get_level(), gc.datos_enemigos[15].nombre, gc.datos_enemigos[15].danio, gc.datos_enemigos[15].defensa, this, gc.datos_enemigos[15].velata, gc.datos_enemigos[15].vida, gc.datos_enemigos[15].vel);
                mana -= cantidad_de_mana_necesaria;
                tiempo_habilidades[index] = DateTime.Now.AddSeconds(tiempo_para_volver_usar_la_habilidad);
                break;
            default:
                Console.WriteLine("el jugador " + ConnectUserId + " uso la habilidad " + habilidades[index] + " pero no se conoce");
                break;
        }
    }
    public float mob_danio = 1;
    float get_danio() {
        if(dueño != null) {
            if(skin == 13) {
                return 1;
            }
            if(skin == 31) {
                return 0.3f;
            }
        }
        if(is_mob) return mob_danio;
        int r = 0;
        if(mele) {
            r += (get_level_espada() + 1) * 10;
        } else {
            r += (get_level_arco() + 1) * 5;
        }
        return r;
    }
    public int mob_defense = 1;
    public int get_defense() {
        if(is_mob) return mob_defense;
        int r = 0;
        if(mele) {
            r += ((get_skin_casco() + 2) + ((get_skin_escudo() + 2) * 4) + (get_skin_armadura() + 2)) * 2;
        } else {
            r += ((get_skin_casco() + 2) + (get_skin_armadura() + 2)) * 2;
        }
        return r;
    }
    bool ataque_electrico_cargado = true;
    public EFECTO get_efect(Func<int, int, int> random, Func<Action, int, PlayerIO.GameLibrary.Timer> Schedulecallback) {
        if(!is_mob) {
            if(mele) {
                if(modificador_espada == 85) return new EFECTO(id_efecto.efecto_veneno, this);
                if(modificador_espada == 86) return new EFECTO(id_efecto.efecto_fuego, this);
                if(modificador_espada == 87) return new EFECTO(id_efecto.efecto_hielo, this);

                if(get_skin_espada() == 6) return new EFECTO(id_efecto.efecto_fuego, this);
                if(get_skin_espada() == 7) return new EFECTO(id_efecto.efecto_hielo, this);
                if(get_skin_espada() == 8) return new EFECTO(id_efecto.efecto_veneno, this);
                if((get_skin_espada() == 9 || modificador_espada == 88) && ataque_electrico_cargado) {
                    ataque_electrico_cargado = false;
                    Schedulecallback(() => ataque_electrico_cargado = true, 5000);
                    return new EFECTO(id_efecto.efecto_electricidad, this);
                }
            } else {
                if(modificador_arco == 85) return new EFECTO(id_efecto.efecto_veneno, this);
                if(modificador_arco == 86) return new EFECTO(id_efecto.efecto_fuego, this);
                if(modificador_arco == 87) return new EFECTO(id_efecto.efecto_hielo, this);

                if(get_skin_arco() == 6) return new EFECTO(id_efecto.efecto_fuego, this);
                if(get_skin_arco() == 7) return new EFECTO(id_efecto.efecto_hielo, this);
                if(get_skin_arco() == 8) return new EFECTO(id_efecto.efecto_veneno, this);
                if((get_skin_arco() == 9 || modificador_arco == 88) && ataque_electrico_cargado) {
                    ataque_electrico_cargado = false;
                    Schedulecallback(() => ataque_electrico_cargado = true, 5000);
                    return new EFECTO(id_efecto.efecto_electricidad, this);
                }
            }
        }

        if(skin == 19 || skin == 21 || skin == 32) return new EFECTO(id_efecto.efecto_hielo, this);
        if(random(0, 11) == 0) if(skin == 25) return new EFECTO(id_efecto.efecto_veneno, this);
        if(skin == 104) return new EFECTO(id_efecto.efecto_veneno, this);
        if(random(0, 21) == 0) if(skin == 24) return new EFECTO(id_efecto.efecto_veneno, this);
        if(skin == 13) return new EFECTO(id_efecto.efecto_fuego, this);
        return null;
    }
    public void show_dps(Func<Action, int, PlayerIO.GameLibrary.Timer> Schedulecallback, Player p) {
        p.log(nombre + " dps:" + daño_hecho);
        daño_hecho = 0;
        Schedulecallback(() => show_dps(Schedulecallback, p), 1000);

    }
    public float get_espinas() {
        float r = 0;
        if(get_skin_casco() == 5) r += 0.2f;
        if(get_skin_armadura() == 5) r += 0.2f;
        if(mele) {
            if(get_skin_escudo() == 5) r += 0.2f;
            if(get_skin_espada() == 5) r += 0.2f;
        } else {

            if(get_skin_arco() == 5) r += 0.2f;
        }

        return r;
    }
    public string log_de_la_mision = "";
    public int daño_hecho = 0;
    public void hit(Player otro, Player otro_xp, bool add_efects, float modificador, bool usar_weapon, GameCode gc, int danio_personalizado = -1) {
        if(otro == dueño) return;
        if(is_team(otro)) return;
        foreach(Player subdito in subditos) {
            if(otro == subdito) return;
        }
        if(dueño != null) return;

        if(vida <= 0) return;
        int danio = (int)(Math.Ceiling((float)((float)otro.get_level() * (usar_weapon ? otro.get_danio() : 1.0f)) / get_defense()) * modificador);
        if(danio_personalizado != -1) danio = danio_personalizado;
        if(danio == 0) return;

        float espinas = get_espinas();

        if(espinas != 0f) {
            if(otro.get_espinas() == 0f && !otro.tiene_efecto(id_efecto.efecto_reflexion_de_danio))
                otro.hit(this, this, false, 1, false, gc, (int)Math.Floor(danio * espinas));
        }

        foreach(EFECTO e in efectos) {
            if(e.id == id_efecto.efecto_invencibilidad) {
                return;
            }
            if(e.id == id_efecto.efecto_inversion_de_danio) {
                vida += danio;
                if(vida > get_vida_max()) vida = get_vida_max();
                return;
            }
            if(e.id == id_efecto.efecto_reflexion_de_danio) {
                if(!otro.tiene_efecto(id_efecto.efecto_reflexion_de_danio))
                    otro.hit(otro, this, false, 1, true, gc);
                return;
            }
        }

        int a_vida = vida;
        /**//**//**//**//**//**//**//**//**//**//**/
        /**//**//**//**//**//*danio*//**//**//**//**/
        if(add_efects) {
            EFECTO e = otro.get_efect(gc.random, gc.Schedulecallback);
            if(e != null) {
                add_efect(e, e.id == id_efecto.efecto_electricidad ? 1000 : 10000, gc.Schedulecallback);
            }
        }



        /**//**//**//**//**//*danio*//**//**//**//**/
        /**//**//**//**//**//**//**//**//**//**//**/

        vida -= danio;
        otro.daño_hecho += a_vida - vida;
        if(getMobType()==MobType.Neutral){
            Objetivo = otro_xp;
            asustar_mob_cercanos(gc);
        }
        else if(getMobType()==MobType.Pasivo){
            Atacador=otro;
            asustar_mob_cercanos(gc);
        }
        else if(Objetivo == null) {
            Objetivo = otro_xp;
        } else if(gc.random(0, 10) == 0) {
            if(new VECTOR(pos.x - otro_xp.pos.x, pos.y - otro_xp.pos.y).get_magnitude() < new VECTOR(pos.x - Objetivo.pos.x, pos.y - Objetivo.pos.y).get_magnitude()) {
                Objetivo = otro_xp;
            }
        }
        if(vida <= 0 && is_mob) {
            vida = 0;
            if(a_vida > 0) {
                otro_xp.subir_xp(this);
                if(otro_xp.mobs_eliminados.ContainsKey(skin)) {
                    otro_xp.mobs_eliminados[skin]++;
                    ulong cantidad_mobs_objetivo = 1;
                    foreach(string s in otro_xp.misiones_activas) {
                        if(gc.misiones.ContainsKey(s)) {
                            if(gc.misiones[s].id_mobs_objetivo == skin) {
                                if(cantidad_mobs_objetivo < gc.misiones[s].cantidad_mobs_objetivo)
                                    cantidad_mobs_objetivo = gc.misiones[s].cantidad_mobs_objetivo;
                            }
                        }
                    }

                    otro_xp.log_de_la_mision = otro_xp.mobs_eliminados[skin] + "/" + cantidad_mobs_objetivo;
                }

                ITEM_PISO item = new ITEM_PISO(otro_xp);
                item.item.id = -1;
                if(skin == 83) {
                    VECTOR tp = gc.mapa.get_tile_pos(pos);
                    VECTOR pos1 = new VECTOR(tp).multiply(64);
                    VECTOR pos2 = new VECTOR(tp).multiply(64);

                    if(!gc.mapa.solid((int)tp.x - 1, (int)tp.y, false) && !gc.mapa.solid((int)tp.x + 1, (int)tp.y, false)) {
                        pos1.x -= 32;
                        pos2.x += 32;
                    } else
                    if(!gc.mapa.solid((int)tp.x, (int)tp.y - 1, false) && !gc.mapa.solid((int)tp.x, (int)tp.y + 1, false)) {
                        pos1.y -= 32;
                        pos2.y += 32;
                    }

                    mob_data d1 = gc.datos_enemigos[84];
                    gc.add_mob(pos1, gc.random(1, 101) <= d1.mele, 84, d1.level, d1.nombre, d1.danio, d1.defensa, null, d1.velata, d1.vida, d1.vel);
                    d1 = gc.datos_enemigos[12];
                    gc.add_mob(pos2, gc.random(1, 101) <= d1.mele, 12, d1.level, d1.nombre, d1.danio, d1.defensa, null, d1.velata, d1.vida, d1.vel);

                }
                bool mision=false;
                switch(skin) {
                    
                    
                    case 104:


                        if(gc.random(0,4)==0){
                            item = new ITEM_PISO(otro_xp);
                            item.item.id = 56;
                            item.item.cantidad=gc.random(1, 4);
                            mision=true;
                        }else goto default;

                        break;
                    
                    
                    case 25:
                        foreach(string s in otro_xp.misiones_activas){
                            if(s=="misionTela"){
                                if(gc.random(0,2)==0){
                                    item = new ITEM_PISO(otro_xp);
                                    item.item.id = 55;
                                    item.item.cantidad=gc.random(1, 4);
                                    mision=true;
                                }
                                break;
                            }
                        }
                        if(!mision)goto default;
                        break;




                    case 20:
                    case 21:/*slimy*/
                        item = new ITEM_PISO(otro_xp);
                        item.item.id = 66;
                        item.item.cantidad = (get_level() * gc.random(3, 6)) * 50;

                        break;


                    case 22:/*cactus*/
                        item = new ITEM_PISO(otro_xp);
                        switch(gc.random(0, 5)) {
                            case 0: item.item.id = 5; break;
                            case 1: item.item.id = 15; break;
                            case 2: item.item.id = 25; break;
                            case 3: item.item.id = 35; break;
                            case 4: item.item.id = 45; break;

                        }
                        item.item.cantidad = 1;
                        break;
                    case 28:/*golem*/
                        item = new ITEM_PISO(otro_xp);
                        switch(gc.random(0, 6)) {
                            case 0: item.item.id = 6; break;
                            case 1: item.item.id = 16; break;
                            case 2: item.item.id = 26; break;
                            case 3: item.item.id = 36; break;
                            case 4: item.item.id = 46; break;
                            case 5: item.item.id = 75; break;

                        }
                        item.item.cantidad = 1;
                        break;
                    case 13:
                        if(gc.random(0, 100) == 0) {
                            item = new ITEM_PISO(otro_xp);
                            item.item.id = 76;
                            item.item.cantidad = 1;
                            break;
                        } else
                            goto default;
                    default:
                        if(gc.random(0, 4) == 0) {
                            item = new ITEM_PISO(otro_xp);
                            item.item.id = 66;
                            item.item.cantidad = (get_level() * gc.random(1, 4)) * 5;
                        }
                        break;

                }
                if(item.item.id != -1) {
                    item.pos.x = pos.x;
                    item.pos.y = pos.y;
                    gc.Schedulecallback(() => item.dueño = "", 10000);
                    gc.items_piso.Add(item);
                }
            }
        }
    }
    public static int get_max_stack_of_item_by_id(int id) {
        switch(id) {
            case 50:
            case 51:
            case 52:
            case 55:
            case 56:
                return 512;
            case 66:
                return 99999;
        }
        return 1;
    }

    public bool tiene_espacio_para(ITEM ite_) {
        ITEM ite = new ITEM();
        ite.id = ite_.id;
        ite.cantidad = ite_.cantidad;

        lock(Inventario) {
            for(int i = 0; i < Inventario.Count; i++) {
                if(Inventario[i].id == ite.id) {
                    if(Inventario[i].cantidad < get_max_stack_of_item_by_id(ite.id)) {
                        ite.cantidad -= get_max_stack_of_item_by_id(ite.id) - Inventario[i].cantidad;
                    }
                }
            }
            for(int i = Inventario.Count; i < max_items; i++) {
                ite.cantidad -= get_max_stack_of_item_by_id(ite.id);
            }
        }

        return ite.cantidad <= 0;
    }
    public ITEM add_item(ITEM ite) {
        lock(Inventario) {
            for(int i = 0; i < Inventario.Count; i++) {
                if(ite.id == Inventario[i].id) {
                    while(Inventario[i].cantidad < get_max_stack_of_item_by_id(Inventario[i].id)) {
                        if(ite.cantidad == 0) break;
                        Inventario[i].cantidad++;
                        ite.cantidad--;
                    }
                }
            }
            if(ite.cantidad != 0 && Inventario.Count < max_items) {
                Inventario.Add(new ITEM(ite.id, 0, ite.modificador));
                return add_item(ite);
            }
        }
        return ite;
    }

    public bool tiene_y_quitar_cantidad_item(int ite_id, int cantidad) {
        int cantidad_encontrada = 0;
        lock(Inventario) {
            foreach(ITEM i in Inventario) {
                if(i.id == ite_id && i.cantidad >= 0) {
                    cantidad_encontrada += i.cantidad;
                    if(cantidad_encontrada >= cantidad) break;
                }
            }
        }
        if(cantidad_encontrada >= cantidad) {
            for(int i = 0; i < cantidad; i++) {
                tiene_y_quitar_item(ite_id);
            }
            return true;
        }

        return false;
    }
    public bool tiene_cantidad_item(int ite_id, int cantidad) {
        int cantidad_encontrada = 0;
        lock(Inventario) {
            foreach(ITEM i in Inventario) {
                if(i.id == ite_id && i.cantidad >= 0) {
                    cantidad_encontrada += i.cantidad;
                    if(cantidad_encontrada >= cantidad) return true;
                }
            }
        }
        return false;
    }

    public bool tiene_y_quitar_item(int ite_id) {
        lock(Inventario) {
            foreach(ITEM i in Inventario) {
                if(i.id == ite_id && i.cantidad > 0) {
                    i.cantidad--;
                    return true;
                }
            }
        }
        return false;
    }
    public void usar_item(int index, Func<Action, int, PlayerIO.GameLibrary.Timer> Schedulecallback) {
        int id = -1;
        lock(Inventario) {
            if(Inventario.Count <= index) return;
            id = Inventario[index].id;
        }

        switch(id) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 79:
            case 80:
            case 81:
                lock(Inventario) {
                    int aux = arco;
                    int aux_m = modificador_arco;
                    arco = Inventario[index].id;
                    modificador_arco = Inventario[index].modificador;
                    Inventario.Remove(Inventario[index]);
                    if(aux != -1)
                        Inventario.Add(new ITEM(aux, 1, aux_m));
                }
                break;

            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 78:
            case 82:
            case 83:
                lock(Inventario) {
                    int aux = espada;
                    int aux_m = modificador_espada;
                    espada = Inventario[index].id;
                    modificador_espada = Inventario[index].modificador;
                    Inventario.Remove(Inventario[index]);
                    if(aux != -1)
                        Inventario.Add(new ITEM(aux, 1, aux_m));
                }
                break;


            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
            case 26:
            case 27:
            case 28:
            case 29:
                lock(Inventario) {
                    int aux = escudo;
                    escudo = Inventario[index].id;
                    Inventario.Remove(Inventario[index]);
                    if(aux != -1)
                        Inventario.Add(new ITEM(aux, 1));
                }
                break;

            case 30:
            case 31:
            case 32:
            case 33:
            case 34:
            case 35:
            case 36:
            case 37:
            case 38:
            case 39:
                lock(Inventario) {
                    int aux = casco;
                    casco = Inventario[index].id;
                    Inventario.Remove(Inventario[index]);
                    if(aux != -1)
                        Inventario.Add(new ITEM(aux, 1));
                }
                break;

            case 40:
            case 41:
            case 42:
            case 43:
            case 44:
            case 45:
            case 46:
            case 47:
            case 48:
            case 49:
                lock(Inventario) {
                    int aux = armadura;
                    armadura = Inventario[index].id;
                    Inventario.Remove(Inventario[index]);
                    if(aux != -1)
                        Inventario.Add(new ITEM(aux, 1));
                }
                break;
            case 56:
                if(tiene_y_quitar_item(56))
                    add_efect(new EFECTO(id_efecto.efecto_veneno, this), 5000, Schedulecallback);
                break;

            case 51:
                if(vida < get_vida_max() && puede_curarse) {
                    if(tiene_y_quitar_item(51)) {
                        vida += get_vida_max() / 5;
                        puede_curarse = false;
                        if(vida > get_vida_max()) {
                            vida = get_vida_max();
                        }
                        Schedulecallback(() => puede_curarse = true, 900);
                    }
                }
                break;
            case 52:
                if(mana < get_mana_max()) {
                    if(tiene_y_quitar_item(52)) {
                        mana += 10;
                        if(mana > get_mana_max()) {
                            mana = get_mana_max();
                        }
                    }
                }
                break;

            case id_hability.espadas:
            case id_hability.bola_de_fuego:
            case id_hability.torreta:
            case id_hability.teletransportacion:
            case id_hability.mina:
            case id_hability.dardos_veneno:
            case id_hability.campo_fuerza_reflexion:
            case id_hability.campo_fuerza_invencibilidad:
            case id_hability.campo_fuerza_inversion:
            case id_hability.flechas_perseguidoras:
            case id_hability.curacion:
            case id_hability.zona_fuego:
            case id_hability.invoca_ovni:
            case id_hability.invoca_dragon:
                lock(Inventario) {
                    int aux = habilidades[0];
                    habilidades.Remove(habilidades[0]);
                    habilidades.Add(Inventario[index].id);
                    Inventario.Remove(Inventario[index]);
                    if(aux != -1)
                        Inventario.Add(new ITEM(aux, 1));
                    enviar_habilidades();
                }
                break;
            case 54:
            case 84: {
                    int aux = item_montura;
                    item_montura = id;
                    Inventario.Remove(Inventario[index]);
                    if(aux != -1)
                        Inventario.Add(new ITEM(aux, 1));
                }

                break;




            default:
                Console.WriteLine("el usuario " + nombre + " uso el item " + id + " pero no tiene efecto");
                break;
        }
        enviar_inventario();
        Send("tiene_montura",item_montura!=-1);
    }

    /**//*mob*//**/
    public PlayerIO.GameLibrary.Timer timeref = null;
    public PlayerIO.GameLibrary.Timer timer_ataque = null;
    public int vel_ataque = 1000;
    public int rango_vision = 300;
    public int rango_ataque = 256;
    public int rango_escape = 192;

    public int rango_ataque_mele = 100;
    public int rango_ataque_distance = 512;
    bool ataque_cargado = true;

    public Player Objetivo = null;
    public bool anular_objetivo = false;
    VECTOR punto_que_persigue = null;

    DatabaseObject get_object_of_skins() {
        DatabaseObject r = new DatabaseObject();
        r.Set("count", skines.Length);
        for(int i = 0; i < skines.Length; i++) {
            r.Set("skin_" + i, skines[i]);
        }
        return r;
    }
    DatabaseObject get_object_of_friends() {
        DatabaseObject r = new DatabaseObject();
        r.Set("count", friends.Count);
        for(int i = 0; i < friends.Count; i++) {
            r.Set("f_" + i, friends[i]);
        }
        return r;
    }

    void set_object_of_frieds(DatabaseObject o) {
        if(o == null) return;
        for(int i = 0; i < o.GetInt("count", 0); i++) {
            friends.Add(o.GetString("f_" + i));
        }
    }


    DatabaseObject get_object_of_mision() {
        DatabaseObject r = new DatabaseObject();
        for(int i = 0; i < misiones_activas.Count; i++) {
            r.Set(i.ToString(), misiones_activas[i]);
        }
        return r;
    }

    void set_object_of_mision(DatabaseObject o) {
        if(o == null) return;
        for(int i = 0; i < o.Count; i++) {
            misiones_activas.Add(o.GetString(i.ToString()));
        }
    }




    DatabaseObject get_object_of_mobs_eliminados() {
        DatabaseObject r = new DatabaseObject();
        foreach(KeyValuePair<int, ulong> v in mobs_eliminados) {
            r.Set(v.Key.ToString(), v.Value.ToString());
        }
        return r;
    }

    void set_object_of_mobs_eliminados(DatabaseObject o) {
        if(o == null) return;
        foreach(KeyValuePair<string, object> v in o) {
            mobs_eliminados.Add(int.Parse(v.Key), ulong.Parse(v.Value.ToString()));
        }

    }




    void set_object_of_skins(DatabaseObject o) {
        if(o == null) return;
        if(!o.Contains("count")) return;
        skines = new int[o.GetInt("count")];
        for(int i = 0; i < skines.Length; i++) {
            skines[i] = o.GetInt("skin_" + i);
        }
    }
    void set_object_of_inventary(DatabaseObject o) {
        if(o == null) return;
        if(!o.Contains("count")) return;
        int count = o.GetInt("count");
        for(int i = 0; i < count; i++) {
            DatabaseObject dbitem = o.GetObject("item_" + i);
            ITEM item = new ITEM();
            item.id = dbitem.GetInt("id");
            item.cantidad = dbitem.GetInt("can", 1);


            item.modificador = dbitem.GetInt("mod", -1);



            lock(Inventario) Inventario.Add(item);
        }
    }



    DatabaseObject get_object_of_inventary() {
        DatabaseObject r = new DatabaseObject();
        lock(Inventario) {
            r.Set("count", Inventario.Count);
            for(int i = 0; i < Inventario.Count; i++) {
                DatabaseObject dbitem = new DatabaseObject();
                dbitem.Set("id", Inventario[i].id);
                if(Inventario[i].cantidad != 1)
                    dbitem.Set("can", Inventario[i].cantidad);
                if(Inventario[i].modificador != -1)
                    dbitem.Set("mod", Inventario[i].modificador);
                r.Set("item_" + i, dbitem);
            }
        }
        return r;
    }
    DatabaseObject get_object_of_habilities() {
        DatabaseObject r = new DatabaseObject();
        r.Set("0", habilidades[0]);
        r.Set("1", habilidades[1]);
        r.Set("2", habilidades[2]);
        r.Set("3", habilidades[3]);
        return r;
    }
    public void send_detail() {
        Message m = Message.Create("detail");
        m.Add(arco);
        m.Add(espada);
        m.Add(escudo);
        m.Add(armadura);
        m.Add(casco);
        m.Add(item_montura);
        m.Add(
            (xp - level_to_xp(get_level() - 1)).ToString()
            + "/" +
            (1 + level_to_xp(get_level()) - level_to_xp(get_level() - 1)).ToString());
        Send(m);
    }
    void set_object_of_habilities(DatabaseObject o) {
        if(o == null) return;
        habilidades[0] = o.GetInt("0", -1);
        habilidades[1] = o.GetInt("1", -1);
        habilidades[2] = o.GetInt("2", -1);
        habilidades[3] = o.GetInt("3", -1);
    }
    public bool cargado = false;
    public void guardar_datos(DatabaseObject db) {
        db.Set("team", team);
        db.Set("name", nombre);
        db.Set("mostrar_armadura", mostrar_armadura);
        db.Set("skines", get_object_of_skins());
        db.Set("skin", skin);
        db.Set("skin_montura", skin_montura);

        db.Set("arco", arco);
        db.Set("modificador_arco", modificador_arco);
        db.Set("armadura", armadura);
        db.Set("casco", casco);
        db.Set("escudo", escudo);
        db.Set("espada", espada);
        db.Set("modificador_espada", modificador_espada);
        db.Set("montura", item_montura);
        db.Set("vida", vida);
        db.Set("mana", mana);
        db.Set("xp", xp.ToString());
        db.Set("inventario", get_object_of_inventary());
        db.Set("habilidades", get_object_of_habilities());
        db.Set("friends", get_object_of_friends());
        db.Set("mision", get_object_of_mision());

        db.Set("mobs_eliminados", get_object_of_mobs_eliminados());

        if(cargado)
            db.Save();
    }
    public void cargar_datos(DatabaseObject db, MAPA mapa, BigDB b, Func<Action, int, PlayerIO.GameLibrary.Timer> Schedulecallback) {
        if(!db.Contains("name") || db.GetString("name").Length == 0) {
            add_item(new ITEM(51, 50));
            add_item(new ITEM(50, 100));
            /*
            for(int i = 0; i < 75; i++){
                add_item(new ITEM(i, 1));
            }
            */
            skines = new int[] { 0, 2, 5 };

            Send("name");
            Schedulecallback(() => {
                if(nombre.Length == 0) {
                    Send("disconect_reason", "bad client");
                    Schedulecallback(() => { Disconnect(); }, 1000);

                }
            }, 30000);
            Console.WriteLine("el usuario con id " + ConnectUserId + " se ha conectado por primera vez");
        } else {
            nombre = db.GetString("name", nombre);
            Send("set_name", nombre);
        }

        set_object_of_skins(db.GetObject("skines"));


        mostrar_armadura = db.GetBool("mostrar_armadura", mostrar_armadura);
        Send("mostrar_armadura", mostrar_armadura);


        team = db.GetString("team", team);

        skin = db.GetInt("skin", skin);
        skin_montura = db.GetInt("skin_montura", skin_montura);



        arco = db.GetInt("arco", arco);
        modificador_arco = db.GetInt("modificador_arco", modificador_arco);
        armadura = db.GetInt("armadura", armadura);
        casco = db.GetInt("casco", casco);
        escudo = db.GetInt("escudo", escudo);
        espada = db.GetInt("espada", espada);
        modificador_espada = db.GetInt("modificador_espada", modificador_espada);
        item_montura = db.GetInt("montura", item_montura);
        vida = db.GetInt("vida", vida);
        mana = db.GetInt("mana", mana);
        xp = ulong.Parse(db.GetString("xp", xp.ToString()));
        set_object_of_inventary(db.GetObject("inventario"));
        set_object_of_habilities(db.GetObject("habilidades"));
        set_object_of_frieds(db.GetObject("friends"));
        set_object_of_mision(db.GetObject("mision"));
        set_object_of_mobs_eliminados(db.GetObject("mobs_eliminados"));



        cargado = true;
        Schedulecallback(() => {
            Send("tiene_montura",item_montura!=-1);
            enviar_inventario();
            enviar_skines();
            enviar_habilidades();
            enviar_amigos(b);
            enviar_misiones_activas();
        }, 25);

    }


    void recalcular_punto_que_persigue(MAPA mapa, VECTOR col, GameCode gc) {

        if(punto_que_persigue == null) {
            Pahtfinder p = new Pahtfinder();
            VECTOR fpos = mapa.get_tile_pos(pos);
            VECTOR fposo = mapa.get_tile_pos(Objetivo.pos);
            VECTOR oc = gc.colisiones[Objetivo.skin];
            if(mapa.solid(fposo, true)) fposo = mapa.get_tile_pos(new VECTOR(Objetivo.pos.x + oc.x, Objetivo.pos.y + oc.y));
            if(mapa.solid(fposo, true)) fposo = mapa.get_tile_pos(new VECTOR(Objetivo.pos.x - oc.x, Objetivo.pos.y - oc.y));
            if(mapa.solid(fposo, true)) fposo = mapa.get_tile_pos(new VECTOR(Objetivo.pos.x + oc.x, Objetivo.pos.y - oc.y));
            if(mapa.solid(fposo, true)) fposo = mapa.get_tile_pos(new VECTOR(Objetivo.pos.x - oc.x, Objetivo.pos.y + oc.y));

            if(mapa.solid(fposo, true)) fposo = mapa.get_tile_pos(new VECTOR(Objetivo.pos.x + oc.x, Objetivo.pos.y));
            if(mapa.solid(fposo, true)) fposo = mapa.get_tile_pos(new VECTOR(Objetivo.pos.x - oc.x, Objetivo.pos.y));
            if(mapa.solid(fposo, true)) fposo = mapa.get_tile_pos(new VECTOR(Objetivo.pos.x, Objetivo.pos.y + oc.y));
            if(mapa.solid(fposo, true)) fposo = mapa.get_tile_pos(new VECTOR(Objetivo.pos.x, Objetivo.pos.y - oc.y));




            List<VECTOR> ubicaciones_a_perseguir = p.Find((int)fpos.x, (int)fpos.y, (int)fposo.x, (int)fposo.y, delegate (int x, int y) {
                if(new VECTOR((int)fpos.x - x, (int)fpos.y - y).get_magnitude() > 10)
                    return true;
                return mapa.solid(x, y, puede_caminar_sobre_liquidos(gc));
            });
            if(ubicaciones_a_perseguir.Count == 0) {
                if(Objetivo != dueño) {
                    anular_objetivo = true;
                }
            }

            for(int i = 1; i < ubicaciones_a_perseguir.Count; i++) {
                ubicaciones_a_perseguir[i].x += ubicaciones_a_perseguir[i - 1].x;
                ubicaciones_a_perseguir[i].y += ubicaciones_a_perseguir[i - 1].y;
            }
            while(ubicaciones_a_perseguir.Count != 0) {
                punto_que_persigue = new VECTOR(((int)ubicaciones_a_perseguir[0].x + (int)fpos.x) * 64, ((int)ubicaciones_a_perseguir[0].y + (int)fpos.y) * 64);
                ubicaciones_a_perseguir.Remove(ubicaciones_a_perseguir[0]);
                if(ubicaciones_a_perseguir.Count != 0) {
                    VECTOR posible_mejor_punto = new VECTOR(((int)ubicaciones_a_perseguir[0].x + (int)fpos.x) * 64, ((int)ubicaciones_a_perseguir[0].y + (int)fpos.y) * 64);
                    if(
                        mapa.ray_cast(new VECTOR(pos.x + col.x, pos.y + col.y), posible_mejor_punto, false) &&
                        mapa.ray_cast(new VECTOR(pos.x - col.x, pos.y - col.y), posible_mejor_punto, false) &&
                        mapa.ray_cast(new VECTOR(pos.x + col.x, pos.y - col.y), posible_mejor_punto, false) &&
                        mapa.ray_cast(new VECTOR(pos.x - col.x, pos.y + col.y), posible_mejor_punto, false)
                        ) {
                        punto_que_persigue = posible_mejor_punto;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    static public bool is_boss(int sk) {
        switch(sk) {
            case 20:
            case 21:
            case 22:
            case 23:
            case 28:
                return true;
        }
        return false;
    }
    int tiempo_spawn_subdito = 250;
    int cont_tiempo_spawn_subdito = 250;
    float angulo_subditos_cactus = 0;
    bool espawnear_cactus = true;
    bool zonas_de_fuego = true;
    public void procesa_boss(GameCode gc) {
        /*golem*/
        if(skin == 28 && zonas_de_fuego && Objetivo != null) {
            if(Objetivo.dueño != null) Objetivo = Objetivo.dueño;

            zonas_de_fuego = false;
            gc.Schedulecallback(() => zonas_de_fuego = true, 10000);


            lock(gc.zonas) {
                ZONA_EFECTO z = new ZONA_EFECTO();
                z.pos = new VECTOR(Objetivo.pos);
                z.dueño = this;
                z.id_efecto = id_efecto.efecto_fuego;
                gc.zonas.Add(z);
                gc.Schedulecallback(() => {
                    lock(gc.zonas) {
                        z.estado = estados_zonas.activo;
                        gc.Schedulecallback(() => {
                            lock(gc.zonas) {
                                z.estado = estados_zonas.inactivo;
                            }
                        }, 10000);
                    }
                }, 1000);
            }
        }
        /*golem*/

        /*cactus*/
        if(skin == 22) {
            Player s1 = null;
            Player s2 = null;
            Player s3 = null;
            Player s4 = null;
            foreach(Player m in gc.mobs) {
                if(m != null && m.get_vivo() && m.vida > 0 && m.skin == 23) {
                    if(s1 == null) s1 = m;
                    else if(s2 == null) s2 = m;
                    else if(s3 == null) s3 = m;
                    else s4 = m;
                }
            }

            if((s1 == null || s2 == null || s3 == null || s4 == null) && espawnear_cactus) {
                //add_mob(VECTOR pos     , bool mele, int skin, int level, string name, int arma, int casco, int armadura, int escudo, Player dueño)
                if(Objetivo != null)
                    gc.add_mob(new VECTOR(pos), false, 23, gc.datos_enemigos[23].level, gc.datos_enemigos[23].nombre, gc.datos_enemigos[23].danio, gc.datos_enemigos[23].defensa, null, gc.datos_enemigos[23].velata, gc.datos_enemigos[23].vida, gc.datos_enemigos[23].vel);
            } else {
                /*zona segura para trabajar la pos de los subditos*/

                espawnear_cactus = false;
                if(s1 != null) if(!s1.get_vivo() || s1.skin != 23) s1 = null;
                if(s2 != null) if(!s2.get_vivo() || s2.skin != 23) s2 = null;
                if(s3 != null) if(!s3.get_vivo() || s3.skin != 23) s3 = null;
                if(s4 != null) if(!s4.get_vivo() || s4.skin != 23) s4 = null;

                if(s1 != null) {
                    if(Objetivo == null && s1.Objetivo != null) Objetivo = s1.Objetivo;
                    VECTOR npos = new VECTOR(1, 0);
                    npos.rotate(angulo_subditos_cactus);
                    npos.multiply(64);
                    s1.pos = new VECTOR(pos.x + npos.x, pos.y + npos.y);
                }
                if(s2 != null) {
                    if(Objetivo == null && s2.Objetivo != null) Objetivo = s2.Objetivo;
                    VECTOR npos = new VECTOR(1, 0);
                    npos.rotate(angulo_subditos_cactus + 90);
                    npos.multiply(64);
                    s2.pos = new VECTOR(pos.x + npos.x, pos.y + npos.y);
                }
                if(s3 != null) {
                    if(Objetivo == null && s3.Objetivo != null) Objetivo = s3.Objetivo;
                    VECTOR npos = new VECTOR(1, 0);
                    npos.rotate(angulo_subditos_cactus + 180);
                    npos.multiply(64);
                    s3.pos = new VECTOR(pos.x + npos.x, pos.y + npos.y);
                }
                if(s4 != null) {
                    if(Objetivo == null && s4.Objetivo != null) Objetivo = s4.Objetivo;
                    VECTOR npos = new VECTOR(1, 0);
                    npos.rotate(angulo_subditos_cactus + 270);
                    npos.multiply(64);
                    s4.pos = new VECTOR(pos.x + npos.x, pos.y + npos.y);
                }







                angulo_subditos_cactus += 4;
                /*zona segura para trabajar la pos de los subditos*/
            }
        }

        /*cactus*/

        /*slime*/

        if(skin == 21) {
            if(mele) {
                rango_ataque = 64;
                rango_escape = 56;
            } else {
                rango_ataque = 256;
                rango_escape = 192;
            }
            casco = 35;
            armadura = 45;
            escudo = 25;
            mele = false;
            arco = 2;
            cont_tiempo_spawn_subdito++;
            if(cont_tiempo_spawn_subdito >= tiempo_spawn_subdito) {
                cont_tiempo_spawn_subdito = 0;
                //add_mob(pos          ,mele,skin,level,name   ,arma,casco,armadura,escudo,dueño)
                if(Objetivo != null)
                    gc.add_mob(new VECTOR(pos), false, 19, gc.datos_enemigos[19].level, gc.datos_enemigos[19].nombre, gc.datos_enemigos[19].danio, gc.datos_enemigos[19].defensa, null, gc.datos_enemigos[19].velata, gc.datos_enemigos[19].vida, gc.datos_enemigos[19].vel);
            }
        }
        if(skin == 20) {
            if(mele) {
                rango_ataque = 64;
                rango_escape = 56;
            } else {
                rango_ataque = 256;
                rango_escape = 192;
            }
            if(vida <= get_vida_max() / 2) {
                skin = 21;
            }
            casco = 34;
            armadura = 44;
            escudo = 24;
            espada = 12;
            mele = true;
            cont_tiempo_spawn_subdito++;
            if(cont_tiempo_spawn_subdito >= tiempo_spawn_subdito) {
                cont_tiempo_spawn_subdito = 0;
                //add_mob(pos          ,mele,skin,level,name   ,arma,casco,armadura,escudo,dueño)
                if(Objetivo != null)
                    gc.add_mob(new VECTOR(pos), false, 12, gc.datos_enemigos[12].level, gc.datos_enemigos[12].nombre, gc.datos_enemigos[12].danio, gc.datos_enemigos[12].defensa, null, gc.datos_enemigos[12].velata, gc.datos_enemigos[12].vida, gc.datos_enemigos[12].vel);
            }
        }
        /*slime*/
    }
    public bool RectRect(float _rx1, float _ry1, float _rw1, float _rh1, float _rx2, float _ry2, float _rw2, float _rh2) {
        if(_rx1 + _rw1 / 2 >= _rx2 - _rw2 / 2 && _rx1 - _rw1 / 2 <= _rx2 + _rw2 / 2 && _ry1 + _rh1 / 2 >= _ry2 - _rh2 / 2 && _ry1 - _rh1 / 2 <= _ry2 + _rh2 / 2)
            return true;

        return false;
    }
    public bool RectBall(float x, float y, float w, float h, float cx, float cy, float r) {
        x -= w / 2;
        y -= h / 2;
        float px = cx; // En principio son iguales
        if(px < x) px = x;
        if(px > x + w) px = x + w;
        float py = cy;
        if(py < y) py = y;
        if(py > y + h) py = y + h;
        return Math.Sqrt((cx - px) * (cx - px) + (cy - py) * (cy - py)) < r;
    }
    public Player Atacador=null;
    int asustar_mob_cercanos(GameCode gc){
        int rango_correr=512;
        Player de_quien=null;
        if(getMobType()==MobType.Pasivo)de_quien=Atacador;
        else if(getMobType()==MobType.Neutral)de_quien=Objetivo;
        if(de_quien==null)return rango_correr;

        foreach(Player p in gc.mobs){
            if(p!=this&&p!=null&&p.dueño==null){
                if(p.getMobType()==MobType.Pasivo&&p.Atacador==null){
                    if(new VECTOR(de_quien.pos.x-p.pos.x, de_quien.pos.y-p.pos.y).get_magnitude()<rango_correr)
                    if(new VECTOR(pos.x-p.pos.x, pos.y-p.pos.y).get_magnitude()<rango_correr){
                        if(gc.mapa.ray_cast(pos,p.pos,puede_caminar_sobre_liquidos(gc),8))
                            p.Atacador=de_quien;
                    }
                }else if(p.getMobType()==MobType.Neutral&&p.Objetivo==null){
                    if(new VECTOR(de_quien.pos.x-p.pos.x, de_quien.pos.y-p.pos.y).get_magnitude()<rango_correr)
                    if(new VECTOR(pos.x-p.pos.x, pos.y-p.pos.y).get_magnitude()<rango_correr){
                        if(gc.mapa.ray_cast(pos,p.pos,puede_caminar_sobre_liquidos(gc),8)){
                            p.Objetivo=de_quien;
                            p.punto_que_persigue=null;
                        }
                    }
                }
            }
        }
        return rango_correr;
    }
    PlayerIO.GameLibrary.Timer timer_caminar=null;
    public void procesa_mob(GameCode gc) {
        int n = 0;
        try {
            n = 1;
            if(anular_objetivo) {
                anular_objetivo = false;
                Objetivo = null;
            }
            if(Objetivo == null) {
                if(timer_ataque != null) {
                    timer_ataque.Stop();
                    timer_ataque = null;
                    ataque_cargado = false;
                }
            }
            n = 2;
            if(vida <= 0) {
                timeref.Stop();
                timeref=null;
                return;
            }
            if(!get_vivo()) return;
            if(is_boss(skin)) procesa_boss(gc);
            if(dueño != null && dueño.is_team(Objetivo)) Objetivo = null;
            if(Objetivo == null&&getMobType()==MobType.Agresivo) {
                return;
            }
            n = 3;
            if(Objetivo!=null&&Objetivo.dueño!=null&&Objetivo.dueño != null) {
                Objetivo = Objetivo.dueño;
            }
            n = 4;
            if(dueño != null) {
                xp = dueño.xp;
            }
            n = 5;

            if(tiene_efecto(id_efecto.efecto_electricidad)) {
                timer_ataque.Stop();
                timer_ataque = null;
                ataque_cargado = false;
            }

            n = 6;
            if(mele) {
                if(rango_ataque < gc.colisiones[skin].get_magnitude() / 2) {
                    rango_ataque = (int)(gc.colisiones[skin].get_magnitude() / 2) + 10;
                    rango_ataque_mele = rango_ataque + 30;
                }
            }
            n = 7;

            if(getMobType()!=MobType.Pasivo&&ataque_cargado && Objetivo != dueño&&Objetivo!=null) {
                if(skin==101){
                    
                    if(gc.mapa.ray_cast(pos, Objetivo.pos, true)){
                        int cont_mons_cercanos=0;
                        foreach(Player p in gc.mobs){
                            if(p==null)continue;
                            if(p.vida<=0)continue;
                            if(p.skin==100){
                                if(new VECTOR(pos.x-p.pos.x,pos.y-p.pos.y).get_magnitude()<512)
                                    cont_mons_cercanos++;
                            }
                        }
                        if(cont_mons_cercanos<5){
                            gc.add_mob(new VECTOR(pos),true,100,
                                gc.datos_enemigos[100].level,
                                gc.datos_enemigos[100].nombre,
                                gc.datos_enemigos[100].danio, 
                                gc.datos_enemigos[100].defensa, 
                                null, 
                                gc.datos_enemigos[100].velata, 
                                gc.datos_enemigos[100].vida, 
                                gc.datos_enemigos[100].vel,Objetivo);
                            ataque_cargado = false;
                            ataque = true;
                            a_quien = Objetivo.nombre;
                            pos_destino_flecha = Objetivo.pos;
                        }
                    }

                }
                else if(
                    (RectBall(Objetivo.pos.x, Objetivo.pos.y, gc.colisiones[Objetivo.skin].x, gc.colisiones[Objetivo.skin].x, pos.x, pos.y, rango_ataque_distance)/*new VECTOR(objetivo.pos.x - pos.x, objetivo.pos.y - pos.y).get_magnitude()<rango_ataque_distance*/&& !mele) ||
                    (RectBall(Objetivo.pos.x, Objetivo.pos.y, gc.colisiones[Objetivo.skin].x, gc.colisiones[Objetivo.skin].x, pos.x, pos.y, rango_ataque_mele)/*new VECTOR(objetivo.pos.x - pos.x, objetivo.pos.y - pos.y).get_magnitude()<rango_ataque_mele*/&& mele)
                    ) {
                    if(gc.mapa.ray_cast(pos, Objetivo.pos, true)) {
                        ataque_cargado = false;
                        ataque = true;
                        a_quien = Objetivo.nombre;
                        pos_destino_flecha = Objetivo.pos;
                        Objetivo.hit(this, this, true, 1, true, gc);
                        if(skin == 28) {
                            custom_vel = 0;
                            gc.Schedulecallback(() => custom_vel = -1, 1000);
                        }
                    }
                }

            }
            if(timer_ataque == null && !ataque_cargado) {
                timer_ataque = gc.Schedulecallback(() => { ataque_cargado = true; timer_ataque = null; }, vel_ataque);
            }
            n = 8;

            bool col_escape_objetivo=false;
            bool col_ataque_objetivo=false;
            if(Objetivo!=null){
                col_escape_objetivo = RectBall(Objetivo.pos.x, Objetivo.pos.y, gc.colisiones[Objetivo.skin].x, gc.colisiones[Objetivo.skin].y, pos.x, pos.y, rango_escape);
                if(mele) col_escape_objetivo = RectRect(Objetivo.pos.x, Objetivo.pos.y, gc.colisiones[Objetivo.skin].x, gc.colisiones[Objetivo.skin].y, pos.x, pos.y, gc.colisiones[skin].x, gc.colisiones[skin].y);
                col_ataque_objetivo = RectBall(Objetivo.pos.x, Objetivo.pos.y, gc.colisiones[Objetivo.skin].x, gc.colisiones[Objetivo.skin].y, pos.x, pos.y, rango_ataque);
            }
            float colx = gc.colisiones[skin].x / 2;
            float coly = gc.colisiones[skin].y / 2;
            
            n = 9;



            



            List<VECTOR> posciciones_mobs_cerca = new List<VECTOR>();
            List<float> pesos_mob_cerca = new List<float>();
            foreach(Player mob in gc.mobs) {
                if(mob == null || mob == this || mob.vida<=0) continue;
                float d = new VECTOR(mob.pos.x - pos.x, mob.pos.y - pos.y).get_magnitude();
                if(d == 0) d = (float)gc.random(0, 100) / (float)100;
                if(RectRect(mob.pos.x, mob.pos.y, gc.colisiones[mob.skin].x, gc.colisiones[mob.skin].y, pos.x, pos.y, gc.colisiones[skin].x, gc.colisiones[skin].y)) {
                    posciciones_mobs_cerca.Add(mob.pos);
                    pesos_mob_cerca.Add(d);
                }
            }
            float pesos_sum = pesos_mob_cerca.Sum();
            VECTOR posicion_ponderada = new VECTOR(0, 0);
            if(pesos_sum != 0) {
                for(int i = 0; i < pesos_mob_cerca.Count; i++) {
                    posicion_ponderada.x += posciciones_mobs_cerca[i].x * pesos_mob_cerca[i];
                    posicion_ponderada.y += posciciones_mobs_cerca[i].y * pesos_mob_cerca[i];
                }
                posicion_ponderada.x /= pesos_sum;
                posicion_ponderada.y /= pesos_sum;
            }


            VECTOR dir = new VECTOR();

            if(timer_caminar==null&&punto_que_persigue==null&&Objetivo==null&&getMobType()==MobType.Neutral){
                punto_que_persigue=new VECTOR(1,0);
                punto_que_persigue.rotate(gc.random(0,360));
                punto_que_persigue.multiply(gc.random(128,256));
                punto_que_persigue.x+=pos.x;
                punto_que_persigue.y+=pos.y;
                punto_que_persigue=gc.mapa.get_tile_pos(punto_que_persigue);
                punto_que_persigue.multiply(64);
                if(gc.mapa.solid(gc.mapa.get_tile_pos(punto_que_persigue),puede_caminar_sobre_liquidos(gc))||!gc.mapa.ray_cast(pos,punto_que_persigue,puede_caminar_sobre_liquidos(gc),1.5f)){
                    punto_que_persigue=null;
                }else{
                    timer_caminar=gc.Schedulecallback(()=>{timer_caminar=null;},gc.random(10000,20000));
                }
            }

            if(Objetivo!=null){
                dir = new VECTOR(Objetivo.pos.x - pos.x, Objetivo.pos.y - pos.y).normalize();
            


                if( gc.mapa.ray_cast(new VECTOR(pos.x + colx, pos.y + coly), Objetivo.pos, false,4) &&
                    gc.mapa.ray_cast(new VECTOR(pos.x - colx, pos.y - coly), Objetivo.pos, false,4) &&
                    gc.mapa.ray_cast(new VECTOR(pos.x - colx, pos.y + coly), Objetivo.pos, false,4) &&
                    gc.mapa.ray_cast(new VECTOR(pos.x + colx, pos.y - coly), Objetivo.pos, false,4)
                    ) {
                    if(col_ataque_objetivo && !col_escape_objetivo) {
                        if(pesos_mob_cerca.Count != 0) {
                            dir = new VECTOR(pos.x - posicion_ponderada.x, pos.y - posicion_ponderada.y).normalize();
                        } else
                            dir = new VECTOR(0, 0);
                    } else if(col_escape_objetivo) {
                        dir.x *= -1;
                        dir.y *= -1;
                    }
                    punto_que_persigue = null;
                } else {
                    recalcular_punto_que_persigue(gc.mapa, gc.colisiones[skin], gc);
                }
                asustar_mob_cercanos(gc);
            }else{
                if(Atacador!=null) {
                    int rango_correr=asustar_mob_cercanos(gc);
                    if(new VECTOR(pos.x-Atacador.pos.x, pos.y-Atacador.pos.y).get_magnitude()<rango_correr)
                        dir = new VECTOR(pos.x-Atacador.pos.x, pos.y-Atacador.pos.y).normalize();
                    else
                        Atacador=null;

                }
            }
            n = 10;








            /**//**//**//**//**//**//**//**//**//**//**//**/
            /**//**//**//**//**//**//**//**//**//**//**//**/
            /**//**//**//**//**//**//**//**//**//**//**//**/
            if(skin != 23)
                for(int k = 0; k < vel(); k++) {
                    

                    if(punto_que_persigue != null) {


                        if(pesos_mob_cerca.Count != 0) {
                            VECTOR dir1 = new VECTOR(punto_que_persigue.x - pos.x, punto_que_persigue.y - pos.y).normalize().multiply(6);
                            VECTOR dir2 = new VECTOR(pos.x - posicion_ponderada.x, pos.y - posicion_ponderada.y).normalize();
                            dir = new VECTOR(dir1.x + dir2.x, dir1.y + dir2.y).normalize();
                        } else {
                            dir = new VECTOR(punto_que_persigue.x - pos.x, punto_que_persigue.y - pos.y).normalize();
                        }

                        if(new VECTOR(punto_que_persigue.x - (int)pos.x, punto_que_persigue.y - (int)pos.y).get_magnitude() < 2) {
                            punto_que_persigue = null;
                            if(Objetivo!=null)
                                recalcular_punto_que_persigue(gc.mapa, gc.colisiones[skin], gc);
                        }
                    } else {
                            
                        if(pesos_mob_cerca.Count != 0) {
                            VECTOR dir1 = new VECTOR(dir).normalize().multiply(6);
                            VECTOR dir2 = new VECTOR(pos.x - posicion_ponderada.x, pos.y - posicion_ponderada.y).normalize();
                            dir = new VECTOR(dir1.x + dir2.x, dir1.y + dir2.y).normalize();
                        }
                    }
                    VECTOR pos_t = new VECTOR((pos.x + 32) / 64, (pos.y + 32) / 64);
                    for(int i = (int)pos_t.x - 2; i <= pos_t.x + 4; i++) {
                        for(int j = (int)pos_t.y - 2; j <= pos_t.y + 4; j++) {
                            bool flag = false;
                            if(i >= 0 && j >= 0 && i < gc.mapa.tx && j < gc.mapa.ty) {
                                if(gc.mapa.solid(i, j, puede_caminar_sobre_liquidos(gc)))
                                    flag = true;
                            } else
                                flag = true;
                            if(flag) {



                                int xs = i * 64;
                                int ys = j * 64;
                                Colision col = gc.mapa.get_colision(i, j);
                                if(((int)((pos.x + dir.x) + (gc.colisiones[skin].x / 2)) > xs - col.izquierda) &&
                                    ((int)((pos.x + dir.x) - (gc.colisiones[skin].x / 2)) < xs + col.derecha - 2) &&
                                    ((int)((pos.y) + (gc.colisiones[skin].y / 2)) > ys - col.arriba) &&
                                    ((int)((pos.y)) < ys + col.abajo)) {
                                    pos.x -= dir.x; dir.x = 0;
                                }
                                if(((int)((pos.x) + (gc.colisiones[skin].x / 2)) > xs - col.izquierda) &&
                                    ((int)((pos.x) - (gc.colisiones[skin].x / 2)) < xs + col.derecha - 2) &&
                                    ((int)((pos.y + dir.y) + (gc.colisiones[skin].y / 2)) > ys - col.arriba) &&
                                    ((int)((pos.y + dir.y)) < ys + col.abajo)) {
                                    pos.y -= dir.y; dir.y = 0;
                                }
                            }
                        }
                    }

                    dir.normalize();
                    pos.x += dir.x;
                    pos.y += dir.y;
                }
            n = 11;

            /**//**//**//**//**//**//**//**//**//**//**//**/
            /**//**//**//**//**//**//**//**//**//**//**//**/
            /**//**//**//**//**//**//**//**//**//**//**//**/
            /**//**//**//**//**//**//**//**//**//**//**//**/

        } catch(Exception e) {
            string str = "error en procesa_mob "+nombre+" n:" + n + ", objetivo es " + (Objetivo == null ? "nulo" : "no nulo") + " x"+pos.x +" y:"+pos.y + " ray i;"+gc.mapa.iteraciones_ray +" error:" + e.ToString();
            throw new Exception(str);
        }
    }

}