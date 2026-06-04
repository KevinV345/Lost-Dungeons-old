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

        static Client client = null;

        static void subir_ftp(string name) {
            Console.WriteLine("sibiendo archivo al sftp");
            SftpClient client = new SftpClient(host, 22, UserId, Password);
            client.Connect();
            FileStream fs = new FileStream("datos.txt", FileMode.Open);
            client.BufferSize = 1024;
            client.UploadFile(fs, "Lddebug/mapas/" + name + ".txt", (ulong a) => {
                Console.WriteLine("cb " + a);
            });
            client.Dispose();
            Console.WriteLine("exito");



        }

		static void subir_a_db(string name,string str) {
            // load my player object from BigDB
            DatabaseObject o = client.BigDB.LoadOrCreate("mapas", name);
            if(o == null) {

                Console.WriteLine("no se pudo cargar");
                return;
            }
            o.Set("name", name);
            Console.WriteLine("name:"+name);
            

            List<string> datos = new List<string>();
            string buf = "";
            for(int i = 0; i < str.Length; i++) {
                if(str[i] == ' ') {
                    if(buf.Length != 0) datos.Add(buf);
                    buf = "";
                    continue;
                }
                buf = buf + str[i];
            }
            if(buf.Length != 0) datos.Add(buf);
            Stopwatch t = new Stopwatch();
            t.Start();
            buf = "";
            Console.WriteLine("guardando");
            int cont = 0;
            for(int i = 0; i < datos.Count; i++) {
                buf += datos[i] + " ";

                if((i+1) % 1000 == 0) {
                    o.Set(cont.ToString(), buf.Trim());
                    buf = "";
                    cont++;
                    Console.WriteLine(i + "/" + datos.Count + " en " + t.ElapsedMilliseconds + " ms");
                    t.Restart();
                    o.Save();
                }

            }
            if(buf.Length != 0) {
                o.Set(cont.ToString(), buf);
                Console.WriteLine("end" + "/" + datos.Count + " en " + t.ElapsedMilliseconds + " ms");
                t.Restart();
                o.Save();
            }

            // save changes
            Console.WriteLine("terminado");
        }
        static void Main(string[] args) {
			//---- Connecting to PlayerIO  --
			//-------------------------------
			client = PlayerIO.Authenticate(
                "lddebug-uyr9nlaiskkby9hhs3mdyg",            //Your game id
				"dcfdgteynoifyek",                               //Your connection id
				new Dictionary<string, string> {        //Authentication arguments
						{ "username", "__admin345__fzfqmmt0woxqmamv86fa" },
                        //{ "register","true" },
						{"password", "fzfqmmt0woxqmamv86faj2912994nn"}

				},
				null									//PlayerInsight segments
			);
			Console.WriteLine("Connected to PlayerIO as: " + client.ConnectUserId);

			Console.WriteLine("cual es el nombre del mapa a subir");
			string mapaname=Console.ReadLine();
            
            subir_a_db(mapaname, File.ReadAllText("datos.txt"));
            subir_ftp(mapaname);

















            Console.WriteLine(" - press enter to quit - ");
			Console.ReadLine();
		}
	}
}