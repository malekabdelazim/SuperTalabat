#ifndef OMARA_H
#define OMARA_H

#include "gameobject.h"

class Omara : public GameObject {
public:
    Omara() {
        initGraphics(":/Graphics/graphics/omara.png");
        //setScale(1);
        setTransformOriginPoint(pixmap().width()/2, pixmap().height());
    }

    void update() override {}

};

#endif // OMARA_H
