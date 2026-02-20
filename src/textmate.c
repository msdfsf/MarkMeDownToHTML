#include "textmate.h"
#include "main.h"
#include "theme.h"
#include <ctype.h>
#define PCRE2_CODE_UNIT_WIDTH 8
#include "../lib/pcre2.h"

#include "textmate.h"
#include "rule.h"
#include "json_lex.h"



Regex tmResolveRegex(String str, uint64_t flags) {
    int errNumber;
    PCRE2_SIZE errOffset;

    // TODO : I guess later have to implement manual line by line
    // scan in write functions to simulate how this suppose to work
    // but for now these flags seesm to work
    pcre2_code* code = pcre2_compile(
        (PCRE2_SPTR) str.buff, str.len,
        flags| PCRE2_MULTILINE | PCRE2_NEWLINE_ANY, //| PCRE2_DOTALL,//| PCRE2_DOTALL,
        &errNumber, &errOffset, NULL
    );


    pcre2_match_data* matchData = pcre2_match_data_create_from_pattern(code, NULL);
    return (Regex) { .code = code, .matchData = matchData };
}

String tmPopSegment(String *scope) {

    String segment = { scope->buff, 0 };

    int i = 0;
    while (i < scope->len && scope->buff[i] != '.') {
        i++;
    }

    segment.len = i;

    if (i < scope->len) {
        scope->buff += (i + 1);
        scope->len -= (i + 1);
    } else {
        scope->len = 0;
    }

    return segment;

}

StyleGroup tmResolveStyle(String str, bool* outIsExact) {
    if (str.len == 0) return SG_NONE;

    StyleGroup bestMatch = SG_NONE;
    bool strictMatch = true;

    uint16_t idx = SG_COMMENT;
    while (str.len > 0) {
        String segment = tmPopSegment(&str);
        bool foundInThisLevel = false;

        while (idx != 0) {
            const StyleGroupNode* node = &styleGroupTree[idx];
            if (match(segment, node->name)) {
                bestMatch = (StyleGroup) idx;

                // advance to the next level down
                idx = node->firstChild;
                foundInThisLevel = true;
                break;
            }

            // next on the same level
            idx = node->nextSibling;
        }

        if (!foundInThisLevel) {
            strictMatch = false;
            break;
        }
    }

    if (outIsExact) *outIsExact = (strictMatch && str.len == 0);

    return bestMatch;
}

RuleID tmParseRule(JsonContext* js, String name, Rule* parent);

// '[' already consumed
void tmParsePatterns(JsonContext* js, Rule* parent) {

    JsonType token = JSON_NONE;

    Rule* lastChild = NULL;
    while (token != JSON_ARRAY_CLOSE && token != JSON_EOF) {

        token = jsonNext(js);
        if (token == JSON_OBJECT_OPEN) {

            RuleID childId = tmParseRule(js, (String) {0, 0}, parent);

            if (!lastChild) {
                parent->firstChild = childId;
            } else {
                lastChild->nextSibling = childId;
            }
            lastChild = getRule(childId);

        } else if (token == JSON_ARRAY_OPEN) {

            jsonSkipValue(js, token);

        }

    }

}

