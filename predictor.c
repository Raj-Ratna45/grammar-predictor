// A small English grammar assistant. Preserves spacing and punctuation.
#include <ctype.h>
#include <stdio.h>
#include <string.h>

static int in(const char *word, const char *list) {
    char key[68];
    if (!*word) return 0;
    snprintf(key, sizeof key, " %s ", word);
    return strstr(list, key) != NULL;
}

static int subject(const char *w) {
    if (!strcmp(w, "i")) return 1;
    if (in(w, " she he it ")) return 2;
    if (in(w, " you we they ")) return 3;
    return 0;
}

static int vowel_sound(const char *word) {
    if (in(word, " hour honest honor heir ")) return 1;
    if (in(word, " university unicorn user european one uniform ")) return 0;
    return strchr("aeiou", word[0]) != NULL;
}

static const char *suggest(int person, const char *verb) {
    if (!person) return NULL;
    if (in(verb, " am is are ")) return person == 1 ? "am" : person == 2 ? "is" : "are";
    if (in(verb, " was were ")) return person == 3 ? "were" : "was";
    static const char *pairs[][2] = {
        {"have","has"}, {"do","does"}, {"go","goes"}, {"play","plays"},
        {"read","reads"}, {"write","writes"}, {"like","likes"}, {"run","runs"},
        {"study","studies"}, {"watch","watches"}, {"eat","eats"}, {"work","works"}
    };
    for (size_t i = 0; i < sizeof pairs / sizeof *pairs; ++i)
        if (!strcmp(verb,pairs[i][0]) || !strcmp(verb,pairs[i][1]))
            return pairs[i][person == 2];
    return NULL;
}

static void check(const unsigned char *line) {
    int person = 0;
    int changes = 0;
    while (*line) {
        if (!isalpha(*line)) {
            if (!isspace(*line)) person = 0;
            putchar(*line++);
            continue;
        }
        const unsigned char *start = line;
        while (isalpha(*line) || *line == '\'') ++line;
        size_t n = (size_t)(line - start);
        if (n >= 64) {
            fwrite(start, 1, n, stdout);
            person = 0;
            continue;
        }
        char word[64] = {0};
        for (size_t i = 0; i < n; ++i) word[i] = (char)tolower(start[i]);
        const char *fix = suggest(person, word);
        if (in(word, " a an ")) {
            const unsigned char *p = line;
            while (isspace(*p)) ++p;
            char next[64] = {0};
            for (size_t k = 0; k < 63 && isalpha(p[k]); ++k)
                next[k] = (char)tolower(p[k]);
            if (*next) fix = vowel_sound(next) ? "an" : "a";
        }
        if (!strcmp(word, "i") && *start == 'i') fix = "I";
        if (fix && strcmp(fix, word)) {
            putchar(isupper(*start) ? toupper(*fix) : *fix);
            fputs(fix + 1, stdout);
            ++changes;
        } else fwrite(start, 1, n, stdout);
        person = subject(word);
    }
    if (person) printf("\nPossible next words: %s", person == 1 ? "am, have, play" :
                       person == 2 ? "is, has, plays" : "are, have, play");
    printf("\n%d suggestion%s\n", changes, changes == 1 ? "" : "s");
}

int main(void) {
    unsigned char line[4096];
    while (fgets((char *)line, sizeof line, stdin)) {
        size_t end = strcspn((char *)line, "\r\n");
        if (end == sizeof line - 1) {
            fputs("Please use fewer than 4095 bytes per line.\n", stderr);
            return 1;
        }
        line[end] = 0;
        check(line);
    }
    return ferror(stdin) ? 1 : 0;
}
