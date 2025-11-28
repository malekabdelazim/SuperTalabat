#ifndef COLLECTIBLE_H
#define COLLECTIBLE_H
#include "gameobject.h"

class Collectible : public GameObject {
public:
    Collectible() { initGraphics(":/Graphics/graphics/geneh.png"); }
    void update() override {}
};

#endif // COLLECTIBLE_H
