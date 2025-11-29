#include "TalabatDriver.h"
#include "Block.h"
#include "Enemy.h"
#include "Collectible.h"
#include "Omara.h"
#include "Game.h"
#include <QGraphicsScene>
#include <typeinfo>
#include <QKeyEvent>
#include <QSoundEffect>

extern Game * game;

TalabatDriver::TalabatDriver() {
    initGraphics(":/Graphics/graphics/tayar.png");
    velocityX = 0;
    velocityY = 0;
    isJumping = false;
    onGround = false;

    // rotate around center of sprite
    setTransformOriginPoint(pixmap().width() / 2.0, pixmap().height() / 2.0);
    setFlag(QGraphicsItem::ItemIsFocusable);
    setFocus();

    //sounds
    coinWinSound.setSource(QUrl(QStringLiteral("qrc:/Audio/Audio/coinWin.wav")));
    coinWinSound.setVolume(0.8f);
    jumpSound.setSource(QUrl(QStringLiteral("qrc:/Audio/Audio/jump.wav")));
    jumpSound.setVolume(0.8f);
    collisionSound.setSource(QUrl(QStringLiteral("qrc:/Audio/Audio/collision.wav")));
    collisionSound.setVolume(0.8f);


}

void TalabatDriver::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Left){ velocityX = -5;setTransform(QTransform(-1, 0, 0, 1, pixmap().width(), 0));}
    else if (event->key() == Qt::Key_Right){ velocityX = 5; setTransform(QTransform());}
    else if ((event->key() == Qt::Key_Space ||event->key() == Qt::Key_Up) && onGround) {
        velocityY = -20;
        jumpSound.play();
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
    // horizontal movement
    setX(x() + velocityX);

    // gravity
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
            // decrease health using the game class
            game->decreaseHealth();
            collisionSound.play();

            if (game->getLives() > 0) {
                setPos(100, 600);
            }
            return;
        }
        Collectible* geneh = dynamic_cast<Collectible*>(item);
        if (geneh) {
            // increase score
            game->increaseScore(20);

            coinWinSound.play();

            // remove from screen
            if(scene()) {
                scene()->removeItem(geneh);
            }

            // delete safely
            geneh->deleteLater();

            return;
        }
    }


    // fall to floor
    if (scene()) {
        qreal groundY = 650;               // same as Block y in GameScene
        qreal feetY  = y() + pixmap().height();
        if (feetY > groundY) {
            setY(groundY - pixmap().height());
            velocityY = 0;
            onGround = true;
        }
    }

    // rotation
    qreal targetAngle = 0;

    if (velocityY < -0.1) { // when going up

        targetAngle = -20;      // tilt up
    } else if (velocityY > 0.1 && !onGround) { // when going down

        targetAngle = 20;           // tilt down
    } else { // on ground or almost not moving vertically

        targetAngle = 0;
    }

    setRotation(targetAngle);
}
