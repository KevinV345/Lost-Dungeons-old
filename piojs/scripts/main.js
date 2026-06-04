PlayerIO.authenticate(
    'lddebug-uyr9nlaiskkby9hhs3mdyg',
    "dcfdgteynoifyek",
    {
        username:'__admin345__fzfqmmt0woxqmamv86fa',password:"fzfqmmt0woxqmamv86faj2912994nn",
        //register: true
    },
    null,
    function(client) {
        console.log("inicio")
        client.bigDB.loadOrCreate("players", "simplekevin", function(obj) {
            console.log(obj.name)
        }, function(error) { console.log(error); });
    },
    function(error) {
        if (error.code == PlayerIOErrorCode.UnknownGame) {
        } else {
            console.log(error);
        }
    }
);
