# Our Blog (C Static CMS Project)

Team project for Programming Fundamentals (VU MIF).
Live page: https://gvuldis.github.io/Programming_team_project/
Repo: https://github.com/Gvuldis/Programming_team_project

## What is this?

A simple HTML + CSS blog where posts can be added, edited, and deleted using a C program instead of editing the HTML by hand.

- Stage 1: static HTML/CSS blog page (`index.html`, `style.css`).
- Stage 2 (current): C module (`post_manager.h`, `post_manager.c`) that handles HTML escaping and reading/writing posts between marker comments in `index.html`, plus a small test file (`test.c`).
- Stage 3 (next): console menu app (`main.c`) using `post_manager`.

## Files

- `index.html` - blog page with `<!-- POSTS_START -->` and `<!-- POSTS_END -->` markers
- `style.css` - basic styling
- `post_manager.h` / `post_manager.c` - Stage 2 C module
- `test.c` - tests for the module
- `Makefile` - builds and runs `test.c`

## How to compile and test

With make:
```bash
make test
```

Or directly with gcc:
```bash
gcc -Wall -Wextra -std=c99 post_manager.c test.c -o test
./test
```

## Using the module in another project

`escape_html`, `unescape_html`, and `replace_between` work on any HTML file, not just our blog. Copy `post_manager.h` and `post_manager.c` into your project, include `"post_manager.h"`, put any two markers in your HTML file, and call `replace_between("index.html", "<!-- START -->", "<!-- END -->", new_html)`.

## Viewing the web page

Just open `index.html` in a browser, or visit https://gvuldis.github.io/Programming_team_project/.
