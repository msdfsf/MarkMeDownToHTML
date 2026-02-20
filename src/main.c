#include "main.h"
#include "theme.h"
#include "rule.h"
#include "textmate.h"
#include "../lib/pcre2.h"
#include "../lib/md4c.h"
#include <ctype.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define MAX_TITLE_SIZE 64
#define MAX_FILE_NAME 4096
#define MAX_LANGUAGES 64

const char jsThemeTogglerCallback[] =
"<script>document.addEventListener('DOMContentLoaded', () => {\n"
"    const html = document.documentElement;\n"
"    const toggleButton = document.getElementById('theme-toggle');\n"
"    let currentTheme = localStorage.getItem('theme') || 'light';\n"
"    html.setAttribute('data-theme', currentTheme);\n"
"    if (toggleButton) {\n"
"        toggleButton.addEventListener('click', () => {\n"
"            const newTheme = html.getAttribute('data-theme') === 'dark' ? 'light' : 'dark';\n"
"            html.setAttribute('data-theme', newTheme);\n"
"            localStorage.setItem('theme', newTheme);\n"
"        });\n"
"    }\n"
"});</script>";

const char htmlHeaderA[] =
"<header>\n"
"  <span class=\"name\">";
const char htmlHeaderB[] =
"</span>\n"
"  <button id=\"theme-toggle\"></button>\n"
"</header>\n";



// Global 'config'
//

typedef struct {
    FILE* outFile;

    String markdown;

    uint64_t tmGrammarCount;
    String tmGrammar[MAX_LANGUAGES];

    uint64_t tmThemeCount;
    String tmTheme[2];

    String css;

    bool noHeader;
    bool themeDark;
    bool themeLight;

    String target;

    bool setTitle;
    String title;

    Rule* rootRule;
} Config;
Config gConfig = { 0 };



typedef struct {
    const String begin;
    const String end;
} BlockInfo;

typedef struct {
    const String tag;
} SpanInfo;

BlockInfo blocks[] = {
    [MD_BLOCK_DOC] = {
        .begin = STR("<body>"),
        .end   = STR("</body>"),
    },

    [MD_BLOCK_QUOTE] = {
        .begin = STR("<blockquote>"),
        .end   = STR("</blockquote>"),
    },

    [MD_BLOCK_UL] = {
        .begin = STR("<ul>"),
        .end   = STR("</ul>"),
    },

    [MD_BLOCK_OL] = {
        .begin = STR("<ol>"),
        .end   = STR("</ol>"),
    },

    [MD_BLOCK_LI] = {
        .begin = STR("<li>"),
        .end   = STR("</li>"),
    },

    [MD_BLOCK_HR] = {
        .begin = STR("<hr>\n"),
        .end   = STR(""),
    },

    [MD_BLOCK_H] = {
        .begin = STR("<h"),
        .end   = STR("</h"),
    },

    [MD_BLOCK_CODE] = {
        .begin = STR("<pre><code>"),
        .end   = STR("</code></pre>"),
    },

    [MD_BLOCK_HTML] = {
        .begin = STR(""),
        .end   = STR(""),
    },

    [MD_BLOCK_P] = {
        .begin = STR("<p>"),
        .end   = STR("</p>"),
    },

    [MD_BLOCK_TABLE] = {
        .begin = STR("<table>"),
        .end   = STR("</table>"),
    },

    [MD_BLOCK_THEAD] = {
        .begin = STR("<thead>"),
        .end   = STR("</thead>"),
    },

    [MD_BLOCK_TBODY] = {
        .begin = STR("<tbody>"),
        .end   = STR("</tbody>"),
    },

    [MD_BLOCK_TR] = {
        .begin = STR("<tr>"),
        .end   = STR("</tr>"),
    },

    [MD_BLOCK_TH] = {
        .begin = STR("<th>"),
        .end   = STR("</th>"),
    },

    [MD_BLOCK_TD] = {
        .begin = STR("<td>"),
        .end   = STR("</td>"),
    }
};

