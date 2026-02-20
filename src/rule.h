#pragma once
#include "main.h"
#include "theme.h"

#define RULES_PER_BLOCK 2048

#define ID_NULL_MASK  (1ULL << 63)
#define ID_BLOCK_MASK 0x7FFF000000000000ULL
#define ID_INDEX_MASK 0x0000FFFFFFFFFFFFULL



typedef enum {
    IS_RULE     = 0,
    IS_CAPTURE  = (1 << 1),
    HAS_CAPTURE = (1 << 2),
} RFlags;

// Bit layout:
// [0]      : first bit — if 0 => NULL (therefore value 0 represents NULL)
// [1..15]  : block index in the pool
// [16..63] : index within the block
typedef uint64_t RuleID;
typedef RuleID RuleCaptureID;

// Just so we don’t have to include that many
// weird definitions. If the project grows, it may be
// good to abstract regexes as a whole, or even
// implement our own engine :P, but for now we chil
typedef struct {
    void* code;
    void* matchData;
} Regex;

// We still use a full slot in the pool
// for this, so this is just future-proofing.
// NOTE : has to be less or equal in size to TMRule.
typedef struct {
    RFlags flags; // has to be first
    uint64_t group;
    StyleGroup style;
    RuleCaptureID next;
} RuleCapture;

typedef struct Rule Rule;
struct Rule {
    RFlags flags; // has to be first
    String name;
    StyleGroup style;
    StyleGroup contentStyle;

    union {
        Regex match;
        Regex begin;
    };
    Regex end;

    String include;

    Rule* parent;

    RuleID firstChild;  // first child in the pool
    RuleID nextSibling; // next rule at the same level

    RuleCaptureID capture;
    RuleCaptureID captureBegin;
    RuleCaptureID captureEnd;
};

// Pool for allocating and storing captures,
// we use so called IDs to reference slots.
//

typedef struct RulePoolBlock RulePoolBlock;
struct RulePoolBlock {
    uint64_t idx;
    Rule* buffer;
    unsigned bufferPos;
    RulePoolBlock* next;
};

typedef struct {
    RulePoolBlock* first;
    RulePoolBlock* current;
} RulePool;



Rule* getRule(RuleID id);
RuleID makeRuleID(uint32_t blockIdx, uint64_t entryIdx);

void           poolInit();
RulePoolBlock* poolInitBlock();
RuleID         poolPush(Rule* rule);
RulePoolBlock* poolFirst();
