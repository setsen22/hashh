#include "DS.h"

/* p-ийн зааж буй List-д x утгыг төгсгөлд хийнэ */
void l_push_back(List *p, Student x)
{
Elm *q = (Elm *)malloc(sizeof(Elm));

    q->x = x;
    q->next = NULL;

    if (p->head == NULL) {
        p->head = q;
        p->tail = q;
    } else {
        p->tail->next = q;
        p->tail = q;
    }

    p->len++;	/* Энд оруулах үйлдлийг хийнэ үү */
}

/* p-ийн зааж буй List-д x утгыг эхэнд хийнэ
   Бүх элементүүд нэг нэг байрлал хойшилно.
 */
void l_push_front(List *p, Student x)
{
 Elm *q = (Elm *)malloc(sizeof(Elm));

    q->x = x;
    q->next = p->head;

    p->head = q;

    if (p->tail == NULL)
        p->tail = q;

    p->len++;	/* Энд оруулах үйлдлийг хийнэ үү */
}

/*
  p-ийн зааж буй List-д x утгыг pos байрлалд хийнэ
  pos болон түүнээс хойшхи элементүүд нэг байрлал ухарна.
  Тухайн байрлал List-ийн сүүлийн индексээс их бол төгсгөлд орно.
 */
void l_insert(List *p, Student x, int pos)
{
 if (pos <= 0) {
        l_push_front(p, x);
        return;
    }

    if (pos >= p->len) {
        l_push_back(p, x);
        return;
    }

    Elm *q = (Elm *)malloc(sizeof(Elm));
    q->x = x;

    Elm *t = p->head;

    for (int i = 0; i < pos - 1; i++)
        t = t->next;

    q->next = t->next;
    t->next = q;

    p->len++;	/* Энд оруулах үйлдлийг хийнэ үү */
}


/*
  p-ийн зааж буй List-н эхлэлээс гаргана.
  List-ийн бүх элементүүд нэг нэг байрлал урагшилна
 */
void l_pop_front(List *p)
{
if (p->head == NULL)
        return;

    Elm *q = p->head;

    p->head = q->next;

    free(q);
    p->len--;

    if (p->head == NULL)
        p->tail = NULL;	/* Энд гаргах үйлдлийг хийнэ үү */
}

/* p-ийн зааж буй List-н төгсгөлөөс гаргана */
void l_pop_back(List *p)
{
if (p->head == NULL)
        return;

    if (p->head == p->tail) {
        free(p->head);

        p->head = NULL;
        p->tail = NULL;
        p->len = 0;

        return;
    }

    Elm *q = p->head;

    while (q->next != p->tail)
        q = q->next;

    free(p->tail);

    p->tail = q;
    p->tail->next = NULL;

    p->len--;	/* Энд гаргах үйлдлийг хийнэ үү */
}

/* p-ийн зааж буй List-н pos байрлалаас гаргана.
   pos болон түүнээс хойшхи элементүүд нэг байрлал урагшилна.
   pos байрлалаас гарах боломжгүй бол юу ч хийхгүй.
 */
void l_erase(List *p, int pos)
{
   if (pos < 0 || pos >= p->len)
        return;

    if (pos == 0) {
        l_pop_front(p);
        return;
    }

    Elm *q = p->head;

    for (int i = 0; i < pos - 1; i++)
        q = q->next;

    Elm *t = q->next;

    q->next = t->next;

    if (t == p->tail)
        p->tail = q;

    free(t);
    p->len--;	/* Энд гаргах үйлдлийг хийнэ үү */
}

/*
  p-ийн зааж буй List-н утгуудыг хэвлэнэ.
  Хамгийн эхний элементээс эхлэн дарааллаар, нэг мөрөнд
  нэг л элемент хэвлэнэ.
 */
void l_print(List *p)
{
 Elm *q;

    for (q = p->head; q != NULL; q = q->next) {
        printf("%s %s %s\n",
               q->x.ovog,
               q->x.ner,
               q->x.id);
    }       /* Энд хэвлэх үйлдлийг хийнэ үү */
}

/*
  p-ийн зааж буй List-с id-тай оюутныг хайн олдсон хаягийг буцаана.
  Олдохгүй бол NULL хаяг буцаана.
 */
Elm *l_search(List *p, const char id[])
{
   Elm *q;

    for (q = p->head; q != NULL; q = q->next) {
        if (strcmp(q->x.id, id) == 0)
            return q;
    }

    return NULL;        /*
          Энд хайх үйлдлийг хийнэ үү.
         */
}
