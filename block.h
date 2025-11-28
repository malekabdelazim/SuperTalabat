#ifndef BLOCK_H
#define BLOCK_H
#include "gameobject.h"

class Block : public GameObject {
public:
    // When created, it loads the block image immediately
    Block() {
        initGraphics(":/Graphics/graphics/hole.png"); }
    void update() override {} // Blocks don't move, so update is empty
};
#endif // BLOCK_H
