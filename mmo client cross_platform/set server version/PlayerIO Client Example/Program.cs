using System;
using System.Collections.Generic;
using System.Collections.Specialized;
using System.Data.Common;
using System.Diagnostics;
using System.IO;
using System.Net;
using PlayerIOClient;
using Renci.SshNet;
using Renci.SshNet.Sftp;

namespace Player.IO_Client_Example {
	class Program {

        static string host = "sftp.playerio.com";
        static string UserId = "kevinVargas345";
        static string Password = "2014757";

        static Client c1 = null;
        static Client c2 = null;
        public static string HttpGet(string uri) {
            string content = null;

            var wc = new WebClient();
            content = wc.DownloadString(uri);

            return content;
        }
        static void actualizar_sftp(string name) {
            Console.WriteLine("descargando " + name);
            string contenido = HttpGet(c1.GameFS.GetUrl("/mapas/" + name + ".txt"));
            Console.WriteLine("guardando");
            File.WriteAllText("mapas/" + name + ".txt", contenido);
            Console.WriteLine("hecho");
            Console.WriteLine("subiendo "+name+" al sftp");
            SftpClient client = new SftpClient(host, 22, UserId, Password);
            client.Connect();
            FileStream fs = new FileStream("mapas/"+name+".txt", FileMode.Open);
            client.BufferSize = 1024;
            client.UploadFile(fs, "Lost Dungeons/mapas/" + name + ".txt", (ulong a) => {});
            client.Dispose();
            Console.WriteLine("exito");
        }

		
        static void Main(string[] args) {
            if(args.Length == 0) return;
            string version = args[0];
            try {
                c1 = PlayerIO.Authenticate(
                    "lddebug-uyr9nlaiskkby9hhs3mdyg",            //Your game id
                    "dcfdgteynoifyek",                               //Your connection id
                    new Dictionary<string, string> {        //Authentication arguments
						{ "username", "__admin345__fzfqmmt0woxqmamv86fa" },
                        //{ "register","true" },
						{"password", "fzfqmmt0woxqmamv86faj2912994nn"}

                    },
                    null                                    //PlayerInsight segments
                );
                c2 = PlayerIO.Authenticate(
                    "rel-dun-fzfqmmt0woxqmamv86fa",            //Your game id
                    "dcfdgteynoifyek",                               //Your connection id
                    new Dictionary<string, string> {        //Authentication arguments
						{ "username", "__admin345__fzfqmmt0woxqmamv86fa" },
                        //{ "register","true" },
						{"password", "fzfqmmt0woxqmamv86faj2912994nn"}

                    },
                    null                                    //PlayerInsight segments
                );
                if(c1 == null || c2 == null) {
                    Console.WriteLine("error");
                    Console.ReadLine();
                    return;
                }
                Console.WriteLine("Connected to PlayerIO as: " + c1.ConnectUserId);
                Console.WriteLine("Connected to PlayerIO as: " + c2.ConnectUserId);

                DatabaseObject config = null;

                config= c1.BigDB.Load("configuracion", "configuracion");
                config.Set("version", version);
                config.Save();

                config = c2.BigDB.Load("configuracion", "configuracion");
                config.Set("version", version);
                config.Save();

            } catch(Exception e) {
                Console.WriteLine(e.ToString());
                Console.ReadLine();
            }
		}
	}
}