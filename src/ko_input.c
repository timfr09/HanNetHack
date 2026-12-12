/* NetHack 3.7  ko_input.c */
/* Copyright (c) HanNetHack Project, 2026. */
/* NetHack may be freely redistributed.  See license for details. */

#include "hack.h"

#ifdef ENABLE_NLS

#include "i18n.h"
#include "ko_input.h"
#include <string.h>

/*
 * Thin overlay: after getlin(), rewrite Korean player text into the
 * English keys the stock parsers expect.  Display translations stay in
 * the .mo catalog; we reverse-lookup them at runtime.
 */

struct ko_pair {
    const char *ko; /* UTF-8 Korean (or alias) */
    const char *en; /* English canonical form for parsers */
    int ko_len;
};

static struct ko_pair *mon_pairs;
static int mon_npairs;
static struct ko_pair *obj_pairs;
static int obj_npairs;
static struct ko_pair *mod_pairs;
static int mod_npairs;
static boolean cache_ready;

/* Fixed aliases (not derived from gettext). */
static const struct ko_pair fixed_aliases[] = {
    { "없음", "none", 0 },
    { "아무것도", "nothing", 0 },
    { "랜덤", "random", 0 },
    { "도움말", "help", 0 },
    { "도움", "help", 0 },
    { (const char *) 0, (const char *) 0, 0 }
};

static int
pair_cmp_len_desc(const void *a, const void *b)
{
    const struct ko_pair *pa = (const struct ko_pair *) a;
    const struct ko_pair *pb = (const struct ko_pair *) b;

    if (pa->ko_len != pb->ko_len)
        return pb->ko_len - pa->ko_len;
    return strcmp(pa->ko, pb->ko);
}

static void
free_pairs(struct ko_pair **arr, int *n)
{
    int i;

    if (!*arr)
        return;
    for (i = 0; i < *n; i++) {
        if ((*arr)[i].ko)
            free((genericptr_t) (*arr)[i].ko);
        if ((*arr)[i].en)
            free((genericptr_t) (*arr)[i].en);
    }
    free((genericptr_t) *arr);
    *arr = (struct ko_pair *) 0;
    *n = 0;
}

void
ko_input_invalidate_cache(void)
{
    free_pairs(&mon_pairs, &mon_npairs);
    free_pairs(&obj_pairs, &obj_npairs);
    free_pairs(&mod_pairs, &mod_npairs);
    cache_ready = FALSE;
}

static void
add_pair(struct ko_pair **arr, int *n, int *cap,
         const char *ko, const char *en)
{
    struct ko_pair *p;
    int klen;

    if (!ko || !*ko || !en || !*en)
        return;
    if (!strcmp(ko, en))
        return;

    klen = (int) strlen(ko);
    if (*n >= *cap) {
        int ncap = *cap ? *cap * 2 : 64;
        struct ko_pair *narr =
            (struct ko_pair *) alloc((unsigned) ncap * sizeof *narr);

        if (*arr) {
            memcpy(narr, *arr, (size_t) (*n) * sizeof *narr);
            free((genericptr_t) *arr);
        }
        *arr = narr;
        *cap = ncap;
    }
    p = &(*arr)[*n];
    p->ko = dupstr(ko);
    p->en = dupstr(en);
    p->ko_len = klen;
    (*n)++;
}

/* Replace first occurrence of 'from' with 'to' in buf (BUFSZ-safe). */
static boolean
str_replace_once(char *buf, size_t bufsz, const char *from, const char *to)
{
    char *p;
    size_t from_len, to_len, prefix, suffix, need;
    char tmp[BUFSZ];

    if (!buf || !from || !*from || !to)
        return FALSE;
    p = strstr(buf, from);
    if (!p)
        return FALSE;

    from_len = strlen(from);
    to_len = strlen(to);
    prefix = (size_t) (p - buf);
    suffix = strlen(p + from_len);
    need = prefix + to_len + suffix + 1;
    if (need > bufsz || need > sizeof tmp)
        return FALSE;

    memcpy(tmp, buf, prefix);
    memcpy(tmp + prefix, to, to_len);
    memcpy(tmp + prefix + to_len, p + from_len, suffix + 1);
    memcpy(buf, tmp, need);
    return TRUE;
}

/* Apply all pairs longest-first; repeat until no more hits (bounded). */
static void
apply_pairs(char *buf, size_t bufsz, struct ko_pair *pairs, int npairs)
{
    int pass, i;
    boolean changed;

    if (!buf || !*buf || !pairs || npairs <= 0)
        return;

    for (pass = 0; pass < 8; pass++) {
        changed = FALSE;
        for (i = 0; i < npairs; i++) {
            while (str_replace_once(buf, bufsz, pairs[i].ko, pairs[i].en))
                changed = TRUE;
        }
        if (!changed)
            break;
    }
}

static void
apply_fixed_aliases(char *buf, size_t bufsz)
{
    int i;

    for (i = 0; fixed_aliases[i].ko; i++) {
        /* Whole-buffer match for short aliases (없음, help, …). */
        if (!strcmp(buf, fixed_aliases[i].ko)) {
            strncpy(buf, fixed_aliases[i].en, bufsz - 1);
            buf[bufsz - 1] = '\0';
            return;
        }
    }
}

