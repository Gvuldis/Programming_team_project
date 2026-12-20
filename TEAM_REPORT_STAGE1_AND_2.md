# Team Project Report — Stage 1
Course: Programming Fundamentals (VU MIF)
Date: 2026-11-29

## 1. Project Title & Concept
Project Title: Minimalist Blog & Static CMS Generator
Repository: https://github.com/Gvuldis/Programming_team_project

Concept:
A lightweight static blog built using semantic HTML and CSS. The goal of the project is to eliminate manual HTML code editing by writing a C console application (in Stages 2 & 3) that allows users to add, edit, and delete blog posts directly from the terminal, generating an updated static web page.

## 2. Stage 1 Deliverables
- Static web page prototype (`index.html`) with sample content and layout.
- External stylesheet (`style.css`) providing responsive layout, typography, and clean visual hierarchy.
- Marker delimiters (`<!-- POSTS_START -->` and `<!-- POSTS_END -->`) integrated into the HTML to prepare for file-stream parsing and text injection in C during Stages 2 and 3.

## 3. Team Composition & Role Distribution (Stage 1)
1. **Jaime**: Facilitator & Architect
   - Led team coordination, scheduled meetings, planned the text-file parsing strategy and module interfaces for C.
2. **Gvuldis**: Builder & Designer
   - Initialized Git repository, implemented semantic HTML structure and CSS styling.
3. **Meighler**: Critic & Architect
   - Reviewed HTML/CSS markup, validated cross-browser compatibility, co-designed C data flow and post storage model.
4. **Mohamed**: Designer & Exhibitor
   - Assisted with UI layout and post styling, packaged the final project deliverables, and handled Moodle submission verification.

## 4. Time Spent by Activity Category (Stage 1)
- Facilitator (Planning / organizing): 3h (Jaime)
- Architect (Analysis / design / C interface planning): 4h (Jaime 2h, Meighler 2h)
- Builder (HTML / CSS implementation): 4h (Gvuldis 3h, Mohamed 1h)
- Critic (Testing / code review / devil's advocate): 3h (Meighler 2h, Jaime 1h)
- Designer (UI design / typography styling): 3h (Gvuldis 2h, Mohamed 1h)
- Exhibitor (Git setup / packaging / deployment): 3h (Mohamed 2h, Gvuldis 1h)
Total Stage 1 hours: 20h

## 5. Architecture & Plan for Stage 2
- Design a standalone C module (`post_manager.h` / `post_manager.c` or `html_sanitizer.h` / `html_sanitizer.c`) that handles string sanitization and post formatting.
- This module will be self-contained so that another team can integrate it into their project for the collaboration bonus points.

---

# Team Project Report — Stage 2
Course: Programming Fundamentals (VU MIF)
Date: 2026-12-20

## 1. Team Update
Meighler left the team after Stage 1. From Stage 2 onward, the team has 3 members: Jaime, Gvuldis, and Mohamed.

## 2. What we made in Stage 2
- `post_manager.h` and `post_manager.c`: a C99 module using only the standard library (`stdio.h`, `stdlib.h`, `string.h`).
  - General helpers that other teams can reuse: `escape_html`, `unescape_html`, and `replace_between` (replaces text between any two marker comments in an HTML file).
  - Blog functions for our project: `format_post`, `load_posts`, `save_posts`, `add_post`, `edit_post`, and `delete_post`.
- `test.c`: tests escaping/unescaping, adding/editing/deleting posts on a temporary file, and reading our `index.html`.
- `Makefile` and updated `README.md` with compile/test instructions.
- Added `<!-- POSTS_START -->` and `<!-- POSTS_END -->` comments to `index.html` so the C module knows where posts go, while keeping the page layout simple.

## 3. Team Roles (Stage 2)
1. **Jaime** (Facilitator, Architect, Builder)
   - Reorganized tasks for 3 people, tracked the Stage 2 deadline, wrote this Stage 2 report section, designed `post_manager.h`, and wrote `escape_html`, `unescape_html`, and `replace_between`.
2. **Gvuldis** (Builder, Critic, Designer)
   - Wrote the blog post functions (`format_post`, `load_posts`, `save_posts`, `add_post`, `edit_post`, `delete_post`), wrote `test.c` to test edge cases, and updated `index.html` / `style.css` with the markers.
3. **Mohamed** (Exhibitor, Critic, Designer)
   - Wrote the `Makefile`, updated `README.md`, tested compiling and running the module, checked the HTML output, and packaged the Stage 2 submission archive for Moodle.

## 4. Time Spent by Activity Category (Stage 2)
- Facilitator (planning / organizing): 2h (Jaime 2h)
- Architect (analysis / design): 2h (Jaime 2h)
- Builder (coding): 5h (Gvuldis 3h, Jaime 2h)
- Critic (testing / reviews): 4h (Gvuldis 2h, Mohamed 2h)
- Designer (HTML / CSS / output formatting): 2h (Gvuldis 1h, Mohamed 1h)
- Exhibitor (Makefile / README / packaging / submission): 3h (Mohamed 3h)
Total Stage 2 hours: 18h

Cumulative hours (Stage 1 + Stage 2):
- Facilitator: 5h
- Architect: 6h
- Builder: 9h
- Critic: 7h
- Designer: 5h
- Exhibitor: 6h
Total so far: 38h

## 5. Plan for Stage 3
- Write `main.c` with a simple terminal menu (list posts, add post, edit post, delete post, exit) that calls `post_manager.c` directly.
- Publish the updated blog page and append Stage 3 to this report.
