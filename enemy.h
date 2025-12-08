#ifndef ENEMY_H
#define ENEMY_H

#include "gameobject.h"

class Enemy : public GameObject {
    Q_OBJECT
public:
    Enemy(QString path, int x, int y, int range = 200); //define position and petrol range

    void update() override;

private:
    int startX;
    int patrolRange;
    int speed;
};


#endif // ENEMY_H
