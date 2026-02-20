#pragma once
#include "main.h"

typedef enum {
    JSON_NONE = 0,
    JSON_OBJECT_OPEN,
    JSON_OBJECT_CLOSE,
    JSON_ARRAY_OPEN,
    JSON_ARRAY_CLOSE,
    JSON_KEY,    // "key":
    JSON_STRING, // "value"
    JSON_NUMBER,
    JSON_BOOL,
    JSON_NULL,
    JSON_ERROR,
    JSON_EOF
} JsonType;

static const char* jsonTypeName(JsonType type) {
    switch (type) {
        case JSON_OBJECT_OPEN:  return "Object Open '{'";
        case JSON_OBJECT_CLOSE: return "Object Close '}'";
        case JSON_ARRAY_OPEN:   return "Array Open '['";
        case JSON_ARRAY_CLOSE:  return "Array Close ']'";
        case JSON_KEY:          return "Key";
        case JSON_STRING:       return "String";
        case JSON_NUMBER:       return "Number";
        case JSON_BOOL:         return "Boolean";
        case JSON_NULL:         return "Null";
        case JSON_ERROR:        return "Syntax Error";
        case JSON_EOF:          return "End of File";
        default:                return "Unknown";
    }
}

typedef struct {
    String src;
    int pos;
    union {
        String s;
        double n;
        bool   b;
    } value;
    String fname;
} JsonContext;

void     jsonInit(JsonContext* ctx, String src, String fname);
JsonType jsonNext(JsonContext* ctx);
void     jsonSkipValue(JsonContext* ctx, JsonType type);
void     jsAssert(JsonContext* js, JsonType provided, JsonType expected);