BlockInfo spans[] = {
    [MD_SPAN_EM] = {
        .begin = STR("<em>"),
        .end   = STR("</em>"),
    },

    [MD_SPAN_STRONG] = {
        .begin = STR("<strong>"),
        .end   = STR("</strong>"),
    },

    [MD_SPAN_CODE] = {
        .begin = STR("<code>"),
        .end   = STR("</code>"),
    },

    [MD_SPAN_DEL] = {
        .begin = STR("<del>"),
        .end   = STR("</del>"),
    },

    [MD_SPAN_A] = {
        .begin = STR("<a"),
        .end   = STR("</a>"),
    },

    [MD_SPAN_IMG] = {
        .begin = STR("<img"),
        .end   = STR(""),
    },

    [MD_SPAN_U] = {
        .begin = STR("<u>"),
        .end   = STR("</u>"),
    },

    [MD_SPAN_LATEXMATH] = {
        .begin = STR("<span class='math'>"),
        .end   = STR("</span>"),
    },

    [MD_SPAN_WIKILINK] = {
        .begin = STR("<a class='wiki'>"),
        .end   = STR("</a>"),
    }
};

const String HTML_ESCAPE_STR[] = {
    ['<']  = STR("&lt;"),
    ['>']  = STR("&gt;"),
    ['&']  = STR("&amp;"),
    ['"']  = STR("&quot;"),
    ['\''] = STR("&#39"),
};



// Language registry
//
// to support multiple languages
// root rule is basicly grammar identificator
// its name is the name of language/grammar

static Rule* languageRegistry[MAX_LANGUAGES];
static int languageCount = 0;

void pushLanguage(Rule* root) {
    if (languageCount < MAX_LANGUAGES) {
        languageRegistry[languageCount] = root;
        languageCount++;
    } else {
        note("Maximum language count meet. Cannot load grammar %.*s", root->name.len, root->name.buff);
    }
}

Rule* findLanguage(String name) {
    if (name.len == 0) return NULL;

    // hopefuly fast for low count
    for (int i = 0; i < languageCount; i++) {
        if (matchEx(name, languageRegistry[i]->name)) {
            return languageRegistry[i];
        }
    }

    return NULL;
}



// CodeAccumulator
//
// code blocks may be provided in small chunks
// we need a way to collect them and process at once
// so highlighter works correctly

typedef struct {
    String code;
    int capacity;
} CodeAccumulator;

static char gCodeAccBuffer[1024 * 1024];
static CodeAccumulator gCodeAcc = {
    .code.buff = gCodeAccBuffer,
    .capacity = sizeof(gCodeAccBuffer)
};

// TODO : supprot any size
void codeAccEnsureSpace(int needed) {
    if (gCodeAcc.code.len + needed > gCodeAcc.capacity) {
        panic("Too large code block encountered...\nLazines prevented this case implementation");
    }
}

void codeAccPush(String str, bool addNewLine) {
    if (str.len + addNewLine <= 0) return;
    codeAccEnsureSpace(str.len + addNewLine);

    memcpy(gCodeAcc.code.buff + gCodeAcc.code.len, str.buff, str.len);
    gCodeAcc.code.len += str.len;

    if (addNewLine) {
        gCodeAcc.code.buff[gCodeAcc.code.len] = '\n';
        gCodeAcc.code.len++;
    }
}

void codeAccReset() {
    gCodeAcc.code.len = 0;
}



// Path pool
//

#define PATH_POOL_BLOCK_SIZE MAX_FILE_NAME
typedef struct PathBlock {
    char buffer[PATH_POOL_BLOCK_SIZE];
    int used;
    struct PathBlock* next;
} PathBlock;

// The first block is always static
static PathBlock gFirstBlock = { .used = 0, .next = NULL };
static PathBlock* gCurrentBlock = &gFirstBlock;

