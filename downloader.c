#include "downloader.h"
#include "http.h"
#include "html.h"
#include "queue.h"
#include "stringutils.h"
// gcc -o downloader downloader.c queue.c http.c html.c stringutils.c $(pkg-config --cflags --libs libxml-2.0) -lcurl
// TODO: what happens if we strcat on a dynamically allocated string with malloc()?
char *DOWNLOADER_OUTPUT_DIRECTORY;
char *DOWNLOADER_MAIN_URL;
bool DOWNLOADER_CROSS_HOST;
/* Number of whole paths i.e. '/' characters that need to be matched*/
int DOWNLOADER_DEPTH;

int main(int argc, char *argv[])
{
    if(argc != 4)
    {
        printf("Usage: ./downloader [url] [depth] [output directory]\n");
        return 1;
    }

    if(strlen(argv[1]) > 100)
    {
        fprintf(stderr, "URL is too large.\n");
        return 1;
    }

    DOWNLOADER_MAIN_URL = malloc(sizeof(char) * (strlen(argv[1]) + 1));
    DOWNLOADER_DEPTH = atoi(argv[2]);
    DOWNLOADER_CROSS_HOST = false;
    DOWNLOADER_OUTPUT_DIRECTORY = argv[3];
    strcpy(DOWNLOADER_MAIN_URL, argv[1]);
    strcat(DOWNLOADER_MAIN_URL, "\0");

    // fix later
    /*if(!isURLValid(url))
    {
        fprintf(stderr, "Download URL is not valid.\n");
        return 1;
    }*/



    struct Queue *q = alloc_queue();
    enqueue(q, DOWNLOADER_MAIN_URL);
    struct Page *p = NULL;
    
    if(!is_empty(q))
        mkdir(DOWNLOADER_OUTPUT_DIRECTORY, S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH);

    while(!is_empty(q))
    {
        p = dequeue(q);
        if(p != NULL)
        {
            char *page_content = http_download(p->url);
            char *filename = html_get_anchors(q, DOWNLOADER_MAIN_URL, DOWNLOADER_DEPTH, p, page_content);
            //save_page("./out/test.html", page_content);
            printf("%s\n", filename);
            free_page(p);
            free(filename);
        }
    }
    free(q);
    return 0;
}

int save_page(char *filename, char *content)
{
    FILE *fp = fopen(filename, "w");
    if(fp == NULL)
    {
        fprintf(stderr, "There was an error saving %s.\n", filename);
        return 1;
    }
    fputs(content, fp);
    fclose(fp);
    return 0;
}