// '{' already consumed
// key is the style group number ex. "1"
// capture object ex. { "name": "keyword.control" }
void tmParseCaptures(JsonContext* js, Rule* parent, int type) {

    RuleCapture* lastCapture = NULL;

    JsonType token = JSON_NONE;
    while (1) {

        token = jsonNext(js);
        if (token == JSON_OBJECT_CLOSE) break;
        jsAssert(js, token, JSON_KEY);

        uint64_t group = stringToUint(js->value.s);

        token = jsonNext(js);
        jsAssert(js, token, JSON_OBJECT_OPEN);

        StyleGroup style = SG_NONE;
        while (1) {

            token = jsonNext(js);
            if (token == JSON_OBJECT_CLOSE) break;
            jsAssert(js, token, JSON_KEY);

            String key = js->value.s;

            // TODO : handle patterns/maybe full rule?
            token = jsonNext(js);
            if (token != JSON_STRING) jsonSkipValue(js, token);

            String val = js->value.s;

            if (match(key, "name")) {
                style = tmResolveStyle(val, NULL);
            }

        }

        RuleCapture capture = { 0 };
        capture.flags = IS_CAPTURE;
        capture.style = style;
        capture.group = group;

        RuleID captureID = poolPush((Rule*) &capture);
        if (!lastCapture) {
            if (type == TM_RU_CAPTURES) {
                parent->capture = captureID;
            } else if (type == TM_RU_BEGIN_CAPTURES) {
                parent->captureBegin = captureID;
            } else if (type == TM_RU_END_CAPTURES) {
                parent->captureEnd = captureID;
            }
            parent->flags = HAS_CAPTURE;
        } else {
            lastCapture->next = captureID;
        }

        lastCapture = (RuleCapture*) getRule(captureID);

    }

}

// '{' already has to be consumed
RuleID tmParseRule(JsonContext* js, String name, Rule* parent) {

    Rule ruleTemplate = { 0 };
    ruleTemplate.parent = parent;
    ruleTemplate.name = name;

    RuleID ruleID = poolPush(&ruleTemplate);
    Rule* rule = getRule(ruleID);

    JsonType token = JSON_NONE;
    while (1) {

        token = jsonNext(js);
        if (token == JSON_OBJECT_CLOSE) break;
        jsAssert(js, token, JSON_KEY);

        String key = js->value.s;
        TMRuleKey ruleKey = TM_RU_NONE;

        if (match(key, "name"))          ruleKey = TM_RU_NAME;
        else if (match(key, "match"))    ruleKey = TM_RU_MATCH;
        else if (match(key, "begin"))    ruleKey = TM_RU_BEGIN;
        else if (match(key, "end"))      ruleKey = TM_RU_END;
        else if (match(key, "include"))  ruleKey = TM_RU_INCLUDE;
        else if (match(key, "patterns")) ruleKey = TM_RU_PATTERNS;
        else if (match(key, "captures")) ruleKey = TM_RU_CAPTURES;
        else if (match(key, "capturesBegin")) ruleKey = TM_RU_BEGIN_CAPTURES;
        else if (match(key, "capturesEnd"))   ruleKey = TM_RU_END_CAPTURES;

        token = jsonNext(js);

        switch(ruleKey) {
            case TM_RU_NAME: {
                jsAssert(js, token, JSON_STRING);
                rule->style = tmResolveStyle(js->value.s, NULL);
                break;
            }

            case TM_RU_CONTENT_NAME: {
                rule->contentStyle = tmResolveStyle(js->value.s, NULL);
                break;
            }

            case TM_RU_MATCH: {
                jsAssert(js, token, JSON_STRING);
                rule->match = tmResolveRegex(js->value.s, 0);
                break;
            }

            case TM_RU_BEGIN: {
                jsAssert(js, token, JSON_STRING);
                rule->begin = tmResolveRegex(js->value.s, 0);
                break;
            }

            case TM_RU_END: {
                jsAssert(js, token, JSON_STRING);
                rule->end = tmResolveRegex(js->value.s, PCRE2_MULTILINE | PCRE2_NOTBOL);
                break;
            }

            case TM_RU_INCLUDE: {
                jsAssert(js, token, JSON_STRING);
                rule->include = js->value.s;
                break;
            }

            case TM_RU_PATTERNS: {
                jsAssert(js, token, JSON_ARRAY_OPEN);
                tmParsePatterns(js, rule);
                break;
            }

            case TM_RU_CAPTURES: {
                jsAssert(js, token, JSON_OBJECT_OPEN);
                tmParseCaptures(js, rule, TM_RU_CAPTURES);
                break;
            }

            case TM_RU_BEGIN_CAPTURES: {
                jsAssert(js, token, JSON_OBJECT_OPEN);
                tmParseCaptures(js, rule, TM_RU_BEGIN_CAPTURES);
                break;
            }

            case TM_RU_END_CAPTURES: {
                jsAssert(js, token, JSON_OBJECT_OPEN);
                tmParseCaptures(js, rule, TM_RU_END_CAPTURES);
                break;
            }

            case TM_RU_NONE: {
                jsonSkipValue(js, token);
            }
        }

    }

    return ruleID;

}

