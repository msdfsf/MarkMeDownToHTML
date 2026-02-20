#pragma once

#include "main.h"
#include <stdbool.h>

typedef struct {
    String color; // maybe fg?
    String bg;
    bool bold;
    bool italic;
} ThemeColorStyle;

typedef enum {
    THEME_FALLBACK = 0,
    THEME_LIGHT,
    THEME_DARK,
    THEME_COUNT
} ThemeVariant;

typedef struct {
    const char* name;
    uint16_t firstChild;
    uint16_t nextSibling;
} StyleGroupNode;

typedef enum {
    SG_NONE = 0,

    // --- Root Groups ---
    SG_COMMENT,
    SG_CONSTANT,
    SG_ENTITY,
    SG_INVALID_SCOPE,
    SG_KEYWORD,
    SG_MARKUP,
    SG_META,
    SG_PUNCTUATION,
    SG_STORAGE,
    SG_STRING,
    SG_SUPPORT,
    SG_VARIABLE,

    // --- Comment Children ---
    SG_COMMENT_LINE,
    SG_COMMENT_BLOCK,
    SG_COMMENT_DOC,

    // --- Constant Children ---
    SG_CONSTANT_NUMERIC,
    SG_CONSTANT_CHARACTER,
    SG_CONSTANT_ESCAPE,
    SG_CONSTANT_LANGUAGE, // true, false, null
    SG_CONSTANT_OTHER,

    // --- Entity Children ---
    SG_ENTITY_NAME,
    SG_ENTITY_NAME_FUNCTION,
    SG_ENTITY_NAME_TYPE,
    SG_ENTITY_NAME_TAG,
    SG_ENTITY_NAME_CLASS,
    SG_ENTITY_NAME_NAMESPACE,
    SG_ENTITY_OTHER,
    SG_ENTITY_OTHER_ATTR, // attribute-name

    // --- Invalid Children ---
    SG_INVALID_ILLEGAL,
    SG_INVALID_DEPRECATED,

    // --- Keyword Children ---
    SG_KEYWORD_CONTROL,    // if, else, return
    SG_KEYWORD_OPERATOR,   // +, -, AND, OR
    SG_KEYWORD_DECLARATION, // var, let, function
    SG_KEYWORD_IMPORT,     // import, include, use
    SG_KEYWORD_PACKAGE,    // package, namespace, module
    SG_KEYWORD_OTHER,

    // --- Markup Children ---
    SG_MARKUP_BOLD,
    SG_MARKUP_ITALIC,
    SG_MARKUP_UNDERLINE,
    SG_MARKUP_STRIKETHROUGH,
    SG_MARKUP_HEADING,
    SG_MARKUP_LINK,
    SG_MARKUP_LIST_NUMBERED,
    SG_MARKUP_LIST_UNNUMBERED,
    SG_MARKUP_QUOTE,
    SG_MARKUP_RAW,         // inline code and code blocks
    SG_MARKUP_INSERTED,    // diff +
    SG_MARKUP_DELETED,     // diff -
    SG_MARKUP_CHANGED,     // diff mod
    SG_MARKUP_OTHER,
    SG_MARKUP_UNDEFINED,

    // --- Meta Children ---
    SG_META_FUNCTION,
    SG_META_CLASS,
    SG_META_TAG,
    SG_META_PREPROCESSOR,  // #define, #ifdef
    SG_META_FUNCTION_CALL,

    // --- Punctuation Children ---
    SG_PUNCTUATION_DEFINITION,
    SG_PUNCTUATION_SECTION,
    SG_PUNCTUATION_SEPARATOR,
    SG_PUNCTUATION_TERMINATOR,
    SG_PUNCTUATION_BRACE,      // { }
    SG_PUNCTUATION_BRACKET,    // [ ]
    SG_PUNCTUATION_PARENTHESIS, // ( )

    // --- Storage Children ---
    SG_STORAGE_TYPE,       // int, char, class
    SG_STORAGE_MODIFIER,   // static, final, const

    // --- String Children ---
    SG_STRING_QUOTED,
    SG_STRING_SINGLE,
    SG_STRING_DOUBLE,
    SG_STRING_TRIPLE,      // Python/Swift """
    SG_STRING_UNQUOTED,
    SG_STRING_REGEX,
    SG_STRING_INTERPOLATED, // `hello ${name}`
    SG_STRING_OTHER,

    // --- Support Children ---
    SG_SUPPORT_FUNCTION,
    SG_SUPPORT_TYPE,
    SG_SUPPORT_CLASS,
    SG_SUPPORT_VARIABLE,
    SG_SUPPORT_CONSTANT,
    SG_SUPPORT_OTHER,

    // --- Variable Children ---
    SG_VARIABLE_PARAMETER,
    SG_VARIABLE_LANGUAGE,  // this, self, super
    SG_VARIABLE_INSTANCE,  // @name, this.name
    SG_VARIABLE_FUNCTION,  // var that is called
    SG_VARIABLE_OTHER,

    // --- UI/Global Fallbacks ---
    SG_FOREGROUND,
    SG_BACKGROUND,

    SG_COUNT
} StyleGroup;

extern String cssStyleMap[SG_COUNT];
extern ThemeColorStyle themes[THEME_COUNT][SG_COUNT];
extern StyleGroupNode styleGroupTree[SG_COUNT];

void cascadeGroupStyles(ThemeVariant variant);
