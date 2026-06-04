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
public class MobType{
    public const int Agresivo=0;
    public const int Pasivo=1;
    public const int Neutral=2;
}
public class mob_data {
    public string nombre = "no info";
    public int level = 1;
    public int danio = 1;
    public int defensa = 1;
    public int vida = 10;
    public int vel = 4;
    public int velata = 1000;
    public int mele = 100;
    public bool Equals(mob_data o) {
        if(
        o.nombre == nombre &&
        o.level == level &&
        o.danio == danio &&
        o.defensa == defensa &&
        o.vida == vida &&
        o.vel == vel &&
        o.velata == velata &&
        o.mele == mele

        ) {
            return true;
        }
        return false;
    }
}
public class Mision {
    public List<ITEM> requisitos = new List<ITEM>();
    public List<ITEM> recompensas = new List<ITEM>();
    public int id_mobs_objetivo = -1;
    public ulong cantidad_mobs_objetivo = 0;

    public bool test(Player player) {
        Console.WriteLine("testeando mision en " + player.nombre);
        bool tiene_todos_los_item = true;
        foreach(ITEM item in requisitos) {
            if(!player.tiene_cantidad_item(item.id, item.cantidad)) {
                tiene_todos_los_item = false;
                break;
            }
        }
        Console.WriteLine((tiene_todos_los_item ? "si" : "no") + " tiene todos los items");

        if(tiene_todos_los_item) {
            if(id_mobs_objetivo == -1) {
                foreach(ITEM item in requisitos) player.tiene_y_quitar_cantidad_item(item.id, item.cantidad);
                return true;
            } else {
                Console.WriteLine("ha vencido a " + player.mobs_eliminados[id_mobs_objetivo] + "/" + cantidad_mobs_objetivo + " objetivos");
                if(player.mobs_eliminados.ContainsKey(id_mobs_objetivo) && player.mobs_eliminados[id_mobs_objetivo] >= cantidad_mobs_objetivo) {
                    foreach(ITEM item in requisitos) player.tiene_y_quitar_cantidad_item(item.id, item.cantidad);
                    return true;
                }
            }
        }
        return false;
    }
}
class id_efecto {
    public const int efecto_espadas = 0;
    public const int efecto_fuego = 1;
    public const int efecto_veneno = 2;
    public const int efecto_hielo = 3;
    public const int efecto_curacion = 4;
    public const int efecto_invencibilidad = 5;
    public const int efecto_inversion_de_danio = 6;
    public const int efecto_reflexion_de_danio = 7;
    public const int efecto_electricidad = 8;
}

public class id_hability {
    public const int espadas = 63;
    public const int bola_de_fuego = 64;
    public const int torreta = 65;
    public const int teletransportacion = 67;
    public const int mina = 68;
    public const int dardos_veneno = 69;
    public const int campo_fuerza_reflexion = 70;
    public const int campo_fuerza_invencibilidad = 71;
    public const int campo_fuerza_inversion = 72;
    public const int flechas_perseguidoras = 73;
    public const int curacion = 74;
    public const int zona_fuego = 75;
    public const int invoca_dragon = 76;
    public const int invoca_ovni = 77;


}

