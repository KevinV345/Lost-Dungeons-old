using System;
using System.IO;
using System.Collections.Generic;
using PlayerIOClient;
using System.Net.Sockets;
using System.Net;
using System.Text;
using System.Collections.Concurrent;
using System.Linq;
using System.Globalization;
using System.Runtime.InteropServices;
using RGiesecke.DllExport;
using System.Threading;

namespace Player.IO_Client_Example
{
    class Program
    {

        static List<string> to_parameters(string str)
        {
            List<string> r = new List<string>();
            string buf = "";
            for (int i = 0; i < str.Length; i++)
            {
                if (str[i] == '|')
                {
                    r.Add(buf);
                    buf = "";
                }
                else
                {
                    buf += str[i];
                }
            }
            r.Add(buf);
            return r;
        }

        static Client client = null;
        static Connection connection = null;
        static string game_id = "";
        static ConcurrentQueue<PlayerIOClient.Message> cola = new ConcurrentQueue<Message>();
        static PlayerIOClient.Message mensaje_enviar = null;
        static Message mes;
        static string error = "";
        static void set_error(PlayerIOError e)
        {
            error = "" + e.ErrorCode;
            Console.WriteLine("dll set_error " + error);
        }

        [DllExport("Cmd", CallingConvention = CallingConvention.StdCall)]
        static IntPtr Cmd(IntPtr inputPtr)
        {
            string ret = null;

            try
            {
                string m = Marshal.PtrToStringAnsi(inputPtr);



                List<string> parametros = to_parameters(m);
                switch (parametros[0])
                {
                    case "error": ret = error; break;
                    case "set_development_server":
                        client.Multiplayer.DevelopmentServer = new ServerEndpoint("192.168.1.50", 8184);
                        ret = "ok";
                        break;
                    case "game_id":
                        game_id = parametros[1];
                        ret = "ok";
                        break;
                    case "iniciar":
                        PlayerIO.Authenticate(
                        game_id,            //Your game id	
                        "public",                               //Your connection id
                        new Dictionary<string, string> {        //Authentication arguments
						{ "username", parametros[1] },
                        {"password", parametros[2]},
                        },
                        null,
                        delegate (Client cli) {
                            client = cli;
                            ret = "true";
                        },
                        delegate (PlayerIOError e) {
                            set_error(e);
                            ret = "false";
                        }
                        );

                        break;
                    case "registrar":
                        PlayerIO.Authenticate(
                        game_id,            //Your game id	
                        "public",                               //Your connection id
                        new Dictionary<string, string> {        //Authentication arguments
						{ "register", "true" },
                        { "username", parametros[1] },
                        {"password", parametros[2]},
                        },
                        null,
                        delegate (Client cli) {
                            client = cli;
                            ret = "true";
                        },
                        delegate (PlayerIOError e) {
                            set_error(e);
                            ret = "false";
                        }                                 //PlayerInsight segments
                        );
                        break;
                    case "hay_mensaje":
                        ret = cola.IsEmpty ? "false" : "true";

                        break;

                    case "borrar_mensaje":
                        while (!cola.TryDequeue(out mes)) ;
                        ret = "ok";
                        break;

                    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
                    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
                    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
                    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
                    case "get_value":
                        ret = client.BigDB.LoadMyPlayerObject().GetString(parametros[1], "");
                        break;
                    case "set_value":
                        client.BigDB.LoadMyPlayerObject().Set(parametros[1], parametros[2]).Save();
                        ret = "ok";
                        break;
                    case "mensaje_get_string":
                        while (!cola.TryPeek(out mes)) ;
                        ret = mes.GetString(uint.Parse(parametros[1]));

                        break;
                    case "mensaje_get_float":
                        while (!cola.TryPeek(out mes)) ;
                        ret = mes.GetFloat(uint.Parse(parametros[1])).ToString(CultureInfo.InvariantCulture);
                        break;
                    case "mensaje_get_int":
                        while (!cola.TryPeek(out mes)) ;
                        ret = mes.GetInt(uint.Parse(parametros[1])).ToString();
                        break;
                    case "mensaje_get_bool":
                        while (!cola.TryPeek(out mes)) ;
                        ret = mes.GetBoolean(uint.Parse(parametros[1])) ? "true" : "false";
                        break;
                    case "mensaje_get_tipo":
                        while (!cola.TryPeek(out mes)) ;
                        ret = mes.Type;
                        break;
                    case "mensaje_queue_size":
                        ret = cola.Count.ToString();
                        break;
                    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
                    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
                    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
                    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
                    case "mensaje_create":
                        mensaje_enviar = PlayerIOClient.Message.Create(parametros[1]);
                        ret = "ok";
                        break;
                    case "mensaje_enviar":
                        connection.Send(mensaje_enviar);
                        ret = "ok";
                        break;
                    case "mensaje_add_string":
                        mensaje_enviar.Add(parametros[1]);
                        ret = "ok";
                        break;
                    case "mensaje_add_int":
                        mensaje_enviar.Add(int.Parse(parametros[1]));
                        ret = "ok";
                        break;
                    case "mensaje_add_float":
                        mensaje_enviar.Add(float.Parse(parametros[1], CultureInfo.InvariantCulture));
                        ret = "ok";
                        break;
                    case "mensaje_add_bool":
                        mensaje_enviar.Add(parametros[1] == "true");
                        ret = "ok";
                        break;
                    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
                    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
                    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
                    /**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/
                    case "is_conected":
                        ret = connection.Connected ? "true" : "false";
                        break;
                    case "desconectar":
                        connection.Disconnect();
                        ret = "ok";
                        break;
                    case "conectar":
                        if (client != null)
                        {
                            client.Multiplayer.CreateJoinRoom(parametros[3], parametros[1], true, new Dictionary<string, string> { { "mapa", parametros[2] } }, null, delegate (Connection connection1) {
                                connection = connection1;
                                connection.OnMessage += delegate (object sender, PlayerIOClient.Message message) {
                                    if (message.Type == "mapa_url")
                                    {
                                        using (var clientD = new WebClient())
                                        {
                                            clientD.DownloadFile(message.GetString(0), "dat.dat");
                                        }
                                    }
                                    cola.Enqueue(message);
                                };
                                connection.OnDisconnect += delegate (object sender, string reason) {
                                    Console.WriteLine("dll disconect reason" + reason);
                                };
                                ret = connection.Connected ? "true" : "false";
                            },
                            delegate (PlayerIOError e) {
                                set_error(e);
                                ret = "false";
                            }
                            );



                        }
                        break;





                    default:
                        ret = parametros[0] + " no se conoce como comando";
                        Console.WriteLine("dll no reconoce "+ parametros[0]+" como comando");
                        break;
                }
            }
            catch (Exception e)
            {
                File.WriteAllText("error.txt", e.ToString());
            }

            while (ret == null){
                Thread.Sleep(10); 
            }
            IntPtr outputPtr = Marshal.StringToHGlobalAnsi(ret);

            return outputPtr;
        }
    }
}
