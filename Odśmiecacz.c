#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/*  STRUKTURY  */

typedef struct Obiekt {
    struct Obiekt *atrybut[2];
    bool oznaczony;
    struct Obiekt *nast;
} Obiekt;

/*  ZMIENNE GLOBALNE  */

static Obiekt *lista_obiektow = NULL;
static Obiekt *zmienne[26] = { NULL };

/* STOS  */

typedef struct {
    Obiekt **dane;
    size_t rozmiar;
    size_t pojemnosc;
} Stos;

 static void stos_init(Stos *s) {
    s->dane = NULL;
    s->rozmiar = 0;
    s->pojemnosc = 0;
}

static void stos_push(Stos *s, Obiekt *o) {
    if (s->rozmiar == s->pojemnosc) {
        size_t nowa = s->pojemnosc ? s->pojemnosc * 2 : 16;
        Obiekt **tmp = realloc(s->dane, nowa * sizeof(*s->dane));
        if (!tmp) exit(1);
        s->dane = tmp;

    }
    s->dane[s->rozmiar++] = o;
}

static Obiekt *stos_pop(Stos *s) {
    return s->dane[--s->rozmiar];
}

static void stos_free(const Stos *s) {
    free(s->dane);
}

/*  OBSŁUGA OBIEKTÓW  */

static Obiekt *nowy_obiekt(void) {
    Obiekt *o = malloc(sizeof(*o));
    if (!o) exit(1);

    o->atrybut[0] = o->atrybut[1] = NULL;
    o->oznaczony = false;
    o->nast = lista_obiektow;
    lista_obiektow = o;

    return o;
}

/*  GARBAGE COLLECTOR  */

static void odsmiecanie(void) {
    Stos stos;
    stos_init(&stos);

    /* MARK */
    for (int i = 0; i < 26; i++) {
        if (zmienne[i] && !zmienne[i]->oznaczony) {
            zmienne[i]->oznaczony = true;
            stos_push(&stos, zmienne[i]);
        }
    }

    while (stos.rozmiar) {
        Obiekt *o = stos_pop(&stos);
        for (int i = 0; i < 2; i++) {
            Obiekt *a = o->atrybut[i];
            if (a && !a->oznaczony) {
                a->oznaczony = true;
                stos_push(&stos, a);
            }
        }
    }

    /* SWEEP */
    int licznik = 0;
    Obiekt **p = &lista_obiektow;

    while (*p) {
        if (!(*p)->oznaczony) {
            Obiekt *martwy = *p;
            *p = martwy->nast;
            free(martwy);
            licznik++;
        } else {
            (*p)->oznaczony = false;
            p = &(*p)->nast;
        }
    }

    stos_free(&stos);
    printf("%d\n", licznik);
}

/* ANALIZA WEJŚCIA   */

static void blad(int linia) {
    printf("-%d\n", linia);
    exit(0);
}

static Obiekt **lewa_strona(const char *s, int linia) {
    Obiekt **wsk = &zmienne[s[0] - 'a'];

    for (int i = 1; s[i]; i++) {
        if (!*wsk) blad(linia);
        wsk = &(*wsk)->atrybut[s[i] - '0'];
    }
    return wsk;
}

static Obiekt *prawa_strona(const char *s, int linia) {
    if (!strcmp(s, "$")) return NULL;
    if (!strcmp(s, "@")) return nowy_obiekt();

    Obiekt *o = zmienne[s[0] - 'a'];
    for (int i = 1; s[i]; i++) {
        if (!o) blad(linia);
        o = o->atrybut[s[i] - '0'];
    }
    return o;
}

/*  WEJŚCIE  */

static char *czytaj_linie(void) {
    size_t cap = 64, len = 0;
    char *buf = malloc(cap);
    int c;

    if (!buf) exit(1);

    while ((c = getchar()) != EOF && c != '\n') {
        if (len + 1 >= cap) {
            cap *= 2;
            char *tmp = realloc(buf, cap);
            if (!tmp) exit(1);
            buf = tmp;
        }
        buf[len++] = (char)c;
    }

    if (c == EOF && len == 0) {
        free(buf);
        return NULL;
    }

    buf[len] = '\0';
    return buf;
}

/* MAIN  */

int main(void) {
    char *linia;
    int nr = 0;

    while ((linia = czytaj_linie())) {
        nr++;

        if (!strcmp(linia, "#")) {
            odsmiecanie();
            free(linia);
            continue;
        }

        char *eq = strchr(linia, '=');
        if (!eq) blad(nr);

        *eq = '\0';

        Obiekt **cel = lewa_strona(linia, nr);
        Obiekt *wartosc = prawa_strona(eq + 1, nr);

        *cel = wartosc;
        free(linia);
    }
    return 0;
}
