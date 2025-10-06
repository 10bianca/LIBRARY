#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include "helpers.h"
#include "requests.h"

using namespace std;

char *compute_get_request(char *host, char *url, char *query_params,
                          char **cookies, int cookies_count)
{
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(LINELEN, sizeof(char));

    // Step 1: write the method name, URL, request params (if any) and protocol type
    if (query_params != NULL)
    {
        sprintf(line, "GET %s?%s HTTP/1.1", url, query_params);
    }
    else
    {
        sprintf(line, "GET %s HTTP/1.1", url);
    }

    compute_message(message, line);

    // Step 2: add the host
    sprintf(line, "Host: %s", host);
    compute_message(message, line);

    // Step 3 (optional): add headers and/or cookies, according to the protocol format
    if (cookies != NULL)
    {
        for (int i = 0; i < cookies_count; i++)
        {
            if (strcmp(cookies[i], ""))
            {
                sprintf(line, "Cookie: %s", cookies[i]);
                compute_message(message, line);
            }
        }
    }

    // Step 4: add final new line
    compute_message(message, "");
    return message;
}

char *compute_get_token_request(char *host, char *url, char *query_params,
                                char **cookies, int cookies_count, char *token)
{
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(LINELEN, sizeof(char));

    // Step 1: write the method name, URL, request params (if any) and protocol type
    if (query_params != NULL)
    {
        sprintf(line, "GET %s?%s HTTP/1.1", url, query_params);
    }
    else
    {
        sprintf(line, "GET %s HTTP/1.1", url);
    }

    compute_message(message, line);

    // Step 2: add the host
    sprintf(line, "Host: %s", host);
    compute_message(message, line);

    // Step 3 (optional): add headers and/or cookies, according to the protocol format
    if (cookies != NULL)
    {
        for (int i = 0; i < cookies_count; i++)
        {

            sprintf(line, "Cookie: %s", cookies[i]);
            compute_message(message, line);
        }
    }

    if (token != NULL)
    {
        sprintf(line, "Authorization: Bearer %s", token);
        compute_message(message, line);
    }

    // Step 4: add final new line
    compute_message(message, "");
    return message;
}

char *compute_delete_request(char *host, char *url, char *query_params,
                             char **cookies, int cookies_count, char *token)
{
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(LINELEN, sizeof(char));

    // Step 1: write the method name, URL, request params (if any) and protocol type
    if (query_params != NULL)
    {
        sprintf(line, "DELETE %s?%s HTTP/1.1", url, query_params);
    }
    else
    {
        sprintf(line, "DELETE %s HTTP/1.1", url);
    }

    compute_message(message, line);

    // Step 2: add the host
    sprintf(line, "Host: %s", host);
    compute_message(message, line);

    // Step 3 (optional): add headers and/or cookies, according to the protocol format
    if (cookies != NULL)
    {
        for (int i = 0; i < cookies_count; i++)
        {

            sprintf(line, "Cookie: %s", cookies[i]);
            compute_message(message, line);
        }
    }

    if (token != NULL)
    {
        sprintf(line, "Authorization: Bearer %s", token);
        compute_message(message, line);
    }

    // Step 4: add final new line
    compute_message(message, "");
    return message;
}

char *compute_post_request(char *host, char *url, char *content_type, char **body_data,
                           int body_data_fields_count, char **cookies, int cookies_count)
{
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(LINELEN, sizeof(char));
    char *body_data_buffer = (char *)calloc(LINELEN, sizeof(char));

    // Step 1: write the request line
    sprintf(line, "POST %s HTTP/1.1", url);
    compute_message(message, line);

    // Step 2: write the Host header
    sprintf(line, "Host: %s", host);
    compute_message(message, line);

    // Step 3: add necessary headers
    int body_data_length = 0;
    for (int i = 0; i < body_data_fields_count; i++)
    {
        body_data_length += strlen(body_data[i]);
    }
    sprintf(line, "Content-Type: %s", content_type);
    compute_message(message, line);
    sprintf(line, "Content-Length: %d", body_data_length);
    compute_message(message, line);

    // Step 4 (optional): add cookies
    if (cookies != NULL)
    {
        for (int i = 0; i < cookies_count; i++)
        {
            sprintf(line, "Cookie: %s", cookies[i]);
            compute_message(message, line);
        }
    }

    // Step 5: add new line at end of header
    sprintf(line, "");
    compute_message(message, line);

    // Step 6: add the actual payload data
    for (int i = 0; i < body_data_fields_count; i++)
    {
        strcat(body_data_buffer, body_data[i]);
    }
    compute_message(message, body_data_buffer);

    free(line);
    return message;
}

char *compute_post_token_request(char *host, char *url, char *content_type, char **body_data,
                                 int body_data_fields_count, char **cookies, int cookies_count, char *token)
{
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(LINELEN, sizeof(char));
    char *body_data_buffer = (char *)calloc(LINELEN, sizeof(char));

    // Step 1: write the request line
    sprintf(line, "POST %s HTTP/1.1", url);
    compute_message(message, line);

    // Step 2: write the Host header
    sprintf(line, "Host: %s", host);
    compute_message(message, line);

    // Step 3: add necessary headers
    int body_data_length = 0;
    for (int i = 0; i < body_data_fields_count; i++)
    {
        body_data_length += strlen(body_data[i]);
    }
    sprintf(line, "Content-Type: %s", content_type);
    compute_message(message, line);
    sprintf(line, "Content-Length: %d", body_data_length);
    compute_message(message, line);

    // Step 4 (optional): add cookies
    if (cookies != NULL)
    {
        for (int i = 0; i < cookies_count; i++)
        {
            sprintf(line, "Cookie: %s", cookies[i]);
            compute_message(message, line);
        }
    }

    if (token != NULL)
    {
        sprintf(line, "Authorization: Bearer %s", token);
        compute_message(message, line);
    }

    // Step 5: add new line at end of header
    sprintf(line, "");
    compute_message(message, line);

    // Step 6: add the actual payload data
    for (int i = 0; i < body_data_fields_count; i++)
    {
        strcat(body_data_buffer, body_data[i]);
    }
    compute_message(message, body_data_buffer);

    free(line);
    return message;
}
