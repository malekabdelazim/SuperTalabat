#ifndef COLLECTIBLE_H
#define COLLECTIBLE_H
#include "gameobject.h"

class Collectible : public GameObject {
public:
    // Constructor now accepts the image path
    Collectible(QString path) {
        initGraphics(path);
    }
    void update() override {}
};

#endif // COLLECTIBLE_H