RuleID tmParseRootKey(JsonContext* js, TMRootKey key) {

    switch (key) {
        case TM_RK_NAME: {
            jsAssert(js, jsonNext(js), JSON_STRING);
            break;
        }

        case TM_RK_PATTERN: {
            Rule ruleTemplate = { 0 };
            RuleID ruleID = poolPush(&ruleTemplate);

            Rule* rule = getRule(ruleID);
            jsAssert(js, jsonNext(js), JSON_ARRAY_OPEN);
            tmParsePatterns(js, rule);

            return ruleID;
        }

        case TM_RK_REPOSITORY: {
            Rule ruleTemplate = { 0 };
            RuleID ruleID = poolPush(&ruleTemplate);
            Rule* rule = getRule(ruleID);

            JsonType token = jsonNext(js);
            jsAssert(js, token, JSON_OBJECT_OPEN);

            Rule* lastChild = NULL;
            while (1) {

                token = jsonNext(js);
                if (token == JSON_OBJECT_CLOSE) break;
                jsAssert(js, token, JSON_KEY);

                String name = js->value.s;

                token = jsonNext(js);
                jsAssert(js, token, JSON_OBJECT_OPEN);

                RuleID childID = tmParseRule(js, name, rule);
                if (!lastChild) {
                    rule->firstChild = childID;
                } else {
                    lastChild->nextSibling = childID;
                }
                lastChild = getRule(childID);

            }

            return ruleID;

        }

        default: {
            jsonSkipValue(js, jsonNext(js));
        }
    }

    return 0;
}

Rule* findInRepository(Rule* repository, String name) {

    RuleID ruleID = repository->firstChild;
    while (ruleID != 0) {
        Rule* rule = getRule(ruleID);
        if (rule->flags & IS_CAPTURE) continue;
        if (matchEx(name, rule->name)) {
            return rule;
        }
        ruleID = rule->nextSibling;
    }

    return 0;
}

void link(Rule* dest, Rule* src) {
    RuleID tmp = dest->nextSibling;
    memcpy(dest, src, sizeof(Rule));
    dest->nextSibling = tmp;
}

Rule* tmParseGrammar(String file, String fname) {

    String grammarName;

    RuleID root = 0;
    Rule* repository = NULL;

    JsonContext js;
    jsonInit(&js, file, fname);

    JsonType token = jsonNext(&js);
    jsAssert(&js, token, JSON_OBJECT_OPEN);

    while (1) {

        token = jsonNext(&js);
        if (token == JSON_OBJECT_CLOSE) break;
        jsAssert(&js, token, JSON_KEY);

        const String key = js.value.s;
        TMRootKey rootKey = TM_RK_NONE;

        if      (match(key, "name"))       rootKey = TM_RK_NAME;
        else if (match(key, "scopeName"))  rootKey = TM_RK_SCOPE_NAME;
        else if (match(key, "fileTypes"))  rootKey = TM_RK_FILE_TYPES;
        else if (match(key, "patterns"))   rootKey = TM_RK_PATTERN;
        else if (match(key, "repository")) rootKey = TM_RK_REPOSITORY;
        else if (match(key, "firstLineMatch"))     rootKey = TM_RK_FIRST_LINE_MATCH;
        else if (match(key, "foldingStartMarker")) rootKey = TM_RK_FOLDING_START_MARKER;
        else if (match(key, "foldingStopMarker"))  rootKey = TM_RK_FOLDING_STOP_MARKER;

        RuleID ruleId = tmParseRootKey(&js, rootKey);

        if (rootKey == TM_RK_NAME) grammarName = js.value.s;
        if (rootKey == TM_RK_REPOSITORY) repository = getRule(ruleId);
        else if (rootKey == TM_RK_PATTERN) root = ruleId;

    }

    // now we need to resolve and link references in pool
    RulePoolBlock* block = poolFirst();
    while (block) {

        for (uint64_t i = 0; i < block->bufferPos; i++) {
            Rule* rule = &block->buffer[i];

            String include = rule->include;
            if (include.len <= 0) continue;

            if (match(include, "$self") || match(include, "$base")) {
                rule->firstChild = root;
            } else if (include.len > 1 && include.buff[0] == '#') {
                String searchKey = (String) { include.buff + 1, include.len - 1 };
                Rule* target = findInRepository(repository, searchKey);
                if (target != NULL) {
                    link(rule, target);
                }
            }
            // TODO : external includes
        }

        block = block->next;

    }

    Rule* tmp = getRule(root);
    if (tmp) tmp->name = grammarName;
    return tmp;

}

