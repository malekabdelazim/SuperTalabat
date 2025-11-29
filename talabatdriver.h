#ifndef TALABATDRIVER_H
#define TALABATDRIVER_H

#include "gameobject.h"
#include <QKeyEvent>
#include <QSoundEffect>

class TalabatDriver : public GameObject {
public:
    TalabatDriver();
    void update() override; // Runs 60 times a second

    // Input handling
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    float velocityX;
    float velocityY;

    bool isJumping;
    bool onGround;
    void checkCollisions();

    QSoundEffect coinWinSound;
    QSoundEffect jumpSound;
    QSoundEffect collisionSound;

};
#endif // TALABATDRIVER_H
