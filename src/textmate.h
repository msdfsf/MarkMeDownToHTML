#pragma once

#include "main.h"
#include "rule.h"
#include "theme.h"
#include <stdint.h>

typedef enum {
    TM_RK_NONE,
    TM_RK_NAME,
    TM_RK_SCOPE_NAME,
    TM_RK_FILE_TYPES,
    TM_RK_FOLDING_START_MARKER,
    TM_RK_FOLDING_STOP_MARKER,
    TM_RK_PATTERN,
    TM_RK_FIRST_LINE_MATCH,
    TM_RK_REPOSITORY
} TMRootKey;

typedef enum {
    TM_RU_NONE,
    TM_RU_NAME,
    TM_RU_MATCH,
    TM_RU_BEGIN,
    TM_RU_END,
    TM_RU_PATTERNS,
    TM_RU_CONTENT_NAME,
    TM_RU_CAPTURES,
    TM_RU_BEGIN_CAPTURES,
    TM_RU_END_CAPTURES,
    TM_RU_INCLUDE,
} TMRuleKey;



StyleGroup tmResolveStyle(String str, bool* outIsExact);

// returns root rule
Rule* tmParseGrammar(String file, String fname);
// returns name of the theme if exits
String tmParseTheme(String file, String fname, ThemeVariant variant);
