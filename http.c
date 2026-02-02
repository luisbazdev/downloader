#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

struct memory {
  char *response;
  size_t size;
};
 
struct memory *mem = NULL;

static size_t cb(char *data, size_t size, size_t nmemb, void *clientp)
{
    size_t realsize = size * nmemb;
    mem = (struct memory *)clientp;
 
    char *ptr = realloc(mem->response, mem->size + realsize + 1);
    if(!ptr)
        return 0;
 
    mem->response = ptr;
    memcpy(&(mem->response[mem->size]), data, realsize);
    mem->size += realsize;
    mem->response[mem->size] = 0;
    return realsize;
}

static size_t header_callback(char *buffer, size_t size, size_t nitems, void *userdata)
{
    size_t header_length = size * nitems;
    
    //printf("Header: %.*s\n", (int)(header_length), buffer); // print the Content-Type header
    
    return header_length;
}

char *http_download(char *url)
{
    struct memory chunk = {0};
    CURL *curl = curl_easy_init();
    if(curl)
    {
        printf("Downloading %s\n", url);

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, cb);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);
        curl_easy_setopt(curl, CURLOPT_HEADERFUNCTION, header_callback);
        curl_easy_setopt(curl, CURLOPT_HEADERDATA, NULL);
        CURLcode code = curl_easy_perform(curl);

        if(code == 0)
        {
            fprintf(stderr, "%s", curl_easy_strerror(code));
            return mem->response;
        }
        curl_easy_cleanup(curl);
    }
    return NULL;
}