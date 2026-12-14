#include "DS.h"

#define RED 1
#define BLACK 0

/*
    Хоёр оюутны ID-г харьцуулах
*/
int less(const Student *a, const Student *b)
{
    return strcmp(a->id, b->id) < 0;
}

/*
    Зүүн хүүхэд улаан эсэх
*/
static int isRed(Elm *p)
{
    return p != NULL && p->color == RED;
}

/*
    Зүүн эргүүлэлт
*/
static Elm *rotateLeft(Elm *h)
{
    Elm *x = h->R;

    h->R = x->L;
    x->L = h;

    x->color = h->color;
    h->color = RED;

    return x;
}

/*
    Баруун эргүүлэлт
*/
static Elm *rotateRight(Elm *h)
{
    Elm *x = h->L;

    h->L = x->R;
    x->R = h;

    x->color = h->color;
    h->color = RED;

    return x;
}

/*
    Өнгө солих
*/
static void flipColors(Elm *h)
{
    h->color = !h->color;

    if (h->L != NULL)
        h->L->color = !h->L->color;

    if (h->R != NULL)
        h->R->color = !h->R->color;
}

/*
    Модны тэнцвэрийг сэргээх
*/
static Elm *fixUp(Elm *h)
{
    if (isRed(h->R))
        h = rotateLeft(h);

    if (isRed(h->L) && isRed(h->L->L))
        h = rotateRight(h);

    if (isRed(h->L) && isRed(h->R))
        flipColors(h);

    return h;
}

/*
    Оруулах
*/
static Elm *insert(Elm *h, const Student *px)
{
    if (h == NULL) {
        Elm *p = (Elm *)malloc(sizeof(Elm));

        if (p == NULL)
            exit(1);

        p->x = *px;
        p->color = RED;
        p->L = NULL;
        p->R = NULL;

        return p;
    }

    if (less(px, &h->x)) {
        h->L = insert(h->L, px);
    }
    else if (less(&h->x, px)) {
        h->R = insert(h->R, px);
    }
    else {
        h->x = *px;
    }

    return fixUp(h);
}

/*
    PUT
*/
void rb_put(RBT *ptree, const Student *px)
{
    ptree->root = insert(ptree->root, px);

    if (ptree->root != NULL)
        ptree->root->color = BLACK;
}

/*
    GET
*/
Elm *rb_get(const RBT *ptree, const char id[])
{
    Elm *p = ptree->root;

    while (p != NULL) {
        int c = strcmp(id, p->x.id);

        if (c < 0)
            p = p->L;
        else if (c > 0)
            p = p->R;
        else
            return p;
    }

    return NULL;
}

/*
    Зүүн тал руу улаан холбоос шилжүүлэх
*/
static Elm *moveRedLeft(Elm *h)
{
    flipColors(h);

    if (h->R != NULL && isRed(h->R->L)) {
        h->R = rotateRight(h->R);
        h = rotateLeft(h);
        flipColors(h);
    }

    return h;
}

/*
    Баруун тал руу улаан холбоос шилжүүлэх
*/
static Elm *moveRedRight(Elm *h)
{
    flipColors(h);

    if (h->L != NULL && isRed(h->L->L)) {
        h = rotateRight(h);
        flipColors(h);
    }

    return h;
}

/*
    Хамгийн бага элементийг олох
*/
static Elm *minNode(Elm *h)
{
    while (h->L != NULL)
        h = h->L;

    return h;
}

/*
    Хамгийн бага элементийг устгах
*/
static Elm *deleteMin(Elm *h)
{
    if (h->L == NULL) {
        free(h);
        return NULL;
    }

    if (!isRed(h->L) && !isRed(h->L->L))
        h = moveRedLeft(h);

    h->L = deleteMin(h->L);

    return fixUp(h);
}

/*
    Үндсэн устгах функц
*/
static Elm *deleteNode(Elm *h, const char id[])
{
    if (strcmp(id, h->x.id) < 0) {

        if (h->L != NULL) {

            if (!isRed(h->L) && !isRed(h->L->L))
                h = moveRedLeft(h);

            h->L = deleteNode(h->L, id);
        }

    } else {

        if (isRed(h->L))
            h = rotateRight(h);

        if (strcmp(id, h->x.id) == 0 && h->R == NULL) {
            free(h);
            return NULL;
        }

        if (h->R != NULL) {

            if (!isRed(h->R) && !isRed(h->R->L))
                h = moveRedRight(h);

            if (strcmp(id, h->x.id) == 0) {

                Elm *m = minNode(h->R);

                h->x = m->x;

                h->R = deleteMin(h->R);

            } else {

                h->R = deleteNode(h->R, id);

            }
        }
    }

    return fixUp(h);
}

/*
    DEL
*/
void rb_del(RBT *ptree, const char id[])
{
    if (ptree->root == NULL)
        return;

    if (rb_get(ptree, id) == NULL)
        return;

    if (!isRed(ptree->root->L) &&
        !isRed(ptree->root->R)) {

        ptree->root->color = RED;
    }

    ptree->root = deleteNode(ptree->root, id);

    if (ptree->root != NULL)
        ptree->root->color = BLACK;
}

/*
    Хэвлэх
*/
void print(Elm *p)
{
    if (p != NULL) {
        printf("%s %s %d %.1f\n",
               p->x.name,
               p->x.id,
               p->x.age,
               p->x.gpa);
    }
    else {
        printf("None\n");
    }
}