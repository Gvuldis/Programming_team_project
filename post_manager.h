#ifndef POST_MANAGER_H
#define POST_MANAGER_H

#define MAX_TITLE 128
#define MAX_DATE  32
#define MAX_BODY  1024
#define MAX_POSTS 100

#define POSTS_START "<!-- POSTS_START -->"
#define POSTS_END   "<!-- POSTS_END -->"

typedef struct {
    char title[MAX_TITLE];
    char date[MAX_DATE];
    char body[MAX_BODY];
} Post;

// general HTML helpers (can also be used by other projects)
int escape_html(const char *src, char *dst, int dst_size);
int unescape_html(const char *src, char *dst, int dst_size);
int replace_between(const char *filename, const char *start_marker,
                    const char *end_marker, const char *new_text);

// blog post functions
int format_post(const Post *p, char *dst, int dst_size);
int load_posts(const char *filename, Post posts[], int max_posts);
int save_posts(const char *filename, const Post posts[], int count);
int add_post(const char *filename, const Post *p);
int edit_post(const char *filename, int index, const Post *p);
int delete_post(const char *filename, int index);

#endif
