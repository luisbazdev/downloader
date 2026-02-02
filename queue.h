#ifndef QUEUE_H
#define QUEUE_H
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>

struct Page
{
    char *url;
    char *protocol;
    char *host;
    char *uri;
    uint depth_compatible;
    struct Page *next;
};

/*struct Page
{
    char *url;
    struct Page *next;
};*/

struct Queue
{
    struct Page *head;
    struct Page *tail;
};
struct Queue *alloc_queue();
struct Page *alloc_page(char *url);
void enqueue(struct Queue *q, char *url);
/* does not deallocate the dynamically allocated page, has to be done using free_page()*/
struct Page *dequeue(struct Queue *q);
void free_page(struct Page *q);
bool is_empty(struct Queue *q);
#endif