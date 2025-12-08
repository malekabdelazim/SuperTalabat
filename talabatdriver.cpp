#include "TalabatDriver.h"
#include "Toktok.h"
#include "Geneh.h"
#include "Omara.h"
#include "Game.h"
#include <QGraphicsScene>
#include <typeinfo>
#include <QKeyEvent>
#include <QSoundEffect>
#include "kameen.h"
#include "koshk.h"

extern Game * game;

TalabatDriver::TalabatDriver() {
    initGraphics(":/Graphics/graphics/tayar.png");
    velocityX = 0;
    velocityY = 0;
    isJumping = false;
    onGround = false;
    isSlowed = false;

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
void TalabatDriver::applySlowEffect() {
    if (!isSlowed) {
        isSlowed = true;
        // Restore speed after 5000ms (5 seconds)
        QTimer::singleShot(5000, this, &TalabatDriver::restoreSpeed);
    }
}

void TalabatDriver::restoreSpeed() {
    isSlowed = false;
}
void TalabatDriver::update() {
    // horizontal movement

    float speedFactor = isSlowed ? 0.4f : 1.0f; // 40% speed if slowed

    // 2. APPLY MOVEMENT WITH FACTOR
    setX(x() + (velocityX * speedFactor));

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
        Kameen* kameen = dynamic_cast<Kameen*>(item);
        if (kameen) {
            applySlowEffect();
            kameen->deleteLater();
            // Optional: Play a "slow down" sound here if you have one
            return;
        }

        // --- NEW: Koshk Collision ---
        if (dynamic_cast<Koshk*>(item)) {
            // Logic: Extra life if < 3, else 200 points
            if (game->getLives() < 3) {
                game->increaseHealth();
            } else {
                game->increaseScore(200);
            }
            coinWinSound.play(); // Reuse coin sound

            scene()->removeItem(item);
            delete item;
            return;
        }
        Toktok* enemy = dynamic_cast<Toktok*>(item);
        if (enemy) {
            // decrease health using the game class
            game->decreaseHealth();
            collisionSound.play();

            if (game->getLives() > 0) {
                setPos(100, 600);
            }
            return;
        }
        Geneh* geneh = dynamic_cast<Geneh*>(item);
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