String storePath(const char* path) {
    int len = (int) strlen(path);

    if (len >= PATH_POOL_BLOCK_SIZE) {
        panic("Path exceeds MAX_POOL_SIZE (%d bytes): %s\n", PATH_POOL_BLOCK_SIZE, path);
    }

    if (gCurrentBlock->used + len + 1 > PATH_POOL_BLOCK_SIZE) {
        PathBlock* newBlock = (PathBlock*) calloc(1, sizeof(PathBlock));
        if (!newBlock) {
            panic("Out of memory for Path Pool allocation\n");
        }

        gCurrentBlock->next = newBlock;
        gCurrentBlock = newBlock;
    }

    char* dest = gCurrentBlock->buffer + gCurrentBlock->used;
    memcpy(dest, path, len);
    dest[len] = '\0';

    gCurrentBlock->used += (len + 1);

    return (String) { .buff = dest, .len = len };
}



// Writer
//
// just buffered writer

#define WRITE_BUFFER_SIZE 1024 * 1024
typedef struct {
    FILE* stream;
    int idx;
    int size;
    char buffer[WRITE_BUFFER_SIZE];
} Writer;
Writer gWriter;

void flush() {
    fwrite(gWriter.buffer, 1, gWriter.idx, gWriter.stream);
    gWriter.idx = 0;
}

void write(String str) {
    if (gWriter.idx + str.len > WRITE_BUFFER_SIZE) {
        flush();
    }

    if (str.len > WRITE_BUFFER_SIZE) {
        fwrite(str.buff, 1, str.len, gWriter.stream);
        return;
    }

    memcpy(gWriter.buffer + gWriter.idx, str.buff, str.len);
    gWriter.idx += str.len;
}

void writeEscaped(String str) {
    int lastFlush = 0;

    for (int i = 0; i < str.len; i++) {
        const unsigned char ch = (unsigned char) str.buff[i];
        if (ch == '<' || ch == '>' || ch == '&' || ch == '"' || ch == '\'') {
            if (i > lastFlush) {
                write((String) { str.buff + lastFlush, i - lastFlush });
            }
            write(HTML_ESCAPE_STR[ch]);
            lastFlush = i + 1;
        }
    }

    if (str.len > lastFlush) {
        write((String) { str.buff + lastFlush, str.len - lastFlush });
    }
}



// Code highlighting
//

typedef enum {
    MT_MATCH,
    MT_BEGIN,
    MT_END
} MatchType;

typedef struct {
    String code;
    int idx;
    Rule* root;
    uint64_t regFlags;
} CodeRenderState;

typedef struct {
    int sidx; // inclusive
    int eidx; // exclusive
} RuleSpan;

// writes whats left before span as normal text
// and wraps the span part into a <span> block
// with corresponding css class name
void writeCodeSpan(CodeRenderState* state, RuleSpan span, StyleGroup style, MatchType matchType) {

    write((String) {
        state->code.buff + state->idx,
        span.sidx - state->idx
    });

    if (matchType == MT_MATCH) {
        String class = cssStyleMap[style];
        write(STR("<span class='"));
        write(class);
        write(STR("'>"));
    }

    write((String) {
        state->code.buff + span.sidx,
        span.eidx - span.sidx
    });

    if (matchType == MT_MATCH) {
        write(STR("</span>"));
    }

    state->idx = span.eidx;

}

RuleSpan matchRegex(CodeRenderState* state, Regex regex) {

    pcre2_code* code = regex.code;
    pcre2_match_data* mdata = regex.matchData;

    int rc = pcre2_match(code, (PCRE2_SPTR) state->code.buff, state->code.len, state->idx, state->regFlags, mdata, NULL);
    if (rc >= 0) {
        PCRE2_SIZE* ovector = pcre2_get_ovector_pointer(mdata);
        return (RuleSpan) { ovector[0], ovector[2 * (rc - 1) + 1] };
    } else {
        return (RuleSpan) { state->code.len, state->code.len };
    }

}

