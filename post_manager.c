#include "post_manager.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// reads whole file into a malloc'd string (caller must free)
static char *read_file(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) return NULL;

    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    if (len < 0) {
        fclose(f);
        return NULL;
    }
    rewind(f);

    char *buf = malloc((size_t)len + 1);
    if (!buf) {
        fclose(f);
        return NULL;
    }

    size_t n = fread(buf, 1, (size_t)len, f);
    fclose(f);
    buf[n] = '\0';
    return buf;
}

// pulls text between open_tag and close_tag inside [block, limit)
static int get_tag_text(const char *block, const char *limit,
                        const char *open_tag, const char *close_tag,
                        char *dst, int dst_size) {
    const char *a = strstr(block, open_tag);
    if (!a || a >= limit) return -1;
    a += strlen(open_tag);

    const char *b = strstr(a, close_tag);
    if (!b || b > limit) return -1;

    int len = (int)(b - a);
    char *tmp = malloc((size_t)len + 1);
    if (!tmp) return -1;

    memcpy(tmp, a, (size_t)len);
    tmp[len] = '\0';

    int res = unescape_html(tmp, dst, dst_size);
    free(tmp);
    return res;
}

int escape_html(const char *src, char *dst, int dst_size) {
    if (!src || !dst || dst_size <= 0) return -1;

    int j = 0;
    for (int i = 0; src[i] != '\0'; i++) {
        const char *rep = NULL;
        if (src[i] == '&') rep = "&amp;";
        else if (src[i] == '<') rep = "&lt;";
        else if (src[i] == '>') rep = "&gt;";
        else if (src[i] == '"') rep = "&quot;";
        else if (src[i] == '\'') rep = "&#39;";

        if (rep) {
            int rlen = (int)strlen(rep);
            if (j + rlen >= dst_size) return -1;
            memcpy(dst + j, rep, (size_t)rlen);
            j += rlen;
        } else {
            if (j + 1 >= dst_size) return -1;
            dst[j++] = src[i];
        }
    }
    dst[j] = '\0';
    return 0;
}

int unescape_html(const char *src, char *dst, int dst_size) {
    if (!src || !dst || dst_size <= 0) return -1;

    int i = 0, j = 0;
    while (src[i] != '\0') {
        if (j + 1 >= dst_size) return -1;

        if (strncmp(src + i, "&amp;", 5) == 0) {
            dst[j++] = '&';
            i += 5;
        } else if (strncmp(src + i, "&lt;", 4) == 0) {
            dst[j++] = '<';
            i += 4;
        } else if (strncmp(src + i, "&gt;", 4) == 0) {
            dst[j++] = '>';
            i += 4;
        } else if (strncmp(src + i, "&quot;", 6) == 0) {
            dst[j++] = '"';
            i += 6;
        } else if (strncmp(src + i, "&#39;", 5) == 0) {
            dst[j++] = '\'';
            i += 5;
        } else {
            dst[j++] = src[i++];
        }
    }
    dst[j] = '\0';
    return 0;
}

int replace_between(const char *filename, const char *start_marker,
                    const char *end_marker, const char *new_text) {
    if (!filename || !start_marker || !end_marker || !new_text) return -1;

    char *content = read_file(filename);
    if (!content) return -1;

    char *start = strstr(content, start_marker);
    if (!start) {
        free(content);
        return -1;
    }
    start += strlen(start_marker);

    char *end = strstr(start, end_marker);
    if (!end) {
        free(content);
        return -1;
    }

    FILE *f = fopen(filename, "wb");
    if (!f) {
        free(content);
        return -1;
    }

    fwrite(content, 1, (size_t)(start - content), f);
    fputs(new_text, f);
    fputs(end, f);

    fclose(f);
    free(content);
    return 0;
}

