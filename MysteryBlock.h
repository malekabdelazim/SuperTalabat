#ifndef MYSTERYBLOCK_H
#define MYSTERYBLOCK_H

#include "block.h"

class MysteryBlock : public Block {
public:
    MysteryBlock() {
        initGraphics(":/Graphics/graphics/mysteryblock.png");
        isActive = true;
    }

    bool isActive; // Becomes false after being hit
};

#endif // MYSTERYBLOCK_H
