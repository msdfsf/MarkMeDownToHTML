#include "rule.h"



RulePool gPool;

RulePoolBlock* poolInitBlock() {
    RulePoolBlock* block = malloc(sizeof(RulePoolBlock));
    block->buffer = malloc(RULES_PER_BLOCK * sizeof(Rule));
    block->bufferPos = 0;
    block->next = NULL;
    block->idx = 0;
    return block;
};

void poolInit() {
    gPool.first = poolInitBlock();
    gPool.first->idx = 0;
    gPool.current = gPool.first;
}

RuleID makeRuleID(uint32_t blockIdx, uint64_t entryIdx) {
    RuleID id = ID_NULL_MASK;

    id |= ((uint64_t) blockIdx << 48) & ID_BLOCK_MASK;
    id |= (entryIdx & ID_INDEX_MASK);

    return id;
}

Rule* getRule(RuleID id) {
    if (!(id & ID_NULL_MASK)) return NULL;

    uint32_t blockIdx = (uint32_t) ((id & ID_BLOCK_MASK) >> 48);
    uint64_t entryIdx = (id & ID_INDEX_MASK);

    int idx = 0;
    RulePoolBlock* block = gPool.first;
    while (block) {
        if (idx == blockIdx) {
            return block->buffer + entryIdx;
        }
        block = block->next;
        idx++;
    }

    return NULL;
}

RuleID poolPush(Rule* rule) {
    if (gPool.current->bufferPos > RULES_PER_BLOCK) {
        RulePoolBlock* block = poolInitBlock();
        gPool.current->next = block;
        block->idx = gPool.current->idx + 1;
        gPool.current = block;
    }

    gPool.current->buffer[gPool.current->bufferPos] = *rule;
    gPool.current->bufferPos++;

    return makeRuleID(gPool.current->idx, gPool.current->bufferPos - 1);
}

RulePoolBlock* poolFirst() {
    return gPool.first;
}