public class ITEM_TIENDA {
    public ITEM item = new ITEM();
    public int precio = 0;
};
public class NPC {
    public List<ITEM_TIENDA> tienda_npc = new List<ITEM_TIENDA>();
    public VECTOR pos = new VECTOR();
    public int id = 0;
    public string nombre = "npc sin nombre";
}
public class Colision {
    public int arriba = 32, abajo = 32, derecha = 32, izquierda = 32;
}
public class MAPA {
    public GameCode gc = null;
    public List<INFO_MOB_SPAWN> zonas = new List<INFO_MOB_SPAWN>();
    public List<NPC> npcs = new List<NPC>();
    public int tx = 1;
    public int ty = 1;
    public VECTOR respawn = new VECTOR();
    public int animacion = 0;
    public int cont_animacion = 0;
    public List<List<short>> walls = new List<List<short>>();
    public List<List<short>> tiles = new List<List<short>>();
    public VECTOR get_tile_pos(VECTOR pos) {
        return new VECTOR((int)((pos.x + 32) / 64), (int)((pos.y + 32) / 64));
    }
    public Colision get_colision(int x, int y) {
        if(x < 0 || x >= tx || y < 0 || y >= ty) return new Colision();
        if(walls[x][y] >= 0) {
            return gc.colisiones_mapa[walls[x][y]];
        }
        return new Colision();
    }
    public bool testear(VECTOR p, bool camina_sobre_agua) {
        VECTOR tp = get_tile_pos(p);
        if(!solid(tp, camina_sobre_agua)) return false;
        Colision col = get_colision((int)tp.x, (int)tp.y);
        tp.multiply(64);
        return (p.x > tp.x - col.izquierda &&
        p.y > tp.y - col.arriba &&
        p.x < tp.x + col.derecha &&
        p.y < tp.y + col.abajo);
    }
    public string iteraciones_ray="";
    public bool ray_cast(VECTOR rposi, VECTOR rposf, bool camina_agua,float precision=1) {
        VECTOR posi = new VECTOR(rposi);
        VECTOR posf = new VECTOR(rposf);
        while(true) {

            VECTOR dir = new VECTOR(posf.x - posi.x, posf.y - posi.y).normalize();
            dir.multiply(precision);
            posi.x += dir.x;
            posi.y += dir.y;


            if(testear(posi, camina_agua)) {
                return false;
            }
            if(new VECTOR(posi.x - posf.x, posi.y - posf.y).get_magnitude() < (precision*2)) {
                return true;
            }
        }
    }
    List<short> descomprimir_mapa(string str) {
        short numero = 0;
        string buf = "";
        List<short> r = new List<short>();
        bool modo = true;
        foreach(char c in str) {
            if(c == '|') {
                if(buf.Length != 0) {
                    if(modo)
                        numero = short.Parse(buf);
                    else {
                        int can = int.Parse(buf);
                        for(int j = 0; j < can; j++)
                            r.Add(numero);
                    }
                    modo = !modo;
                    buf = "";
                }
            } else buf += c;
        }
        if(buf.Length != 0) {
            if(modo)
                numero = short.Parse(buf);
            else {
                int can = int.Parse(buf);
                for(int j = 0; j < can; j++)
                    r.Add(numero);
            }
        }

        return r;
    }
    public List<Player> ray_cast_lanza(VECTOR rposi, VECTOR rposf, bool camina_agua, Player[] mobs, List<VECTOR> colisiones) {
        VECTOR posi = new VECTOR(rposi);
        VECTOR posf = new VECTOR(rposf);
        List<Player> mob_que_pego = new List<Player>();
        while(true) {
            VECTOR dir = new VECTOR(posf.x - posi.x, posf.y - posi.y).normalize();
            posi.x += dir.x;
            posi.y += dir.y;
            if(testear(posi, camina_agua)) {
                return mob_que_pego;
            }
            if(new VECTOR(posi.x - posf.x, posi.y - posf.y).get_magnitude() < 2) {
                return mob_que_pego;
            }

            foreach(Player p in mobs) {
                if(p == null) continue;
                if(p.vida <= 0) continue;
                if(p.dueño != null) continue;
                if(posi.x > p.pos.x - (colisiones[p.skin].x / 2))
                    if(posi.x < p.pos.x + (colisiones[p.skin].x / 2))
                        if(posi.y > p.pos.y - (colisiones[p.skin].y / 2))
                            if(posi.y < p.pos.y + (colisiones[p.skin].y / 2)) {
                                bool encontrado = false;
                                for(int i = 0; i < mob_que_pego.Count; i++) {
                                    if(mob_que_pego[i] == p) { encontrado = true; break; }
                                }
                                if(!encontrado)
                                    mob_que_pego.Add(p);
                            }
            }

        }
    }
    public string data = "";
    public delegate void CallBack();
    //public delegate PlayerIO.GameLibrary.Timer Schedulecallback(Callback c,int m);
    //Func<int, int, bool> collision
    public void carga(string str, CallBack callback, Func<Action, int, PlayerIO.GameLibrary.Timer> Schedulecallback, GameCode gc_) {
        gc = gc_;
        data = str;

        string[] datos = str.Split(' ');
        Schedulecallback(() => {

            int index = 0;
            tx = int.Parse(datos[index++]);
            ty = int.Parse(datos[index++]);
            //reespawn
            respawn.x = int.Parse(datos[index++]) * 64;
            respawn.y = int.Parse(datos[index++]) * 64;
            //reespawn

            Schedulecallback(() => {
                List<short> tile_data = descomprimir_mapa(datos[index++]);
                int index_data = 0;
                for(int i = 0; i < tx; i++) {
                    for(int j = 0; j < ty; j++) {
                        tiles[i][j] = tile_data[index_data++];
                    }
                }
                for(int i = 0; i < tx; i++) {
                    for(int j = 0; j < ty; j++) {
                        walls[i][j] = tile_data[index_data++];
                    }
                }


                int cantidad_adornos = int.Parse(datos[index++]);
                index += cantidad_adornos * 3;
                int cantidad_de_puntos = int.Parse(datos[index++]);
                index += cantidad_de_puntos * 3;

                Schedulecallback(() => {
                    int cantidad_npc = int.Parse(datos[index++]);
                    for(int i = 0; i < cantidad_npc; i++) {
                        NPC npc = new NPC();
                        npc.pos.x = int.Parse(datos[index++]);
                        npc.pos.y = int.Parse(datos[index++]);
                        npc.id = int.Parse(datos[index++]);
                        npc.nombre = datos[index++];
                        int cantidad_items = int.Parse(datos[index++]);
                        for(int j = 0; j < cantidad_items; j++) {
                            ITEM_TIENDA it = new ITEM_TIENDA();
                            it.precio = int.Parse(datos[index++]);
                            it.item.cantidad = int.Parse(datos[index++]);
                            it.item.id = int.Parse(datos[index++]);
                            npc.tienda_npc.Add(it);
                        }

                        Console.WriteLine("nuevo npc se llama " + npc.nombre);
                        npcs.Add(npc);
                    }

                    /*zonas*/
                    Schedulecallback(() => {
                        int cantidad_zonas = int.Parse(datos[index++]);
                        for(int i = 0; i < cantidad_zonas; i++) {
                            INFO_MOB_SPAWN info = new INFO_MOB_SPAWN();
                            info.x_min = int.Parse(datos[index++]);
                            info.y_min = int.Parse(datos[index++]);
                            info.x_max = int.Parse(datos[index++]);
                            info.y_max = int.Parse(datos[index++]);
                            int cantidad_de_tiles = int.Parse(datos[index++]);
                            for(int j = 0; j < cantidad_de_tiles; j++) {
                                info.tiles_en_que_spawnea.Add(int.Parse(datos[index++]));
                            }

                            info.distancia_a_la_que_spawnea = int.Parse(datos[index++]);
                            info.skin_mob = new List<int>();
                            info.prob_mob = new List<double>();
                            int cantidad_de_skins = int.Parse(datos[index++]);
                            for(int j = 0; j < cantidad_de_skins; j++) {
                                info.skin_mob.Add(int.Parse(datos[index++]));
                                info.prob_mob.Add(int.Parse(datos[index++]));
                            }
                            zonas.Add(info);
                        }
                        /*zonas*/
                        Schedulecallback(delegate () { callback(); }, 25);
                        Console.WriteLine("mapa cargado");

                    }, 25);

                }, 25);

            }, 25);

        }, 25);

    }
    public MAPA(int tx_, int ty_, Action callback, Func<Action, int, PlayerIO.GameLibrary.Timer> Schedulecallback) {
        tx = tx_;
        ty = ty_;
        Schedulecallback(() => {
            for(int i = 0; i < tx; i++) {
                walls.Add(new List<short>());
                for(int j = 0; j < ty; j++) {
                    walls[i].Add(-1);
                }
            }
            Schedulecallback(() => {
                for(int i = 0; i < tx; i++) {
                    tiles.Add(new List<short>());
                    for(int j = 0; j < ty; j++) {
                        tiles[i].Add(0);
                    }
                }
                Schedulecallback(callback, 25);
            }, 25);
        }, 25);

    }
    int[] tiles_que_son_agua ={
            6,9,11,12,23
        };
    bool tile_es_agua(int t) {
        foreach(int i in tiles_que_son_agua) {
            if(i == t) return true;
        }
        return false;
    }
    public bool solid(VECTOR v, bool camina_sobre_agua) {
        return solid((int)v.x, (int)v.y, camina_sobre_agua);
    }