// If not exact match, return any parent rule
// If exact match, returns it and mark the group in array
bool isExactMatch[SG_COUNT];
StyleGroup tmThemeResolveStyle(String str) {
    bool currentMatch;
    StyleGroup group = tmResolveStyle(str, &currentMatch);
    if (!isExactMatch[group] || currentMatch) {
        isExactMatch[group] = currentMatch;
        return group;
    }
    return SG_NONE;
}

void tmParseThemeScope(JsonContext* js, ThemeColorStyle* style, ThemeVariant variant) {

    JsonType token = jsonNext(js);
    if (token == JSON_STRING) {
        // "scope": "typeA typeB etc.."

        String list = js->value.s;

        int i = 0;
        while (i < list.len) {

            while (i < list.len && (isspace(list.buff[i]) || list.buff[i] == ',')) i++;

            int start = i;
            while (i < list.len && list.buff[i] != ',') i++;

            String singleScope = { list.buff + start, i - start };
            if (singleScope.len > 0) {
                StyleGroup group = tmThemeResolveStyle(singleScope);
                if (group != SG_NONE) themes[variant][group] = *style;
            }
        }

    } else if (token == JSON_ARRAY_OPEN) {
        // "scope": ["typeA", "typeB"]

        while (true) {
            token = jsonNext(js);
            if (token == JSON_ARRAY_CLOSE) break;
            jsAssert(js, token, JSON_STRING);

            StyleGroup group = tmThemeResolveStyle(js->value.s);
            if (group != SG_NONE) themes[variant][group] = *style;
        }

    } else {

        jsonSkipValue(js, token);

    }

}

ThemeColorStyle tmParseThemeSettings(JsonContext* js) {

    ThemeColorStyle style = { 0 };

    JsonType token = jsonNext(js);
    jsAssert(js, token, JSON_OBJECT_OPEN);

    while (1) {

        token = jsonNext(js);
        if (token == JSON_OBJECT_CLOSE) break;
        jsAssert(js, token, JSON_KEY);

        String key = js->value.s;

        token = jsonNext(js);
        if (token != JSON_STRING) {
            jsonSkipValue(js, token);
            continue;
        }

        String val = js->value.s;

        if (match(key, "foreground")) {
            style.color = val;
        } else if (match(key, "background")) {
            style.bg = val;
        } else if (match(key, "fontStyle")) {
            if (match(val, "bold"))   style.bold = true;
            if (match(val, "italic")) style.italic = true;
        }

    }

    return style;

}

