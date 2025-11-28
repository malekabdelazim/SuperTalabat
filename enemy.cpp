#include "enemy.h"

// Implementation of the constructor
Enemy::Enemy(int x, int y, int range) : GameObject() {
    // Initialize the graphics (Ensure "toktok.png" is in your resources!)
    initGraphics(":/Graphics/graphics/toktok.png");
    setScale(0.6);

    // Set the position
    setPos(x, y- (0.9*pixmap().height()));

    // Save variables for logic
    startX = x;
    patrolRange = range;
    speed = 2; // Speed of the Toktok
}

void Enemy::update() {
    // Move the enemy
    setPos(x() + speed, y());

    // Patrol Logic: Turn around if we go too far
    if (x() > startX + patrolRange) {
        speed = -2; // Move Left
        // Optional: Flip image to look left
        //setTransform(QTransform(-1, 0, 0, 1, pixmap().width(), 0));
    }
    else if (x() < startX) {
        speed = 2; // Move Right
        setTransform(QTransform()); // Reset flip
    }
}
