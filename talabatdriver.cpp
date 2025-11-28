#include "TalabatDriver.h"
#include "Block.h"
#include "MysteryBlock.h"
#include "Enemy.h"
#include "Floor.h"
#include "Collectible.h"
#include "Omara.h"
#include "Game.h"
#include <QGraphicsScene>
#include <typeinfo>
#include <QKeyEvent>

extern Game * game;

TalabatDriver::TalabatDriver() {
    // Ensure this path matches your qrc file exactly
    // If your image is in the root, use "/tayar.png"
    initGraphics(":/Graphics/graphics/tayar.png");
    velocityX = 0;
    velocityY = 0;
    isJumping = false;
    onGround = false;

    // rotate around center of sprite
    setTransformOriginPoint(pixmap().width() / 2.0, pixmap().height() / 2.0);
    setFlag(QGraphicsItem::ItemIsFocusable);
    setFocus();

}

void TalabatDriver::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Left){ velocityX = -5;setTransform(QTransform(-1, 0, 0, 1, pixmap().width(), 0));}
    else if (event->key() == Qt::Key_Right){ velocityX = 5; setTransform(QTransform());}
    else if ((event->key() == Qt::Key_Space ||event->key() == Qt::Key_Up) && onGround) {
        velocityY = -20;
        onGround = false;
        isJumping = true;
    }
}

void TalabatDriver::keyReleaseEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Left || event->key() == Qt::Key_Right) {
        velocityX = 0;
    }
}
void TalabatDriver::update() {
    // 1) Horizontal movement from key presses
    setX(x() + velocityX);

    // 2) Gravity
    const qreal gravity = 0.8;
    velocityY += gravity;
    setY(y() + velocityY);

    //CHECK END OF LEVEL
    QList<QGraphicsItem*> cols = collidingItems();
    for (QGraphicsItem* item : cols){
        Omara* house = dynamic_cast<Omara*>(item);
        if (house){
            if (game) game->onLevel1Complete();
            return;
        }
        Enemy* enemy = dynamic_cast<Enemy*>(item);
        if (enemy) {
            // Decrease health using the Game class
            game->decreaseHealth();

            if (game->getLives() > 0) {
                setPos(100, 600);
            }
            return;
        }
        Collectible* geneh = dynamic_cast<Collectible*>(item);
        if (geneh) {
            // Increase Score
            game->increaseScore(20);

            // Remove from screen
            if(scene()) {
                scene()->removeItem(geneh);
            }

            // Delete safely (deleteLater prevents crashes if other loops are checking this item)
            geneh->deleteLater();

            return; // Stop checking this item
        }
    }


    // 3) Collision with blocks: stand on top of them
    onGround = false;
    for (QGraphicsItem* item : cols) {
        Floor* f = dynamic_cast<Floor*>(item);
        if (f && velocityY > 0) {          // only when falling down
            qreal floorTop = f->y();
            qreal newY    = floorTop - pixmap().height();
            setY(newY);
            velocityY = 0;
            onGround = true;
        }
    }



    // 4) Fallback floor at y = 450 in case there is no block under feet
    if (scene()) {
        qreal groundY = 650;               // same as Block y in GameScene
        qreal feetY  = y() + pixmap().height();
        if (feetY > groundY) {
            setY(groundY - pixmap().height());
            velocityY = 0;
            onGround = true;
        }
    }

    // 5) NOW decide rotation, after collisions & final velocity
    qreal targetAngle = 0;

    if (velocityY < -0.1) {
        // going up
        targetAngle = -20;          // tilt up
    } else if (velocityY > 0.1 && !onGround) {
        // going down in the air
        targetAngle = 20;           // tilt down
    } else {
        // on ground or almost not moving vertically
        targetAngle = 0;
    }

    setRotation(targetAngle);
}
