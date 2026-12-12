/* NetHack 3.7  ko_input.h */
/* Copyright (c) HanNetHack Project, 2026. */
/* NetHack may be freely redistributed.  See license for details. */

#ifndef KO_INPUT_H
#define KO_INPUT_H

/*
 * Korean player-input normalization: map Korean display names back to
 * the English keys that name_to_mon() / readobjnam() understand.
 * No-op when the current language is not Korean.
 */

#ifdef ENABLE_NLS

/* In-place: genocide / controlled polymorph monster prompts. */
extern void ko_normalize_mon_input(char *buf);

/* In-place: wish prompts (modifiers + object/monster names). */
extern void ko_normalize_wish_input(char *buf);

/* Drop reverse-lookup caches (call from set_language). */
extern void ko_input_invalidate_cache(void);

#else /* !ENABLE_NLS */

#define ko_normalize_mon_input(buf) ((void) 0)
#define ko_normalize_wish_input(buf) ((void) 0)
#define ko_input_invalidate_cache() ((void) 0)

#endif /* ENABLE_NLS */

#endif /* KO_INPUT_H */