static const char *
ko_obj_display_name(int otyp)
{
    const char *n, *tr;
    char key[BUFSZ];
    const char *fmt;

    n = OBJ_NAME(objects[otyp]);
    if (!n || !*n)
        return (const char *) 0;

    switch (objects[otyp].oc_class) {
    case POTION_CLASS:
        fmt = "potion of %s";
        break;
    case SCROLL_CLASS:
        fmt = "scroll of %s";
        break;
    case SPBOOK_CLASS:
        if (objects[otyp].oc_unique)
            return tr_obj_name(n);
        fmt = "spellbook of %s";
        break;
    case RING_CLASS:
        fmt = "ring of %s";
        break;
    case WAND_CLASS:
        fmt = "wand of %s";
        break;
    case AMULET_CLASS:
        /* Full name is usually the msgid itself. */
        tr = C_("objname", n);
        if (strcmp(tr, n))
            return tr;
        return tr_obj_name(n);
    default:
        return tr_obj_name(n);
    }

    Snprintf(key, sizeof key, fmt, n);
    tr = C_("objname", key);
    if (strcmp(tr, key))
        return tr;
    /* Fallback: full English phrase as msgid (not bare effect name). */
    tr = _(key);
    if (strcmp(tr, key))
        return tr;
    return (const char *) 0;
}

static const char *
ko_obj_english_key(int otyp)
{
    const char *n;
    static char key[BUFSZ];

    n = OBJ_NAME(objects[otyp]);
    if (!n || !*n)
        return (const char *) 0;

    switch (objects[otyp].oc_class) {
    case POTION_CLASS:
        Snprintf(key, sizeof key, "potion of %s", n);
        return key;
    case SCROLL_CLASS:
        Snprintf(key, sizeof key, "scroll of %s", n);
        return key;
    case SPBOOK_CLASS:
        if (objects[otyp].oc_unique)
            return n;
        Snprintf(key, sizeof key, "spellbook of %s", n);
        return key;
    case RING_CLASS:
        Snprintf(key, sizeof key, "ring of %s", n);
        return key;
    case WAND_CLASS:
        Snprintf(key, sizeof key, "wand of %s", n);
        return key;
    default:
        return n;
    }
}

static void
build_mon_pairs(void)
{
    int i, g, cap = 0;
    const char *en, *ko;

    free_pairs(&mon_pairs, &mon_npairs);
    for (i = LOW_PM; i < NUMMONS; i++) {
        for (g = 0; g < NUM_MGENDERS; g++) {
            en = mons[i].pmnames[g];
            if (!en || !*en)
                continue;
            ko = _(en);
            add_pair(&mon_pairs, &mon_npairs, &cap, ko, en);
        }
    }
    if (mon_npairs > 1)
        qsort(mon_pairs, (size_t) mon_npairs, sizeof *mon_pairs,
              pair_cmp_len_desc);
}

static void
build_obj_pairs(void)
{
    int otyp, cap = 0;
    const char *en, *ko;

    free_pairs(&obj_pairs, &obj_npairs);
    for (otyp = 0; otyp < NUM_OBJECTS; otyp++) {
        en = ko_obj_english_key(otyp);
        ko = ko_obj_display_name(otyp);
        if (!en || !ko)
            continue;
        add_pair(&obj_pairs, &obj_npairs, &cap, ko, en);
    }
    if (obj_npairs > 1)
        qsort(obj_pairs, (size_t) obj_npairs, sizeof *obj_pairs,
              pair_cmp_len_desc);
}

static void
build_mod_pairs(void)
{
    static const char *const mod_msgids[] = {
        "blessed ", "cursed ", "uncursed ",
        "blessed",  "cursed",  "uncursed",
        (const char *) 0
    };
    int i, cap = 0;
    const char *en, *ko;

    free_pairs(&mod_pairs, &mod_npairs);
    for (i = 0; mod_msgids[i]; i++) {
        en = mod_msgids[i];
        ko = _(en);
        add_pair(&mod_pairs, &mod_npairs, &cap, ko, en);
    }
    if (mod_npairs > 1)
        qsort(mod_pairs, (size_t) mod_npairs, sizeof *mod_pairs,
              pair_cmp_len_desc);
}

static void
ensure_cache(void)
{
    if (cache_ready || !is_korean_locale())
        return;
    build_mon_pairs();
    build_obj_pairs();
    build_mod_pairs();
    cache_ready = TRUE;
}

void
ko_normalize_mon_input(char *buf)
{
    if (!buf || !*buf || !is_korean_locale())
        return;
    ensure_cache();
    apply_fixed_aliases(buf, BUFSZ);
    apply_pairs(buf, BUFSZ, mon_pairs, mon_npairs);
}

void
ko_normalize_wish_input(char *buf)
{
    if (!buf || !*buf || !is_korean_locale())
        return;
    ensure_cache();
    apply_fixed_aliases(buf, BUFSZ);
    apply_pairs(buf, BUFSZ, mod_pairs, mod_npairs);
    apply_pairs(buf, BUFSZ, obj_pairs, obj_npairs);
    apply_pairs(buf, BUFSZ, mon_pairs, mon_npairs);
}

#endif /* ENABLE_NLS */
