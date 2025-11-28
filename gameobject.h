#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include <QGraphicsPixmapItem>
#include <QObject>

// Inherits from QObject (logic) and QGraphicsPixmapItem (visuals)
class GameObject : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
public:
    GameObject(QGraphicsItem* parent = nullptr);
    virtual void update() = 0; // Pure virtual: Children MUST implement this
    void initGraphics(QString path); // Helper to load images
};

#endif // GAMEOBJECT_H