// bestSpan has to be either the span of the end
// portion of the rule, or simply { code.len, code.len }.
// The best rule is returned and bestSpan is updated accordingly.
Rule* findBestRule(CodeRenderState* state, Rule* bestRule, RuleSpan* bestSpan) {

    state->regFlags = PCRE2_NOTEMPTY;

    RuleID ruleID = bestRule->firstChild;
    while (ruleID != 0) {
        Rule* rule = getRule(ruleID);
        ruleID = rule->nextSibling;

        RuleSpan span;
        if (!rule->match.code) {
            // have to search children
            span = (RuleSpan) { state->code.len, state->code.len };
            rule = findBestRule(state, rule, &span);
        } else {
            span = matchRegex(state, rule->match);
        }

        if (span.sidx < bestSpan->sidx) {
            bestRule = rule;
            *bestSpan = span;
        }

        if (span.sidx == state->idx) {
            break;
        }

    }

    return bestRule;

}

void writeMatch(CodeRenderState* state, RuleSpan span, Rule* rule, MatchType matchType) {

    if (rule->flags & HAS_CAPTURE) {

        write((String) {
            state->code.buff + state->idx,
            span.sidx - state->idx
        });

        String class = cssStyleMap[rule->style];
        write(STR("<span class='"));
        write(class);
        write(STR("'>"));

        Regex regex;
        RuleCaptureID captureID;
        if (matchType == MT_MATCH) {
            regex = rule->match;
            captureID = rule->capture;
        } else if (matchType == MT_BEGIN) {
            regex = rule->begin;
            captureID = rule->captureBegin;
        } else {
            regex = rule->end;
            captureID = rule->captureEnd;
        }

        pcre2_match_data* mdata = regex.matchData;
        PCRE2_SIZE* ovector = pcre2_get_ovector_pointer(mdata);
        PCRE2_SIZE ovectorSize = pcre2_get_ovector_count(mdata);

        RuleSpan cSpan = span;
        while (captureID != 0) {
            RuleCapture* capture = (RuleCapture*) getRule(captureID);

            const uint32_t i = capture->group;
            if (i < ovectorSize) {
                cSpan.sidx = ovector[i * 2];
                cSpan.eidx = ovector[i * 2 + 1];
                writeCodeSpan(state, cSpan, capture->style, MT_MATCH);
            }

            captureID = capture->next;
        }

        write((String) {
            state->code.buff + cSpan.eidx,
            span.eidx - cSpan.eidx
        });
        write(STR("</span>"));

        state->idx = span.eidx;

    } else {

        writeCodeSpan(state, span, rule->style, matchType);

    }

}

RuleSpan writeBeginEndRule(CodeRenderState* state, RuleSpan beginSpan, Rule* rule) {

    // write whats was left
    write((String) {
        state->code.buff + state->idx,
        beginSpan.sidx - state->idx
    });
    state->idx = beginSpan.sidx;

    // write self begining
    String class = cssStyleMap[rule->style];
    write(STR("<span class='"));
    write(class);
    write(STR("'>"));

    // write begin delimiter
    writeMatch(state, beginSpan, rule, MT_BEGIN);

    // and process the rule
    while (state->idx < state->code.len) {

        state->regFlags = 0;
        RuleSpan bestSpan = matchRegex(state, rule->end);
        Rule* bestRule = findBestRule(state, rule, &bestSpan);

        if (bestRule == rule) {
            writeMatch(state, bestSpan, bestRule, MT_END);
            write(STR("</span>"));
            return (RuleSpan) { beginSpan.sidx, bestSpan.eidx };
        }

        if (bestRule->end.code) {
            // nested begin-end
            bestSpan = writeBeginEndRule(state, bestSpan, bestRule);
        } else {
            // just match
            writeCodeSpan(state, bestSpan, bestRule->style, MT_MATCH);
        }

    }

    return (RuleSpan) { beginSpan.sidx, state->code.len };

}

