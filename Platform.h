#pragma once

#include "gameobject.h"
#include <QGraphicsPixmapItem>

class Platform : public GameObject {
public:
    Platform(qreal x, qreal y) {
        // use any platform sprite you like
        setPixmap(QPixmap(":/Graphics/graphics/platform.png"));
        setPos(x, y);
        //setPos(x, y-pixmap().height());
        setScale(1.2);
        setZValue(0);           // behind player but above background if you want
    }

    void update() override {
        // usually static -> nothing to do
    }
};
