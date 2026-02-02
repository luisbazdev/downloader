#include "html.h"

#define XPATH_EXPRESSION "//a[@href]//@href"

char *html_get_anchors(struct Queue *q, char *main_url, int depth, struct Page *page, char *htmlContent)
{
    htmlDocPtr doc = htmlReadDoc((const xmlChar *) htmlContent, NULL, NULL, HTML_PARSE_NOERROR | HTML_PARSE_NOWARNING);
    if(doc == NULL)
    {
        fprintf(stderr, "There was an error parsing the HTML.\n");
    }
    xmlXPathContextPtr xpathContextPtr = xmlXPathNewContext(doc);
    xmlXPathObjectPtr eval = xmlXPathEval (XPATH_EXPRESSION, xpathContextPtr);
    
    if(eval == NULL)
    {
        fprintf(stderr, "Failed to evaluate expression.\n");
    }

    xmlNodeSetPtr nodeset = eval->nodesetval;
    if(!xmlXPathNodeSetIsEmpty(nodeset))
    {
        for(int i = 0; i < xmlXPathNodeSetGetLength(nodeset); i++)
        {
            xmlNodePtr node = xmlXPathNodeSetItem(nodeset, i);
            char *hrefValue = xmlNodeGetContent(node);
            
            /*
            check if the URL shares same host, the function call below
            assumes it does.
            */
            bool compatible = is_uri_depth_compatible(main_url, hrefValue, depth);
            
            if(!compatible)
                continue; 
            /*the resulting depth compatible string could be calculated
            as follows:
            
            1. recreate the original URL string with no URI
            2. copy the hrefValue to this resulting array*/

            char *str = get_depth_compatible_string(main_url, hrefValue);
            enqueue(q, str);
            //printf("%s is compatible with %s using %d depth.\n", hrefValue, main_url, depth);
            return str;
        }
    }
    else
    {
        printf("Couldn't find any nodes.\n");
    }

    xmlXPathFreeObject(eval);
    xmlXPathFreeContext(xpathContextPtr);
    return NULL;
}