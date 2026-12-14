#include "DS.h"

#define RED 1
#define BLACK 0

int less(const Student *a, const Student *b)
{
    return strcmp(a->id, b->id) < 0;
}

static int isRed(Elm *p)
{
    return p != NULL && p->color == RED;
}

/* Зүүн эргүүлэлт */
static void rotateLeft(RBT *t, Elm *x)
{
    Elm *y = x->R;

    x->R = y->L;

    if (y->L)
        y->L->L = y->L->L; /* Өөрчлөхгүй */

    y->L = x;

    /* Эцэг заагч хадгалдаггүй хувилбар */
}

/*
   Доорх оруулах, устгах үйлдлүүдийг
   эцэг заагч ашиглахгүй рекурсив байдлаар хэрэгжүүлнэ.
*/

static Elm *leftRotate(Elm *h)
{
    Elm *x = h->R;

    h->R = x->L;
    x->L = h;

    x->color = h->color;
    h->color = RED;

    return x;
}

static Elm *rightRotate(Elm *h)
{
    Elm *x = h->L;

    h->L = x->R;
    x->R = h;

    x->color = h->color;
    h->color = RED;

    return x;
}

static void flipColors(Elm *h)
{
    h->color = !h->color;

    if (h->L)
        h->L->color = !h->L->color;

    if (h->R)
        h->R->color = !h->R->color;
}

static Elm *fixUp(Elm *h)
{
    if (isRed(h->R))
        h = leftRotate(h);

    if (isRed(h->L) && isRed(h->L->L))
        h = rightRotate(h);

    if (isRed(h->L) && isRed(h->R))
        flipColors(h);

    return h;
}

static Elm *insert(Elm *h, const Student *x)
{
    if (h == NULL) {
        Elm *p = malloc(sizeof(Elm));

        if (p == NULL)
            exit(1);

        p->x = *x;
        p->color = RED;
        p->L = NULL;
        p->R = NULL;

        return p;
    }

    if (less(x, &h->x))
        h->L = insert(h->L, x);

    else if (less(&h->x, x))
        h->R = insert(h->R, x);

    else
        h->x = *x;

    return fixUp(h);
}

void rb_put(RBT *ptree, const Student *px)
{
    ptree->root = insert(ptree->root, px);

    if (ptree->root)
        ptree->root->color = BLACK;
}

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

static Elm *moveRedLeft(Elm *h)
{
    flipColors(h);

    if (h->R && isRed(h->R->L)) {
        h->R = rightRotate(h->R);
        h = leftRotate(h);
        flipColors(h);
    }

    return h;
}

static Elm *moveRedRight(Elm *h)
{
    flipColors(h);

    if (h->L && isRed(h->L->L)) {
        h = rightRotate(h);
        flipColors(h);
    }

    return h;
}

static Elm *minNode(Elm *h)
{
    while (h->L)
        h = h->L;

    return h;
}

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

static Elm *deleteNode(Elm *h, const char id[])
{
    if (strcmp(id, h->x.id) < 0) {

        if (h->L) {
            if (!isRed(h->L) && !isRed(h->L->L))
                h = moveRedLeft(h);

            h->L = deleteNode(h->L, id);
        }

    } else {

        if (isRed(h->L))
            h = rightRotate(h);

        if (strcmp(id, h->x.id) == 0 && h->R == NULL) {
            free(h);
            return NULL;
        }

        if (h->R) {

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

void rb_del(RBT *ptree, const char id[])
{
    if (ptree->root == NULL)
        return;

    if (rb_get(ptree, id) == NULL)
        return;

    if (!isRed(ptree->root->L) &&
        !isRed(ptree->root->R))
        ptree->root->color = RED;

    ptree->root = deleteNode(ptree->root, id);

    if (ptree->root)
        ptree->root->color = BLACK;
}

void print(Elm *p)
{
    if (p)
        printf("%s %s %d %.1f\n",
               p->x.name,
               p->x.id,
               p->x.age,
               p->x.gpa);
    else
        printf("None\n");
}