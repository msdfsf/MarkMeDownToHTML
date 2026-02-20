#include "theme.h"
#include "main.h"



String cssStyleMap[SG_COUNT] = {
    [SG_NONE]            = STR("sg-none"),

    // Roots
    [SG_COMMENT]         = STR("sg-comment"),
    [SG_ENTITY]          = STR("sg-entity"),
    [SG_INVALID_SCOPE]   = STR("sg-invalid"),
    [SG_KEYWORD]         = STR("sg-keyword"),
    [SG_MARKUP]          = STR("sg-markup"),
    [SG_META]            = STR("sg-meta"),
    [SG_PUNCTUATION]     = STR("sg-punctuation"),
    [SG_STORAGE]         = STR("sg-storage"),
    [SG_STRING]          = STR("sg-string"),
    [SG_SUPPORT]         = STR("sg-support"),
    [SG_VARIABLE]        = STR("sg-variable"),

    // Comments
    [SG_COMMENT_LINE]    = STR("sg-comment-line"),
    [SG_COMMENT_BLOCK]   = STR("sg-comment-block"),
    [SG_COMMENT_DOC]     = STR("sg-comment-doc"),

    // Constants
    [SG_CONSTANT_NUMERIC]   = STR("sg-constant-numeric"),
    [SG_CONSTANT_CHARACTER] = STR("sg-constant-char"),
    [SG_CONSTANT_ESCAPE]    = STR("sg-constant-escape"),
    [SG_CONSTANT_LANGUAGE]  = STR("sg-constant-lang"),
    [SG_CONSTANT_OTHER]     = STR("sg-constant-other"),

    // Entities
    [SG_ENTITY_NAME]           = STR("sg-entity-name"),
    [SG_ENTITY_NAME_FUNCTION]  = STR("sg-entity-name-func"),
    [SG_ENTITY_NAME_TYPE]      = STR("sg-entity-name-type"),
    [SG_ENTITY_NAME_TAG]       = STR("sg-entity-name-tag"),
    [SG_ENTITY_NAME_CLASS]     = STR("sg-entity-name-class"),
    [SG_ENTITY_NAME_NAMESPACE] = STR("sg-entity-name-ns"),
    [SG_ENTITY_OTHER]          = STR("sg-entity-other"),
    [SG_ENTITY_OTHER_ATTR]     = STR("sg-entity-other-attr"),

    // Invalid
    [SG_INVALID_ILLEGAL]    = STR("sg-invalid-illegal"),
    [SG_INVALID_DEPRECATED] = STR("sg-invalid-deprecated"),

    // Keywords
    [SG_KEYWORD_CONTROL]     = STR("sg-keyword-control"),
    [SG_KEYWORD_OPERATOR]    = STR("sg-keyword-operator"),
    [SG_KEYWORD_DECLARATION] = STR("sg-keyword-decl"),
    [SG_KEYWORD_IMPORT]      = STR("sg-keyword-import"),
    [SG_KEYWORD_PACKAGE]     = STR("sg-keyword-pkg"),
    [SG_KEYWORD_OTHER]       = STR("sg-keyword-other"),

    // Markup
    [SG_MARKUP_BOLD]            = STR("sg-markup-bold"),
    [SG_MARKUP_ITALIC]          = STR("sg-markup-italic"),
    [SG_MARKUP_UNDERLINE]       = STR("sg-markup-underline"),
    [SG_MARKUP_STRIKETHROUGH]   = STR("sg-markup-strike"),
    [SG_MARKUP_HEADING]         = STR("sg-markup-heading"),
    [SG_MARKUP_LINK]            = STR("sg-markup-link"),
    [SG_MARKUP_LIST_NUMBERED]   = STR("sg-markup-list-num"),
    [SG_MARKUP_LIST_UNNUMBERED] = STR("sg-markup-list-unnum"),
    [SG_MARKUP_QUOTE]           = STR("sg-markup-quote"),
    [SG_MARKUP_RAW]             = STR("sg-markup-raw"),
    [SG_MARKUP_INSERTED]        = STR("sg-markup-inserted"),
    [SG_MARKUP_DELETED]         = STR("sg-markup-deleted"),
    [SG_MARKUP_CHANGED]         = STR("sg-markup-changed"),
    [SG_MARKUP_OTHER]           = STR("sg-markup-other"),
    [SG_MARKUP_UNDEFINED]       = STR("sg-markup-undef"),

    // Meta
    [SG_META_FUNCTION]      = STR("sg-meta-func"),
    [SG_META_CLASS]         = STR("sg-meta-class"),
    [SG_META_TAG]           = STR("sg-meta-tag"),
    [SG_META_PREPROCESSOR]  = STR("sg-meta-pre"),
    [SG_META_FUNCTION_CALL] = STR("sg-meta-call"),

    // Punctuation
    [SG_PUNCTUATION_DEFINITION]  = STR("sg-punctuation-def"),
    [SG_PUNCTUATION_SECTION]     = STR("sg-punctuation-sec"),
    [SG_PUNCTUATION_SEPARATOR]   = STR("sg-punctuation-sep"),
    [SG_PUNCTUATION_TERMINATOR]  = STR("sg-punctuation-term"),
    [SG_PUNCTUATION_BRACE]       = STR("sg-punctuation-brace"),
    [SG_PUNCTUATION_BRACKET]     = STR("sg-punctuation-bracket"),
    [SG_PUNCTUATION_PARENTHESIS] = STR("sg-punctuation-paren"),

    // Storage
    [SG_STORAGE_TYPE]     = STR("sg-storage-type"),
    [SG_STORAGE_MODIFIER] = STR("sg-storage-mod"),

    // Strings
    [SG_STRING_QUOTED]       = STR("sg-string-quoted"),
    [SG_STRING_SINGLE]       = STR("sg-string-single"),
    [SG_STRING_DOUBLE]       = STR("sg-string-double"),
    [SG_STRING_TRIPLE]       = STR("sg-string-triple"),
    [SG_STRING_UNQUOTED]     = STR("sg-string-unquoted"),
    [SG_STRING_REGEX]        = STR("sg-string-regex"),
    [SG_STRING_INTERPOLATED] = STR("sg-string-interp"),
    [SG_STRING_OTHER]        = STR("sg-string-other"),

    // Support
    [SG_SUPPORT_FUNCTION] = STR("sg-support-func"),
    [SG_SUPPORT_TYPE]     = STR("sg-support-type"),
    [SG_SUPPORT_CLASS]    = STR("sg-support-class"),
    [SG_SUPPORT_VARIABLE] = STR("sg-support-var"),
    [SG_SUPPORT_CONSTANT] = STR("sg-support-const"),
    [SG_SUPPORT_OTHER]    = STR("sg-support-other"),

    // Variables
    [SG_VARIABLE_PARAMETER] = STR("sg-variable-param"),
    [SG_VARIABLE_LANGUAGE]  = STR("sg-variable-lang"),
    [SG_VARIABLE_INSTANCE]  = STR("sg-variable-inst"),
    [SG_VARIABLE_FUNCTION]  = STR("sg-variable-func"),
    [SG_VARIABLE_OTHER]     = STR("sg-variable-other"),

    // UI
    [SG_FOREGROUND] = STR("sg-editor-fg"),
    [SG_BACKGROUND] = STR("sg-editor-bg"),
};

