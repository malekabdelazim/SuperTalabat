#pragma once

#include "gameobject.h"
#include <QGraphicsPixmapItem>

class Platform : public GameObject {
public:
    Platform(qreal x, qreal y) {
        // use any platform sprite you like
        setPixmap(QPixmap(":/Graphics/graphics/platform.png"));


        setScale(1.2);
        setPos(x, y-(1.2*pixmap().height()));
        setZValue(0);           // behind player but above background if you want
    }

    void update() override {
        // usually static -> nothing to do
    }
};
