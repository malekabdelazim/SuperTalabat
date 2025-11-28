#include "GameObject.h"
#include <QPixmap>

GameObject::GameObject(QGraphicsItem* parent) : QGraphicsPixmapItem(parent) {}

void GameObject::initGraphics(QString path) {
    QPixmap image(path);

    // --- THE FIX: Resize image if it's too big ---
    // If the image is wider than 100px, shrink it!
    if (image.width() > 100) {
        image = image.scaledToWidth(200, Qt::SmoothTransformation);
    }
    // If it's a block, make it exactly 50x50
    if (path.contains("block")) {
        image = image.scaled(50, 50, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    }

    setPixmap(image);
}