ThemeColorStyle themes[THEME_COUNT][SG_COUNT] = {
    [THEME_FALLBACK] = {
        // --- Root Groups ---
        [SG_COMMENT]        = { STR("#808080"), STR(""), false, false },
        [SG_CONSTANT]       = { STR("#9876aa"), STR(""), false, false },
        [SG_ENTITY]         = { STR("#ffc66d"), STR(""), false, false },
        [SG_INVALID_SCOPE]  = { STR("#ffffff"), STR("#bc3f3c"), false, false },
        [SG_KEYWORD]        = { STR("#cc7832"), STR(""), true,  false },
        [SG_MARKUP]         = { STR("#a9b7c6"), STR(""), false, false },
        [SG_META]           = { STR("#a9b7c6"), STR(""), false, false },
        [SG_PUNCTUATION]    = { STR("#a9b7c6"), STR(""), false, false },
        [SG_STORAGE]        = { STR("#cc7832"), STR(""), true,  false },
        [SG_STRING]         = { STR("#6a8759"), STR(""), false, false },
        [SG_SUPPORT]        = { STR("#ffc66d"), STR(""), false, false },
        [SG_VARIABLE]       = { STR("#a9b7c6"), STR(""), false, false },

        // --- Comment Children ---
        [SG_COMMENT_LINE]   = { STR("#808080"), STR(""), false, false },
        [SG_COMMENT_BLOCK]  = { STR("#808080"), STR(""), false, false },
        [SG_COMMENT_DOC]    = { STR("#629755"), STR(""), false, false },

        // --- Constant Children ---
        [SG_CONSTANT_NUMERIC]   = { STR("#6897bb"), STR(""), false, false },
        [SG_CONSTANT_CHARACTER] = { STR("#6a8759"), STR(""), false, false },
        [SG_CONSTANT_ESCAPE]    = { STR("#cc7832"), STR(""), false, false },
        [SG_CONSTANT_LANGUAGE]  = { STR("#cc7832"), STR(""), true,  false },
        [SG_CONSTANT_OTHER]     = { STR("#9876aa"), STR(""), false, false },

        // --- Entity Children ---
        [SG_ENTITY_NAME]           = { STR("#ffc66d"), STR(""), false, false },
        [SG_ENTITY_NAME_FUNCTION]  = { STR("#ffc66d"), STR(""), false, false },
        [SG_ENTITY_NAME_TYPE]      = { STR("#a9b7c6"), STR(""), false, false },
        [SG_ENTITY_NAME_TAG]       = { STR("#e8bf6a"), STR(""), false, false },
        [SG_ENTITY_NAME_CLASS]     = { STR("#a9b7c6"), STR(""), false, false },
        [SG_ENTITY_NAME_NAMESPACE] = { STR("#a9b7c6"), STR(""), false, false },
        [SG_ENTITY_OTHER]          = { STR("#a9b7c6"), STR(""), false, false },
        [SG_ENTITY_OTHER_ATTR]     = { STR("#bababa"), STR(""), false, false },

        // --- Invalid Children ---
        [SG_INVALID_ILLEGAL]    = { STR("#ffffff"), STR("#bc3f3c"), false, false },
        [SG_INVALID_DEPRECATED] = { STR("#ffffff"), STR("#4b443a"), false, false },

        // --- Keyword Children ---
        [SG_KEYWORD_CONTROL]     = { STR("#cc7832"), STR(""), true,  false },
        [SG_KEYWORD_OPERATOR]    = { STR("#bcbec4"), STR(""), false, false },
        [SG_KEYWORD_DECLARATION] = { STR("#cc7832"), STR(""), true,  false },
        [SG_KEYWORD_IMPORT]      = { STR("#cc7832"), STR(""), true,  false },
        [SG_KEYWORD_PACKAGE]     = { STR("#cc7832"), STR(""), true,  false },
        [SG_KEYWORD_OTHER]       = { STR("#cc7832"), STR(""), true,  false },

        // --- Markup Children ---
        [SG_MARKUP_BOLD]            = { STR("#a9b7c6"), STR(""), true,  false },
        [SG_MARKUP_ITALIC]          = { STR("#a9b7c6"), STR(""), false, true  },
        [SG_MARKUP_UNDERLINE]       = { STR("#a9b7c6"), STR(""), false, false },
        [SG_MARKUP_STRIKETHROUGH]   = { STR("#a9b7c6"), STR(""), false, false },
        [SG_MARKUP_HEADING]         = { STR("#ffc66d"), STR(""), true,  false },
        [SG_MARKUP_LINK]            = { STR("#589df6"), STR(""), false, false },
        [SG_MARKUP_LIST_NUMBERED]   = { STR("#a9b7c6"), STR(""), false, false },
        [SG_MARKUP_LIST_UNNUMBERED] = { STR("#a9b7c6"), STR(""), false, false },
        [SG_MARKUP_QUOTE]           = { STR("#6a8759"), STR(""), false, true  },
        [SG_MARKUP_RAW]             = { STR("#a5c261"), STR(""), false, false },
        [SG_MARKUP_INSERTED]        = { STR("#297b48"), STR(""), false, false },
        [SG_MARKUP_DELETED]         = { STR("#bc3f3c"), STR(""), false, false },
        [SG_MARKUP_CHANGED]         = { STR("#589df6"), STR(""), false, false },
        [SG_MARKUP_OTHER]           = { STR("#a9b7c6"), STR(""), false, false },
        [SG_MARKUP_UNDEFINED]       = { STR("#a9b7c6"), STR(""), false, false },

        // --- Meta Children ---
        [SG_META_FUNCTION]      = { STR("#a9b7c6"), STR(""), false, false },
        [SG_META_CLASS]         = { STR("#a9b7c6"), STR(""), false, false },
        [SG_META_TAG]           = { STR("#e8bf6a"), STR(""), false, false },
        [SG_META_PREPROCESSOR]  = { STR("#bbb529"), STR(""), false, false },
        [SG_META_FUNCTION_CALL] = { STR("#bbb529"), STR(""), false, false },

        // --- Punctuation Children ---
        [SG_PUNCTUATION_DEFINITION]  = { STR("#a9b7c6"), STR(""), false, false },
        [SG_PUNCTUATION_SECTION]     = { STR("#a9b7c6"), STR(""), false, false },
        [SG_PUNCTUATION_SEPARATOR]   = { STR("#bcbec4"), STR(""), false, false },
        [SG_PUNCTUATION_TERMINATOR]  = { STR("#bcbec4"), STR(""), false, false },
        [SG_PUNCTUATION_BRACE]       = { STR("#bcbec4"), STR(""), false, false },
        [SG_PUNCTUATION_BRACKET]     = { STR("#bcbec4"), STR(""), false, false },
        [SG_PUNCTUATION_PARENTHESIS] = { STR("#bcbec4"), STR(""), false, false },

        // --- Storage Children ---
        [SG_STORAGE_TYPE]     = { STR("#cc7832"), STR(""), true,  false },
        [SG_STORAGE_MODIFIER] = { STR("#cc7832"), STR(""), true,  false },

        // --- String Children ---
        [SG_STRING_QUOTED]       = { STR("#6a8759"), STR(""), false, false },
        [SG_STRING_SINGLE]       = { STR("#6a8759"), STR(""), false, false },
        [SG_STRING_DOUBLE]       = { STR("#6a8759"), STR(""), false, false },
        [SG_STRING_TRIPLE]       = { STR("#6a8759"), STR(""), false, false },
        [SG_STRING_UNQUOTED]     = { STR("#6a8759"), STR(""), false, false },
        [SG_STRING_REGEX]        = { STR("#ffc66d"), STR(""), false, false },
        [SG_STRING_INTERPOLATED] = { STR("#cc7832"), STR(""), false, false },
        [SG_STRING_OTHER]        = { STR("#6a8759"), STR(""), false, false },

        // --- Support Children ---
        [SG_SUPPORT_FUNCTION] = { STR("#ffc66d"), STR(""), false, false },
        [SG_SUPPORT_TYPE]     = { STR("#a9b7c6"), STR(""), false, false },
        [SG_SUPPORT_CLASS]    = { STR("#a9b7c6"), STR(""), false, false },
        [SG_SUPPORT_VARIABLE] = { STR("#a9b7c6"), STR(""), false, false },
        [SG_SUPPORT_CONSTANT] = { STR("#9876aa"), STR(""), false, false },
        [SG_SUPPORT_OTHER]    = { STR("#a9b7c6"), STR(""), false, false },

        // --- Variable Children ---
        [SG_VARIABLE_PARAMETER] = { STR("#a9b7c6"), STR(""), false, false },
        [SG_VARIABLE_LANGUAGE]  = { STR("#9876aa"), STR(""), false, false },
        [SG_VARIABLE_INSTANCE]  = { STR("#9876aa"), STR(""), false, false },
        [SG_VARIABLE_FUNCTION]  = { STR("#ffc66d"), STR(""), false, false },
        [SG_VARIABLE_OTHER]     = { STR("#a9b7c6"), STR(""), false, false },

        // --- UI ---
        [SG_FOREGROUND] = { STR("#a9b7c6"), STR(""), false, false },
        [SG_BACKGROUND] = { STR("#2b2b2b"), STR(""), false, false },
    },

    // Specifying {0} for the first element ensures the rest are zeroed.
    [THEME_LIGHT] = { 0 },
    [THEME_DARK]  = { 0 }
};

