#include <iostream>
#include <string>
#include <sys/socket.h> /* socket, connect */
#include <netinet/in.h> /* struct sockaddr_in, struct sockaddr */
#include <netdb.h>      /* struct hostent, gethostbyname */
#include <arpa/inet.h>
#include <cctype> // for isalpha() || isdigit()
#include "helpers.h"
#include "requests.h"
#include "json.hpp"

using json = nlohmann::json;
using namespace std;

#define MAX_LENGTH_CREDIT 256
#define MAX_LENGTH_COOKIE 2000
#define MAX_LENGTH_TOKEN 2000

const char *SERVERADDR = "34.254.242.81";
const char *URL_REGISTER = "/api/v1/tema/auth/register";
const char *URL_LOGIN = "/api/v1/tema/auth/login";
const char *URL_ENTER_LIBRARY = "/api/v1/tema/library/access";
const char *URL_GET_BOOKS = "/api/v1/tema/library/books";
const char *URL_LOGOUT = "/api/v1/tema/auth/logout";
const char *CONTENT_TYPE = "application/json";

bool is_string(const string &str)
{
    if (str == " ")
        return false;
    for (char c : str)
    {
        if (!isalpha(c) && c != ' ')
        {
            return false;
        }
    }
    return true;
}

bool is_number(const string &str)
{
    for (char c : str)
    {
        if (!isdigit(c))
        {
            return false;
        }
    }
    return true;
}

char *extract_substring(char *input, const char *start, const char *end)
{
    char *substring_start = strstr(input, start);
    if (substring_start == NULL)
    {
        return NULL;
    }
    substring_start += strlen(start);

    char *substring_end = strstr(substring_start, end);
    if (substring_end == NULL)
    {
        return NULL;
    }

    int length = substring_end - substring_start;
    char *substring = new char[length + 1];
    strncpy(substring, substring_start, length);
    substring[length] = '\0';

    return substring;
}