void writeCode(String code, Rule* root) {

    if (!root) {
        writeEscaped(code);
        return;
    }

    CodeRenderState state = {
        .code = code,
        .idx = 0,
        .root = root,
    };

    while (state.idx < code.len) {

        RuleSpan bestSpan = { code.len, code.len };
        Rule* bestRule = findBestRule(&state, root, &bestSpan);

        if (bestRule == root) {
            // no match
            writeEscaped((String) {
                state.code.buff + state.idx,
                state.code.len - state.idx
            });
            break;
        }

        if (bestRule->end.code) {
            // begin-end block
            writeBeginEndRule(&state, bestSpan, bestRule);
        } else {
            // just match
            writeCodeSpan(&state, bestSpan, bestRule->style, MT_MATCH);
        }

    }

}

void writeStyleGroups(ThemeVariant type) {
    if (type == THEME_DARK) {
        write(STR("[data-theme='dark']{"));
    } else {
        write(STR(":root{"));
    }

    ThemeColorStyle* theme = themes[type];
    for (int i = 0; i < SG_COUNT; i++) {
        if (i == SG_META || i == SG_META_CLASS ||
            i == SG_META_FUNCTION || i == SG_META_TAG
        ) {
            // TODO : these are usually meta info about span
            // for now we just dont render them.
            continue;
        }

        ThemeColorStyle style = theme[i];
        String name = cssStyleMap[i];

        if (style.color.len > 0) {
            write(STR("--"));
            write(name);
            write(STR("-fg:"));
            write(style.color);
            write(STR(";"));
        }

        if (style.bg.len > 0) {
            write(STR("--"));
            write(name);
            write(STR("-bg:"));
            write(style.bg);
            write(STR(";"));
        }

        if (style.italic) {
            write(STR("--"));
            write(name);
            write(STR("-i: italic;"));
        }

        if (style.bold) {
            write(STR("--"));
            write(name);
            write(STR("-b: bold;"));
        }
    }

    write(STR("}"));

}

void writeThemeClasses() {

    String name;
    for (int i = 0; i < SG_COUNT; i++) {
        name = cssStyleMap[i];

        write(STR("."));
        write(name);
        write(STR("{"));

        write(STR("color:var(--"));
        write(name);
        write(STR("-fg,inherit);"));

        write(STR("background-color:var(--"));
        write(name);
        write(STR("-bg,transparent);"));

        write(STR("font-style:var(--"));
        write(name);
        write(STR("-i,normal);"));

        write(STR("font-weight:var(--"));
        write(name);
        write(STR("-b,normal);"));

        write(STR("}"));
    }

    name = cssStyleMap[SG_FOREGROUND];
    write(STR("pre{color:var(--"));
    write(name);
    write(STR("-fg,inherit);"));

    name = cssStyleMap[SG_BACKGROUND];
    write(STR("background-color:var(--"));
    write(name);
    write(STR("-bg,transparent);}"));

}



// md4c callbacks
//

static int mdEnterBlock(MD_BLOCKTYPE type, void* detail, void* userdata) {
    write(blocks[type].begin);
    if (type == MD_BLOCK_H) {
        const int level = ((MD_BLOCK_H_DETAIL*) detail)->level;
        if (level == 1 && gConfig.title.len == 0) {
            gConfig.setTitle = true;
        }
        char tmp[] = { '0' + level, '>', '\0'};
        write(STR(tmp));
    } else if (type == MD_BLOCK_CODE) {
        codeAccReset();
    }
    return 0;
}

static int mdLeaveBlock(MD_BLOCKTYPE type, void* detail, void* userdata) {

    if (type == MD_BLOCK_CODE) {

        MD_BLOCK_CODE_DETAIL* d = (MD_BLOCK_CODE_DETAIL*) detail;
        String lang = { d->lang.text, d->lang.size };
        Rule* root = findLanguage(lang);
        writeCode(gCodeAcc.code, root);

    } else if (type == MD_BLOCK_DOC) {
        if (!gConfig.noHeader && gConfig.themeLight && gConfig.themeDark) {
            write(STR(htmlHeaderA));
            write(gConfig.title);
            write(STR(htmlHeaderB));

            write(STR(jsThemeTogglerCallback));
        }
    }

    write(blocks[type].end);

    if (type == MD_BLOCK_H) {
        const int level = ((MD_BLOCK_H_DETAIL*) detail)->level;
        char tmp[] = { '0' + level, '>' , '\0' };
        write(STR(tmp));
    }

    return 0;
}

