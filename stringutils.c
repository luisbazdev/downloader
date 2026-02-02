#include "stringutils.h"
bool isProtocolValid(char *url)
{
    return (isProtocolHTTP(url) || isProtocolHTTPS(url));
}

bool isProtocolHTTP(char *url)
{
    return strncmp(url, "http://", 7) == 0;
}

bool isProtocolHTTPS(char *url)
{
    return strncmp(url, "https://", 8) == 0;
}

/* has to include '.www'*/
/*bool isURLValid(char *url)
{
    int i, length = strlen(url);
    if(isProtocolHTTP(url)) i = 11;
    else if(isProtocolHTTPS(url)) i = 12;
    else return false;

    // scan host
    while(i < length && url[i] != '.')
    {
        if(!isalnum(url[i++]))
            return false;
    }

    if(i >= length || url[i-1] == '.') 
        return false;

    // scan URI paths
    while(i < length && (isalpha(url[i]) || url[i] == '.'))
    {
        if(url[i] == '.')
        {
            if(url[i-1] == '.') return false;
        }
        i++;
    }

    // reached URL end (url has no URI)
    if(i == length)
    {
        if(url[i-1] == '.') 
            return false;
        return true;
    }
    else if(url[i] != '/')
        return false;

    return true;
}*/

char *get_url_protocol_with_host(char *url)
{
    int i, start;

    if(isProtocolHTTP(url))
        i = start = 11;
    else if(isProtocolHTTPS(url)) 
        i = start = 12;
    else 
        return NULL;

    size_t length = strlen(url);
    
    while(i < length && url[i] != '/')
    {
        i++;
    }
}
char *get_depth_compatible_string(char *main_url, char *hrefValue)
{
    char *url_protocol_host = extract_url_properties(main_url, PROTOCOL_HOST);
    char *str = malloc(strlen(url_protocol_host) + strlen(hrefValue) + 1);
    strcpy(str, url_protocol_host);
    free(url_protocol_host);
    strcat(str, hrefValue);
    strcat(str, "\0");
    return str;
}

char *extract_url_properties(char *url, enum EXTRACT_URL_OPTS opts)
{
    char *_url = malloc(sizeof(char) * strlen(url) + 1);
    /*extract protocol*/
    if(opts <= 2)
    {
        if(isProtocolHTTP(url))
            strcpy(_url, "http://");
        else if(isProtocolHTTPS(url))
            strcpy(_url, "https://");
        else
            fprintf(stderr, "URL protocol is NOT valid!!!\n");
        strcat(_url, "\0");
    }
    int end = -1;

    /*extract host*/
    if(opts >= 1 && opts <= 4)
    {
        int start; end = start = 6;

        do{
            start++; end++;
        } while(url[start] == '/');

        while(url[end] != '/') end++;

        char *str = malloc(sizeof(char) * (end - start) + 1);

        int i = 0;

        while(start < end)
        {
            str[i] = url[start];
            i++; start++;
        }

        str[i] = '\0';
        strcat(_url, str);
        
        free(str);
    }

    /*extract uri*/
    if(opts >= 4 || opts == 2)
    {
        /*host wasnt extracted therefore we need to reach uri from start*/
        if(end == -1)
        {
            int start = 0;

            if(isProtocolHTTP(url)) 
                start = 7;
            else
                start = 8;
            
            end = start;

            while(url[end] != '/')
                end++;

            start = end;

            while(end < strlen(url))
                end++;
            
            char *str = malloc(sizeof(char) * (end - start + 1));

            int i = 0;

            while(start < end)
            {   
                str[i++] = url[start++];
            }

            str[i] = '\0';
            strcpy(_url, str);

            free(str);
        }
        else
        {
            int start = end;
        
            while(end < strlen(url))
                end++;
        
            char *str = malloc(sizeof(char) * (end - start));

            int i = 0;

            while(start < end)
            {
                str[i++] = url[start++];
            }

            strcat(_url, str);
            free(str);
        }
    }
    //strcat(_url, "\0");
    return _url;
}

/*URL paths utils*/
bool is_uri_depth_compatible(char *main_url, char *uri, int depth)
{
    // TODO: what if depth is greater than the slashes in the url?
    int MATCH_ALL_PATHS = 0;
    // depth 0: all uris are OK as long as the host is the same.
    if(depth == 0) return true;
    // depth -1: all paths of the original URL need to be matched.
    if(depth == -1) MATCH_ALL_PATHS = 1;

    char *uri_path = extract_url_properties(main_url, URI);
    int i = 0, slashes = 0;

    while(i < strlen(uri_path) && i < strlen(uri)){
        if(slashes != 0 && ((slashes - 1) == depth)) return true;

        if(uri_path[i] == uri[i])
        {
            if(uri[i] == '/') slashes++;
            i++;
        }
        else break;
    }

    if(MATCH_ALL_PATHS)
        return (i == strlen(uri_path));

    free(uri_path);
    uri_path = NULL;

    return false;
}