int main(int argc, char *argv[])
{
    char *message;
    char *response;
    char **cookies = (char **)calloc(1, sizeof(char)); // aloc un singur cookie
    cookies[0] = (char *)calloc(MAX_LENGTH_COOKIE, sizeof(char));
    char *token = (char *)calloc(MAX_LENGTH_TOKEN, sizeof(char));
    json books;
    int login = -1; // nu este niciun user activ
    int enter = -1; // user-ul nu are acces la biblioteca
    int sockfd;
    string command;

    while (true)
    {
        getline(cin, command);
        if (command == "register")
        {
            string username;
            string password;
            json json;
            char **body_data = (char **)calloc(1, sizeof(char)); // aloc un singur client/string
            body_data[0] = (char *)calloc(MAX_LENGTH_CREDIT, sizeof(char));

            cout << "username=";
            getline(cin, username);
            cout << "password=";
            getline(cin, password);

            json["username"] = username;
            json["password"] = password;

            string body_str = json.dump();
            strcpy(body_data[0], body_str.c_str());

            sockfd = open_connection((char *)SERVERADDR, 8080, AF_INET, SOCK_STREAM, 0);
            message = compute_post_request((char *)SERVERADDR, (char *)URL_REGISTER, (char *)CONTENT_TYPE, body_data, 1, NULL, 0);
            send_to_server(sockfd, message);
            response = receive_from_server(sockfd);

            cout << response << endl;

            if (strstr(response, "Created"))
                cout << "User " << username << " has been successfully registered!" << endl;
            else
                cout << "Error: User " << username << " already exists!" << endl;
            close_connection(sockfd);
        }
        if (command == "login")
        {
            // in cazul in care se autentifica a doua oara in aceeasi sesiune
            if (login == 1)
            {
                cout << "Error: User already logged in! You need to log out before authenticating again." << endl;
            }
            else
            {
                string username;
                string password;
                json json;
                char **body_data = (char **)calloc(1, sizeof(char)); // aloc un singur client/string
                body_data[0] = (char *)calloc(MAX_LENGTH_CREDIT, sizeof(char));

                cout << "username=";
                getline(cin, username);
                cout << "password=";
                getline(cin, password);

                json["username"] = username;
                json["password"] = password;

                string body_str = json.dump();
                strcpy(body_data[0], body_str.c_str());

                sockfd = open_connection((char *)SERVERADDR, 8080, AF_INET, SOCK_STREAM, 0);
                message = compute_post_request((char *)SERVERADDR, (char *)URL_LOGIN, (char *)CONTENT_TYPE, body_data, 1, NULL, 0);
                send_to_server(sockfd, message);
                response = receive_from_server(sockfd);

                cout << response << endl;
                cookies[0] = extract_substring(response, "Set-Cookie: ", ";");
                // daca user-ul s-a autentificat cu succes
                if (cookies[0] != NULL)
                {
                    login = 1; // user ul este activ
                    cout << "The user has been successfully authenticated!" << endl;
                    cout << "Cookie: " << cookies[0] << endl;
                }
                else
                    cout << "Error: User login failed!";
                close_connection(sockfd);
            }
        }
        if (command == "enter_library")
        {
            if (login == 1)
            {
                sockfd = open_connection((char *)SERVERADDR, 8080, AF_INET, SOCK_STREAM, 0);
                message = compute_get_request((char *)SERVERADDR, (char *)URL_ENTER_LIBRARY, NULL,
                                              cookies, 1);
                send_to_server(sockfd, message);
                response = receive_from_server(sockfd);

                cout << response << endl;
                token = extract_substring(response, "{", "}");
                token = token + 9;
                token[strlen(token) - 1] = '\0';
                close_connection(sockfd);
                cout << "User has successfully accessed the library!" << endl;
                cout << "Token: " << token << endl;
                enter = 1;
            }
            else
                cout << "Error: You are not logged in!" << endl;
        }
        else if (command == "get_books")
        {
            if (enter == 1)
            {
                sockfd = open_connection((char *)SERVERADDR, 8080, AF_INET, SOCK_STREAM, 0);
                message = compute_get_token_request((char *)SERVERADDR, (char *)URL_GET_BOOKS, NULL,
                                                    cookies, 1, token);
                send_to_server(sockfd, message);
                response = receive_from_server(sockfd);

                cout << response << endl;
                string booksJSON = extract_substring(response, "[", "]");
                if (booksJSON == "")
                    cout << "No books found!" << endl;
                else
                {
                    books = json::parse("[" + booksJSON + "]");
                    cout << "Book List:" << endl;
                    for (const auto &book : books)
                    {
                        cout << "{id: " << book["id"] << ", title: " << book["title"] << "}" << endl;
                    }
                }
                close_connection(sockfd);
            }
            else
                cout << "Error: User does not have acces to the library!" << endl;
        }
        else if (command == "get_book")
        {
            string id;
            cout << "id=";
            getline(cin, id);

            if (enter == 1)
            {

                if (is_number(id))
                {

                    string url = "/api/v1/tema/library/books/" + id;
                    char *URL_GET_BOOK_ID = new char[url.length() + 1];
                    strcpy(URL_GET_BOOK_ID, url.c_str());
                    sockfd = open_connection((char *)SERVERADDR, 8080, AF_INET, SOCK_STREAM, 0);
                    message = compute_get_token_request((char *)SERVERADDR, (char *)URL_GET_BOOK_ID, NULL,
                                                        cookies, 1, token);
                    send_to_server(sockfd, message);
                    response = receive_from_server(sockfd);

                    cout << response << endl;

                    if (strstr(response, "Not Found"))
                        cout << "Error: No book with this id was found." << endl;
                    else
                    {
                        string bookID = extract_substring(response, "{", "}");
                        cout << "The book with id " << id << " is: {" << bookID << "}" << endl;
                    }
                }
                else
                    cout << "Error: Invalid id. The requested id is not a number!" << endl;
            }

            else
                cout << "Error: User does not have acces to the library!" << endl;
        }

        else if (command == "add_book")
        {

            if (enter == 1)
            {
                string title;
                string author;
                string genre;
                string page_count;
                string publisher;
                json json;
                char **body_data = (char **)calloc(1, sizeof(char)); // aloc un singur client/string
                body_data[0] = (char *)calloc(MAX_LENGTH_CREDIT, sizeof(char));

                cout << "title=";
                getline(cin, title);
                cout << "author=";
                getline(cin, author);
                cout << "genre=";
                getline(cin, genre);
                cout << "page_count=";
                getline(cin, page_count);
                cout << "publisher=";
                getline(cin, publisher);

                if (is_string(title) == false || is_string(author) == false || is_string(genre) == false ||
                    is_number(page_count) == false || is_string(publisher) == false)
                    cout << "The entered data is incomplete or does not respect the formatting.";
                else
                {
                    json["title"] = title;
                    json["author"] = author;
                    json["genre"] = genre;
                    json["page_count"] = page_count;
                    json["publisher"] = publisher;
                    string body_str = json.dump();
                    strcpy(body_data[0], body_str.c_str());

                    sockfd = open_connection((char *)SERVERADDR, 8080, AF_INET, SOCK_STREAM, 0);
                    message = compute_post_token_request((char *)SERVERADDR, (char *)URL_GET_BOOKS, (char *)CONTENT_TYPE, body_data, 1, NULL, 0, token);
                    send_to_server(sockfd, message);
                    response = receive_from_server(sockfd);

                    cout << response << endl;
                    close_connection(sockfd);
                }
            }
            else
                cout << "Error: User does not have acces to the library!" << endl;
        }
        else if (command == "delete_book")
        {
            if (enter == 1)
            {

                string id;
                cout << "id=";
                getline(cin, id);
                if (is_number(id))
                {

                    string url = "/api/v1/tema/library/books/" + id;
                    char *URL_GET_BOOK_ID = new char[url.length() + 1];
                    strcpy(URL_GET_BOOK_ID, url.c_str());
                    sockfd = open_connection((char *)SERVERADDR, 8080, AF_INET, SOCK_STREAM, 0);
                    message = compute_delete_request((char *)SERVERADDR, (char *)URL_GET_BOOK_ID, NULL,
                                                     cookies, 1, token);
                    send_to_server(sockfd, message);
                    response = receive_from_server(sockfd);

                    cout << response << endl;
                }
                else
                    cout << "Error: Invalid id. The requested id is not a number!" << endl;
            }
            else
                cout << "Error: User does not have acces to the library!" << endl;
        }
        else if (command == "logout")
        {
            if (login == 1)
            {
                sockfd = open_connection((char *)SERVERADDR, 8080, AF_INET, SOCK_STREAM, 0);
                message = compute_get_request((char *)SERVERADDR, (char *)URL_LOGOUT, NULL,
                                              cookies, 1);
                send_to_server(sockfd, message);
                response = receive_from_server(sockfd);

                cout << response << endl;
                // resetez tot
                login = -1;
                enter = -1;
            }
            else
                cout << "Error: You are not logged in!" << endl;
        }
        else if (command == "exit")
        {
            // logout
            if (login == 1)
            {
                sockfd = open_connection((char *)SERVERADDR, 8080, AF_INET, SOCK_STREAM, 0);
                message = compute_get_request((char *)SERVERADDR, (char *)URL_LOGOUT, NULL,
                                              cookies, 1);
                send_to_server(sockfd, message);
                response = receive_from_server(sockfd);

                cout << response << endl;
                // resetez tot
                login = -1;
                enter = -1;
            }

            break;
        }
    }

    return 0;
}
