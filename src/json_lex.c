#include "json_lex.h"
#include "main.h"
#include <ctype.h>




void jsonSkip(JsonContext* ctx) {

    while (ctx->pos < ctx->src.len) {

        const char ch = ctx->src.buff[ctx->pos];
        if (isspace(ch) || ch == ',') {
            ctx->pos++;
            continue;
        }

        // skip comments
        if (ch == '/' && ctx->pos + 1 < ctx->src.len) {

            // line comment
            if (ctx->src.buff[ctx->pos + 1] == '/') {
                while (ctx->pos < ctx->src.len &&
                       ctx->src.buff[ctx->pos] != '\n'
                ) ctx->pos++;
                continue;
            }

            // block comment
            if (ctx->src.buff[ctx->pos + 1] == '*') {
                ctx->pos += 2;
                while (ctx->pos + 1 < ctx->src.len &&
                       !(ctx->src.buff[ctx->pos] == '*' &&
                       ctx->src.buff[ctx->pos+1] == '/')
                ) ctx->pos++;
                ctx->pos += 2;
                continue;
            }

            break;
        }

        break;

    }

}

bool jsonIsDelimiter(char ch) {
    return isspace((unsigned char)ch) || ch == ',' || ch == ']' ||
           ch == '}' || ch == ':' || ch == '/' || ch == '\0';
}

// TODO : for now we inplace escape string in src
// buffer, maybe add a flag to disable this behavior
String jsonParseString(JsonContext* ctx) {

    // skip '"'
    ctx->pos++;

    int start = ctx->pos;
    int writeIdx = start;
    while (ctx->pos < ctx->src.len &&
           ctx->src.buff[ctx->pos] != '"'
    ) {

        if (ctx->src.buff[ctx->pos] == '\\' && ctx->pos + 1 < ctx->src.len) {
            ctx->pos++;
            const char ch = ctx->src.buff[ctx->pos];
            switch (ch) {
                case '"':  ctx->src.buff[writeIdx] = '"';  break;
                case '\\': ctx->src.buff[writeIdx] = '\\'; break;
                case '/':  ctx->src.buff[writeIdx] = '/';  break;
                case 'b':  ctx->src.buff[writeIdx] = '\b'; break;
                case 'f':  ctx->src.buff[writeIdx] = '\f'; break;
                case 'n':  ctx->src.buff[writeIdx] = '\n'; break;
                case 'r':  ctx->src.buff[writeIdx] = '\r'; break;
                case 't':  ctx->src.buff[writeIdx] = '\t'; break;
                default:   ctx->src.buff[writeIdx] = ch; break;
            }

        } else {
            ctx->src.buff[writeIdx] = ctx->src.buff[ctx->pos];
        }

        writeIdx++;
        (ctx->pos)++;

    }

    String res = { ctx->src.buff + start, writeIdx - start };
    if (ctx->pos < ctx->src.len) ctx->pos++;

    return res;

}

// Logic to handle true, false, null, and numbers
JsonType jsonParseBareWord(JsonContext* ctx) {
    int start = ctx->pos;
    while (ctx->pos < ctx->src.len && !jsonIsDelimiter(ctx->src.buff[ctx->pos])) {
        ctx->pos++;
    }

    String word = { ctx->src.buff + start, ctx->pos - start };

    if (match(word, "true"))  {
        ctx->value.b = true;
        return JSON_BOOL;
    }

    if (match(word, "false")) {
        ctx->value.b = false;
        return JSON_BOOL;
    }

    if (match(word, "null"))  {
        return JSON_NULL;
    }

    const char ch = word.buff[0];
    if (isdigit(ch) || ch == '-') {
        if (ch == '-') {
            word.buff += 1;
            word.len -= 1;
            ctx->value.n = -stringToUint(word);
        }else {
            ctx->value.n = stringToUint(word);
        }
        return JSON_NUMBER;
    }

    ctx->value.s = word;
    return JSON_ERROR;
}

JsonType jsonNext(JsonContext* ctx) {

    jsonSkip(ctx);
    if (ctx->pos >= ctx->src.len) return JSON_EOF;

    char ch = ctx->src.buff[ctx->pos];
    switch (ch) {
        case '{': ctx->pos++; return JSON_OBJECT_OPEN;
        case '}': ctx->pos++; return JSON_OBJECT_CLOSE;
        case '[': ctx->pos++; return JSON_ARRAY_OPEN;
        case ']': ctx->pos++; return JSON_ARRAY_CLOSE;
        case '"': {
            ctx->value.s = jsonParseString(ctx);
            jsonSkip(ctx);
            if (ctx->pos < ctx->src.len && ctx->src.buff[ctx->pos] == ':') {
                ctx->pos++;
                return JSON_KEY;
            }
            return JSON_STRING;
        }
        default: return jsonParseBareWord(ctx);
    }

}

void jsonSkipValue(JsonContext* ctx, JsonType type) {
    if (type == JSON_OBJECT_OPEN || type == JSON_ARRAY_OPEN) {
        int depth = 1;
        while (depth > 0) {
            JsonType t = jsonNext(ctx);
            if (t == JSON_OBJECT_OPEN || t == JSON_ARRAY_OPEN) depth++;
            else if (t == JSON_OBJECT_CLOSE || t == JSON_ARRAY_CLOSE) depth--;
            else if (t == JSON_EOF) break;
        }
    } else if (type == JSON_KEY) {
        jsonSkipValue(ctx, jsonNext(ctx));
    }
}

void jsAssert(JsonContext* ctx, JsonType provided, JsonType expected) {

    if (provided == expected) return;

    // Here we in slow maner cook error, as who cares anyway..
    // we failed already
    int line = 1;
    int col = 1;
    int lineStart = 0;

    for (int i = 0; i < ctx->pos; i++) {
        if (ctx->src.buff[i] == '\n') {
            line++;
            lineStart = i + 1;
        }
    }
    col = (ctx->pos - lineStart);

    int lineEnd = ctx->pos;
    while (lineEnd < ctx->src.len &&
           ctx->src.buff[lineEnd] != '\n'
    ) {
        lineEnd++;
    }

    // fancy error message
    printf("\n\033[1;31mJSON Error:\033[0m Expected \033[1;32m%s\033[0m, but got \033[1;31m%s\033[0m\n",
            jsonTypeName(expected), jsonTypeName(provided));

    printf("\033[1;34m  --> \033[0mLine %d, Column %d\n", line, col);
    printf("%4d \033[1;34m|\033[0m ", line);

    for (int i = lineStart; i < lineEnd; i++) {
        fputc(ctx->src.buff[i], stdout);
    }
    printf("\n");

    printf("       ");
    for (int i = 0; i < col - 1; i++) putc(' ', stdout);
    printf("\033[1;31m^\033[0m\n\n");
    printf("in file: %.*s", ctx->fname.len, ctx->fname.buff);

    exit(1);

}

void jsonInit(JsonContext* ctx, String src, String fname) {
    ctx->src = src;
    ctx->pos = 0;
    ctx->value.s = (String) { 0 };
    ctx->fname = fname;
}
