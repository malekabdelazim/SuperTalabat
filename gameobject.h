#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include <QGraphicsPixmapItem>
#include <QObject>

class GameObject : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
public:
    GameObject(QGraphicsItem* parent = nullptr);
    virtual void update() = 0;
    void initGraphics(QString path); // helper to load images: user by object "talabatdriver"
};

#endif // GAMEOBJECT_H