static int mdEnterSpan(MD_SPANTYPE type, void* detail, void* userdata) {
    write(spans[type].begin);

    if (type == MD_SPAN_A) {
        MD_SPAN_A_DETAIL* d = (MD_SPAN_A_DETAIL*) detail;
        write(STR(" href='"));
        writeEscaped((String) { d->href.text, d->href.size });
        write(STR("'>"));
    } else if (type == MD_SPAN_IMG) {
        MD_SPAN_IMG_DETAIL* d = (MD_SPAN_IMG_DETAIL*)detail;
        write(STR(" src='"));
        write((String) { d->src.text, d->src.size });
        write(STR("' />"));
    } else if (type == MD_SPAN_CODE) {
        codeAccReset();
    }

    return 0;
}

static int mdLeaveSpan(MD_SPANTYPE type, void* detail, void* userdata) {
    if (type == MD_SPAN_CODE) {
        write(gCodeAcc.code);
    }
    write(spans[type].end);
    return 0;
}

static int mdText(MD_TEXTTYPE type, const MD_CHAR* text, MD_SIZE size, void* userdata) {

    if (type == MD_TEXT_CODE) {
        codeAccPush((String) { text, size }, false);
    } else if (type == MD_TEXT_NORMAL){
        writeEscaped((String) { text, size });
        if (gConfig.setTitle) {
            gConfig.setTitle = false;
            gConfig.title = (String) { text, size };
        }
    } else {
        write((String) { text, size });
    }

    return 0;
}



// CLI / Config loading
//
// a bunch of meh functions, the interface is hepefuly
// explained in readme :3

void skipWhitespace(String file, int* idx) {
    while (*idx < file.len && (
        file.buff[*idx] == ' ' ||
        file.buff[*idx] == '\t' ||
        file.buff[*idx] == '\r')
    ) {
        *idx += 1;
    }
}

String skipWord(String file, int* idx) {
    skipWhitespace(file, idx);

    if (*idx >= file.len) {
        return (String){ NULL, 0 };
    }
    int start = *idx;

    while (*idx < file.len && !isspace((unsigned char) file.buff[*idx])) {
        (*idx)++;
    }

    return (String){
        .buff = file.buff + start,
        .len = *idx - start
    };
}

// true if file was loaded
bool readFile(const char* const fname, String* out, bool mandatory) {

    FILE* file;
    file = fopen(fname, "rb");
    if (!file) {
        if (!mandatory) return false;
        panic("Wasn't able to open file %s, happens...", fname);
    }

    fseek(file, 0, SEEK_END);
	const int fileSize = ftell(file);
	fseek(file, 0, SEEK_SET);

    out->buff = (char*) malloc(fileSize + 1);
    if (!out->buff) {
        fclose(file);
        if (!mandatory) return false;
        panic("Malloc had a bad day while reading file %s...", fname);
    }

    fread(out->buff, 1, fileSize + 1, file);
    (out->buff)[fileSize] = '\0';

    fclose(file);
    out->len = fileSize;

    return true;

}

// reads file from provided String and sotres here data after
bool readFileInPlace(String* str, bool mandatory) {
    char path[MAX_FILE_NAME];
    snprintf(path, sizeof(path), "%.*s", str->len, str->buff);
    return readFile(path, str, mandatory);
}

bool resolveFile(String target, String ext, String* content, bool mandatory) {
    char buffer[MAX_FILE_NAME];
    if (target.len + ext.len + 1 >= MAX_FILE_NAME) {
        panic("Maximum file name length exceeded!");
    }

    memcpy(buffer, target.buff, target.len);
    memcpy(buffer + target.len, ext.buff, ext.len);
    buffer[target.len + ext.len] = '\0';

    return readFile(buffer, content, mandatory);
}