    public bool solid(int x, int y, bool camina_sobre_agua) {
        if(data.Length == 0) return false;
        if(x < 0 || x >= tx || y < 0 || y >= ty) return true;
        if(!camina_sobre_agua)
            return walls[x][y] >= 0 || tile_es_agua(tiles[x][y]);
        else {
            return walls[x][y] >= 0;
        }

    }

};

public class ITEM {
    public int id = 0;
    public int cantidad = 0;
    public int modificador = -1;
    public ITEM() { }
    public ITEM(int id_, int cantidad_, int modificador_ = -1) {
        id = id_;
        cantidad = cantidad_;
        modificador = modificador_;
    }
}

public class ITEM_PISO {
    public VECTOR pos = new VECTOR();
    public ITEM item = new ITEM();
    public string dueño = "";
    public ITEM_PISO() { }
    public ITEM_PISO(Player Dueño) {
        dueño = Dueño.nombre;
    }
}
public class estados_zonas {
    public const int advertencia = 0;
    public const int activo = 1;
    public const int inactivo = 2;
}
public class ZONA_EFECTO {
    public Player dueño = null;
    public VECTOR pos;
    public int r = 256;
    public int estado = estados_zonas.advertencia;
    public int id_efecto = 0;
}
public class EFECTO {
    public int id = -1;
    public Player responsable = null;
    public PlayerIO.GameLibrary.Timer timeref = null;
    public EFECTO(int id_, Player responsable_) {
        id = id_;
        responsable = responsable_;
    }
    public static EFECTO[] create_array(int l) {
        EFECTO[] r = new EFECTO[l];
        for(int i = 0; i < l; i++) {
            r[i] = new EFECTO(-1, null);
        }
        return r;
    }
}
class Lienzo {
    public bool cambio = false;
    public PlayerIO.GameLibrary.Timer timeref = null;
    public string colors;
    public Player usuario = null;
    public Lienzo() {
        colors = "";
    }
}
public class INFO_MOB_SPAWN {
    public int x_min, y_min, x_max, y_max;
    public List<int> tiles_en_que_spawnea = new List<int>();
    public int distancia_a_la_que_spawnea;
    public List<int> skin_mob;
    public List<double> prob_mob;
    public INFO_MOB_SPAWN() {

    }
    public INFO_MOB_SPAWN(int x_min_, int y_min_, int x_max_, int y_max_, List<int> tiles_en_que_spawnea_, int distancia_a_la_que_spawnea_, List<int> skin_mob_, List<double> prob_mob_) {
        x_min = x_min_;
        y_min = y_min_;
        x_max = x_max_;
        y_max = y_max_;
        tiles_en_que_spawnea = tiles_en_que_spawnea_;
        distancia_a_la_que_spawnea = distancia_a_la_que_spawnea_;
        skin_mob = skin_mob_;
        prob_mob = prob_mob_;
    }
}