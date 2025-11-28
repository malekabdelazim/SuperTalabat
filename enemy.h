#ifndef ENEMY_H
#define ENEMY_H

#include "gameobject.h"

// Error Fix 2: Must inherit 'public GameObject' so it can be added to the scene
class Enemy : public GameObject {
    Q_OBJECT
public:
    // Error Fix 1: Define a constructor that accepts x, y (and optional range)
    Enemy(int x, int y, int range = 200);

    // Override the update method from GameObject
    void update() override;

private:
    int startX;
    int patrolRange;
    int speed;
};

#endif // ENEMY_H
