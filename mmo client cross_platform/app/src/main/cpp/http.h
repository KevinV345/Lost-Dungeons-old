#ifndef HTTP_H_INCLUDED
#define HTTP_H_INCLUDED

struct Response {
    std::string data;
    long http_code;
};

// Función de escritura de datos de cURL
size_t write_callback(void *ptr, size_t size, size_t nmemb, std::string *data) {
    data->append((char*)ptr, size * nmemb);
    return size * nmemb;
}

// Función para realizar una solicitud POST
Response http_post(const std::string& url, const std::string& body) {
    Response response;

    // Inicializar cURL
    CURL *curl = curl_easy_init();
    if (curl) {
        // Establecer la URL objetivo
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

        // Establecer el cuerpo de la solicitud
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());

        // Definir la función de escritura de datos
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response.data);

        // Realizar la solicitud HTTP POST
        CURLcode res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            std::cerr << "Error en la solicitud: " << curl_easy_strerror(res) << std::endl;
        }

        // Obtener el código de estado HTTP
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response.http_code);

        // Limpiar y liberar recursos
        curl_easy_cleanup(curl);
    } else {
        std::cerr << "Error al inicializar cURL." << std::endl;
    }

    return response;
}

#endif // HTTP_H_INCLUDED