// '{' already consumed
void tmParseThemeRule(JsonContext* js, ThemeVariant variant) {

    ThemeColorStyle pendingStyle = { 0 };
    bool hasStyle = false;
    bool hasScope = false;
    int scopePos  = 0;

    while (1) {

        JsonType token = jsonNext(js);
        if (token == JSON_OBJECT_CLOSE) break;
        jsAssert(js, token, JSON_KEY);

        String key = js->value.s;

        if (match(key, "scope")) {
            hasScope = true;

            if (hasStyle) {
                tmParseThemeScope(js, &pendingStyle, variant);
            } else {
                scopePos = js->pos;
                jsonSkipValue(js, JSON_KEY);
            }
        } else if (match(key, "settings")) {
            pendingStyle = tmParseThemeSettings(js);
            hasStyle = true;

            if (hasScope) {
                int currentPos = js->pos;
                js->pos = scopePos;
                tmParseThemeScope(js, &pendingStyle, variant);
                js->pos = currentPos;
            }
        } else {
            jsonSkipValue(js, JSON_KEY);
        }

    }

    if (!hasScope && hasStyle) {
        // assuming global style
        themes[variant][SG_FOREGROUND].color = pendingStyle.color;
        themes[variant][SG_BACKGROUND].bg = pendingStyle.bg;
    }

}

// we basicly just need to search for
// editor.background
// editor.foreground
// so we do it 'by hand'
void tmParseEditorColors(JsonContext* js, ThemeVariant variant) {

    JsonType token = jsonNext(js);
    jsAssert(js, token, JSON_OBJECT_OPEN);

    while (1) {

        token = jsonNext(js);
        if (token == JSON_OBJECT_CLOSE) break;
        jsAssert(js, token, JSON_KEY);

        String key = js->value.s;

        token = jsonNext(js);
        jsAssert(js, token, JSON_STRING);

        if (match(key, "editor.foreground")) {
            themes[variant][SG_FOREGROUND].color = js->value.s;
        } else if (match(key, "editor.background")) {
            themes[variant][SG_BACKGROUND].bg = js->value.s;
        }

    }

}

// There can be two following formats, as I understand
// Modern one:
// {
//  "name": "whatever",
//  "colors": { // Global, usually UI stuff
//    "editor.background": "#1e1e1e",
//    "editor.foreground": "#d4d4d4"
//  },
//  "tokenColors": [ // 'rules' for actual syntax elements
//    {
//      "name": "Comment",
//      "scope": "comment", // Either array or string list
//      "settings": {
//        "foreground": "#6a9955",
//        "fontStyle": "italic"
//      }
//    }
//  ]
// }
// Old one:
// {
//  "settings": [
//   {
//    "settings": { // Global
//     "background": "#1e1e1e"
//    }
//   },
//   {
//    "name": "Comment",
//    "scope": "comment",
//    "settings": {
//    "foreground": "#6a9955",
//    "fontStyle": "italic"
//   }
//  ]
// }

String tmParseTheme(String file, String fname, ThemeVariant variant) {

    String name = { 0 };
    memset(isExactMatch, false, SG_COUNT);

    JsonContext js;
    jsonInit(&js, file, fname);

    JsonType token = jsonNext(&js);
    jsAssert(&js, token, JSON_OBJECT_OPEN);

    while (1) {

        token = jsonNext(&js);
        if (token == JSON_OBJECT_CLOSE) break;
        jsAssert(&js, token, JSON_KEY);

        const String key = js.value.s;
        TMRootKey rootKey = TM_RK_NONE;

        if (match(key, "name")) {
            token = jsonNext(&js);
            jsAssert(&js, token, JSON_STRING);
            name = js.value.s;
            continue;
        }

        if (match(key, "colors")) {
            tmParseEditorColors(&js, variant);
            continue;
        }

        if (!match(key, "settings") && !match(key, "tokenColors")) {
            jsonSkipValue(&js, token);
            continue;
        }

        token = jsonNext(&js);
        jsAssert(&js, token, JSON_ARRAY_OPEN);

        while (1) {

            bool areSettingsReady = false;
            ThemeColorStyle settings;

            token = jsonNext(&js);
            if (token == JSON_ARRAY_CLOSE) break;
            jsAssert(&js, token, JSON_OBJECT_OPEN);

            tmParseThemeRule(&js, variant);

        }

    }

    return name;

}
