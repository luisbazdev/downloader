#include "queue.h"

struct Queue *alloc_queue()
{
    struct Queue *q = malloc(sizeof(struct Queue));
    if(q == NULL)
        return NULL;
    q->head = NULL;
    q->tail = NULL;
    return q;
}

struct Page *alloc_page(char *url)
{
    struct Page *p = malloc(sizeof(struct Page));

    if(p == NULL)
    {
        fprintf(stderr, "Couldn't queue page with URL '%s', not enough memory!!!\n", url);
        free(p);
        return NULL;
    }

    p->url = malloc(sizeof(char) * (strlen(url) + 1));

    if(p->url == NULL)
    {
        fprintf(stderr, "Couldn't queue page with URL '%s', not enough memory!!!\n", url);
        free(p->url);
        free(p);
        return NULL;
    }

    strcpy(p->url, url);

    p->url[strlen(url)] = '\0';
    // this line was missing. my first C debugging session ever
    p->next = NULL;

    return p;
}

void enqueue(struct Queue *q, char *url)
{
    struct Page *p = alloc_page(url);
    if(p == NULL)
    {
        fprintf(stderr, "Couldn't queue page with URL '%s', not enough memory!!!\n", url);
        return;
    }
    // enqueueing starts here
    if(is_empty(q))
    {
        q->head = p;
        q->tail = p;
    } else{
        q->tail->next = p;
        q->tail = p;
    }
}

struct Page *dequeue(struct Queue *q)
{
    assert(!is_empty(q));
    struct Page *tmp = q->head;
    q->head = tmp->next;
    if(q->head == NULL)
        q->tail = NULL;
    // deallocate after using it
    return tmp;
}

void free_page(struct Page *p)
{
    if(p != NULL)
    {
        free(p->url);
        free(p);
        p = NULL;
    }
}

bool is_empty(struct Queue *q)
{
    return (q->head == NULL && q->tail == NULL);
}