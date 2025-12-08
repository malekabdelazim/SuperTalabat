#include "enemy.h"

Enemy::Enemy(QString path, int x, int y, int range) : GameObject() {
    initGraphics(path);
    setScale(0.6);

    setPos(x, y- (0.9*pixmap().height()));

    startX = x;
    patrolRange = range;
    speed = 2; // Speed of the Toktok
}

void Enemy::update() {

    if(patrolRange>0){
        setPos(x() + speed, y());

        // turn around if we go too far
        if (x() > startX + patrolRange) {
        speed = -2; // move left
        }
        else if (x() < startX) {
        speed = 2; // Move Right
        }
    }
}
