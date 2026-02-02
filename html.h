#ifndef HTML_H
#define HTML_H
#include "queue.h"
#include "stringutils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <libxml/HTMLparser.h>
#include <libxml/xpath.h>
char *html_get_anchors(struct Queue *q, char *url, int depth, struct Page *page, char *htmlContent);
#endif