StyleGroupNode styleGroupTree[SG_COUNT] = {
    [SG_NONE] = { NULL, 0, 0 },

    // --- Roots (Level 1 Chain) ---
    [SG_COMMENT]       = { "comment",     SG_COMMENT_LINE,   SG_CONSTANT },
    [SG_CONSTANT]      = { "constant",    SG_CONSTANT_NUMERIC, SG_ENTITY },
    [SG_ENTITY]        = { "entity",      SG_ENTITY_NAME,    SG_INVALID_SCOPE },
    [SG_INVALID_SCOPE] = { "invalid",     SG_INVALID_ILLEGAL, SG_KEYWORD },
    [SG_KEYWORD]       = { "keyword",     SG_KEYWORD_CONTROL, SG_MARKUP },
    [SG_MARKUP]        = { "markup",      SG_MARKUP_BOLD,    SG_META },
    [SG_META]          = { "meta",        SG_META_FUNCTION,  SG_PUNCTUATION },
    [SG_PUNCTUATION]   = { "punctuation", SG_PUNCTUATION_DEFINITION, SG_STORAGE },
    [SG_STORAGE]       = { "storage",     SG_STORAGE_TYPE,   SG_STRING },
    [SG_STRING]        = { "string",      SG_STRING_QUOTED,  SG_SUPPORT },
    [SG_SUPPORT]       = { "support",     SG_SUPPORT_FUNCTION, SG_VARIABLE },
    [SG_VARIABLE]      = { "variable",    SG_VARIABLE_PARAMETER, 0 },

    // --- Comment Children ---
    [SG_COMMENT_LINE]  = { "line",          0, SG_COMMENT_BLOCK },
    [SG_COMMENT_BLOCK] = { "block",         0, SG_COMMENT_DOC },
    [SG_COMMENT_DOC]   = { "documentation", 0, 0 },

    // --- Constant Children ---
    [SG_CONSTANT_NUMERIC]   = { "numeric",   0, SG_CONSTANT_CHARACTER },
    [SG_CONSTANT_CHARACTER] = { "character", SG_CONSTANT_ESCAPE, SG_CONSTANT_LANGUAGE },
    [SG_CONSTANT_ESCAPE]    = { "escape",    0, 0 },
    [SG_CONSTANT_LANGUAGE]  = { "language",  0, SG_CONSTANT_OTHER },
    [SG_CONSTANT_OTHER]     = { "other",     0, 0 },

    // --- Entity Children ---
    [SG_ENTITY_NAME]           = { "name", SG_ENTITY_NAME_FUNCTION, SG_ENTITY_OTHER },
    [SG_ENTITY_NAME_FUNCTION]  = { "function",  0, SG_ENTITY_NAME_TYPE },
    [SG_ENTITY_NAME_TYPE]      = { "type",      0, SG_ENTITY_NAME_TAG },
    [SG_ENTITY_NAME_TAG]       = { "tag",       0, SG_ENTITY_NAME_CLASS },
    [SG_ENTITY_NAME_CLASS]     = { "class",     0, SG_ENTITY_NAME_NAMESPACE },
    [SG_ENTITY_NAME_NAMESPACE] = { "namespace", 0, 0 },
    [SG_ENTITY_OTHER]          = { "other", SG_ENTITY_OTHER_ATTR, 0 },
    [SG_ENTITY_OTHER_ATTR]     = { "attribute-name", 0, 0 },

    // --- Invalid Children ---
    [SG_INVALID_ILLEGAL]    = { "illegal",    0, SG_INVALID_DEPRECATED },
    [SG_INVALID_DEPRECATED] = { "deprecated", 0, 0 },

    // --- Keyword Children ---
    [SG_KEYWORD_CONTROL]     = { "control",     0, SG_KEYWORD_OPERATOR },
    [SG_KEYWORD_OPERATOR]    = { "operator",    0, SG_KEYWORD_DECLARATION },
    [SG_KEYWORD_DECLARATION] = { "declaration", 0, SG_KEYWORD_IMPORT },
    [SG_KEYWORD_IMPORT]      = { "import",      0, SG_KEYWORD_PACKAGE },
    [SG_KEYWORD_PACKAGE]     = { "package",     0, SG_KEYWORD_OTHER },
    [SG_KEYWORD_OTHER]       = { "other",       0, 0 },

    // --- Markup Children ---
    [SG_MARKUP_BOLD]            = { "bold",        0, SG_MARKUP_ITALIC },
    [SG_MARKUP_ITALIC]          = { "italic",      0, SG_MARKUP_UNDERLINE },
    [SG_MARKUP_UNDERLINE]       = { "underline",   0, SG_MARKUP_STRIKETHROUGH },
    [SG_MARKUP_STRIKETHROUGH]   = { "strikethrough", 0, SG_MARKUP_HEADING },
    [SG_MARKUP_HEADING]         = { "heading",     0, SG_MARKUP_LINK },
    [SG_MARKUP_LINK]            = { "link",        0, SG_MARKUP_LIST_NUMBERED },
    [SG_MARKUP_LIST_NUMBERED]   = { "list",        0, SG_MARKUP_LIST_UNNUMBERED }, // Simplified
    [SG_MARKUP_LIST_UNNUMBERED] = { "list",        0, SG_MARKUP_QUOTE },           // Simplified
    [SG_MARKUP_QUOTE]           = { "quote",       0, SG_MARKUP_RAW },
    [SG_MARKUP_RAW]             = { "raw",         0, SG_MARKUP_INSERTED },
    [SG_MARKUP_INSERTED]        = { "inserted",    0, SG_MARKUP_DELETED },
    [SG_MARKUP_DELETED]         = { "deleted",     0, SG_MARKUP_CHANGED },
    [SG_MARKUP_CHANGED]         = { "changed",     0, SG_MARKUP_OTHER },
    [SG_MARKUP_OTHER]           = { "other",       0, SG_MARKUP_UNDEFINED },
    [SG_MARKUP_UNDEFINED]       = { "undefined",   0, 0 },

    // --- Meta Children ---
    [SG_META_FUNCTION]      = { "function",     0, SG_META_CLASS },
    [SG_META_CLASS]         = { "class",        0, SG_META_TAG },
    [SG_META_TAG]           = { "tag",          0, SG_META_PREPROCESSOR },
    [SG_META_PREPROCESSOR]  = { "preprocessor", 0, SG_META_FUNCTION_CALL },
    [SG_META_FUNCTION_CALL] = { "function-call", 0, 0},

    // --- Punctuation Children ---
    [SG_PUNCTUATION_DEFINITION]  = { "definition",  0, SG_PUNCTUATION_SECTION },
    [SG_PUNCTUATION_SECTION]     = { "section",     0, SG_PUNCTUATION_SEPARATOR },
    [SG_PUNCTUATION_SEPARATOR]   = { "separator",   0, SG_PUNCTUATION_TERMINATOR },
    [SG_PUNCTUATION_TERMINATOR]  = { "terminator",  0, SG_PUNCTUATION_BRACE },
    [SG_PUNCTUATION_BRACE]       = { "section",     0, SG_PUNCTUATION_BRACKET }, // { } often use section
    [SG_PUNCTUATION_BRACKET]     = { "section",     0, SG_PUNCTUATION_PARENTHESIS },
    [SG_PUNCTUATION_PARENTHESIS] = { "section",     0, 0 },

    // --- Storage Children ---
    [SG_STORAGE_TYPE]     = { "type",     0, SG_STORAGE_MODIFIER },
    [SG_STORAGE_MODIFIER] = { "modifier", 0, 0 },

    // --- String Children ---
    [SG_STRING_QUOTED]       = { "quoted",   SG_STRING_SINGLE, SG_STRING_UNQUOTED },
    [SG_STRING_SINGLE]       = { "single",   0, SG_STRING_DOUBLE },
    [SG_STRING_DOUBLE]       = { "double",   0, SG_STRING_TRIPLE },
    [SG_STRING_TRIPLE]       = { "triple",   0, 0 },
    [SG_STRING_UNQUOTED]     = { "unquoted", 0, SG_STRING_REGEX },
    [SG_STRING_REGEX]        = { "regexp",   0, SG_STRING_INTERPOLATED },
    [SG_STRING_INTERPOLATED] = { "interpolated", 0, SG_STRING_OTHER },
    [SG_STRING_OTHER]        = { "other",    0, 0 },

    // --- Support Children ---
    [SG_SUPPORT_FUNCTION] = { "function", 0, SG_SUPPORT_TYPE },
    [SG_SUPPORT_TYPE]     = { "type",     SG_SUPPORT_CLASS, SG_SUPPORT_VARIABLE },
    [SG_SUPPORT_CLASS]    = { "class",    0, 0 },
    [SG_SUPPORT_VARIABLE] = { "variable", 0, SG_SUPPORT_CONSTANT },
    [SG_SUPPORT_CONSTANT] = { "constant", 0, SG_SUPPORT_OTHER },
    [SG_SUPPORT_OTHER]    = { "other",    0, 0 },

    // --- Variable Children ---
    [SG_VARIABLE_PARAMETER] = { "parameter", 0, SG_VARIABLE_LANGUAGE },
    [SG_VARIABLE_LANGUAGE]  = { "language",  0, SG_VARIABLE_INSTANCE },
    [SG_VARIABLE_INSTANCE]  = { "instance",  0, SG_VARIABLE_FUNCTION },
    [SG_VARIABLE_FUNCTION]  = { "function",  0, SG_VARIABLE_OTHER },
    [SG_VARIABLE_OTHER]     = { "other",     0, 0 },
};