void configSet(String key, String val) {

    // normalize cli and config keys
    if (key.len > 0 && key.buff[0] == '-') {
        key.buff++;
        key.len--;
    }

    if (match(key, "tmg")) {
        if (gConfig.tmGrammarCount < MAX_LANGUAGES && val.len > 0) {
            gConfig.tmGrammar[gConfig.tmGrammarCount++] = val;
        } else {
            note("TODO");
        }
    } else if (match(key, "tmt")) {
        if (gConfig.tmThemeCount < 2 && val.len > 0) {
            gConfig.tmTheme[gConfig.tmThemeCount++] = val;
        } else {
            note("TODO");
        }
    } else if (match(key, "css") && gConfig.css.len == 0) {
        gConfig.css = val;
    } else if (match(key, "theme_light")) {
        gConfig.themeLight = true;
    } else if (match(key, "theme_dark")) {
        gConfig.themeDark = true;
    } else if (match(key, "no_header")) {
        gConfig.noHeader = true;
    } else if (match(key, "target") && gConfig.target.len == 0) {
        gConfig.target = val;
    } else if (match(key, "title") && gConfig.title.len == 0) {
        gConfig.title = val;
    } else if (match(key, "out") && gConfig.outFile == NULL) {
        char path[MAX_FILE_NAME + 1];
        size_t len = val.len > MAX_FILE_NAME ? MAX_FILE_NAME : val.len;
        memcpy(path, val.buff, len);
        path[len] = '\0';

        gConfig.outFile = fopen(path, "wb");
        if (gConfig.outFile == NULL) {
            note("Wasn't able to load out file: %s", path);
        }
    }

}

// to get multiple files for -target list case
// ex. themes, grammars
// search pattern: <target>*<extension>
// returns number of elements inserted
extern int configDiscoverListTargets(String target, const char* ext, String* out, int outLen);
extern String getExecutableDir();