int format_post(const Post *p, char *dst, int dst_size) {
    if (!p || !dst || dst_size <= 0) return -1;

    char title[MAX_TITLE * 6];
    char date[MAX_DATE * 6];
    char body[MAX_BODY * 6];

    if (escape_html(p->title, title, sizeof(title)) != 0 ||
        escape_html(p->date, date, sizeof(date)) != 0 ||
        escape_html(p->body, body, sizeof(body)) != 0) {
        return -1;
    }

    int n;
    if (date[0] != '\0') {
        n = snprintf(dst, (size_t)dst_size,
            "  <article>\n"
            "    <h2>%s</h2>\n"
            "    <small>%s</small>\n"
            "    <p>%s</p>\n"
            "  </article>\n",
            title, date, body);
    } else {
        n = snprintf(dst, (size_t)dst_size,
            "  <article>\n"
            "    <h2>%s</h2>\n"
            "    <p>%s</p>\n"
            "  </article>\n",
            title, body);
    }

    if (n < 0 || n >= dst_size) return -1;
    return 0;
}

int load_posts(const char *filename, Post posts[], int max_posts) {
    if (!filename || !posts || max_posts <= 0) return -1;

    char *content = read_file(filename);
    if (!content) return -1;

    const char *start = strstr(content, POSTS_START);
    if (!start) {
        free(content);
        return -1;
    }
    start += strlen(POSTS_START);

    const char *end = strstr(start, POSTS_END);
    if (!end) {
        free(content);
        return -1;
    }

    int count = 0;
    const char *cur = start;
    while (count < max_posts) {
        const char *a = strstr(cur, "<article");
        if (!a || a >= end) break;

        const char *b = strstr(a, "</article>");
        if (!b || b > end) break;

        Post p;
        memset(&p, 0, sizeof(p));

        if (get_tag_text(a, b, "<h2>", "</h2>", p.title, MAX_TITLE) == 0 &&
            get_tag_text(a, b, "<p>", "</p>", p.body, MAX_BODY) == 0) {
            // date is optional
            if (get_tag_text(a, b, "<small>", "</small>", p.date, MAX_DATE) != 0) {
                p.date[0] = '\0';
            }
            posts[count++] = p;
        }

        cur = b + strlen("</article>");
    }

    free(content);
    return count;
}

int save_posts(const char *filename, const Post posts[], int count) {
    if (!filename || count < 0) return -1;

    int per_post = (MAX_TITLE + MAX_DATE + MAX_BODY) * 6 + 128;
    int total_size = (count > 0 ? count : 1) * per_post + 32;

    char *all = malloc((size_t)total_size);
    char *one = malloc((size_t)per_post);
    if (!all || !one) {
        free(all);
        free(one);
        return -1;
    }

    int pos = 0;
    all[pos++] = '\n';

    for (int i = 0; i < count; i++) {
        if (format_post(&posts[i], one, per_post) != 0) {
            free(all);
            free(one);
            return -1;
        }
        int len = (int)strlen(one);
        memcpy(all + pos, one, (size_t)len);
        pos += len;
    }

    all[pos++] = ' ';
    all[pos++] = ' ';
    all[pos] = '\0';

    int res = replace_between(filename, POSTS_START, POSTS_END, all);
    free(all);
    free(one);
    return res;
}

int add_post(const char *filename, const Post *p) {
    Post posts[MAX_POSTS];
    int count = load_posts(filename, posts, MAX_POSTS);
    if (count < 0 || count >= MAX_POSTS) return -1;

    posts[count++] = *p;
    return save_posts(filename, posts, count);
}

int edit_post(const char *filename, int index, const Post *p) {
    Post posts[MAX_POSTS];
    int count = load_posts(filename, posts, MAX_POSTS);
    if (count < 0 || index < 0 || index >= count) return -1;

    posts[index] = *p;
    return save_posts(filename, posts, count);
}

int delete_post(const char *filename, int index) {
    Post posts[MAX_POSTS];
    int count = load_posts(filename, posts, MAX_POSTS);
    if (count < 0 || index < 0 || index >= count) return -1;

    for (int i = index; i < count - 1; i++) {
        posts[i] = posts[i + 1];
    }
    return save_posts(filename, posts, count - 1);
}
