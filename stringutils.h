#ifndef STRINGUTILS_H
#define STRINGUTILS_H
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>
enum EXTRACT_URL_OPTS{
    PROTOCOL,
    PROTOCOL_HOST,
    PROTOCOL_HOST_URI,
    HOST,
    HOST_URI,
    URI,
};
bool isProtocolValid(char *url);
bool isProtocolHTTP(char *url);
bool isProtocolHTTPS(char *url);
char *extract_url_properties(char *url, enum EXTRACT_URL_OPTS opts); /*extracts properties from 'url' such as protocol, host and uri*/
char *get_depth_compatible_string(char *main_url, char *hrefValue);
bool is_uri_depth_compatible(char *url, char *uri, int depth); /*calculates whether uri is compatible to download based on its depth on url*/
//bool is_page_uri_depth_compatible(struct Page *page, char *uri, int depth); /*calculates whether uri is compatible to download based on its depth on url*/
#endif