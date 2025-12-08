#ifndef KOSHK_H
#define KOSHK_H

#include "collectible.h"

class Koshk : public Collectible {
public:
    // Pass koshk.png to the base Collectible constructor
    Koshk(int x, int y) : Collectible(":/Graphics/graphics/koshk.png") {
        setPos(x, y-pixmap().height());
    }
};

#endif // KOSHK_H
