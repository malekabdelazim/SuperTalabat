#ifndef KAMEEN_H
#define KAMEEN_H

#include "gameobject.h"

class Kameen : public GameObject {
public:
    Kameen(int x, int y) {
        initGraphics(":/Graphics/graphics/kameen.png");
        setPos(x, y - pixmap().height());
    }
    void update() override {} // It doesn't move
};

#endif // KAMEEN_H
