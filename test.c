#include "post_manager.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void make_test_file(const char *path) {
    FILE *f = fopen(path, "wb");
    assert(f != NULL);
    fprintf(f,
        "<!DOCTYPE html>\n"
        "<html><body><main>\n"
        "  <!-- POSTS_START -->\n"
        "  <article>\n"
        "    <h2>First post</h2>\n"
        "    <p>Hello world!</p>\n"
        "  </article>\n"
        "  <!-- POSTS_END -->\n"
        "</main></body></html>\n");
    fclose(f);
}

int main(void) {
    // 1. test escaping and unescaping
    char esc[128], unesc[128];
    const char *text = "a < b & \"c\" > 'd'";
    assert(escape_html(text, esc, sizeof(esc)) == 0);
    assert(strcmp(esc, "a &lt; b &amp; &quot;c&quot; &gt; &#39;d&#39;") == 0);
    assert(unescape_html(esc, unesc, sizeof(unesc)) == 0);
    assert(strcmp(unesc, text) == 0);
    assert(escape_html(text, esc, 4) == -1); // too small

    // 2. test add / edit / delete on a temp html file
    const char *tmp = "tmp_blog.html";
    make_test_file(tmp);

    Post list[MAX_POSTS];
    assert(load_posts(tmp, list, MAX_POSTS) == 1);
    assert(strcmp(list[0].title, "First post") == 0);

    Post p2 = {"C & HTML", "2026-12-20", "Testing <tags> and \"quotes\"."};
    assert(add_post(tmp, &p2) == 0);
    assert(load_posts(tmp, list, MAX_POSTS) == 2);
    assert(strcmp(list[1].title, "C & HTML") == 0);

    Post edited = {"Edited title", "", "New body text."};
    assert(edit_post(tmp, 0, &edited) == 0);
    assert(load_posts(tmp, list, MAX_POSTS) == 2);
    assert(strcmp(list[0].title, "Edited title") == 0);

    assert(delete_post(tmp, 0) == 0);
    assert(load_posts(tmp, list, MAX_POSTS) == 1);
    assert(strcmp(list[0].title, "C & HTML") == 0);
    assert(delete_post(tmp, 99) == -1); // out of range

    remove(tmp);

    // 3. check reading our real index.html
    int n = load_posts("index.html", list, MAX_POSTS);
    assert(n == 3);
    printf("Loaded %d posts from index.html:\n", n);
    for (int i = 0; i < n; i++) {
        printf("  %d) %s - %s\n", i + 1, list[i].title, list[i].body);
    }

    printf("All tests passed!\n");
    return 0;
}
