#ifndef GENEH_H
#define GENEH_H

#include "collectible.h"

class Geneh : public Collectible {
public:
    Geneh(int x, int y) : Collectible(":/Graphics/graphics/geneh.png") {
        setPos(x, y);
    }
};

#endif // GENEH_H
