// quick an dirty server for files in C++
// iteration 1 (build 1) standard: C++17

/*
THIS SERVER IS NOT TO BE USED IN PUBLIC SETTINGS, MUCH LESS IN PRODUCTION.
ESTE SERVIDOR NO DEBE SER USADO PUBLICAMENTE, MUCHO MENOS EN PRODUCCION.

Credits:
Jimena Neumann - schjmann19@gmail.com
Alina Kravetska - alikrv@protonmail.com
*/


#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <string>
#include <cstring>
#include <netinet/in.h>
#include <unistd.h>
#include <algorithm> //r

using namespace std;
namespace fs = filesystem; 

//  const string ADMIN_AUTH = "Basic dGV4dHVyYXdhc2Q6MjEwMjA5"; // -> texturawasd:210209 base64
//  const string ADMIN_AUTH = "Basic YWRtaW46MTIzNA=="; // -> admin:1234 base64
    const string ADMIN_AUTH = "Basic dXNlcjoxMjM0"; // -> user:1234 base64

const int PORT = 8000; // <- I THINK 8000 IS THE ONE U USE IDRK

fs::path base_dir = fs::canonical(fs::current_path()); // dont go off the mother directory 

string http_response(int code, const string &message, const string &body) {
    ostringstream oss;
    oss << "HTTP/1.1 " << code << " " << message << "\r\n"
        << "Content-Type: text/html\r\n"
        << "Content-Length: " << body.size() << "\r\n";

    if (code == 401) {
        oss << "WWW-Authenticate: Basic realm=\"My Server\"\r\n";
    }

    oss << "\r\n" << body;
    return oss.str();
}

string list_directory(const fs::path &path) {
    ostringstream body;
    body << "<html><body><h1>dir list :3</h1><ul>";
    for (const auto &entry : fs::directory_iterator(path)) {
        string name = entry.path().filename().string();
        body << "<li><a href=\"" << name << "\">" << name << "</a></li>";
    }
    body << "</ul></body></html>";
    return body.str();
}

string handle_request(const string &request) {
    if (request.find("Authorization: ") == string::npos)
        return http_response(401, "Unauthorized", "<h1>401 Unauthorized</h1>");

    string auth_line;
    istringstream iss(request);
    string line;
    while (getline(iss, line)) {
        if (line.compare(0, 15, "Authorization: ") == 0) {
            auth_line = line.substr(15);
            break;
        }
    }

    // strip crlf
    auth_line.erase(remove(auth_line.begin(), auth_line.end(), '\r'), auth_line.end());
    auth_line.erase(remove(auth_line.begin(), auth_line.end(), '\n'), auth_line.end());

    if (auth_line != ADMIN_AUTH)
        return http_response(403, "Forbidden", "<h1>403 Forbidden</h1>");

    string path;
    if (size_t start = request.find("GET /"); start != string::npos) {
        size_t end = request.find(' ', start + 4);
        path = request.substr(start + 5, end - (start + 5));
    }

    // decode url thingies
    replace(path.begin(), path.end(), '%', '_'); // crude fallback

    fs::path requested = base_dir / path;
    error_code ec;
    fs::path resolved = fs::weakly_canonical(requested, ec);
    fs::path canonical_base = fs::canonical(base_dir, ec);

    if (ec || resolved.string().find(canonical_base.string()) != 0) {
        return http_response(403, "Forbidden", "<h1>403 Forbidden</h1><p>Access denied.</p>");
    }

    if (fs::is_directory(resolved)) {
        ostringstream body;
        body << "<html><body><h1>Directory Listing</h1><ul>";

        // add ".." link if not at base_dir
        if (resolved != base_dir) {
            fs::path rel = fs::relative(resolved.parent_path(), base_dir);
            body << "<li><a href=\"/" << rel.string() << "\">..</a></li>";
        }

        for (const auto &entry : fs::directory_iterator(resolved)) {
            fs::path rel_path = fs::relative(entry.path(), base_dir);
            string display_name = entry.path().filename().string();

            if (fs::is_directory(entry.status())) {
                body << "<li><a href=\"/" << rel_path.string() << "/\">" << display_name << "/</a></li>";
            } else {
                body << "<li><a href=\"/" << rel_path.string() << "\">" << display_name << "</a></li>";
            }
        }


        body << "</ul></body></html>";
        return http_response(200, "OK", body.str());
    }

    if (fs::exists(resolved) && fs::is_regular_file(resolved)) {
        ifstream file(resolved, ios::binary);
        ostringstream contents;
        contents << file.rdbuf();
        string data = contents.str();
        return "HTTP/1.1 200 OK\r\nContent-Length: " + to_string(data.size()) + "\r\n\r\n" + data;
    }

    return http_response(404, "Not Found", "<h1>404 Not Found</h1>");
}



int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 10);

    cout << "Serving from: " << base_dir << "\n";
    cout << "Listening on port " << PORT << "...\n";

    while (true) {
        int client = accept(server_fd, nullptr, nullptr);
        char buffer[4096] = {};
        read(client, buffer, sizeof(buffer));
        string response = handle_request(buffer);
        send(client, response.c_str(), response.size(), 0);
        close(client);
    }

    return 0; // :)
}
