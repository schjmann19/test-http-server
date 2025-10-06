hello world                     (linea 57 para español)

# -- quick and dirty http server and base64 credentials encoder in C++ (standard: C++17) --

### THIS SERVER IS NOT TO BE USED IN PUBLIC SETTINGS, MUCH LESS IN PRODUCTION.

PORT: the default port is 8000. It is hardcoded as "const int PORT = 8000;" in server.cpp.
AUTH: so is ADMIN_AUTH (as "const std::string ADMIN_AUTH = "Basic dXNlcjoxMjM0"; // -> user:1234 base64" in server.cpp) as user:1234. [1*]
To change these, you need change in the source and recompile.

To change the credentials (format: username:password) you must encode them in base64 first, you can use b64pwd to do this. [1*]

### yes, the password is safely stored in the source code :)

1) usage:
run the server:
  linux: 
    $ chmod +x ./server.bin
    $ ./server.bin
    
    now, it is serving the folder it was run at as the server directory, at localhost:PORT. (so, by  default: http://localhost:8000/)
    It will serve whatever folder you are in ($PWD), even if it isn't there itself.
    
    to publish it (not recommended - only to trusted people), you need to forward the PORT.
    The procedure to do this will vary depending on your ISP (internet company) and router brand.
    If you do it, it should end up looking like [http://<yourIPV4>:8000/]
    
2) compilation:
  using g++, linux:
    $ g++ -std=c++17 -o server.bin server.cpp 
    $ g++ -std=c++17 -o b64pwd.bin b64pwd.cpp 
    
  I don't know how to do it in windows.
  Just use WSL2! (windows subsystem for linux) Instructions:
  in an elevated (admin privileges) terminal:
    $ wsl --install
    [follow installation procedure]
    This will give you a linux environment.
    If "g++" is not found, install it.
    ( $ sudo apt install -y g++ or $ sudo pacman -S gcc)


1*:
b64pwd:
  usage, linux:
    $ ./b64pwd.bin
    this will prompt you to enter an username
    then a password; then it will output the base64 encoded value. (format: [Basic xxxxxxxxxxxxxxx])
    that value should be put in server.cpp as ADMIN_AUTH.

------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

hola mundo

-- servidor http y codificador de credenciales en base64 en C++ (standard: C++17) --

ESTE SERVIDOR NO DEBE SER USADO PUBLICAMENTE, MUCHO MENOS EN PRODUCCION.

PORT: (puerto) el puerto por defecto es 8000. Esta codificado en server.cpp como "const int PORT = 8000;".
AUTH: (autenticacion) ADMIN_AUTH tambien esta codificado (como "const std::string ADMIN_AUTH = "Basic dXNlcjoxMjM0"; // -> user:1234 base64" en server.cpp) como user:1234. [1*]
Para cambiar esto, necesitas cambiarlos en el codigo fuente y recompilar.

Para cambiar las credenciales (formato: nombre:contraseÃ±a) necesitas codificarla en base64, podes usar b64pwd para esto. [1*]


1) uso:
ejecutar el servidor:
  linux: 
    $ chmod +x ./server.bin
    $ ./server.bin
    
    ahora, esta sirviendo la carpeta desde la cual se ejecuto como el directorio del servidor, en localhost:PUERTO. (por defecto: http://localhost:8000/)
    Va a servir la carpeta en la que estas ($PWD), incluso si el binario no se encuentra ahi.
    
    para publicarlo (no recomendado - solo a gente de confianza), tenes que abrir el PUERTO.
    El procedimiento para eso va a variar dependiando de tu ISP (compaÃ±ia de internet) y la marca de tu router.
    Si lo haces, deberia verse asi: [http://<tuIPV4>:8000/]
    
2) compilar:
  usando g++, linux:
    $ g++ -std=c++17 -o server.bin server.cpp 
    $ g++ -std=c++17 -o b64pwd.bin b64pwd.cpp
    
  No se como se hace en windows.
  Usa WSL2! (windows subsystem for linux) Instrucciones:
  en una terminal elevada (privvilegios de admin):
    $ wsl --install
    [seguir procedimiento de instalacion]
    Esto proporciona un ambiente de Linux.
    Si no se encuentra "g++", instalalo:
    ( $ sudo apt install -y g++ or $ sudo pacman -S gcc)


1*:
b64pwd:
  uso, linux: 
    $ ./b64pwd.bin
    esto te va a pedir un nombre de usuario.
    luego una contraseÃ±a; luego va a dar el valor codificado en base64. (formato: [Basic xxxxxxxxxxxxxxx])
    ese valor debe ser puesto en server.cpp como ADMIN_AUTH.