// NOTE : Config contains filenames first, content later
int main(int argc, char** argv) {

    String tmp    = { 0 };
    String exeDir = { 0 };

    if (argc < 2) {
        panic("At least markdown file or -target should be provided!");
    }

    bool markdownProvided = false;
    for (int i = 1; i < argc; i++) {
        String key = { argv[i], (int) strlen(argv[i]) };

        if (key.buff[0] == '-') {
            bool hadValue = false;
            while (i + 1 < argc && argv[i + 1][0] != '-') {
                i++;
                hadValue = true;
                // NOTE : here we could convert str to enum after first usage
                configSet(key, (String) { argv[i], (int)strlen(argv[i]) });
            }

            if (!hadValue) {
                // bool flag
                configSet(key, (String) {0, 0});
            }
        } else {
            // we expect only markdown
            if (markdownProvided) {
                panic("Only one non-flag argument allowed! Ensure to pass only one markdown file!");
            }
            markdownProvided = true;
            readFile(argv[i], &gConfig.markdown, true);
        }
    }

    String cfgFile = { 0 };
    readFile("config.cfg", &cfgFile, false);
    for (int i = 0; i < cfgFile.len; i++) {
        skipWhitespace(cfgFile, &i);
        if (i >= cfgFile.len) break;

        String key = skipWord(cfgFile, &i);

        bool hadValue = false;
        while (i < cfgFile.len && cfgFile.buff[i] != '\n') {
            skipWhitespace(cfgFile, &i);
            if (i >= cfgFile.len || cfgFile.buff[i] == '\n') break;

            String val = skipWord(cfgFile, &i);
            configSet(key, val);
            hadValue = true;
        }

        if (!hadValue) configSet(key, (String){0, 0});
        for (; i < cfgFile.len; i++) {
            if (cfgFile.buff[i] == '\n' || cfgFile.buff[i] == '\0') break;
        }
    }

    if (gConfig.target.len > 0) {
        if (!markdownProvided) {
            resolveFile(gConfig.target, STR(".md"), &gConfig.markdown, true);
        }

        if (gConfig.css.len == 0) {
            resolveFile(gConfig.target, STR(".css"), &gConfig.css, false);
        }

        gConfig.tmGrammarCount += configDiscoverListTargets(
            gConfig.target,
            ".grammar.json",
            gConfig.tmGrammar + gConfig.tmGrammarCount,
            MAX_LANGUAGES - gConfig.tmGrammarCount
        );

        gConfig.tmThemeCount += configDiscoverListTargets(
            gConfig.target,
            ".theme.json",
            gConfig.tmTheme + gConfig.tmThemeCount,
            2 - gConfig.tmThemeCount
        );
    }

    if (gConfig.outFile == NULL) {
        gConfig.outFile = fopen("out.html", "wb");
        if (gConfig.outFile == NULL) {
            panic("Wasn't able to open output file: out.html");
        }
    }

    if (!gConfig.themeLight && !gConfig.themeDark) {
        gConfig.themeLight = true;
    }

    if (gConfig.css.len > 0) {
        tmp = gConfig.css;
        if (readFileInPlace(&gConfig.css, false)) {
            note("Css file loaded: '%.*s'", tmp.len, tmp.buff);
        }
    } else if (gConfig.themeLight || gConfig.themeDark) {
        if (exeDir.len == 0) exeDir = getExecutableDir();
        if (resolveFile(exeDir, STR("/assets/fallback.css"), &gConfig.css, false)) {
            note("Css falback file loaded: 'fallback.css'");
        }
    }

    for (int i = 0; i < gConfig.tmThemeCount; i++) {
        tmp = gConfig.tmTheme[i];
        if (tmp.len > 0 && readFileInPlace(&gConfig.tmTheme[i], false)) {
            String name = tmParseTheme(gConfig.tmTheme[i], tmp, i + 1);
            if (name.len > 0) tmp = name;
            note("Theme loaded: %.*s", tmp.len, tmp.buff);
        }
    }

    poolInit();
    for (int i = 0; i < gConfig.tmGrammarCount; i++) {
        tmp = gConfig.tmGrammar[i];
        if (tmp.len > 0 && readFileInPlace(&gConfig.tmGrammar[i], false)) {
            Rule* root = tmParseGrammar(gConfig.tmGrammar[i], tmp);
            note("Grammar loaded: %.*s", root->name.len, root->name.buff);
            pushLanguage(root);
        }
    }



    gWriter.idx = 0;
    gWriter.size = WRITE_BUFFER_SIZE;
    gWriter.stream = gConfig.outFile;

    if (gConfig.themeDark && !gConfig.themeLight) {
        write(STR("<html data-theme='dark'><head><style>"));
    } else {
        write(STR("<html><head><style>"));
    }

    if (gConfig.noHeader || !gConfig.themeDark || !gConfig.themeLight) {
        write(STR(":root{--no_header: 0;}"));
    }

    write(gConfig.css);
    if (gConfig.tmThemeCount == 0) {
        cascadeGroupStyles(THEME_FALLBACK);
        writeStyleGroups(THEME_FALLBACK);
    } else {
        cascadeGroupStyles(THEME_LIGHT);
        writeStyleGroups(THEME_LIGHT);

        if (gConfig.themeDark) {
            cascadeGroupStyles(THEME_DARK);
            writeStyleGroups(THEME_DARK);
        }
    }
    writeThemeClasses();

    write(STR("</style></head>"));

    MD_PARSER parser = {
        0,
        MD_DIALECT_GITHUB,
        mdEnterBlock,
        mdLeaveBlock,
        mdEnterSpan,
        mdLeaveSpan,
        mdText,
        NULL, NULL
    };

    uint64_t state = 0;
    int err = md_parse(
        gConfig.markdown.buff,
        (MD_SIZE) gConfig.markdown.len,
        &parser,
        &state
    );

    if (err != 0) {
        fclose(gConfig.outFile);
        panic("Failed to parse markdown file, sorry...");
    }

    flush();

    fclose(gConfig.outFile);
    note("\033[1;35mOutput should be ready.\033[0m");

    return 0;

}