void cascadeGroupStyles(ThemeVariant variant) {

    ThemeColorStyle* theme = themes[variant];

    #define INHERIT(parent, child) \
    if (theme[child].color.len == 0) theme[child].color = theme[parent].color; \
    if (theme[child].bg.len == 0)    theme[child].bg    = theme[parent].bg;    \
    theme[child].bold |= theme[parent].bold; \
    theme[child].italic |= theme[parent].italic

    // --- Comments ---
    INHERIT(SG_COMMENT, SG_COMMENT_LINE);
    INHERIT(SG_COMMENT, SG_COMMENT_BLOCK);
    INHERIT(SG_COMMENT, SG_COMMENT_DOC);

    // --- Constants ---
    INHERIT(SG_CONSTANT, SG_CONSTANT_NUMERIC);
    INHERIT(SG_CONSTANT, SG_CONSTANT_CHARACTER);
    INHERIT(SG_CONSTANT_CHARACTER, SG_CONSTANT_ESCAPE); // Nested
    INHERIT(SG_CONSTANT, SG_CONSTANT_LANGUAGE);
    INHERIT(SG_CONSTANT, SG_CONSTANT_OTHER);

    // --- Entity ---
    INHERIT(SG_ENTITY, SG_ENTITY_NAME);
    INHERIT(SG_ENTITY_NAME, SG_ENTITY_NAME_FUNCTION);
    INHERIT(SG_ENTITY_NAME, SG_ENTITY_NAME_TYPE);
    INHERIT(SG_ENTITY_NAME, SG_ENTITY_NAME_TAG);
    INHERIT(SG_ENTITY_NAME, SG_ENTITY_NAME_CLASS);
    INHERIT(SG_ENTITY_NAME, SG_ENTITY_NAME_NAMESPACE);
    INHERIT(SG_ENTITY, SG_ENTITY_OTHER);
    INHERIT(SG_ENTITY_OTHER, SG_ENTITY_OTHER_ATTR);

    // --- Invalid ---
    INHERIT(SG_INVALID_SCOPE, SG_INVALID_ILLEGAL);
    INHERIT(SG_INVALID_SCOPE, SG_INVALID_DEPRECATED);

    // --- Keyword ---
    INHERIT(SG_KEYWORD, SG_KEYWORD_CONTROL);
    INHERIT(SG_KEYWORD, SG_KEYWORD_OPERATOR);
    INHERIT(SG_KEYWORD, SG_KEYWORD_DECLARATION);
    INHERIT(SG_KEYWORD, SG_KEYWORD_IMPORT);
    INHERIT(SG_KEYWORD, SG_KEYWORD_PACKAGE);
    INHERIT(SG_KEYWORD, SG_KEYWORD_OTHER);

    // --- Markup ---
    INHERIT(SG_MARKUP, SG_MARKUP_BOLD);
    INHERIT(SG_MARKUP, SG_MARKUP_ITALIC);
    INHERIT(SG_MARKUP, SG_MARKUP_UNDERLINE);
    INHERIT(SG_MARKUP, SG_MARKUP_STRIKETHROUGH);
    INHERIT(SG_MARKUP, SG_MARKUP_HEADING);
    INHERIT(SG_MARKUP, SG_MARKUP_LINK);
    INHERIT(SG_MARKUP, SG_MARKUP_LIST_NUMBERED);
    INHERIT(SG_MARKUP, SG_MARKUP_LIST_UNNUMBERED);
    INHERIT(SG_MARKUP, SG_MARKUP_QUOTE);
    INHERIT(SG_MARKUP, SG_MARKUP_RAW);
    INHERIT(SG_MARKUP, SG_MARKUP_INSERTED);
    INHERIT(SG_MARKUP, SG_MARKUP_DELETED);
    INHERIT(SG_MARKUP, SG_MARKUP_CHANGED);
    INHERIT(SG_MARKUP, SG_MARKUP_OTHER);
    INHERIT(SG_MARKUP, SG_MARKUP_UNDEFINED);

    // --- Meta ---
    // TODO : not sure
    // INHERIT(SG_META, SG_META_FUNCTION);
    // INHERIT(SG_META, SG_META_CLASS);
    // INHERIT(SG_META, SG_META_TAG);
    // INHERIT(SG_META, SG_META_PREPROCESSOR);

    // --- Punctuation ---
    INHERIT(SG_PUNCTUATION, SG_PUNCTUATION_DEFINITION);
    INHERIT(SG_PUNCTUATION, SG_PUNCTUATION_SECTION);
    INHERIT(SG_PUNCTUATION, SG_PUNCTUATION_SEPARATOR);
    INHERIT(SG_PUNCTUATION, SG_PUNCTUATION_TERMINATOR);
    INHERIT(SG_PUNCTUATION, SG_PUNCTUATION_BRACE);
    INHERIT(SG_PUNCTUATION, SG_PUNCTUATION_BRACKET);
    INHERIT(SG_PUNCTUATION, SG_PUNCTUATION_PARENTHESIS);

    // --- Storage ---
    INHERIT(SG_STORAGE, SG_STORAGE_TYPE);
    INHERIT(SG_STORAGE, SG_STORAGE_MODIFIER);

    // --- Strings ---
    INHERIT(SG_STRING, SG_STRING_QUOTED);
    INHERIT(SG_STRING_QUOTED, SG_STRING_SINGLE);
    INHERIT(SG_STRING_QUOTED, SG_STRING_DOUBLE);
    INHERIT(SG_STRING_QUOTED, SG_STRING_TRIPLE);
    INHERIT(SG_STRING, SG_STRING_UNQUOTED);
    INHERIT(SG_STRING, SG_STRING_REGEX);
    INHERIT(SG_STRING, SG_STRING_INTERPOLATED);
    INHERIT(SG_STRING, SG_STRING_OTHER);

    // --- Support ---
    INHERIT(SG_SUPPORT, SG_SUPPORT_FUNCTION);
    INHERIT(SG_SUPPORT, SG_SUPPORT_TYPE);
    INHERIT(SG_SUPPORT_TYPE, SG_SUPPORT_CLASS);
    INHERIT(SG_SUPPORT, SG_SUPPORT_VARIABLE);
    INHERIT(SG_SUPPORT, SG_SUPPORT_CONSTANT);
    INHERIT(SG_SUPPORT, SG_SUPPORT_OTHER);

    // --- Variable ---
    INHERIT(SG_VARIABLE, SG_VARIABLE_PARAMETER);
    INHERIT(SG_VARIABLE, SG_VARIABLE_LANGUAGE);
    INHERIT(SG_VARIABLE, SG_VARIABLE_INSTANCE);
    INHERIT(SG_VARIABLE, SG_VARIABLE_FUNCTION);
    INHERIT(SG_VARIABLE, SG_VARIABLE_OTHER);

    #undef IS_EMPTY
    #undef INHERIT

}
